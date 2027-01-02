#pragma once
 
#include <cstdint>
#include <filesystem>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
 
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
 
enum class ItemKind { Upgrade, Mission, Trinket, Journal };
 
struct ItemInfo{
    ItemKind kind;
    std::string target;     // ap_ tree, quest id or trinket id
    int journal;            // journal number
};
 
class Client{
private:
    inline static DualMap UpgradeMap;   // fill with add() before creating the Client
    inline static DualMap TrinketMap;
    inline static SaveModifier modifier;
    inline static std::map<int64_t,int> Recieved;   // listed by the server this connection
    inline static std::map<int64_t,int> AllItems;   // delivered to the save, ever
 
    inline static std::filesystem::path saveDir;
    inline static std::filesystem::path itemsFile;
    inline static std::recursive_mutex saveMutex;
    inline static std::unordered_map<std::string,size_t> known;
 
    inline static std::set<int64_t> checked;        // locations the server has
 
    static void FillMaps();
    static const std::map<int64_t,ItemInfo>& Items();
    static void LoadItems();
    static void SaveItems();
public:
    Client(std::string save_path,std::string ip,std::string slot_name,std::string passwd="");
    static void GetNewItems();      // sends completed locations
    static std::vector<std::string> GetNewTrinkets();
    static std::vector<std::string> GetNewUpgrades();
    static void RecievedItem(int64_t id,bool notif);
    static void ClearAll();
    static void MarkChecked(int64_t id);
    static void Exec();             // blocks while watching the saves
    static bool ScanSaves();
};
 