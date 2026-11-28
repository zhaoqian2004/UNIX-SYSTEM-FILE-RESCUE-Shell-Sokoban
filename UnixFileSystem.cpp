
#include "UnixFileSystem.h"

#include <sstream>

namespace unix_system
{
    // 初始化虚拟文件系统
    UnixFileSystem::UnixFileSystem()
    {
        root_ = std::make_unique<FileNode>();

        root_->name = "";
        root_->content = "";
        root_->isDirectory = true;
        root_->permissions = 755;
        root_->parent = nullptr;

        currentDirectory_ = root_.get();

        // 创建初始目录
        Mkdir("home");
        Mkdir("etc");
        Mkdir("var");

        // 创建初始文件
        Touch("welcome.txt");

        // 写入欢迎信息
        FileNode* welcome = FindChild(currentDirectory_, "welcome.txt");

        if (welcome != nullptr)
        {
            welcome->content = "Welcome to UNIX SYSTEM: FILE RESCUE!";
        }
    }

    // 查找当前目录中的文件或目录
    UnixFileSystem::FileNode* UnixFileSystem::FindChild(
        FileNode* directory,
        const std::string& name) const
    {
        if (directory == nullptr || !directory->isDirectory)
        {
            return nullptr;
        }

        for (const auto& child : directory->children)
        {
            if (child->name == name)
            {
                return child.get();
            }
        }

        return nullptr;
    }

    // 根据路径查找文件或目录
    UnixFileSystem::FileNode* UnixFileSystem::ResolvePath(
        const std::string& path)
    {
        if (path.empty())
        {
            return currentDirectory_;
        }

        if (path == "..")
        {
            if (currentDirectory_->parent != nullptr)
            {
                return currentDirectory_->parent;
            }

            return currentDirectory_;
        }

        FileNode* node = nullptr;

        if (path[0] == '/')
        {
            node = root_.get();
        }
        else
        {
            node = currentDirectory_;
        }

        std::stringstream stream(path);
        std::string part;

        while (std::getline(stream, part, '/'))
        {
            if (part.empty() || part == ".")
            {
                continue;
            }

            if (part == "..")
            {
                if (node->parent != nullptr)
                {
                    node = node->parent;
                }
            }
            else
            {
                node = FindChild(node, part);

                if (node == nullptr)
                {
                    return nullptr;
                }
            }
        }

        return node;
    }

    // 显示当前路径
    std::string UnixFileSystem::Pwd() const
    {
        std::vector<std::string> names;

        FileNode* node = currentDirectory_;

        while (node != nullptr && node->parent != nullptr)
        {
            names.push_back(node->name);
            node = node->parent;
        }

        std::string path = "";

        for (int i = static_cast<int>(names.size()) - 1; i >= 0; --i)
        {
            path += "/" + names[i];
        }

        if (path.empty())
        {
            path = "/";
        }

        return path;
    }

    // 显示当前目录内容

    std::string UnixFileSystem::Ls() const
    {
        std::stringstream result;

        for (const auto& child : currentDirectory_->children)
        {
            // Directory or file
            result << (child->isDirectory ? "d" : "-");

            // Read permission number
            int permission = child->permissions;

            int owner = permission / 100;
            int group = (permission / 10) % 10;
            int other = permission % 10;

            int values[3] = { owner, group, other };

            // Convert permission numbers to rwx
            for (int i = 0; i < 3; i++)
            {
                result << ((values[i] & 4) ? "r" : "-");
                result << ((values[i] & 2) ? "w" : "-");
                result << ((values[i] & 1) ? "x" : "-");
            }

            result << " " << child->name;

            if (child->isDirectory)
            {
                result << "/";
            }

            result << "\n";
        }

        if (currentDirectory_->children.empty())
        {
            return "Directory is empty.";
        }

        return result.str();
    }


    // 切换目录
    std::string UnixFileSystem::Cd(const std::string& path)
    {
        FileNode* target = ResolvePath(path);

        if (target == nullptr)
        {
            return "cd: directory not found.";
        }

        if (!target->isDirectory)
        {
            return "cd: not a directory.";
        }

        int ownerPermission = target->permissions / 100;

        if ((ownerPermission & 1) == 0)
        {
            return "cd: permission denied.";
        }

        currentDirectory_ = target;

        return "Directory changed: " + Pwd();
    }

    // 创建目录
    std::string UnixFileSystem::Mkdir(const std::string& name)
    {
        if (name.empty() || name == "." || name == ".." ||
            name.find('/') != std::string::npos)
        {
            return "mkdir: invalid directory name.";
        }

        if (FindChild(currentDirectory_, name) != nullptr)
        {
            return "mkdir: file or directory already exists.";
        }

        auto directory = std::make_unique<FileNode>();

        directory->name = name;
        directory->content = "";
        directory->isDirectory = true;
        directory->permissions = 755;
        directory->parent = currentDirectory_;

        currentDirectory_->children.push_back(std::move(directory));

        return "Directory created: " + name;
    }

    // 创建文件
    std::string UnixFileSystem::Touch(const std::string& name)
    {
        if (name.empty() || name == "." || name == ".." ||
            name.find('/') != std::string::npos)
        {
            return "touch: invalid file name.";
        }

        if (FindChild(currentDirectory_, name) != nullptr)
        {
            return "touch: file already exists.";
        }

        auto file = std::make_unique<FileNode>();

        file->name = name;
        file->content = "";
        file->isDirectory = false;
        file->permissions = 644;
        file->parent = currentDirectory_;

        currentDirectory_->children.push_back(std::move(file));

        return "File created: " + name;
    }

    // 查看文件内容
    std::string UnixFileSystem::Cat(const std::string& name)
    {
        FileNode* file = ResolvePath(name);

        if (file == nullptr)
        {
            return "cat: file not found.";
        }

        if (file->isDirectory)
        {
            return "cat: is a directory.";
        }

        int ownerPermission = file->permissions / 100;

        if ((ownerPermission & 4) == 0)
        {
            return "cat: permission denied.";
        }

        return file->content;
    }

    // 写入文件内容
    // 写入文件内容
    std::string UnixFileSystem::WriteFile(
        const std::string& name,
        const std::string& content)
    {
        FileNode* file = ResolvePath(name);

        if (file == nullptr)
        {
            return "write: file not found.";
        }

        if (file->isDirectory)
        {
            return "write: is a directory.";
        }

        int ownerPermission = file->permissions / 100;

        if ((ownerPermission & 2) == 0)
        {
            return "write: permission denied.";
        }

        file->content = content;

        return "File written: " + name;
    }

    // 删除文件
    std::string UnixFileSystem::Rm(const std::string& name)
    {
        FileNode* file = ResolvePath(name);

        if (file == nullptr)
        {
            return "rm: file not found.";
        }

        if (file->isDirectory)
        {
            return "rm: is a directory.";
        }

        FileNode* parent = file->parent;

        for (auto it = parent->children.begin(); it != parent->children.end(); ++it)
        {
            if (it->get() == file)
            {
                parent->children.erase(it);
                return "File removed: " + name;
            }
        }

        return "rm: failed to remove file.";
    }

    // 复制文件
    std::string UnixFileSystem::Cp(
        const std::string& source,
        const std::string& destination)
    {
        FileNode* sourceFile = ResolvePath(source);

        if (sourceFile == nullptr)
        {
            return "cp: source file not found.";
        }

        if (sourceFile->isDirectory)
        {
            return "cp: cannot copy a directory.";
        }

        FileNode* destinationFile = ResolvePath(destination);

        if (destinationFile != nullptr)
        {
            return "cp: destination already exists.";
        }

        std::string newName = destination;
        size_t pos = newName.find_last_of('/');

        if (pos != std::string::npos)
        {
            newName = newName.substr(pos + 1);
        }

        if (newName.empty() || newName == "." || newName == "..")
        {
            return "cp: invalid destination name.";
        }

        auto newFile = std::make_unique<FileNode>();

        newFile->name = newName;
        newFile->content = sourceFile->content;
        newFile->isDirectory = false;
        newFile->permissions = sourceFile->permissions;
        newFile->parent = currentDirectory_;

        currentDirectory_->children.push_back(std::move(newFile));

        return "File copied: " + source + " -> " + destination;
    }

    // 移动或重命名文件
    std::string UnixFileSystem::Mv(
        const std::string& source,
        const std::string& destination)
    {
        FileNode* sourceFile = ResolvePath(source);

        if (sourceFile == nullptr)
        {
            return "mv: source file not found.";
        }

        if (sourceFile->isDirectory)
        {
            return "mv: cannot move a directory.";
        }

        FileNode* destinationFile = ResolvePath(destination);

        if (destinationFile != nullptr)
        {
            return "mv: destination already exists.";
        }

        std::string newName = destination;
        size_t pos = newName.find_last_of('/');

        if (pos != std::string::npos)
        {
            newName = newName.substr(pos + 1);
        }

        if (newName.empty() || newName == "." || newName == "..")
        {
            return "mv: invalid destination name.";
        }

        FileNode* parent = sourceFile->parent;

        for (auto it = parent->children.begin(); it != parent->children.end(); ++it)
        {
            if (it->get() == sourceFile)
            {
                (*it)->name = newName;

                return "File moved: " + source + " -> " + destination;
            }
        }

        return "mv: failed to move file.";
    }

    // 修改文件权限
   // 修改文件权限
    std::string UnixFileSystem::Chmod(
        const std::string& permission,
        const std::string& name)
    {
        FileNode* file = ResolvePath(name);

        if (file == nullptr)
        {
            return "chmod: file not found.";
        }

        if (permission != "644" &&
            permission != "755" &&
            permission != "777" &&
            permission != "600" &&
            permission != "444" &&
            permission != "000")
        {
            return "chmod: invalid permission.";
        }

        file->permissions = std::stoi(permission);

        return "Permissions changed: " + permission + " " + name;
    }


    // 根据关卡重新初始化文件系统
    void UnixFileSystem::ResetForLevel(int levelNumber)
    {
        root_ = std::make_unique<FileNode>();

        root_->name = "";
        root_->content = "";
        root_->isDirectory = true;
        root_->permissions = 755;
        root_->parent = nullptr;

        currentDirectory_ = root_.get();

        // 每关都保留基本目录
        Mkdir("home");
        Mkdir("etc");
        Mkdir("var");

        switch (levelNumber)
        {
        case 1:
            Touch("system.log");
            WriteFile("system.log",
                "System Error: Server connection lost.\n"
                "Warning: File system requires recovery.");
            break;

        case 2:
            Touch("config.txt");
            WriteFile("config.txt",
                "System configuration backup.");
            break;

        case 3:
            Touch("welcome.txt");
            WriteFile("welcome.txt",
                "Create a backup and recovery file.");
            break;

        case 4:
            Touch("data.txt");
            WriteFile("data.txt",
                "Important system data.");
            break;

        case 5:
            Touch("recovery.txt");
            WriteFile("recovery.txt",
                "System recovery is in progress.");
            break;

        default:
            Touch("welcome.txt");
            WriteFile("welcome.txt",
                "Welcome to UNIX SYSTEM: FILE RESCUE!");
            break;
        }
    }

    // 检查文件或目录是否存在
    bool UnixFileSystem::FileExists(const std::string& path)
    {
        return ResolvePath(path) != nullptr;
    }

    // 检查路径是否为目录
    bool UnixFileSystem::IsDirectory(const std::string& path)
    {
        FileNode* node = ResolvePath(path);

        return node != nullptr && node->isDirectory;
    }

    // 获取文件权限
    int UnixFileSystem::GetPermissions(const std::string& path)
    {
        FileNode* node = ResolvePath(path);

        if (node == nullptr)
        {
            return -1;
        }

        return node->permissions;
    }

    // 获取文件内容
    std::string UnixFileSystem::GetFileContent(const std::string& path)
    {
        FileNode* node = ResolvePath(path);

        if (node == nullptr || node->isDirectory)
        {
            return "";
        }

        return node->content;
    }

}
