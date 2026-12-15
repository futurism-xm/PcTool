#pragma once
#include <windows.h>
#include <shellapi.h>
#include <string>

inline void LaunchTaskManager(HWND owner) {
    wchar_t directory[MAX_PATH]{};
    const UINT length = GetSystemDirectoryW(directory, MAX_PATH);
    if (length && length < MAX_PATH) {
        const auto path = std::wstring(directory) + L"\\taskmgr.exe";
        const auto result = ShellExecuteW(owner, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(result) > 32) return;
    }
    MessageBoxW(owner, L"无法启动任务管理器。", L"PcTool", MB_OK | MB_ICONWARNING);
}
