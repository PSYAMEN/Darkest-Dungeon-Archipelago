#include <iostream>

struct Upgrade{

};

struct Trinket{

};
struct Mission{

};
class SaveModifier{
    SaveModifier(std::string s);
    void AddUpgrades(Upgrade u);
    void AddTrinket(Upgrade u);
    void AddJournal(int j);
    void AddMission(Mission m);
};