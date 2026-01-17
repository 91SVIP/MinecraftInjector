#ifndef PROCESS_UTILS_H
#define PROCESS_UTILS_H

#include <windows.h>
#include <vector>
#include <string>

// 进程信息结构
struct ProcessInfo {
    DWORD pid;
    std::string windowTitle;
};

// 查找所有正在运行的Minecraft进程
// 返回进程ID列表
std::vector<DWORD> FindMinecraftProcesses();

// 查找所有正在运行的Minecraft进程及其窗口标题
// 返回进程信息列表
std::vector<ProcessInfo> FindMinecraftProcessesWithTitle();

// 获取进程名称
std::string GetProcessName(DWORD processId);

// 获取进程的主窗口标题
std::string GetProcessWindowTitle(DWORD processId);

#endif // PROCESS_UTILS_H
