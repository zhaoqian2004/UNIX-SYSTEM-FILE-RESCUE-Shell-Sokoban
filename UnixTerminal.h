
#pragma once

#include "./UnixFileSystem.h"
#include "./UnixMission.h"

#include <string>

namespace unix_system
{
    class UnixTerminal
    {
    private:
        UnixFileSystem& fileSystem_;
        UnixMission& mission_;

        void UpdateMission(
            const std::string& command,
            const std::string& result);

    public:
        UnixTerminal(
            UnixFileSystem& fileSystem,
            UnixMission& mission);

        std::string ExecuteCommand(const std::string& command);
    };
}
