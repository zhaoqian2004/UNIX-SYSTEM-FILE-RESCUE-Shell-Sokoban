
#pragma once

#include "../../UnixFileSystem.h"
#include "../../UnixMission.h"
#include "../../UnixTerminal.h"

namespace core
{
    class Application
    {
    private:
        // UNIX 文件系统
        unix_system::UnixFileSystem unixFileSystem_;

        // 当前关卡任务
        unix_system::UnixMission unixMission_;

        // UNIX Terminal
        unix_system::UnixTerminal unixTerminal_;

    public:
        Application();
        int Run();
    };
}
