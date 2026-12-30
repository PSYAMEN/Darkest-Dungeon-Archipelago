#include "ModGenerator.hpp"
#include "SaveModifier.hpp"

int main(int argc, char *argv[]){
    ModGenerator mod_generator(argv[1]);
    mod_generator.Generate(argv[2]);
    SaveModifier test= SaveModifier(argv[1]);
    Upgrade u;
    u.instance_number = 0;
    u.tree_id = "ap_sanitarium.cost";
    u.requirement_code = 'a';
    u.is_purchased = true;
    //test.AddUpgrade(u);

    Trinket t;
    t.id="move_stone";
    //test.AddTrinket(t);

    //test.AddJournal(18);

    Mission m;
    m.plot_quest_id="plot_tutorial_crypts";
    //test.AddMission(m);
    return 0;
}