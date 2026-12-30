#include "Client.hpp"


Client::Client(std::string save_path,std::string ip,std::string,std::string slot_name,std::string passwd=""){
    modifier=SaveModifier(save_path);
    AP_Init(ip.c_str(),"Darkest Dungeon",slot_name.c_str(),passwd.c_str());
    AP_SetItemRecvCallback(RecievedItem);
    AP_SetItemClearCallback(ClearAll);
    AP_SetLocationCheckedCallback(MarkChecked);
    AP_Start();
}

std::vector<std::string> Client::GetNewItems(){
    std::vector<std::string> new_upgrades=GetNewUpgrades();
    std::vector<std::string> new_trinkets=GetNewTrinkets();
    new_trinkets.insert(new_trinkets.begin(),new_upgrades.begin(),new_upgrades.end());
    return new_trinkets;
}


std::vector<std::string> Client::GetNewTrinkets(){
    Entry new_trinkets=modifier.GetNewTrinket();
}

std::vector<std::string> Client::GetNewUpgrades(){
    Entry new_upgrades=modifier.GetNewUpgrade();

}

void Client::RecievedItem(int id,bool notif){

}

void Client::ClearAll(){

}

void Client::MarkChecked(int id){
    
}