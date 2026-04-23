#include "pch.h"
#include "KeyPeeleAnonymizer.h"
#include <ctime>
#include <algorithm>

BAKKESMOD_PLUGIN(KeyPeeleAnonymizer, "K&P Name Swapper", "1.0", PLUGINTYPE_FREEPLAY | PLUGINTYPE_SPECTATOR | PLUGINTYPE_REPLAY)

// This definition fixes the LNK2001 error
std::shared_ptr<CVarManagerWrapper> _globalCvarManager;

void KeyPeeleAnonymizer::onLoad()
{
    _globalCvarManager = cvarManager;
    std::srand((unsigned int)std::time(0));

    auto safeHook = [this](const std::string& eventName, bool post)
    {
        try
        {
            if (post)
                gameWrapper->HookEventPost(eventName, [this](std::string) { ChangeName(); });
            else
                gameWrapper->HookEvent(eventName, [this](std::string) { ChangeName(); });
        }
        catch (...)
        {
            cvarManager->log("[K&P] Hook not found: " + eventName);
        }
    };

    safeHook("Function TAGame.GameEvent_Soccar_TA.OnAllTeamsCreated", false);
    safeHook("Function TAGame.GameEvent_Soccar_TA.EventGoalScored", false);
    safeHook("Function TAGame.GameEvent_TA.PostBeginPlay", true);

    auto periodicRename = std::make_shared<std::function<void(GameWrapper*)>>();
    *periodicRename = [this, periodicRename](GameWrapper*)
    {
        ChangeName();
        gameWrapper->SetTimeout(*periodicRename, 0.5f);
    };
    gameWrapper->SetTimeout(*periodicRename, 0.5f);

    gameWrapper->HookEvent("Function TAGame.GameEvent_TA.Destroyed", [this](std::string) {
        assignedNames.clear();
    });
}

void KeyPeeleAnonymizer::ChangeName()
{
    if (isApplyingNames) return;
    if (!gameWrapper->IsInGame() && !gameWrapper->IsInReplay()) return;

    ServerWrapper server = gameWrapper->GetCurrentGameState();
    if (!server) return;

    auto pris = server.GetPRIs();
    if (pris.Count() == 0) return;

    isApplyingNames = true;
    try
    {
        for (int i = 0; i < pris.Count(); ++i)
        {
            PriWrapper pri = pris.Get(i);
            if (!pri) continue;

            const std::string id = pri.GetUniqueIdWrapper().GetIdString();
            if (id.empty()) continue;

            auto it = assignedNames.find(id);
            if (it == assignedNames.end())
            {
                std::vector<std::string> available = kpNames;
                for (const auto& pair : assignedNames)
                {
                    available.erase(std::remove(available.begin(), available.end(), pair.second), available.end());
                }

                const std::string chosenName = available.empty()
                    ? kpNames[std::rand() % kpNames.size()]
                    : available[std::rand() % available.size()];

                it = assignedNames.emplace(id, chosenName).first;
            }

            const std::string& targetName = it->second;
            if (pri.GetPlayerName().ToString() != targetName)
            {
                pri.eventSetPlayerName(targetName);
                pri.ChangeNameForScoreboardAndNameplateInReplay(targetName);
            }
        }
    }
    catch (...) {}

    isApplyingNames = false;
}