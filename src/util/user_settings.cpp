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
    std::ifstream file(m_filePath);

    const nlohmann::json data = nlohmann::json::parse(file);

    m_userName              = data.value("UserName", m_userName);
    m_categorySortAscending = data.value("CategorySortAscending", m_categorySortAscending);
    m_darkMode              = data.value("DarkMode", m_darkMode);
    m_logSortAscending      = data.value("LogSortAscending", m_logSortAscending);
    m_showSubcatTotals      = data.value("ShowSubcatTotals", m_showSubcatTotals);
    m_showUsername          = data.value("ShowUsername", m_showUsername);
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
