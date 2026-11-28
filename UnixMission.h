
#pragma once

#include <string>
#include <vector>

namespace unix_system
{
    struct Mission
    {
        std::string title;
        std::string description;
        bool completed = false;
    };

    class UnixMission
    {
    public:
        void LoadMission(int levelNumber);

        void CompleteMission(int missionIndex);

        bool IsMissionComplete() const;

        int GetMissionCount() const;

        int GetCompletedCount() const;

        const std::vector<Mission>& GetMissions() const;

        void Reset();

    private:
        std::vector<Mission> missions_;
    };
}

