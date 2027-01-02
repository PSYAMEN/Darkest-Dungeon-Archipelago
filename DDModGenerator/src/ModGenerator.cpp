#include "ModGenerator.hpp"
 
#include <fstream>
#include <cstdlib>
#include <filesystem>
#include <set>
 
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
    if(key.contains("A Trampled Journal")|| key.contains("Blood Soaked Pages") || key.contains("Journal of Darius") || key.contains("The Blackest of Fates")){
        return "no";
    }
    if(key.contains("Upgrade")){
        std::string newkey;
        int split=key.find(" -");
        key=key.substr(0,split);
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
            if(key=="Players"){
                while (temp.replacment.find(',')!=std::string::npos){
                    players.push_back(temp.replacment.substr(0,temp.replacment.find(',')));
                    temp.replacment=temp.replacment.substr(temp.replacment.find(',')+1,temp.replacment.length());
                }
 
                players.push_back(temp.replacment.substr(0,temp.replacment.length()));
            }
            else if(items.find(key) != items.end()){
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
    content.close();
}
 
ModGenerator::~ModGenerator(){
}
 
void ModGenerator::APStringsGenerate(std::string ap_strings_path){
    std::ifstream base_file("./base/archipelago_items_base.string_table.xml");
    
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
        std::ifstream base_file("./base/loot.json");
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
    bool vvulf=items.find("Defeat Vvulf")!=items.end();
 
    // open = no gate: nothing to unlock, or its location is not in items
    std::set<std::string> open;
    if(items.find("Defeat Necromancer - 1")==items.end()){open.insert("plot_kill_necromancer_1");}
    if(items.find("Defeat Necromancer - 2")==items.end()){open.insert("plot_kill_necromancer_2");}
    if(items.find("Defeat Necromancer - 3")==items.end()){open.insert("plot_kill_necromancer_3");}
    if(items.find("Defeat Prophet - 1")==items.end()){open.insert("plot_kill_prophet_1");}
    if(items.find("Defeat Prophet - 2")==items.end()){open.insert("plot_kill_prophet_2");}
    if(items.find("Defeat Prophet - 3")==items.end()){open.insert("plot_kill_prophet_3");}
    if(items.find("Defeat Hag - 1")==items.end()){open.insert("plot_kill_hag_1");}
    if(items.find("Defeat Hag - 2")==items.end()){open.insert("plot_kill_hag_2");}
    if(items.find("Defeat Hag - 3")==items.end()){open.insert("plot_kill_hag_3");}
    if(items.find("Defeat Pounder - 1")==items.end()){open.insert("plot_kill_brigand_cannon_1");}
    if(items.find("Defeat Pounder - 2")==items.end()){open.insert("plot_kill_brigand_cannon_2");}
    if(items.find("Defeat Pounder - 3")==items.end()){open.insert("plot_kill_brigand_cannon_3");}
    if(items.find("Defeat Swine - 1")==items.end()){open.insert("plot_kill_swine_prince_1");}
    if(items.find("Defeat Swine - 2")==items.end()){open.insert("plot_kill_swine_prince_2");}
    if(items.find("Defeat Swine - 3")==items.end()){open.insert("plot_kill_swine_prince_3");}
    if(items.find("Defeat Flesh - 1")==items.end()){open.insert("plot_kill_formless_flesh_1");}
    if(items.find("Defeat Flesh - 2")==items.end()){open.insert("plot_kill_formless_flesh_2");}
    if(items.find("Defeat Flesh - 3")==items.end()){open.insert("plot_kill_formless_flesh_3");}
    if(items.find("Defeat Siren - 1")==items.end()){open.insert("plot_kill_siren_1");}
    if(items.find("Defeat Siren - 2")==items.end()){open.insert("plot_kill_siren_2");}
    if(items.find("Defeat Siren - 3")==items.end()){open.insert("plot_kill_siren_3");}
    if(items.find("Defeat Crew - 1")==items.end()){open.insert("plot_kill_drowned_crew_1");}
    if(items.find("Defeat Crew - 2")==items.end()){open.insert("plot_kill_drowned_crew_2");}
    if(items.find("Defeat Crew - 3")==items.end()){open.insert("plot_kill_drowned_crew_3");}
    if(items.find("Complete Darkest Dungeon Assault 1")==items.end()){open.insert("plot_darkest_dungeon_1");}
    if(items.find("Complete Darkest Dungeon Assault 2")==items.end()){open.insert("plot_darkest_dungeon_2");}
    if(items.find("Complete Darkest Dungeon Assault 3")==items.end()){open.insert("plot_darkest_dungeon_3");}
    if(items.find("Complete Darkest Dungeon Assault 4")==items.end()){open.insert("plot_darkest_dungeon_4");}
    if(!vvulf){open.insert("plot_town_invasion_0");}
 
    // quest -> reward trinket, only when its location is in items
    std::map<std::string,std::string> rewards;
    struct Reward{std::string quest,location,trinket;};
    const Reward bosses[]={
        {"necromancer","Necromancer","necromancer"},{"prophet","Prophet","prophet"},
        {"hag","Hag","hag"},{"brigand_cannon","Pounder","cannon"},
        {"swine_prince","Swine","swine"},{"formless_flesh","Flesh","flesh"},
        {"siren","Siren","siren"},{"drowned_crew","Crew","crew"},
    };
    for(const Reward& b:bosses){
        for(int t=1;t<=3;t++){
            std::string n=std::to_string(t);
            if(items.find("Defeat "+b.location+" - "+n)!=items.end()){
                rewards["plot_kill_"+b.quest+"_"+n]="ap_"+b.trinket+"_"+n;
            }
        }
    }
    for(int t=1;t<=4;t++){
        if(items.find("Complete Darkest Dungeon Assault "+std::to_string(t))!=items.end()){
            rewards["plot_darkest_dungeon_"+std::to_string(t)]="ap_dd_"+std::to_string(t);
        }
    }
    if(vvulf){rewards["plot_town_invasion_0"]="ap_plot_town_invasion_0";}
    bool in_reward=false;
    int depth=0,count=0;
 
    std::ofstream output_file(ap_plot_quest_path);
    std::ifstream base_file("./base/quest.plot_quests.json");
    std::string line,id;
    while(getline(base_file,line)){
        if(line.contains("\"id\": \"plot_") || line.contains("\"id\": \"ap_plot_")){
            std::size_t start=line.find('"',line.find(':'))+1;
            id=line.substr(start,line.find('"',start)-start);
        }
        if(open.contains(id)){
            std::string gate="\"ap_"+id+"\"",previous="\"\"";
            if(id.contains("darkest_dungeon") && id.back()>'1'){previous="\""+id.substr(0,id.size()-1)+char(id.back()-1)+"\"";}
            if(line.contains("\"plot_quest_dependency\"") && line.contains(gate)){line.replace(line.find(gate),gate.size(),previous);}
            if(id!="plot_town_invasion_0" && line.contains("\"is_progression\": false")){line.replace(line.find("false"),5,"true");}
        }
        // enabled Darkest Dungeon missions: take them out of the story queue
        if(id.starts_with("plot_darkest_dungeon_") && !open.contains(id) && line.contains("\"is_progression\": true")){
            line.replace(line.find("true"),4,"false");
        }
 
        // gated bosses: only the credit should lock them, not the region level (ap_ gates stay at 8)
        if(id.starts_with("plot_kill_") && !open.contains(id) && line.contains("\"dungeon_level\"")){line.replace(line.find(':'),std::string::npos,": 0,");}
 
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
        // add the trinket as the last entry of completion_reward items
        if(line.contains("\"completion_reward\"") && rewards.contains(id)){in_reward=true;depth=0;count=0;}
        if(in_reward && (depth>0 || line.contains("\"items\": {"))){
            if(depth==1 && line.contains("{")){count++;}
            for(char c:line){depth+=(c=='{')-(c=='}');}
            if(depth==0){
                output_file<<",\""<<count<<"\": {\"id\": \""<<rewards[id]<<"\", \"type\": \"trinket\", \"amount\": 1}"<<std::endl;
                in_reward=false;
            }
        }
        output_file<<line<<std::endl;
    }
}
void ModGenerator::APQuestGenerationSetter(std::string ap_quest_generations_path){
    bool ancestral=items.find("Find Ancestor's Pen")!=items.end();
    std::ofstream output_file(ap_quest_generations_path);
    std::ifstream base_file("./base/quest.generation.json");
    std::string line;
    while(getline(base_file,line)){
        if(line.contains("ancestral") && ancestral){line.replace(line.find("ancestral"),9,"ap_ancestral");}
        output_file<<line<<std::endl;
    }
    output_file.close();
    base_file.close();
}
 
void ModGenerator::APTreeSetter(std::string ap_tree_path){
    bool abbey=items.find("Abbey (Cloister)")!=items.end();
    bool coach=items.find("Stage Coach (Network)")!=items.end();
    bool wagon=items.find("Nomad Wagon (Size)")!=items.end();
    bool guild=items.find("Guild (Instructor)")!=items.end();
    bool tavern=items.find("Tavern (Bar)")!=items.end();
    bool sanitarium=items.find("Sanitarium (Treatment)")!=items.end();
    bool survivalist=items.find("Survivalist (Bonfire)")!=items.end();
    bool blacksmith=items.find("Blacksmith (Weaponsmithing)")!=items.end();
 
    {
        std::ofstream output_file(ap_tree_path+"abbey.upgrades.json");
        std::ifstream base_file("./base/abbey.upgrades.json");
        std::string line;
        while(getline(base_file,line)){
                
            if(!abbey){
                if(line.contains("tree_id")){line.replace(line.find(".ap_"),4,".");}
                if(!(line.contains("requirement_code") && line.contains("0"))){
                    output_file<<line<<std::endl;
                }
            }else{
                output_file<<line<<std::endl;
            }
        }
        output_file.close();
        base_file.close();
    }
/*
                        {"tree_id": "guild.skill_levels","requirement_code": "b"},
                        {"tree_id": "blacksmith.weapon","requirement_code": "b"},
                        {"tree_id": "blacksmith.armour","requirement_code": "b"}*/
 
    {
        char level='b';
        std::ofstream output_file(ap_tree_path+"stage_coach.upgrades.json");
        std::ifstream base_file("./base/stage_coach.upgrades.json");
        std::string line;
        while(getline(base_file,line)){
            if(!coach){
                if(line.contains("tree_id")){
                    line.replace(line.find("ap_"),3,"");
                }
                if(!(line.contains("requirement_code") && line.contains("0"))){
                    if(line.contains("upgraded_recruits") && line.contains("tree_id")){
                        output_file<<line.replace(line.find('}'),1,"},")<<std::endl;
                    }else{
                        output_file<<line<<std::endl;
                    }
                }
                if(line.contains("upgraded_recruits") && line.contains("tree_id")){
                    output_file<<"{\"tree_id\": \"guild.skill_levels\",\"requirement_code\": \""<<level<<"\"},"<<std::endl;
                    output_file<<"{\"tree_id\": \"blacksmith.weapon\",\"requirement_code\": \""<<level<<"\"},"<<std::endl;
                    output_file<<"{\"tree_id\": \"blacksmith.armour\",\"requirement_code\": \""<<level<<"\"}"<<std::endl;
                    level=level+1;
                }
            }else{
                output_file<<line<<std::endl;
            }
        }
        output_file.close();
        base_file.close();
    }
 
    {
        std::ofstream output_file(ap_tree_path+"nomad_wagon.upgrades.json");
        std::ifstream base_file("./base/nomad_wagon.upgrades.json");
        std::string line;
        while(getline(base_file,line)){
            if(!wagon){
                if(line.contains("tree_id")){
                    line.replace(line.find("ap_"),3,"");
                }
                if(!(line.contains("requirement_code") && line.contains("0"))){
                    output_file<<line<<std::endl;
                }
            }else{
                output_file<<line<<std::endl;
            }
        }
        output_file.close();
        base_file.close();
    }
 
    {
        std::ofstream output_file(ap_tree_path+"sanitarium.upgrades.json");
        std::ifstream base_file("./base/sanitarium.upgrades.json");
        std::string line;
        while(getline(base_file,line)){
            if(!sanitarium){
                if(line.contains("tree_id")){
                    line.replace(line.find("ap_"),3,"");
                }
                if(!(line.contains("requirement_code") && line.contains("0"))){
                    output_file<<line<<std::endl;
                }
            }else{
                output_file<<line<<std::endl;
            }
        }
        output_file.close();
        base_file.close();
    }
 
    {
        std::ofstream output_file(ap_tree_path+"tavern.upgrades.json");
        std::ifstream base_file("./base/tavern.upgrades.json");
        std::string line;
        while(getline(base_file,line)){
            if(!tavern){
                if(line.contains("tree_id")){
                    line.replace(line.find("ap_"),3,"");
                }
                if(!(line.contains("requirement_code") && line.contains("0"))){
                    output_file<<line<<std::endl;
                }
            }else{
                output_file<<line<<std::endl;
            }
        }
        output_file.close();
        base_file.close();
    }
 
    {
        std::ofstream output_file(ap_tree_path+"blacksmith.upgrades.json");
        std::ifstream base_file("./base/blacksmith.upgrades.json");
        std::string line;
        while(getline(base_file,line)){
            if(!blacksmith){
                if(line.contains("tree_id")){
                    line.replace(line.find("ap_"),3,"");
                }
                if(!(line.contains("requirement_code") && line.contains("0"))){
                    output_file<<line<<std::endl;
                }
            }else{
                output_file<<line<<std::endl;
            }
        }
        output_file.close();
        base_file.close();
    }
 
    {
        std::ofstream output_file(ap_tree_path+"camping_trainer.upgrades.json");
        std::ifstream base_file("./base/camping_trainer.upgrades.json");
        std::string line;
        while(getline(base_file,line)){
            if(!survivalist){
                if(line.contains("tree_id")){
                    line.replace(line.find("ap_"),3,"");
                }
                if(!(line.contains("requirement_code") && line.contains("0"))){
                    output_file<<line<<std::endl;
                }
            }else{
                output_file<<line<<std::endl;
            }
        }
        output_file.close();
        base_file.close();
    }
 
    {
        std::ofstream output_file(ap_tree_path+"guild.upgrades.json");
        std::ifstream base_file("./base/guild.upgrades.json");
        std::string line;
        while(getline(base_file,line)){
            if(!guild){
                if(line.contains("tree_id")){
                    line.replace(line.find("ap_"),3,"");
                }
                if(!(line.contains("requirement_code") && line.contains("0"))){
                    output_file<<line<<std::endl;
                }
            }else{
                output_file<<line<<std::endl;
            }
        }
        output_file.close();
        base_file.close();
    }
}
 
void ModGenerator::APPlayerNameSetter(std::string ap_names_path){
 
    std::ifstream base_file("./base/names.string_table.xml");
    
    std::vector<std::string> file_content;
    std::string line;
 
    while(getline(base_file,line)){
        file_content.push_back(line);
    }
    base_file.close();
 
    std::ofstream output_file(ap_names_path);
 
    for(int i=0;i<3;i++){
        output_file<<file_content[i]<<'\n';
    }
    for(int i=0;i<players.size();i++){
        output_file<<"<entry id=\"hero_name_"<<i<<"\"><![CDATA["<<players[i]<<"]]></entry>\n";
    }
    for(int i=3;i<file_content.size();i++){
        output_file<<file_content[i]<<"\n";
    }
}
 
void ModGenerator::Generate(std::string output_path){
    APStringsGenerate(output_path+"/localization/archipelago_items.string_table.xml");
    APLootSetter(output_path+"/loot/loot.json");
    APQuestSetter(output_path+"/campaign/quest/quest.plot_quests.json");
    APQuestGenerationSetter(output_path+"/campaign/quest/quest.generation.json");
    APTreeSetter(output_path+"/upgrades/building/");
    APPlayerNameSetter(output_path+"/localization/names.string_table.xml");
 
    const fs::path original = fs::current_path();
    const fs::path exe = original / "localization" / "localization.exe";
    const fs::path mod = fs::absolute(output_path);
 
    fs::current_path(mod / "localization");
#ifdef _WIN32
    // cmd.exe needs an extra pair of quotes around the whole command
    std::string compile = "\"\"" + exe.string() + "\" -prefix AP_Test > NUL 2>&1\"";
#else
    std::string compile = "WINEDEBUG=-all wine \"" + exe.string() + "\" -prefix AP_Test > /dev/null 2>&1";
#endif
    if (std::system(compile.c_str()) != 0) {
        std::cerr << "localization.exe failed\n";
    }
 
    fs::current_path(mod);
    {
        std::ofstream list("modfiles.txt", std::ios::binary);
        for (const auto& e : fs::recursive_directory_iterator(".")) {
            if (!e.is_regular_file() || e.path().filename() == "modfiles.txt") continue;
            list << e.path().lexically_relative(".").generic_string() << ' ' << e.file_size() << '\n';
        }
    }
    fs::current_path(original);
}
 