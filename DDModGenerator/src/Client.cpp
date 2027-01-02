#include "Client.hpp"

#include <chrono>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <thread>
#include <variant>

#include <poll.h>
#include <sys/inotify.h>
#include <unistd.h>

Client::Client(std::string save_path,std::string ip,std::string slot_name,std::string passwd){
    modifier=SaveModifier(save_path);
    saveDir=save_path;
    itemsFile=saveDir/("ap_items_"+slot_name+".txt");   // delete for a new seed
    LoadItems();
    ScanSaves();    // remember the starting state

    AP_Init(ip.c_str(),"Darkest Dungeon",slot_name.c_str(),passwd.c_str());
    AP_SetItemClearCallback(ClearAll);
    AP_SetItemRecvCallback(RecievedItem);
    AP_SetLocationCheckedCallback(MarkChecked);
    AP_Start();
}

void Client::LoadItems(){
    std::ifstream f(itemsFile);
    int64_t id;
    int count;
    while(f>>id>>count) AllItems[id]=count;
}

void Client::SaveItems(){
    std::ofstream f(itemsFile);
    for(const auto& [id,count]:AllItems) f<<id<<' '<<count<<'\n';
}

std::vector<std::string> Client::GetNewTrinkets(){
    std::vector<std::string> parsed;
    Entry new_trinkets=modifier.GetNewTrinket();

    for(auto& t:new_trinkets.content){
        Entry trinket=std::get<Entry>(t.second);
        std::string id=std::get<std::string>(trinket.content.at("id"));
        if(TrinketMap.location_to_id.count (id)) parsed.push_back(id);
    }
    return parsed;
}

std::vector<std::string> Client::GetNewUpgrades(){
    std::vector<std::string> parsed;
    Entry new_upgrades=modifier.GetNewUpgrade();

    for(auto& full:new_upgrades.content){
        Entry upgrade=std::get<Entry>(full.second);
        for(const auto& [id,tree]:UpgradeMap.id_to_location){
            if(std::get<int>(upgrade.content.at("tree_id"))==modifier.StringHash(tree)){
                parsed.push_back(tree);
            }
        }
    }
    return parsed;
}

void Client::GetNewItems(){
    std::lock_guard<std::recursive_mutex> lock(saveMutex);
    for(const auto& trinket:GetNewTrinkets()){
        AP_SendItem(TrinketMap.location_to_id.at(trinket));
    }
    for(const auto& upgrade:GetNewUpgrades()){
        AP_SendItem(UpgradeMap.location_to_id.at(upgrade));
    }
}

void Client::RecievedItem(int64_t id,bool notif){
    std::lock_guard<std::recursive_mutex> lock(saveMutex);
    if(++Recieved[id]<=AllItems[id]) return;    // already delivered
    if(ScanSaves()) GetNewItems();              // game changes first

    int count=AllItems[id]+1;
    if(UpgradeMap.id_to_location.count(id)){
        Upgrade new_upgrade;
        new_upgrade.tree_id=UpgradeMap.id_to_location.at(id);
        new_upgrade.requirement_code=static_cast<char>(count==1 ? '0' : 'a'+count-2);
        modifier.AddUpgrade(new_upgrade);
    } else if(TrinketMap.id_to_location.count(id)){
        Trinket new_trinket;
        new_trinket.id=TrinketMap.id_to_location.at(id);
        modifier.AddTrinket(new_trinket);
    }
    // other items (journals) are only counted

    AllItems[id]=count;
    SaveItems();
    ScanSaves();                                // remember our own write
}

void Client::ClearAll(){
    std::lock_guard<std::recursive_mutex> lock(saveMutex);
    Recieved.clear();
}

void Client::MarkChecked(int64_t id){}

bool Client::ScanSaves(){
    std::lock_guard<std::recursive_mutex> lock(saveMutex);
    bool changed=false;
    for(const auto& e:std::filesystem::directory_iterator(saveDir)){
        std::string name=e.path().filename().string();
        if(name.rfind("persist.",0)!=0 || e.path().extension()!=".json") continue;
        std::ifstream f(e.path(),std::ios::binary);
        std::string data((std::istreambuf_iterator<char>(f)),{});
        size_t h=std::hash<std::string>{}(data);
        auto it=known.find(name);
        if(it==known.end() || it->second!=h) changed=true;
        known[name]=h;
    }
    return changed;
}

void Client::Exec(){
    int fd=inotify_init1(IN_CLOEXEC);
    if(fd<0) throw std::runtime_error("inotify_init1 failed");
    if(inotify_add_watch(fd,saveDir.c_str(),IN_CLOSE_WRITE|IN_MOVED_TO)<0){
        close(fd);
        throw std::runtime_error("cannot watch save folder");
    }

    while(AP_GetConnectionStatus()!=AP_ConnectionStatus::Authenticated){
        if(AP_GetConnectionStatus()==AP_ConnectionStatus::ConnectionRefused){
            close(fd);
            throw std::runtime_error("connection refused");
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    ScanSaves();
    GetNewItems();      // catch up on anything done while the client was closed

    alignas(inotify_event) char buf[4096];
    pollfd pfd{fd,POLLIN,0};
    while(read(fd,buf,sizeof(buf))>0){          // wait for a change
        while(poll(&pfd,1,300)>0){              // wait until writes stop
            if(read(fd,buf,sizeof(buf))<=0) break;
        }
        std::lock_guard<std::recursive_mutex> lock(saveMutex);
        if(ScanSaves()) GetNewItems();
    }
    close(fd);
}