#pragma once

#include "pch.h"
#include "paths.h"


class UserSettings
{
public:
    explicit UserSettings();

    void GenerateFile();
    const std::filesystem::path& GetFilePath() const;
    bool FileExists() const;
    void Load();
    void Save();
    void SetFlag();
    void SetUserName();


    std::string m_userName{};

    bool m_categorySortAscending{true};
    bool m_darkMode{true};
    bool m_logSortAscending{false};
    bool m_showSubcatTotals{true};
    bool m_showUsername{true};

private:
    const std::filesystem::path m_filePath{};
};
