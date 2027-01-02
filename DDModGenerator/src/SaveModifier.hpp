#include <cstdint>
#include <iostream>
#include <string>
#include <variant>
#include <vector>
#include <map>
 
struct TwoBool{
    bool a = false;
    bool b = false;
    TwoBool() = default;
    TwoBool(bool a, bool b) : a(a), b(b) {}
};
 
struct TwoInt {
    int32_t a = 0;
    int32_t b = 0;
    TwoInt() = default;
    TwoInt(int32_t a, int32_t b) : a(a), b(b) {}
};
 
 
struct Entry;
typedef std::variant<bool,char,TwoBool,std::string,Entry,int32_t,float,std::vector<int32_t>,std::vector<std::string>,std::vector<float>,TwoInt> Content; 
 
struct Entry{
    bool valid=false;
    std::map<std::string,Content> content;
};
 
struct Trinket{
    std::string id;
    std::string type="trinket";
    int amount=1;
    std::vector<std::string> added_buffs={};
    std::string hero_name="";
    std::string previous_trinket_id = "";
    bool did_transform = false;
    int32_t trinkets_gained_count= 0;
};
 
struct Mission{
    std::string plot_quest_id;
    Entry heroes;
};
 
struct Upgrade{
    Content instance_number=0;
    std::string tree_id; //This will be hashed when saved
    char requirement_code;
    Content is_purchased=true;
};
 
/*
    Journals:
    Journal of Darius : 1-6
    Blackest Fate : 7-11
    A Trampled Journal : 12-15
    Blood Soaked Pages : 16-21
*/
 
class SaveModifier{
private:
    std::string upgrades_path;
    std::string trikets_path;
    std::string journal_path;
    std::string mission_path;
    Entry previous_upgrades;
    Entry previous_trinkets;
    std::vector<int32_t> previous_journal;
public:
    SaveModifier(std::string s="");//path to the save folder
    //Adding stuff when recieveing checks
    void AddUpgrade(Upgrade u);
    void AddTrinket(Trinket t);
    void AddJournal(int j);
    void AddMission(Mission m);
    //Comparing
    Entry GetNewUpgrade();
    Entry GetNewTrinket();
    std::vector<int32_t> GetNewJournal();
    //Removing stuff that need to be removed (Upgrades and Journal entries)
    void RemoveJournal(std::vector<int32_t> j);//takes all obtained jounals and removes others from the list
    //Utils
    int StringHash(const std::string& s);
    Entry GetFileContent(std::string p);
    bool WriteDsonFile(const Entry& root, const std::string& path);
};