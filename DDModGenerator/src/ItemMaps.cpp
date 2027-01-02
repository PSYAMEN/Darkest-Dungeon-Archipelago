#include "Client.hpp"

// IDs are base_id + position in item_list
const std::map<int64_t,ItemInfo>& Client::Items(){
    constexpr int64_t base=2006000;
    static const std::map<int64_t,ItemInfo> items={
        {base+0, {ItemKind::Upgrade, "tavern.ap_bar", 0}},   // Tavern (Bar)
        {base+1, {ItemKind::Upgrade, "tavern.ap_gambling", 0}},   // Tavern (Gambling)
        {base+2, {ItemKind::Upgrade, "tavern.ap_brothel", 0}},   // Tavern (Brothel)
        {base+3, {ItemKind::Upgrade, "stage_coach.ap_numrecruits", 0}},   // Stage Coach (Network)
        {base+4, {ItemKind::Upgrade, "stage_coach.ap_rostersize", 0}},   // Stage Coach (Barracks)
        {base+5, {ItemKind::Upgrade, "stage_coach.ap_upgraded_recruits", 0}},   // Stage Coach (Recruits)
        {base+6, {ItemKind::Upgrade, "nomad_wagon.ap_numitems", 0}},   // Nomad Wagon (Size)
        {base+7, {ItemKind::Upgrade, "nomad_wagon.ap_cost", 0}},   // Nomad Wagon (Network)
        {base+8, {ItemKind::Upgrade, "camping_trainer.ap_cost", 0}},   // Survivalist (Bonfire)
        {base+9, {ItemKind::Upgrade, "blacksmith.ap_weapon", 0}},   // Blacksmith (Weaponsmithing)
        {base+10, {ItemKind::Upgrade, "blacksmith.ap_armour", 0}},   // Blacksmith (Armorsmithing)
        {base+11, {ItemKind::Upgrade, "blacksmith.ap_cost", 0}},   // Blacksmith (Furnace)
        {base+12, {ItemKind::Upgrade, "guild.ap_skill_levels", 0}},   // Guild (Instructor)
        {base+13, {ItemKind::Upgrade, "guild.ap_cost", 0}},   // Guild (Training)
        {base+14, {ItemKind::Upgrade, "sanitarium.ap_cost", 0}},   // Sanitarium (Treatment)
        {base+15, {ItemKind::Upgrade, "sanitarium.ap_disease_quirk_cost", 0}},   // Sanitarium (Medical)
        {base+16, {ItemKind::Upgrade, "sanitarium.ap_slots", 0}},   // Sanitarium (Cells)
        {base+17, {ItemKind::Upgrade, "abbey.ap_meditation", 0}},   // Abbey (Cloister)
        {base+18, {ItemKind::Upgrade, "abbey.ap_prayer", 0}},   // Abbey (Transept)
        {base+19, {ItemKind::Upgrade, "abbey.ap_flagellation", 0}},   // Abbey (Penance)
        {base+20, {ItemKind::Mission, "ap_plot_kill_necromancer_1", 0}},   // Necromancer Unlock - 1
        {base+21, {ItemKind::Mission, "ap_plot_kill_necromancer_2", 0}},   // Necromancer Unlock - 2
        {base+22, {ItemKind::Mission, "ap_plot_kill_necromancer_3", 0}},   // Necromancer Unlock - 3
        {base+23, {ItemKind::Mission, "ap_plot_kill_drowned_crew_1", 0}},   // Crew Unlock - 1
        {base+24, {ItemKind::Mission, "ap_plot_kill_drowned_crew_2", 0}},   // Crew Unlock - 2
        {base+25, {ItemKind::Mission, "ap_plot_kill_drowned_crew_3", 0}},   // Crew Unlock - 3
        {base+26, {ItemKind::Mission, "ap_plot_kill_formless_flesh_1", 0}},   // Flesh Unlock - 1
        {base+27, {ItemKind::Mission, "ap_plot_kill_formless_flesh_2", 0}},   // Flesh Unlock - 2
        {base+28, {ItemKind::Mission, "ap_plot_kill_formless_flesh_3", 0}},   // Flesh Unlock - 3
        {base+29, {ItemKind::Mission, "ap_plot_kill_brigand_cannon_1", 0}},   // Pounder Unlock - 1
        {base+30, {ItemKind::Mission, "ap_plot_kill_brigand_cannon_2", 0}},   // Pounder Unlock - 2
        {base+31, {ItemKind::Mission, "ap_plot_kill_brigand_cannon_3", 0}},   // Pounder Unlock - 3
        {base+32, {ItemKind::Mission, "ap_plot_kill_hag_1", 0}},   // Hag Unlock - 1
        {base+33, {ItemKind::Mission, "ap_plot_kill_hag_2", 0}},   // Hag Unlock - 2
        {base+34, {ItemKind::Mission, "ap_plot_kill_hag_3", 0}},   // Hag Unlock - 3
        {base+35, {ItemKind::Mission, "ap_plot_kill_prophet_1", 0}},   // Prophet Unlock - 1
        {base+36, {ItemKind::Mission, "ap_plot_kill_prophet_2", 0}},   // Prophet Unlock - 2
        {base+37, {ItemKind::Mission, "ap_plot_kill_prophet_3", 0}},   // Prophet Unlock - 3
        {base+38, {ItemKind::Mission, "ap_plot_kill_siren_1", 0}},   // Siren Unlock - 1
        {base+39, {ItemKind::Mission, "ap_plot_kill_siren_2", 0}},   // Siren Unlock - 2
        {base+40, {ItemKind::Mission, "ap_plot_kill_siren_3", 0}},   // Siren Unlock - 3
        {base+41, {ItemKind::Mission, "ap_plot_kill_swine_prince_1", 0}},   // Swine Unlock - 1
        {base+42, {ItemKind::Mission, "ap_plot_kill_swine_prince_2", 0}},   // Swine Unlock - 2
        {base+43, {ItemKind::Mission, "ap_plot_kill_swine_prince_3", 0}},   // Swine Unlock - 3
        {base+44, {ItemKind::Mission, "ap_plot_town_invasion_0", 0}},   // Vvulf Unlock
        {base+45, {ItemKind::Mission, "ap_plot_darkest_dungeon_1", 0}},   // DD Assault Unlock - 1
        {base+46, {ItemKind::Mission, "ap_plot_darkest_dungeon_2", 0}},   // DD Assault Unlock - 2
        {base+47, {ItemKind::Mission, "ap_plot_darkest_dungeon_3", 0}},   // DD Assault Unlock - 3
        {base+48, {ItemKind::Mission, "ap_plot_darkest_dungeon_4", 0}},   // DD Assault Unlock - 4
        {base+49, {ItemKind::Trinket, "boss_crew", 0}},   // boss_crew
        {base+50, {ItemKind::Trinket, "boss_flesh", 0}},   // boss_flesh
        {base+51, {ItemKind::Trinket, "boss_cannon", 0}},   // boss_cannon
        {base+52, {ItemKind::Trinket, "boss_hag", 0}},   // boss_hag
        {base+53, {ItemKind::Trinket, "boss_necromancer", 0}},   // boss_necromancer
        {base+54, {ItemKind::Trinket, "boss_prophet", 0}},   // boss_prophet
        {base+55, {ItemKind::Trinket, "boss_siren", 0}},   // boss_siren
        {base+56, {ItemKind::Trinket, "boss_tassle", 0}},   // boss_tassle
        {base+57, {ItemKind::Trinket, "boss_wilbur", 0}},   // boss_wilbur
        {base+58, {ItemKind::Trinket, "collector_2", 0}},   // collector_2
        {base+59, {ItemKind::Trinket, "collector_1", 0}},   // collector_1
        {base+60, {ItemKind::Trinket, "collector_3", 0}},   // collector_3
        {base+61, {ItemKind::Trinket, "madman_1", 0}},   // madman_1
        {base+62, {ItemKind::Trinket, "madman_3", 0}},   // madman_3
        {base+63, {ItemKind::Trinket, "madman_2", 0}},   // madman_2
        {base+64, {ItemKind::Trinket, "tempting_goblet", 0}},   // tempting_goblet
        {base+65, {ItemKind::Trinket, "dd_trinket", 0}},   // dd_trinket
        {base+66, {ItemKind::Trinket, "crow_talon", 0}},   // crow_talon
        {base+67, {ItemKind::Trinket, "crow_eye", 0}},   // crow_eye
        {base+68, {ItemKind::Trinket, "crow_tailfeather", 0}},   // crow_tailfeather
        {base+69, {ItemKind::Trinket, "crow_wingfeather", 0}},   // crow_wingfeather
        {base+70, {ItemKind::Trinket, "ancestors_coat", 0}},   // ancestors_coat
        {base+71, {ItemKind::Trinket, "ancestors_handkerchief", 0}},   // ancestors_handkerchief
        {base+72, {ItemKind::Trinket, "ancestors_lantern", 0}},   // ancestors_lantern
        {base+73, {ItemKind::Trinket, "ancestors_moustache_cream", 0}},   // ancestors_moustache_cream
        {base+74, {ItemKind::Trinket, "ancestors_musket_ball", 0}},   // ancestors_musket_ball
        {base+75, {ItemKind::Trinket, "ancestors_pen", 0}},   // ancestors_pen
        {base+76, {ItemKind::Trinket, "ancestors_pistol", 0}},   // ancestors_pistol
        {base+77, {ItemKind::Trinket, "ancestors_portrait", 0}},   // ancestors_portrait
        {base+78, {ItemKind::Trinket, "ancestors_signet_ring", 0}},   // ancestors_signet_ring
        {base+79, {ItemKind::Trinket, "ancestors_bottle", 0}},   // ancestors_bottle
        {base+80, {ItemKind::Trinket, "ancestors_candle", 0}},   // ancestors_candle
        {base+81, {ItemKind::Trinket, "ancestors_map", 0}},   // ancestors_map
        {base+82, {ItemKind::Trinket, "ancestors_scroll", 0}},   // ancestors_scroll
        {base+83, {ItemKind::Trinket, "ancestors_tentacle_idol", 0}},   // ancestors_tentacle_idol
        {base+84, {ItemKind::Journal, "", 12}},   // A Trampled Journal 1
        {base+85, {ItemKind::Journal, "", 13}},   // A Trampled Journal 2
        {base+86, {ItemKind::Journal, "", 14}},   // A Trampled Journal 3
        {base+87, {ItemKind::Journal, "", 15}},   // A Trampled Journal 4
        {base+88, {ItemKind::Journal, "", 16}},   // Blood Soaked Pages 1
        {base+89, {ItemKind::Journal, "", 17}},   // Blood Soaked Pages 2
        {base+90, {ItemKind::Journal, "", 18}},   // Blood Soaked Pages 3
        {base+91, {ItemKind::Journal, "", 19}},   // Blood Soaked Pages 4
        {base+92, {ItemKind::Journal, "", 20}},   // Blood Soaked Pages 5
        {base+93, {ItemKind::Journal, "", 21}},   // Blood Soaked Pages 6
        {base+94, {ItemKind::Journal, "", 1}},   // Journal of Darius 1
        {base+95, {ItemKind::Journal, "", 2}},   // Journal of Darius 2
        {base+96, {ItemKind::Journal, "", 3}},   // Journal of Darius 3
        {base+97, {ItemKind::Journal, "", 4}},   // Journal of Darius 4
        {base+98, {ItemKind::Journal, "", 5}},   // Journal of Darius 5
        {base+99, {ItemKind::Journal, "", 6}},   // Journal of Darius 6
        {base+100, {ItemKind::Journal, "", 7}},   // The Blackest of Fates 1
        {base+101, {ItemKind::Journal, "", 8}},   // The Blackest of Fates 2
        {base+102, {ItemKind::Journal, "", 9}},   // The Blackest of Fates 3
        {base+103, {ItemKind::Journal, "", 10}},   // The Blackest of Fates 4
        {base+104, {ItemKind::Journal, "", 11}},   // The Blackest of Fates 5
    };
    return items;
}
