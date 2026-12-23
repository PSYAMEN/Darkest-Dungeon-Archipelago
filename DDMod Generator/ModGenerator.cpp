#include "ModGenerator.hpp"

#include <fstream>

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
    if(key.contains("Defeat") || key.contains("A Trampled Journal") || key.contains("Blood Soaked Pages") || key.contains("Journal of Darius") || key.contains("The Blackest of Fates") || key.contains("Talismant of the Flame") || key.contains("Darkest Dungeon Assault")){
        return "no";
    }
    if (key.contains("Upgrade")){
        std::string newkey;
        int split=key.find(" -");
        newkey=key.substr(0,split);
        key=newkey;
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
    for (auto i : items){
        std::cout<<i.first<<std::endl;
    }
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

    for( auto item : items){
        std::string& new_line=file_content[APStrings.find(item.first)->second-1];
        new_line.replace(new_line.find("placeholder"),11,item.second);
    }
    std::ofstream new_file_content(ap_strings_path);
    for(auto i : file_content){
        if(!i.contains("placeholder"))new_file_content<<i<<'\n';
    }
}
void ModGenerator::Generate(std::string output_path){
    APStringsGenerate(output_path+"/localization/archipelago_items.string_table.xml");
};