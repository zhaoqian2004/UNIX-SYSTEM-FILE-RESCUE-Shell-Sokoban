#include "UnixMission.h"

namespace unix_system
{
    // 根据当前关卡加载任务
    void UnixMission::LoadMission(int levelNumber)
    {
        missions_.clear();

        switch (levelNumber)
        {
        case 1:
            missions_.push_back({
                "Find system log",
                "List root directory files to find 'system.log' (Command: ls)",
                false
                });

            missions_.push_back({
                "Read system log",
                "Read the contents of 'system.log' (Command: cat system.log)",
                false
                });
            break;

        case 2:
            missions_.push_back({
                "Check file permission",
                "Check files in root directory to inspect 'config.txt' (Command: ls)",
                false
                });

            missions_.push_back({
                "Repair file permission",
                "Change 'config.txt' permission to 644 (Command: chmod 644 config.txt)",
                false
                });
            break;

        case 3:
            missions_.push_back({
                "Create backup directory",
                "Create a directory named 'backup' (Command: mkdir backup)",
                false
                });

            missions_.push_back({
                "Create recovery file",
                "Create a file named 'recovery.txt' (Command: touch recovery.txt)",
                false
                });
            break;

        case 4:
            missions_.push_back({
                "Copy system data",
                "Copy 'data.txt' to 'backup.txt' (Command: cp data.txt backup.txt)",
                false
                });

            missions_.push_back({
                "Rename backup file",
                "Rename 'backup.txt' to 'recovered.txt' (Command: mv backup.txt recovered.txt)",
                false
                });
            break;

        case 5:
            missions_.push_back({
                "Create system directory",
                "Create a directory named 'system' (Command: mkdir system)",
                false
                });

            missions_.push_back({
                "Create final report",
                "Create a file named 'report.txt' (Command: touch report.txt)",
                false
                });

            missions_.push_back({
                "Write recovery report",
                "Write 'recovery' information into 'report.txt' (Command: write report.txt recovery)",
                false
                });
            break;

        default:
            break;
        }
    }

    // 完成指定任务
    void UnixMission::CompleteMission(int missionIndex)
    {
        if (missionIndex < 0 ||
            missionIndex >= static_cast<int>(missions_.size()))
        {
            return;
        }

        missions_[missionIndex].completed = true;
    }

    // 检查当前关卡是否全部完成
    bool UnixMission::IsMissionComplete() const
    {
        if (missions_.empty())
        {
            return false;
        }

        for (const Mission& mission : missions_)
        {
            if (!mission.completed)
            {
                return false;
            }
        }

        return true;
    }

    // 获取任务总数
    int UnixMission::GetMissionCount() const
    {
        return static_cast<int>(missions_.size());
    }

    // 获取已完成任务数量
    int UnixMission::GetCompletedCount() const
    {
        int count = 0;

        for (const Mission& mission : missions_)
        {
            if (mission.completed)
            {
                count++;
            }
        }

        return count;
    }

    // 获取当前任务列表
    const std::vector<Mission>& UnixMission::GetMissions() const
    {
        return missions_;
    }

    // 重置当前关卡任务
    void UnixMission::Reset()
    {
        for (Mission& mission : missions_)
        {
            mission.completed = false;
        }
    }
}