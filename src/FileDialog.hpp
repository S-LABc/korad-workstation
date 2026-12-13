#pragma once
#include <string>
#include <filesystem>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>
#endif

namespace FileDialog {

    inline std::filesystem::path openFile(const wchar_t* filter = L"CSV Files (*.csv)\0*.csv\0All Files (*.*)\0*.*\0") {
#ifdef _WIN32
        wchar_t szFile[MAX_PATH] = { 0 };

        OPENFILENAMEW ofn = { 0 };
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = GetActiveWindow();
        ofn.lpstrFile = szFile;
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrFilter = filter;
        ofn.nFilterIndex = 1;
        ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

        if (GetOpenFileNameW(&ofn) == TRUE) return std::filesystem::path(szFile);
#endif
        return {};
    }

    inline std::filesystem::path saveFile(const wchar_t* defaultName = L"sequence_profile.csv",
        const wchar_t* filter = L"CSV Files (*.csv)\0*.csv\0All Files (*.*)\0*.*\0") {
#ifdef _WIN32
        wchar_t szFile[MAX_PATH] = { 0 };

        if (defaultName) wcsncpy_s(szFile, defaultName, MAX_PATH - 1);

        OPENFILENAMEW ofn = { 0 };
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = GetActiveWindow();
        ofn.lpstrFile = szFile;
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrFilter = filter;
        ofn.nFilterIndex = 1;
        ofn.lpstrDefExt = L"csv";
        ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR;

        if (GetSaveFileNameW(&ofn) == TRUE) return std::filesystem::path(szFile);
#endif
        return {};
    }

} // namespace FileDialog
