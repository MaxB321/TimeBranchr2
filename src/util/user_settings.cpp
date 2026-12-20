#include "pch.h"
#include "user_settings.h"


void SettingsFile::GenerateFile()
{

}

bool SettingsFile::FileExists()
{
    const std::filesystem::path path{Paths::GetSettingsPath()};

    return std::filesystem::exists(path) && std::filesystem::is_regular_file(path);
}

void SettingsFile::Load(UserSettings& settingsStruct)
{
    if (!FileExists())
    {
        GenerateFile();
        return;
    }

    // populate struct 

}

void SettingsFile::Save()
{

}

void SettingsFile::SetFlag()
{

}

void SettingsFile::SetUserName(std::string& name)
{

}
