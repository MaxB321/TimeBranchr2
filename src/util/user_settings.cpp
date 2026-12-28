#include "pch.h"
#include "user_settings.h"


UserSettings::UserSettings()
    : m_filePath(Paths::GetSettingsPath())
{
    Load();
}

void UserSettings::GenerateFile()
{
    const nlohmann::ordered_json data = {
        {"UserName",              m_userName},
        {"CategorySortAscending", m_categorySortAscending},
        {"DarkMode",              m_darkMode},
        {"LogSortAscending",      m_logSortAscending},
        {"ShowSubcatTotals",      m_showSubcatTotals},
        {"ShowUsername",          m_showUsername}
    };

    std::ofstream file(m_filePath);
    file << data.dump(4) << '\n';
}

const std::filesystem::path& UserSettings::GetFilePath() const
{
    return m_filePath;
}

bool UserSettings::FileExists() const
{
    return std::filesystem::exists(m_filePath) && std::filesystem::is_regular_file(m_filePath);
}

void UserSettings::Load()
{
    if (!FileExists())
    {
        GenerateFile();
        return;
    }

    // populate members 

}

void UserSettings::Save()
{

}

void UserSettings::SetFlag()
{

}

void UserSettings::SetUserName()
{

}
