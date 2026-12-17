#pragma once

#include "pch.h"


namespace Paths
{
    std::filesystem::path GetCategoriesPath();
    std::filesystem::path GetLogsPath(const char* categoryName);
    std::filesystem::path GetRoamingAppData();
    std::filesystem::path GetSettingsPath();
}
