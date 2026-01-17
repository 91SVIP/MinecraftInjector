#ifndef INJECTOR_H
#define INJECTOR_H

#include <windows.h>
#include <string>

// 将DLL注入到指定进程
// pid: 目标进程ID
// dllPath: DLL文件的完整路径
// 返回true表示成功，false表示失败
bool InjectDLL(DWORD pid, const std::string& dllPath);

#endif // INJECTOR_H
