
#pragma once

#include <string>
#include <vector>
#include <memory>

namespace unix_system
{
    class UnixFileSystem
    {
    private:

        // 文件或目录的数据结构
        struct FileNode
        {
            std::string name;
            std::string content;
            bool isDirectory;
            int permissions;

            FileNode* parent;
            std::vector<std::unique_ptr<FileNode>> children;
        };

        // 根目录和当前目录
        std::unique_ptr<FileNode> root_;
        FileNode* currentDirectory_;

        // 查找当前目录中的子文件或子目录
        FileNode* FindChild(FileNode* directory, const std::string& name) const;

        // 根据路径查找文件或目录
        FileNode* ResolvePath(const std::string& path);

    public:

        // 初始化虚拟文件系统
        UnixFileSystem();

        // 显示当前路径
        std::string Pwd() const;

        // 显示当前目录中的文件
        std::string Ls() const;

        // 切换目录
        std::string Cd(const std::string& path);

        // 创建目录
        std::string Mkdir(const std::string& name);

        // 创建文件
        std::string Touch(const std::string& name);

        // 查看文件内容
        std::string Cat(const std::string& name);

        // 写入文件内容
        std::string WriteFile(const std::string& name, const std::string& content);

        // 删除文件
        std::string Rm(const std::string& name);

        // 复制文件
        std::string Cp(const std::string& source, const std::string& destination);

        // 移动或重命名文件
        std::string Mv(const std::string& source, const std::string& destination);

        // 修改文件权限
        std::string Chmod(const std::string& permission, const std::string& name);


        // 根据关卡重新初始化文件系统
        void ResetForLevel(int levelNumber);

        // 检查文件或目录是否存在
        bool FileExists(const std::string& path);

        // 检查路径是否为目录
        bool IsDirectory(const std::string& path);

        // 获取文件权限
        int GetPermissions(const std::string& path);

        // 获取文件内容
        std::string GetFileContent(const std::string& path);


    };
}