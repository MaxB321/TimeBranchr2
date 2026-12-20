#pragma once

#include "pch.h"
#include "paths.h"


struct UserSettings
{
    std::string userName{};

    bool DarkMode{true};
    bool CategorySortAscending{true};
    bool LogSortAscending{false};
    bool ShowSubcatTotals{true};
    bool ShowUsername{true};
};


namespace SettingsFile
{
    void GenerateFile();
    bool FileExists();
    void Load(UserSettings& settingsStruct);
    void Save();
    void SetFlag();
    void SetUserName(std::string& name);
}
