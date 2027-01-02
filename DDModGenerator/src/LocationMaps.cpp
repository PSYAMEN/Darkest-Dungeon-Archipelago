#include "Client.hpp"

// IDs assume the apworld uses base_id + position in location_list
void Client::FillMaps(){
    constexpr int64_t base=2006000;

    // key is "tree:level"
    UpgradeMap.add(base+0,"tavern.bar:a");   // Tavern (Bar) - Upgrade 1
    UpgradeMap.add(base+1,"tavern.bar:b");   // Tavern (Bar) - Upgrade 2
    UpgradeMap.add(base+2,"tavern.bar:c");   // Tavern (Bar) - Upgrade 3
    UpgradeMap.add(base+3,"tavern.bar:d");   // Tavern (Bar) - Upgrade 4
    UpgradeMap.add(base+4,"tavern.bar:e");   // Tavern (Bar) - Upgrade 5
    UpgradeMap.add(base+5,"tavern.bar:f");   // Tavern (Bar) - Upgrade 6
    UpgradeMap.add(base+6,"tavern.gambling:a");   // Tavern (Gambling) - Upgrade 1
    UpgradeMap.add(base+7,"tavern.gambling:b");   // Tavern (Gambling) - Upgrade 2
    UpgradeMap.add(base+8,"tavern.gambling:c");   // Tavern (Gambling) - Upgrade 3
    UpgradeMap.add(base+9,"tavern.gambling:d");   // Tavern (Gambling) - Upgrade 4
    UpgradeMap.add(base+10,"tavern.gambling:e");   // Tavern (Gambling) - Upgrade 5
    UpgradeMap.add(base+11,"tavern.gambling:f");   // Tavern (Gambling) - Upgrade 6
    UpgradeMap.add(base+12,"tavern.brothel:a");   // Tavern (Brothel) - Upgrade 1
    UpgradeMap.add(base+13,"tavern.brothel:b");   // Tavern (Brothel) - Upgrade 2
    UpgradeMap.add(base+14,"tavern.brothel:c");   // Tavern (Brothel) - Upgrade 3
    UpgradeMap.add(base+15,"tavern.brothel:d");   // Tavern (Brothel) - Upgrade 4
    UpgradeMap.add(base+16,"tavern.brothel:e");   // Tavern (Brothel) - Upgrade 5
    UpgradeMap.add(base+17,"tavern.brothel:f");   // Tavern (Brothel) - Upgrade 6
    UpgradeMap.add(base+18,"stage_coach.numrecruits:a");   // Stage Coach (Network) - Upgrade 1
    UpgradeMap.add(base+19,"stage_coach.numrecruits:b");   // Stage Coach (Network) - Upgrade 2
    UpgradeMap.add(base+20,"stage_coach.numrecruits:c");   // Stage Coach (Network) - Upgrade 3
    UpgradeMap.add(base+21,"stage_coach.numrecruits:d");   // Stage Coach (Network) - Upgrade 4
    UpgradeMap.add(base+22,"stage_coach.numrecruits:e");   // Stage Coach (Network) - Upgrade 5
    UpgradeMap.add(base+23,"stage_coach.rostersize:a");   // Stage Coach (Barracks) - Upgrade 1
    UpgradeMap.add(base+24,"stage_coach.rostersize:b");   // Stage Coach (Barracks) - Upgrade 2
    UpgradeMap.add(base+25,"stage_coach.rostersize:c");   // Stage Coach (Barracks) - Upgrade 3
    UpgradeMap.add(base+26,"stage_coach.rostersize:d");   // Stage Coach (Barracks) - Upgrade 4
    UpgradeMap.add(base+27,"stage_coach.rostersize:e");   // Stage Coach (Barracks) - Upgrade 5
    UpgradeMap.add(base+28,"stage_coach.upgraded_recruits:a");   // Stage Coach (Recruits) - Upgrade 1
    UpgradeMap.add(base+29,"stage_coach.upgraded_recruits:b");   // Stage Coach (Recruits) - Upgrade 2
    UpgradeMap.add(base+30,"stage_coach.upgraded_recruits:c");   // Stage Coach (Recruits) - Upgrade 3
    UpgradeMap.add(base+31,"nomad_wagon.numitems:a");   // Nomad Wagon (Size) - Upgrade 1
    UpgradeMap.add(base+32,"nomad_wagon.numitems:b");   // Nomad Wagon (Size) - Upgrade 2
    UpgradeMap.add(base+33,"nomad_wagon.numitems:c");   // Nomad Wagon (Size) - Upgrade 3
    UpgradeMap.add(base+34,"nomad_wagon.numitems:d");   // Nomad Wagon (Size) - Upgrade 4
    UpgradeMap.add(base+35,"nomad_wagon.cost:a");   // Nomad Wagon (Network) - Upgrade 1
    UpgradeMap.add(base+36,"nomad_wagon.cost:b");   // Nomad Wagon (Network) - Upgrade 2
    UpgradeMap.add(base+37,"nomad_wagon.cost:c");   // Nomad Wagon (Network) - Upgrade 3
    UpgradeMap.add(base+38,"nomad_wagon.cost:d");   // Nomad Wagon (Network) - Upgrade 4
    UpgradeMap.add(base+39,"nomad_wagon.cost:e");   // Nomad Wagon (Network) - Upgrade 5
    UpgradeMap.add(base+40,"camping_trainer.cost:a");   // Survivalist (Bonfire) - Upgrade 1
    UpgradeMap.add(base+41,"camping_trainer.cost:b");   // Survivalist (Bonfire) - Upgrade 2
    UpgradeMap.add(base+42,"camping_trainer.cost:c");   // Survivalist (Bonfire) - Upgrade 3
    UpgradeMap.add(base+43,"camping_trainer.cost:d");   // Survivalist (Bonfire) - Upgrade 4
    UpgradeMap.add(base+44,"camping_trainer.cost:e");   // Survivalist (Bonfire) - Upgrade 5
    UpgradeMap.add(base+45,"blacksmith.weapon:a");   // Blacksmith (Weaponsmithing) - Upgrade 1
    UpgradeMap.add(base+46,"blacksmith.weapon:b");   // Blacksmith (Weaponsmithing) - Upgrade 2
    UpgradeMap.add(base+47,"blacksmith.weapon:c");   // Blacksmith (Weaponsmithing) - Upgrade 3
    UpgradeMap.add(base+48,"blacksmith.weapon:d");   // Blacksmith (Weaponsmithing) - Upgrade 4
    UpgradeMap.add(base+49,"blacksmith.armour:a");   // Blacksmith (Armorsmithing) - Upgrade 1
    UpgradeMap.add(base+50,"blacksmith.armour:b");   // Blacksmith (Armorsmithing) - Upgrade 2
    UpgradeMap.add(base+51,"blacksmith.armour:c");   // Blacksmith (Armorsmithing) - Upgrade 3
    UpgradeMap.add(base+52,"blacksmith.armour:d");   // Blacksmith (Armorsmithing) - Upgrade 4
    UpgradeMap.add(base+53,"blacksmith.cost:a");   // Blacksmith (Furnace) - Upgrade 1
    UpgradeMap.add(base+54,"blacksmith.cost:b");   // Blacksmith (Furnace) - Upgrade 2
    UpgradeMap.add(base+55,"blacksmith.cost:c");   // Blacksmith (Furnace) - Upgrade 3
    UpgradeMap.add(base+56,"blacksmith.cost:d");   // Blacksmith (Furnace) - Upgrade 4
    UpgradeMap.add(base+57,"blacksmith.cost:e");   // Blacksmith (Furnace) - Upgrade 5
    UpgradeMap.add(base+58,"guild.skill_levels:a");   // Guild (Instructor) - Upgrade 1
    UpgradeMap.add(base+59,"guild.skill_levels:b");   // Guild (Instructor) - Upgrade 2
    UpgradeMap.add(base+60,"guild.skill_levels:c");   // Guild (Instructor) - Upgrade 3
    UpgradeMap.add(base+61,"guild.skill_levels:d");   // Guild (Instructor) - Upgrade 4
    UpgradeMap.add(base+62,"guild.cost:a");   // Guild (Training) - Upgrade 1
    UpgradeMap.add(base+63,"guild.cost:b");   // Guild (Training) - Upgrade 2
    UpgradeMap.add(base+64,"guild.cost:c");   // Guild (Training) - Upgrade 3
    UpgradeMap.add(base+65,"guild.cost:d");   // Guild (Training) - Upgrade 4
    UpgradeMap.add(base+66,"guild.cost:e");   // Guild (Training) - Upgrade 5
    UpgradeMap.add(base+67,"sanitarium.cost:a");   // Sanitarium (Treatment) - Upgrade 1
    UpgradeMap.add(base+68,"sanitarium.cost:b");   // Sanitarium (Treatment) - Upgrade 2
    UpgradeMap.add(base+69,"sanitarium.cost:c");   // Sanitarium (Treatment) - Upgrade 3
    UpgradeMap.add(base+70,"sanitarium.cost:d");   // Sanitarium (Treatment) - Upgrade 4
    UpgradeMap.add(base+71,"sanitarium.cost:e");   // Sanitarium (Treatment) - Upgrade 5
    UpgradeMap.add(base+72,"sanitarium.disease_quirk_cost:a");   // Sanitarium (Medical) - Upgrade 1
    UpgradeMap.add(base+73,"sanitarium.disease_quirk_cost:b");   // Sanitarium (Medical) - Upgrade 2
    UpgradeMap.add(base+74,"sanitarium.disease_quirk_cost:c");   // Sanitarium (Medical) - Upgrade 3
    UpgradeMap.add(base+75,"sanitarium.disease_quirk_cost:d");   // Sanitarium (Medical) - Upgrade 4
    UpgradeMap.add(base+76,"sanitarium.disease_quirk_cost:e");   // Sanitarium (Medical) - Upgrade 5
    UpgradeMap.add(base+77,"sanitarium.slots:a");   // Sanitarium (Cells) - Upgrade 1
    UpgradeMap.add(base+78,"sanitarium.slots:b");   // Sanitarium (Cells) - Upgrade 2
    UpgradeMap.add(base+79,"sanitarium.slots:c");   // Sanitarium (Cells) - Upgrade 3
    UpgradeMap.add(base+80,"sanitarium.slots:d");   // Sanitarium (Cells) - Upgrade 4
    UpgradeMap.add(base+81,"abbey.meditation:a");   // Abbey (Cloister) - Upgrade 1
    UpgradeMap.add(base+82,"abbey.meditation:b");   // Abbey (Cloister) - Upgrade 2
    UpgradeMap.add(base+83,"abbey.meditation:c");   // Abbey (Cloister) - Upgrade 3
    UpgradeMap.add(base+84,"abbey.meditation:d");   // Abbey (Cloister) - Upgrade 4
    UpgradeMap.add(base+85,"abbey.meditation:e");   // Abbey (Cloister) - Upgrade 5
    UpgradeMap.add(base+86,"abbey.meditation:f");   // Abbey (Cloister) - Upgrade 6
    UpgradeMap.add(base+87,"abbey.prayer:a");   // Abbey (Transept) - Upgrade 1
    UpgradeMap.add(base+88,"abbey.prayer:b");   // Abbey (Transept) - Upgrade 2
    UpgradeMap.add(base+89,"abbey.prayer:c");   // Abbey (Transept) - Upgrade 3
    UpgradeMap.add(base+90,"abbey.prayer:d");   // Abbey (Transept) - Upgrade 4
    UpgradeMap.add(base+91,"abbey.prayer:e");   // Abbey (Transept) - Upgrade 5
    UpgradeMap.add(base+92,"abbey.prayer:f");   // Abbey (Transept) - Upgrade 6
    UpgradeMap.add(base+93,"abbey.flagellation:a");   // Abbey (Penance) - Upgrade 1
    UpgradeMap.add(base+94,"abbey.flagellation:b");   // Abbey (Penance) - Upgrade 2
    UpgradeMap.add(base+95,"abbey.flagellation:c");   // Abbey (Penance) - Upgrade 3
    UpgradeMap.add(base+96,"abbey.flagellation:d");   // Abbey (Penance) - Upgrade 4
    UpgradeMap.add(base+97,"abbey.flagellation:e");   // Abbey (Penance) - Upgrade 5
    UpgradeMap.add(base+98,"abbey.flagellation:f");   // Abbey (Penance) - Upgrade 6

    // key is the trinket id
    TrinketMap.add(base+99,"ap_necromancer_1");   // Defeat Necromancer - 1
    TrinketMap.add(base+100,"ap_necromancer_2");   // Defeat Necromancer - 2
    TrinketMap.add(base+101,"ap_necromancer_3");   // Defeat Necromancer - 3
    TrinketMap.add(base+102,"ap_prophet_1");   // Defeat Prophet - 1
    TrinketMap.add(base+103,"ap_prophet_2");   // Defeat Prophet - 2
    TrinketMap.add(base+104,"ap_prophet_3");   // Defeat Prophet - 3
    TrinketMap.add(base+105,"ap_hag_1");   // Defeat Hag - 1
    TrinketMap.add(base+106,"ap_hag_2");   // Defeat Hag - 2
    TrinketMap.add(base+107,"ap_hag_3");   // Defeat Hag - 3
    TrinketMap.add(base+108,"ap_cannon_1");   // Defeat Pounder - 1
    TrinketMap.add(base+109,"ap_cannon_2");   // Defeat Pounder - 2
    TrinketMap.add(base+110,"ap_cannon_3");   // Defeat Pounder - 3
    TrinketMap.add(base+111,"ap_swine_1");   // Defeat Swine - 1
    TrinketMap.add(base+112,"ap_swine_2");   // Defeat Swine - 2
    TrinketMap.add(base+113,"ap_swine_3");   // Defeat Swine - 3
    TrinketMap.add(base+114,"ap_flesh_1");   // Defeat Flesh - 1
    TrinketMap.add(base+115,"ap_flesh_2");   // Defeat Flesh - 2
    TrinketMap.add(base+116,"ap_flesh_3");   // Defeat Flesh - 3
    TrinketMap.add(base+117,"ap_siren_1");   // Defeat Siren - 1
    TrinketMap.add(base+118,"ap_siren_2");   // Defeat Siren - 2
    TrinketMap.add(base+119,"ap_siren_3");   // Defeat Siren - 3
    TrinketMap.add(base+120,"ap_crew_1");   // Defeat Crew - 1
    TrinketMap.add(base+121,"ap_crew_2");   // Defeat Crew - 2
    TrinketMap.add(base+122,"ap_crew_3");   // Defeat Crew - 3
    TrinketMap.add(base+123,"ap_plot_town_invasion_0");   // Defeat Vvulf
    TrinketMap.add(base+124,"ap_boss_crew");   // Find Crew's Bell
    TrinketMap.add(base+125,"ap_boss_flesh");   // Find Flesh's Heart
    TrinketMap.add(base+126,"ap_boss_cannon");   // Find Fuseman's Matchstick
    TrinketMap.add(base+127,"ap_boss_hag");   // Find Hag's Ladle
    TrinketMap.add(base+128,"ap_boss_necromancer");   // Find Necromancer's Collar
    TrinketMap.add(base+129,"ap_boss_prophet");   // Find Prophet's Eye
    TrinketMap.add(base+130,"ap_boss_siren");   // Find Siren's Conch
    TrinketMap.add(base+131,"ap_boss_tassle");   // Find Vvulf's Tassel
    TrinketMap.add(base+132,"ap_boss_wilbur");   // Find Wilbur's Flag
    TrinketMap.add(base+133,"ap_ancestors_coat");   // Find Ancestor's Coat
    TrinketMap.add(base+134,"ap_ancestors_handkerchief");   // Find Ancestor's Handkerchief
    TrinketMap.add(base+135,"ap_ancestors_lantern");   // Find Ancestor's Lantern
    TrinketMap.add(base+136,"ap_ancestors_moustache_cream");   // Find Ancestor's Mustache Cream
    TrinketMap.add(base+137,"ap_ancestors_musket_ball");   // Find Ancestor's Musket Ball
    TrinketMap.add(base+138,"ap_ancestors_pen");   // Find Ancestor's Pen
    TrinketMap.add(base+139,"ap_ancestors_pistol");   // Find Ancestor's Pistol
    TrinketMap.add(base+140,"ap_ancestors_portrait");   // Find Ancestor's Portrait
    TrinketMap.add(base+141,"ap_ancestors_signet_ring");   // Find Ancestor's Signet Ring
    TrinketMap.add(base+142,"ap_ancestors_bottle");   // Find Ancestor's Bottle
    TrinketMap.add(base+143,"ap_ancestors_candle");   // Find Ancestor's Candle
    TrinketMap.add(base+144,"ap_ancestors_map");   // Find Ancestor's Map
    TrinketMap.add(base+145,"ap_ancestors_scroll");   // Find Ancestor's Scroll
    TrinketMap.add(base+146,"ap_ancestors_tentacle_idol");   // Find Ancestor's Tentacle Idol
    TrinketMap.add(base+147,"ap_collector_2");   // Find Barristan's Head
    TrinketMap.add(base+148,"ap_collector_1");   // Find Dismas's Head
    TrinketMap.add(base+149,"ap_collector_3");   // Find Junia's Head
    TrinketMap.add(base+150,"ap_madman_1");   // Find Aria Box
    TrinketMap.add(base+151,"ap_madman_3");   // Find Crescendo Box
    TrinketMap.add(base+152,"ap_madman_2");   // Find Overture Box
    TrinketMap.add(base+153,"ap_tempting_goblet");   // Find Tempting Goblet
    TrinketMap.add(base+154,"ap_dd_trinket");   // Find Talismant of the Flame 1 (2 and 3 are +1, +2)
    TrinketMap.add(base+157,"ap_crow_talon");   // Find Callous Talon
    TrinketMap.add(base+158,"ap_crow_eye");   // Find Distended Crowseye
    TrinketMap.add(base+159,"ap_crow_tailfeather");   // Find Molted Tailfeather
    TrinketMap.add(base+160,"ap_crow_wingfeather");   // Find Molted Wingfeather
    TrinketMap.add(base+182,"ap_dd_1");   // Complete Darkest Dungeon Assault 1
    TrinketMap.add(base+183,"ap_dd_2");   // Complete Darkest Dungeon Assault 2
    TrinketMap.add(base+184,"ap_dd_3");   // Complete Darkest Dungeon Assault 3
    TrinketMap.add(base+185,"ap_dd_4");   // Complete Darkest Dungeon Assault 4
}
