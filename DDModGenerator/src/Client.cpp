#include "Client.hpp"

#include <algorithm>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>
#include <algorithm>
#include <variant>
#include <vector>
#include <map>

Client::Client(std::string save_path,std::string ip,std::string,std::string slot_name,std::string passwd){
    modifier=SaveModifier(save_path);

    std::vector<std::string> upgrade_strings=GetNewUpgrades();
    for(auto upgrade:UpgradeMap.id_to_location){
        if(std::find(upgrade_strings.begin(),upgrade_strings.end(),upgrade.second)!=upgrade_strings.end()){
            if(AllItems.find(upgrade.first)==AllItems.end()){
                AllItems[upgrade.first]=0;
            }
            AllItems[upgrade.first]++;
        }
    }

    std::vector<std::string> trinket_strings=GetNewTrinkets();
    for(auto trinket:TrinketMap.id_to_location){
        if(std::find(trinket_strings.begin(),trinket_strings.end(),trinket.second)!=trinket_strings.end()){
            if(AllItems.find(trinket.first)==AllItems.end()){
                AllItems[trinket.first]=0;
            }
            AllItems[trinket.first]++;
        }
    }

    AP_Init(ip.c_str(),"Darkest Dungeon",slot_name.c_str(),passwd.c_str());
    AP_SetItemRecvCallback(RecievedItem);
    AP_SetItemClearCallback(ClearAll);
    AP_SetLocationCheckedCallback(MarkChecked);
    AP_Start();
}



std::vector<std::string> Client::GetNewTrinkets(){
    Entry new_trinkets=modifier.GetNewTrinket();

    std::vector<std::string> new_trinkets_parsed;

    for(auto t:new_trinkets.content){
        Entry trinket=std::get<Entry>(t.second);
        if(TrinketMap.location_to_id.find(std::get<std::string>(trinket.content.at("id")))!=TrinketMap.location_to_id.end()){
            new_trinkets_parsed.push_back(std::get<std::string>(trinket.content.at("id")));
        }
    }

    return new_trinkets_parsed;
}
    


std::vector<std::string> Client::GetNewUpgrades(){

    Entry new_upgrades=modifier.GetNewUpgrade();


    std::vector<std::string> new_trinkets_parsed;
    for(auto upgrade_full:new_upgrades.content){
        Entry upgrade=std::get<Entry>(upgrade_full.second);
        for(auto upgrade_id:UpgradeMap.id_to_location){
            if(std::get<int>(upgrade.content.at("tree"))==modifier.StringHash(upgrade_id.second)){
                new_trinkets_parsed.push_back(upgrade_id.second);
            }
        }
    }

    return new_trinkets_parsed;
}

void Client::GetNewItems(){
    for(auto trinket_string:GetNewTrinkets()){
        AP_SendItem(TrinketMap.location_to_id[trinket_string]);
    }
    for(auto upgrade_location:GetNewUpgrades()){
        AP_SendItem(UpgradeMap.location_to_id[upgrade_location]);

    }
}

void Client::RecievedItem(int id,bool notif){
    //check if its a Trinket or an Upgrade (We do not care for journals atm and will just ignore them if they come in)
    if(Recieved.find(id)!=Recieved.end()){
        if(Recieved[id]<= AllItems[id]) return;
    }
    if(AllItems.find(id)==AllItems.end()) AllItems[id]=0;
    if(Recieved.find(id)==Recieved.end()) Recieved[id]=0;
    AllItems[id]++;
    Recieved[id]++;
    if (UpgradeMap.id_to_location.find(id)!=UpgradeMap.id_to_location.end()){
        Upgrade new_upgrade;
        new_upgrade.tree_id=UpgradeMap.id_to_location[id];
        new_upgrade.requirement_code=AllItems[id]==1? '0':'a'+AllItems[id]-1;

        modifier.AddUpgrade(new_upgrade);
    }
    if (TrinketMap.id_to_location.find(id)!=TrinketMap.id_to_location.end()){
        Trinket new_trinket;
        new_trinket.id=TrinketMap.id_to_location[id];
        new_trinket.id=TrinketMap.id_to_location[id];

        modifier.AddTrinket(new_trinket);
    }
}

void Client::ClearAll(){
    Recieved.clear();
}

void Client::MarkChecked(int id){

}