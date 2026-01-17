#include "file_utils.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <windows.h>

OptionsData ReadOptionsFromFile(const std::string& filename) {
    OptionsData result;
    result.autoSelectAll = -1;  // 默认不是数字（将直接注入所有进程）
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        return result;
    }

    std::string line;
    bool firstLine = true;
    bool firstLineIsValidNumber = false;
    
    while (std::getline(file, line)) {
        // 去除首尾空白
        line = Trim(line);
        
        // 跳过空行和注释行（以#开头）
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // 第一行尝试解析为数字（0或1）
        if (firstLine) {
            firstLine = false;
            // 尝试解析为数字
            try {
                int value = std::stoi(line);
                if (value == 0 || value == 1) {
                    result.autoSelectAll = value;
                    firstLineIsValidNumber = true;
                }
            } catch (...) {
                // 如果解析失败，说明第一行不是数字，保持为-1，将这一行当作DLL路径处理
                firstLineIsValidNumber = false;
            }
            
            // 如果第一行是有效数字，跳过这一行；否则将其作为DLL路径处理
            if (firstLineIsValidNumber) {
                continue;
            }
            // 否则继续执行下面的DLL路径处理逻辑
        }

        // 后续行应该是.dll文件路径
        if (line.length() > 4) {
            std::string lowerLine = line;
            std::transform(lowerLine.begin(), lowerLine.end(), lowerLine.begin(), ::tolower);
            
            // 检查是否以.dll结尾
            if (lowerLine.substr(lowerLine.length() - 4) == ".dll") {
                result.dllPaths.push_back(line);
            }
        }
    }

    file.close();
    return result;
}

std::vector<std::string> ReadDllPathsFromFile(const std::string& filename) {
    std::vector<std::string> paths;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        return paths;
    }

    std::string line;
    while (std::getline(file, line)) {
        // 去除首尾空白
        line = Trim(line);
        
        // 跳过空行和注释行（以#开头）
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // 检查是否是.dll文件路径
        if (line.length() > 4) {
            std::string lowerLine = line;
            std::transform(lowerLine.begin(), lowerLine.end(), lowerLine.begin(), ::tolower);
            
            // 检查是否以.dll结尾
            if (lowerLine.substr(lowerLine.length() - 4) == ".dll") {
                paths.push_back(line);
            }
        }
    }

    file.close();
    return paths;
}

bool FileExists(const std::string& path) {
    DWORD dwAttrib = GetFileAttributesA(path.c_str());
    return (dwAttrib != INVALID_FILE_ATTRIBUTES && 
            !(dwAttrib & FILE_ATTRIBUTE_DIRECTORY));
}

std::string Trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}
