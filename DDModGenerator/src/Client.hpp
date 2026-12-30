#include <map>
#include <iostream>

#include "SaveModifier.hpp"
#include "../APCpp/Archipelago.h"

class Client{
private:
    static std::map<std::string,std::string> UpgradeMap;
    static std::map<std::string,std::string> TrinketMap;
    static SaveModifier modifier;
public:
    Client(std::string save_path,std::string ip,std::string,std::string slot_name,std::string passwd="");
    //AP add item
    static std::vector<std::string> GetNewItems();
    static std::vector<std::string> GetNewTrinkets();//parses the new Trinkets to get the itmes it sends
    static std::vector<std::string> GetNewUpgrades();//parses the new Upgrades to get the itmes it sends
    static void RecievedItem(int id,bool notif);//called to use midifier to send item to save file
    static void ClearAll();//does nothing caus uhh darkest dunegon is a pain in the ass
    static void MarkChecked(int id);
};