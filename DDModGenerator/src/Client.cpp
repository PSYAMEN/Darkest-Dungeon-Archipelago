#include "Client.hpp"
 
#include <chrono>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <thread>
#include <variant>
 
 
Client::Client(std::string save_path,std::string ip,std::string slot_name,std::string passwd){
    FillMaps();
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
        int tree=std::get<int>(upgrade.content.at("tree_id"));
 
        const Content& code=upgrade.content.at("requirement_code");
        std::string level;
        if(auto ch=std::get_if<char>(&code)) level=std::string(1,*ch);
        else if(auto str=std::get_if<std::string>(&code)) level=*str;
 
        for(const auto& [id,key]:UpgradeMap.id_to_location){
            auto colon=key.find(':');
            if(tree==modifier.StringHash(key.substr(0,colon)) && level==key.substr(colon+1)){
                parsed.push_back(key);
            }
        }
    }
    return parsed;
}
 
void Client::GetNewItems(){
    std::lock_guard<std::recursive_mutex> lock(saveMutex);
    for(const auto& trinket:GetNewTrinkets()){
        int64_t id=TrinketMap.location_to_id.at(trinket);
        if(trinket=="ap_dd_trinket"){
            // one trinket id, three locations: take the next unchecked one
            int64_t last=id+2;
            while(id<last && checked.count(id)) id++;
        }
        checked.insert(id);
        AP_SendItem(id);
    }
    for(const auto& upgrade:GetNewUpgrades()){
        AP_SendItem(UpgradeMap.location_to_id.at(upgrade));
    }
}
 
void Client::RecievedItem(int64_t id,bool notif){
    (void)notif;
    std::lock_guard<std::recursive_mutex> lock(saveMutex);
    if(++Recieved[id]<=AllItems[id]) return;    // already delivered
 
    auto found=Items().find(id);
    if(found==Items().end()){
        std::cerr<<"Unknown item id "<<id<<'\n';
        return;
    }
    const ItemInfo& item=found->second;
    if(ScanSaves()) GetNewItems();              // game changes first
 
    int count=AllItems[id]+1;
    switch(item.kind){
        case ItemKind::Upgrade:{
            Upgrade up;
            up.tree_id=item.target;
            up.requirement_code=static_cast<char>(count==1 ? '0' : 'a'+count-2);
            modifier.AddUpgrade(up);
            break;
        }
        case ItemKind::Mission:{
            Mission mission;
            mission.plot_quest_id=item.target;
            modifier.AddMission(mission);
            break;
        }
        case ItemKind::Trinket:{
            Trinket trinket;
            trinket.id=item.target;
            modifier.AddTrinket(trinket);
            break;
        }
        case ItemKind::Journal:
            modifier.AddJournal(item.journal);
            break;
    }
 
    AllItems[id]=count;
    SaveItems();
    ScanSaves();                                // remember our own write
}
 
void Client::ClearAll(){
    std::lock_guard<std::recursive_mutex> lock(saveMutex);
    Recieved.clear();
}
 
void Client::MarkChecked(int64_t id){
    std::lock_guard<std::recursive_mutex> lock(saveMutex);
    checked.insert(id);
}
 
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
 
// Checks the saves twice a second: works on both Linux and Windows
void Client::Exec(){
    while(AP_GetConnectionStatus()!=AP_ConnectionStatus::Authenticated){
        if(AP_GetConnectionStatus()==AP_ConnectionStatus::ConnectionRefused){
            throw std::runtime_error("connection refused");
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
 
    ScanSaves();
    GetNewItems();      // catch up on anything done while the client was closed
 
    bool pending=false;
    while(true){
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::lock_guard<std::recursive_mutex> lock(saveMutex);
        if(ScanSaves()) pending=true;           // the game is still writing
        else if(pending){ GetNewItems(); pending=false; }
    }
}
 