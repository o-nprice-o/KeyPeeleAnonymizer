#pragma once
#include "bakkesmod/plugin/bakkesmodplugin.h"
#include <vector>
#include <string>
#include <unordered_map>

class KeyPeeleAnonymizer : public BakkesMod::Plugin::BakkesModPlugin
{
public:
    void onLoad() override;

private:
    void ChangeName();
    std::unordered_map<std::string, std::string> assignedNames;
    bool isApplyingNames = false;
    std::vector<std::string> kpNames = {
        "Hingle McCringleberry", "Jackmerious Tacktheritrix", "D'Glester Hardunkichud",
        "Ozamataz Buckshank", "Beezer Twelve Washingbeard", "L'Carpetron Dookmarriot",
        "Xmus Jaxon Flaxon-Waxon", "A.A. Ron Balakay", "Donkey Teeth", "Fudge",
        "Dan Smith", "Grunky Peep", "Quatro Quatro", "Bismo Funyuns", "Goolius Boozler",
        "Cartoons Plural", "Legume Duprix", "Faux Doadles"
    };
};