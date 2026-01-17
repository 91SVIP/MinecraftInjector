#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <windows.h>
#include <tlhelp32.h>
#include <fstream>
#include <sstream>
#include "process_utils.h"
#include "file_utils.h"
#include "injector.h"

int main() {
    // 设置控制台代码页为UTF-8以正确显示中文
    // 65001 是 UTF-8 的代码页编号
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    std::cout << "=== Minecraft DLL 注入器 ===" << std::endl;
    std::cout << "正在搜索 Minecraft 进程..." << std::endl;

    // 搜索所有Minecraft进程及其窗口标题
    std::vector<ProcessInfo> processes = FindMinecraftProcessesWithTitle();
    
    if (processes.empty()) {
        std::cout << "未找到正在运行的 Minecraft 进程！" << std::endl;
        std::cout << "按任意键退出..." << std::endl;
        std::cin.get();
        return 1;
    }

    // 显示找到的进程信息
    std::cout << "\n找到 " << processes.size() << " 个 Minecraft 进程：" << std::endl;
    for (size_t i = 0; i < processes.size(); i++) {
        std::cout << "  [" << (i + 1) << "] PID: " << processes[i].pid 
                  << " - " << processes[i].windowTitle << std::endl;
    }

    // 读取options.txt文件
    std::cout << "\n正在读取 options.txt 文件..." << std::endl;
    OptionsData options = ReadOptionsFromFile("options.txt");
    
    if (options.dllPaths.empty()) {
        std::cout << "警告：options.txt 中未找到有效的 DLL 路径！" << std::endl;
        std::cout << "按任意键退出..." << std::endl;
        std::cin.get();
        return 1;
    }

    std::cout << "找到 " << options.dllPaths.size() << " 个 DLL 文件：" << std::endl;
    for (const std::string& path : options.dllPaths) {
        std::cout << "  - " << path << std::endl;
    }

    // 验证DLL文件是否存在
    std::vector<std::string> validDllPaths;
    for (const std::string& path : options.dllPaths) {
        if (FileExists(path)) {
            validDllPaths.push_back(path);
        } else {
            std::cout << "警告：DLL 文件不存在，跳过: " << path << std::endl;
        }
    }

    if (validDllPaths.empty()) {
        std::cout << "错误：没有有效的 DLL 文件可以注入！" << std::endl;
        std::cout << "按任意键退出..." << std::endl;
        std::cin.get();
        return 1;
    }

    // 确定要注入的进程列表
    std::vector<ProcessInfo> targetProcesses;
    
    if (processes.size() == 1) {
        // 只有一个进程，直接注入
        targetProcesses = processes;
        std::cout << "\n只有一个 Minecraft 进程，将直接注入。" << std::endl;
    } else {
        // 多个进程的情况
        if (options.autoSelectAll == -1 || options.autoSelectAll == 1) {
            // 第一行不是数字（-1）或配置为1，直接注入所有进程
            targetProcesses = processes;
            if (options.autoSelectAll == -1) {
                std::cout << "\n配置为直接注入所有进程。" << std::endl;
            } else {
                std::cout << "\n配置为自动注入所有进程。" << std::endl;
            }
        } else {
            // 配置为0，让用户选择
            std::cout << "\n配置为手动选择进程。" << std::endl;
            std::cout << "请选择要注入的进程编号 (1-" << processes.size() << "): ";
            
            int choice;
            std::cin >> choice;
            
            // 清空输入缓冲区
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            
            if (choice >= 1 && choice <= static_cast<int>(processes.size())) {
                targetProcesses.push_back(processes[choice - 1]);
                std::cout << "已选择进程: PID " << targetProcesses[0].pid 
                          << " - " << targetProcesses[0].windowTitle << std::endl;
            } else {
                std::cout << "无效的选择！" << std::endl;
                std::cout << "按任意键退出..." << std::endl;
                std::cin.get();
                return 1;
            }
        }
    }

    // 注入DLL到选定的进程
    std::cout << "\n开始注入 DLL..." << std::endl;
    int successCount = 0;
    int failCount = 0;

    for (const ProcessInfo& procInfo : targetProcesses) {
        std::cout << "\n处理进程 PID: " << procInfo.pid 
                  << " (" << procInfo.windowTitle << ")" << std::endl;
        
        for (const std::string& dllPath : validDllPaths) {
            std::cout << "  注入: " << dllPath << " ... ";
            
            if (InjectDLL(procInfo.pid, dllPath)) {
                std::cout << "成功" << std::endl;
                successCount++;
            } else {
                std::cout << "失败" << std::endl;
                failCount++;
            }
        }
    }

    std::cout << "\n=== 注入完成 ===" << std::endl;
    std::cout << "成功: " << successCount << " 次" << std::endl;
    std::cout << "失败: " << failCount << " 次" << std::endl;
    std::cout << "\n按任意键退出..." << std::endl;
    std::cin.get();

    return 0;
}
