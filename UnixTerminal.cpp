
#include "UnixTerminal.h"
#include <sstream>
#include <vector>

namespace unix_system
{
    UnixTerminal::UnixTerminal(
        UnixFileSystem& fileSystem,
        UnixMission& mission)
        : fileSystem_(fileSystem),
        mission_(mission)
    {
    }


    void UnixTerminal::UpdateMission(
        const std::string& command,
        const std::string& result)
    {
        std::stringstream stream(command);

        std::string cmd;
        std::string arg1;
        std::string arg2;

        stream >> cmd >> arg1 >> arg2;

        const std::vector<Mission>& missions = mission_.GetMissions();

        if (missions.empty())
        {
            return;
        }

        const std::string& firstTitle = missions[0].title;

        // Level 1
        if (firstTitle == "Find system log")
        {
            if (cmd == "ls" &&
                fileSystem_.Pwd() == "/" &&
                fileSystem_.FileExists("/system.log") &&
                result.find("system.log") != std::string::npos)
            {
                mission_.CompleteMission(0);
            }

            if (cmd == "cat" &&
                (arg1 == "system.log" || arg1 == "/system.log") &&
                !fileSystem_.GetFileContent("/system.log").empty() &&
                result == fileSystem_.GetFileContent("/system.log"))
            {
                mission_.CompleteMission(1);
            }
        }

        // Level 2
        else if (firstTitle == "Check file permission")
        {
            if (cmd == "ls" &&
                fileSystem_.Pwd() == "/" &&
                result.find("config.txt") != std::string::npos)
            {
                mission_.CompleteMission(0);
            }

            if (cmd == "chmod" &&
                arg1 == "644" &&
                (arg2 == "config.txt" || arg2 == "/config.txt") &&
                result.find("Permissions changed: 644") == 0 &&
                fileSystem_.GetPermissions("/config.txt") == 644)
            {
                mission_.CompleteMission(1);
            }
        }

        // Level 3
        else if (firstTitle == "Create backup directory")
        {
            if (cmd == "mkdir" &&
                arg1 == "backup" &&
                result == "Directory created: backup" &&
                fileSystem_.IsDirectory("/backup"))
            {
                mission_.CompleteMission(0);
            }

            if (cmd == "touch" &&
                arg1 == "recovery.txt" &&
                result == "File created: recovery.txt" &&
                fileSystem_.FileExists("/recovery.txt") &&
                !fileSystem_.IsDirectory("/recovery.txt"))
            {
                mission_.CompleteMission(1);
            }
        }

        // Level 4
        else if (firstTitle == "Copy system data")
        {
            if (cmd == "cp" &&
                arg1 == "data.txt" &&
                arg2 == "backup.txt" &&
                result == "File copied: data.txt -> backup.txt" &&
                fileSystem_.FileExists("/backup.txt"))
            {
                mission_.CompleteMission(0);
            }

            if (cmd == "mv" &&
                arg1 == "backup.txt" &&
                arg2 == "recovered.txt" &&
                result == "File moved: backup.txt -> recovered.txt" &&
                fileSystem_.FileExists("/recovered.txt") &&
                !fileSystem_.FileExists("/backup.txt"))
            {
                mission_.CompleteMission(1);
            }
        }

        // Level 5
        else if (firstTitle == "Create system directory")
        {
            if (cmd == "mkdir" &&
                arg1 == "system" &&
                result == "Directory created: system" &&
                fileSystem_.IsDirectory("/system"))
            {
                mission_.CompleteMission(0);
            }

            if (cmd == "touch" &&
                arg1 == "report.txt" &&
                result == "File created: report.txt" &&
                fileSystem_.FileExists("/report.txt") &&
                !fileSystem_.IsDirectory("/report.txt"))
            {
                mission_.CompleteMission(1);
            }

            if (cmd == "write" &&
                (arg1 == "report.txt" || arg1 == "/report.txt") &&
                result == "File written: " + arg1 &&
                fileSystem_.GetFileContent("/report.txt").find("recovery")
                != std::string::npos)
            {
                mission_.CompleteMission(2);
            }
        }
    }

    std::string UnixTerminal::ExecuteCommand(
        const std::string& command)
    {
        std::stringstream stream(command);

        std::string cmd;
        std::string argument;
        std::string result;

        stream >> cmd;
        stream >> argument;

        if (cmd == "pwd")
        {
            result = fileSystem_.Pwd();
        }
        else if (cmd == "ls")
        {
            result = fileSystem_.Ls();
        }
        else if (cmd == "cd")
        {
            if (argument.empty())
            {
                argument = "/";
            }

            result = fileSystem_.Cd(argument);
        }
        else if (cmd == "mkdir")
        {
            result = fileSystem_.Mkdir(argument);
        }
        else if (cmd == "touch")
        {
            result = fileSystem_.Touch(argument);
        }
        else if (cmd == "cat")
        {
            result = fileSystem_.Cat(argument);
        }
        else if (cmd == "write")
        {
            std::string content;
            std::getline(stream >> std::ws, content);
            result = fileSystem_.WriteFile(argument, content);
        }
        else if (cmd == "rm")
        {
            result = fileSystem_.Rm(argument);
        }
        else if (cmd == "cp")
        {
            std::string destination;
            stream >> destination;
            result = fileSystem_.Cp(argument, destination);
        }
        else if (cmd == "mv")
        {
            std::string destination;
            stream >> destination;
            result = fileSystem_.Mv(argument, destination);
        }
        else if (cmd == "chmod")
        {
            std::string name;
            stream >> name;
            result = fileSystem_.Chmod(argument, name);
        }
        else if (cmd.empty())
        {
            return "";
        }
        else
        {
            result = "Command not found: " + cmd;
        }

        UpdateMission(command, result);

        return result;
    }
}
