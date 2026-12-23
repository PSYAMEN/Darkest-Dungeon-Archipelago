#include <iostream>
#include <vector>
#include <map>

struct Item{
    std::string original,replacment;
    bool checked;
};

class ModGenerator
{
private:
    std::map<std::string,std::string> items;

    const std::map<std::string,int> APStrings={
        {"Find Necromancer's Collar",4},
        {"Find Prophet's Eye",5},
        {"Find Wilbur's Flag",6},
        {"Find Flesh's Heart",7},
        {"Find Hag's Ladle",8},
        {"Find Fuseman's Matchstick",9},
        {"Find Siren's Conch",10},
        {"Find Crew's Bell",11},
        {"Find Vvulf's Tassel",12},

        {"Tavern (Bar)",14},
        {"Tavern (Gambling)",15},
        {"Tavern (Brothel)",16},

        {"Stage Coach (Network)",18},
        {"Stage Coach (Barracks)",19},
        {"Stage Coach (Recruits)",20},

        {"Nomad Wagon (Network)",22},
        {"Nomad Wagon (Size)",23},

        {"Survivalist (Bonfire)",25},

        {"Blacksmith (Armorsmithing)",27},
        {"Blacksmith (Weaponsmithing)",28},
        {"Blacksmith (Furnace)",29},

        {"Guild (Training)",31},
        {"Guild (Instructor)",32},

        {"Sanitarium (Medical)",34},
        {"Sanitarium (Cells)",35},
        {"Sanitarium (Treatment)",36},

        {"Abbey (Transept)",38},
        {"Abbey (Penance)",39},
        {"Abbey (Cloister)",40},

        {"Find Ancestor's Bottle",42},
        {"Find Ancestor's Candle",43},
        {"Find Ancestor's Coat",44},
        {"Find Ancestor's Handkerchief",45},
        {"Find Ancestor's Lantern",46},
        {"Find Ancestor's Map",47},
        {"Find Ancestor's Mustache Cream",48},
        {"Find Ancestor's Musket Ball",49},
        {"Find Ancestor's Pen",50},
        {"Find Ancestor's Pistol",51},
        {"Find Ancestor's Portrait",52},
        {"Find Ancestor's Scroll",53},
        {"Find Ancestor's Signet Ring",54},
        {"Find Ancestor's Tentacle Idol",55},

        {"Find Distended Crowseye",57},
        {"Find Molted Tailfeather",58},
        {"Find Callous Talon",59},
        {"Find Molted Wingfeather",60},

        {"Find Aria Box",62},
        {"Find Overture Box",63},
        {"Find Crescendo Box",64},

        {"Find Dismas's Head",66},
        {"Find Barristan's Head",67},
        {"Find Junia's Head",68},

        {"Find Tempting Goblet",70},

        {"Find Talismant of the Flame",72},
    };
public:
    Item ParseLine(std::string line);
    std::string ParseKey(std::string key);
    ModGenerator(std::string replacments_path);
    ~ModGenerator();
    void APStringsGenerate(std::string ap_strings_path);
    void APLootSetter(std::string ap_loot_path);
    void APQuestSetter(std::string ap_plot_quest_path);
    void APQuestGenerationSetter(std::string ap_quest_generations_path);
    void Generate(std::string output_path);
};