#include "process_utils.h"
#include <tlhelp32.h>
#include <psapi.h>
#include <vector>
#include <string>

// EnumWindows回调函数使用的结构
struct EnumWindowsData {
    DWORD processId;
    std::string windowTitle;
};

std::vector<DWORD> FindMinecraftProcesses() {
    std::vector<DWORD> pids;
    
    // 获取当前进程ID，避免搜索到自己
    DWORD currentPid = GetCurrentProcessId();
    
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return pids;
    }

    PROCESSENTRY32W pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32W);

    if (Process32FirstW(snapshot, &pe32)) {
        do {
            // 排除当前进程
            if (pe32.th32ProcessID == currentPid) {
                continue;
            }
            
            // 将宽字符串转换为多字节字符串进行比较
            char processName[260];
            WideCharToMultiByte(CP_ACP, 0, pe32.szExeFile, -1, processName, sizeof(processName), NULL, NULL);
            
            std::string name(processName);
            // 转换为小写进行比较
            for (char& c : name) {
                c = tolower(c);
            }

            // 检查是否是Minecraft相关进程
            // Minecraft Java版通常为 javaw.exe 或 java.exe
            // 排除包含"injector"的进程名，避免匹配到MinecraftInjector.exe
            if (name == "javaw.exe" || name == "java.exe") {
                pids.push_back(pe32.th32ProcessID);
            } else if (name.find("minecraft") != std::string::npos && 
                       name.find("injector") == std::string::npos) {
                // 包含minecraft但不包含injector的进程
                pids.push_back(pe32.th32ProcessID);
            }
        } while (Process32NextW(snapshot, &pe32));
    }

    CloseHandle(snapshot);
    return pids;
}

std::string GetProcessName(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
    if (hProcess == NULL) {
        return "";
    }

    char processName[MAX_PATH];
    if (GetModuleFileNameExA(hProcess, NULL, processName, MAX_PATH)) {
        CloseHandle(hProcess);
        return std::string(processName);
    }

    CloseHandle(hProcess);
    return "";
}

// EnumWindows回调函数
static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    EnumWindowsData* data = reinterpret_cast<EnumWindowsData*>(lParam);
    DWORD windowProcessId;
    
    GetWindowThreadProcessId(hwnd, &windowProcessId);
    
    if (windowProcessId == data->processId) {
        // 检查窗口是否可见且有标题
        if (IsWindowVisible(hwnd) && GetWindowTextLengthA(hwnd) > 0) {
            char windowTitle[256];
            if (GetWindowTextA(hwnd, windowTitle, sizeof(windowTitle))) {
                std::string title(windowTitle);
                // 如果窗口标题不为空，保存它
                if (!title.empty() && data->windowTitle.empty()) {
                    data->windowTitle = title;
                }
            }
        }
    }
    
    return TRUE;  // 继续枚举
}

std::string GetProcessWindowTitle(DWORD processId) {
    EnumWindowsData data;
    data.processId = processId;
    data.windowTitle = "";
    
    EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&data));
    
    if (data.windowTitle.empty()) {
        return "(无标题)";
    }
    
    return data.windowTitle;
}

std::vector<ProcessInfo> FindMinecraftProcessesWithTitle() {
    std::vector<ProcessInfo> processes;
    std::vector<DWORD> pids = FindMinecraftProcesses();
    
    for (DWORD pid : pids) {
        ProcessInfo info;
        info.pid = pid;
        info.windowTitle = GetProcessWindowTitle(pid);
        processes.push_back(info);
    }
    
    return processes;
}
