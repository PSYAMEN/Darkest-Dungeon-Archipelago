#include <map>
#include <iostream>

#include "SaveModifier.hpp"
#include "../APCpp/Archipelago.h"


struct UpgradeLevel{
    std::string tree;
    char requierment='a';

    UpgradeLevel(std::string t){
        tree=t;
    }
};

struct DualMap {
    std::map<int64_t, std::string> id_to_location;
    std::map<std::string, int64_t> location_to_id;

    void add(int64_t id, const std::string& location) {
        location_to_id[location]=id;
        id_to_location[id]=location;
    }
};

class Client{
private:
    static DualMap UpgradeMap;
    static DualMap TrinketMap;
    static SaveModifier modifier;
    static std::map<int,int> Recieved;
    static std::map<int,int> AllItems;
public:
    Client(std::string save_path,std::string ip,std::string,std::string slot_name,std::string passwd="");
    //AP add item
    static void GetNewItems();
    static std::vector<std::string> GetNewTrinkets();//parses the new Trinkets to get the itmes it sends
    static std::vector<std::string> GetNewUpgrades();//parses the new Upgrades to get the itmes it sends
    static void RecievedItem(int id,bool notif);//called to use midifier to send item to save file
    static void ClearAll();//does nothing caus uhh darkest dunegon is a pain in the ass
    static void MarkChecked(int id);
};