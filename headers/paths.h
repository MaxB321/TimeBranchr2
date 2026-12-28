#pragma once

#include "pch.h"
#include "constants.h"


namespace Paths
{
    std::filesystem::path GetCategoriesPath();
    std::filesystem::path GetDataPath();
    std::filesystem::path GetLogsPath(const char* categoryName);
    std::filesystem::path GetRoamingAppData();
    std::filesystem::path GetRootPath();
    std::filesystem::path GetSettingsPath();

    void GenerateRootDir();

    bool RootExists();
}
