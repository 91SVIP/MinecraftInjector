#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <string>
#include <vector>

// 从文件中读取配置和DLL路径列表
// 第一行可以是一个数字（0或1），表示多进程时的选择模式
// 如果第一行不是数字（或不存在），则忽略该配置，直接注入所有进程
// 后续行是DLL路径，每行一个路径，空行和以#开头的行会被忽略
struct OptionsData {
    int autoSelectAll;  // 0: 手动选择, 1: 自动注入所有, -1: 不是数字（直接注入所有）
    std::vector<std::string> dllPaths;
};

OptionsData ReadOptionsFromFile(const std::string& filename);

// 从文件中读取DLL路径列表（旧版兼容，第一行作为注释跳过）
std::vector<std::string> ReadDllPathsFromFile(const std::string& filename);

// 检查文件是否存在
bool FileExists(const std::string& path);

// 去除字符串首尾空白字符
std::string Trim(const std::string& str);

#endif // FILE_UTILS_H
