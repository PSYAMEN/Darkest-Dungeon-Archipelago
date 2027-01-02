#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
 
#include "Client.hpp"
#include "ModGenerator.hpp"
 
static std::string Ask(const std::string& question, const std::string& fallback = "") {
    std::cout << question;
    if (!fallback.empty()) std::cout << " [" << fallback << "]";
    std::cout << ": " << std::flush;
 
    std::string answer;
    std::getline(std::cin, answer);
    return answer.empty() ? fallback : answer;
}
 
// C++ does not expand "~" by itself
static std::string ExpandHome(std::string path) {
    // Windows "Copy as path" adds quotes
    if (path.size() > 1 && path.front() == '"' && path.back() == '"') path = path.substr(1, path.size() - 2);
#ifdef _WIN32
    const char* home = std::getenv("USERPROFILE");
#else
    const char* home = std::getenv("HOME");
#endif
    if (home && !path.empty() && path[0] == '~') path.replace(0, 1, home);
    return path;
}
 
int main() {
    try {

 
        // the second argument your old main passed to Generate()
        std::string generateArg = ExpandHome(Ask("Mod foler Path (empty if already generated)"));
        while(!std::filesystem::is_directory(generateArg) && generateArg!="") {
            std::cerr << "That folder does not exist.\n";
            generateArg = ExpandHome(Ask("Mod foler Path (empty if already generated)"));
        }
        std::string replacments = ExpandHome(Ask("Replacement file (AP_*_P*_PlayerName.csv)"));
        while (!std::filesystem::is_regular_file(replacments) && replacments!="") {
            std::cerr << "That file does not exist.\n";
            replacments = ExpandHome(Ask("Replacement file (AP_*_P*_PlayerName.csv)"));
        }
        if(replacments!="" && generateArg!=""){
            ModGenerator generator(replacments);
            generator.Generate(generateArg);
        }
        std::string savePath = ExpandHome(Ask("Save folder (.../262060/remote/profile_N)"));
        while(!std::filesystem::is_directory(savePath)) {
            std::cerr << "That folder does not exist.\n";
            savePath = ExpandHome(Ask("Save folder (.../262060/remote/profile_N)"));
        }
        std::string server = Ask("Server", "localhost:38281");
        std::string slot = Ask("Slot name");
        if (slot.empty()) {
            std::cerr << "A slot name is required.\n";
            return 1;
        }
        std::string password = Ask("Password (empty if none)");
 
        Client client(savePath, server, slot, password);
        std::cout << "Client started, press Ctrl+C to quit.\n";
        Client::Exec();     // blocks
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}