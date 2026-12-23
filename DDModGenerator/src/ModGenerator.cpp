#include "ModGenerator.hpp"

#include <fstream>
#include <cstdlib>
#include <filesystem>

namespace fs = std::filesystem;

Item ModGenerator::ParseLine(std::string line){
    std::string original;
    std::string replacment;
    int split=line.find(',');
    original=line.substr(0,split);
    replacment=line.substr(split+1,line.length());
    return Item({original,replacment,false});
};

std::string ModGenerator::ParseKey(std::string key){
    std::string newkey;
    if(key.contains("Defeat") || key.contains("A Trampled Journal") || key.contains("Blood Soaked Pages") || key.contains("Journal of Darius") || key.contains("The Blackest of Fates") || key.contains("Darkest Dungeon Assault")){
        return "no";
    }
    if(key.contains("Upgrade")){
        std::string newkey;
        int split=key.find(" -");
        newkey=key.substr(0,split);
        key=newkey;
    }
    if(key.contains("Talismant of the Flame")){
        key=key.substr(0,27);
    }
    return key;
}

ModGenerator::ModGenerator(std::string replacments_path){
    std::ifstream content(replacments_path);
    std::string line;
    Item temp;
    while (getline (content, line)) {
        temp=ParseLine(line);
        std::string key=ParseKey(temp.original);
        if (key!="no"){
            if(items.find(key) != items.end()){
                if (!items[key].contains("1-"))items[key].insert(0,"1-");
                std::string temp_string="\n";
                temp_string.append(1,temp.original.back());
                temp_string.append("-"+temp.replacment);
                items[key].append(temp_string);
            }
            else{
                items[key]=temp.replacment;
            }
        }
    }
    //for (auto i : items){
    //    std::cout<<i.first<<std::endl;
    //}
    content.close();
}

ModGenerator::~ModGenerator(){
}

void ModGenerator::APStringsGenerate(std::string ap_strings_path){
    std::ifstream base_file("../base/archipelago_items_base.string_table.xml");
    
    std::vector<std::string> file_content;
    std::string line;

    while(getline(base_file,line)){
        file_content.push_back(line);
    }
    base_file.close();
    for( auto item : items){
        std::string& new_line=file_content[APStrings.find(item.first)->second-1];
        new_line.replace(new_line.find("placeholder"),11,item.second);
    }
    std::ofstream 
        output_file(ap_strings_path);
    for(auto i : file_content){
        if(!i.contains("placeholder"))output_file<<i<<'\n';
    }
    output_file.close();
}



void ModGenerator::APLootSetter(std::string ap_loot_path){
    bool ancestral=items.find("Find Ancestor's Pen")!=items.end();
    bool ancestral_shuffler=items.find("Find Ancestor's Bottle")!=items.end();
    bool madman=items.find("Find Aria Box")!=items.end();
    bool collector=items.find("Find Dismas's Head")!=items.end();
    bool courtier=items.find("Find Tempting Goblet")!=items.end();

    if(ancestral || ancestral_shuffler || madman || collector || courtier){
        std::ofstream output_file(ap_loot_path);
        std::ifstream base_file("../base/loot.json");
        std::string line;
        while(getline(base_file,line)){
            if(line.contains("ancestral\"") && ancestral){line.replace(line.find("ancestral\""),10,"ap_ancestral\"");}
            if(line.contains("ancestral_shambler") && ancestral_shuffler){line.replace(line.find("ancestral_shambler"),18,"ap_ancestral_shambler");}
            if(line.contains("madman") && madman){line.replace(line.find("madman"),6,"ap_madman");}
            if(line.contains("collector") && collector){line.replace(line.find("collector"),9,"ap_collector");}
            if(line.contains("courtier") && courtier){line.replace(line.find("courtier"),8,"ap_courtier");}
            output_file<<line<<std::endl;
        }
        output_file.close();
        base_file.close();
    }
}
void ModGenerator::APQuestSetter(std::string ap_plot_quest_path){
    bool boss_crew=items.find("Find Crew's Bell")!=items.end();
    bool boss_siren=items.find("Find Siren's Conch")!=items.end();
    bool boss_cannon=items.find("Find Fuseman's Matchstick")!=items.end();
    bool boss_hag=items.find("Find Hag's Ladle")!=items.end();
    bool boss_necromancer=items.find("Find Necromancer's Collar")!=items.end();
    bool boss_prophet=items.find("Find Prophet's Eye")!=items.end();
    bool boss_wilbur=items.find("Find Wilbur's Flag")!=items.end();
    bool boss_flesh=items.find("Find Flesh's Heart")!=items.end();
    bool boss_tassle=items.find("Find Vvulf's Tassel")!=items.end();
    bool dd_trinket=items.find("Find Talismant of the Flame")!=items.end();
    bool crow=items.find("Find Distended Crowseye")!=items.end();
 

    if(boss_crew || boss_siren || boss_cannon || boss_hag || boss_necromancer || boss_prophet || boss_wilbur || boss_flesh || boss_tassle || dd_trinket || crow){
        std::ofstream output_file(ap_plot_quest_path);
        std::ifstream base_file("../base/quest.plot_quests.json");
        std::string line;
        while(getline(base_file,line)){
            if(line.contains("\"rarity\": \"crow\"") && crow){line.replace(line.find("\"crow\""),6,"\"ap_crow\"");}
            if(line.contains("boss_crew") && boss_crew){line.replace(line.find("boss_crew"),9,"ap_boss_crew");}
            if(line.contains("boss_siren") && boss_siren){line.replace(line.find("boss_siren"),10,"ap_boss_siren");}
            if(line.contains("boss_cannon") && boss_cannon){line.replace(line.find("boss_cannon"),11,"ap_boss_cannon");}
            if(line.contains("boss_hag") && boss_hag){line.replace(line.find("boss_hag"),8,"ap_boss_hag");}
            if(line.contains("boss_necromancer") && boss_necromancer){line.replace(line.find("boss_necromancer"),16,"ap_boss_necromancer");}
            if(line.contains("boss_prophet") && boss_prophet){line.replace(line.find("boss_prophet"),12,"ap_boss_prophet");}
            if(line.contains("boss_wilbur") && boss_wilbur){line.replace(line.find("boss_wilbur"),11,"ap_boss_wilbur");}
            if(line.contains("boss_flesh") && boss_flesh){line.replace(line.find("boss_flesh"),10,"ap_boss_flesh");}
            if(line.contains("boss_tassle") && boss_tassle){line.replace(line.find("boss_tassle"),11,"ap_boss_tassle");}
            if(line.contains("\"id\": \"dd_trinket\"") && dd_trinket){line.replace(line.find("\"id\": \"dd_trinket\""),18,"\"id\": \"ap_dd_trinket\"");}
            if(line.contains("trinket_unlock") && dd_trinket){line.replace(line.find("trinket_unlock"),14,"trinket");}
            output_file<<line<<std::endl;        
        }
        output_file.close();
        base_file.close();
    }
}
void ModGenerator::APQuestGenerationSetter(std::string ap_quest_generations_path){
    bool ancestral=items.find("Find Ancestor's Pen")!=items.end();
    if(ancestral){
        std::ofstream output_file(ap_quest_generations_path);
        std::ifstream base_file("../base/quest.generation.json");
        std::string line;
        while(getline(base_file,line)){
            if(line.contains("ancestral") && ancestral){line.replace(line.find("ancestral"),9,"ap_ancestral");}
            output_file<<line<<std::endl;
        }
        output_file.close();
        base_file.close();
    }
}

void ModGenerator::Generate(std::string output_path){
    APStringsGenerate(output_path+"/localization/archipelago_items.string_table.xml");
    APLootSetter(output_path+"/loot/loot.json");
    APQuestSetter(output_path+"/campaign/quest/quest.plot_quests.json");
    APQuestGenerationSetter(output_path+"/campaign/quest/quest.generation.json");
    std::string localization="cd ";
    localization.append(output_path);
    localization.append("/localization");

    fs::current_path("../localization");
    fs::path start = fs::current_path();
    std::cout<<start<<std::endl;
    
    fs::current_path(fs::path(output_path) / "localization");
    std::cout<<fs::current_path()<<std::endl;
    std::string compile="wine ";
    compile.append(start / "localization.exe -prefix AP_Test");
    std::cout<<compile<<std::endl;
    std::system(compile.c_str());

    fs::current_path("..");
    std::system("find . -type f ! -name modfiles.txt -printf '%P %s\\n' > modfiles.txt");

    fs::current_path(start);
};