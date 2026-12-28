#include "pch.h"
#include "paths.h"


std::filesystem::path Paths::GetCategoriesPath()
{
    return {};
}

std::filesystem::path Paths::GetDataPath()
{
    return {};
}

std::filesystem::path Paths::GetLogsPath(const char* categoryName)
{
    return {};
}

std::filesystem::path Paths::GetRoamingAppData()
{
#ifdef _WIN32
    PWSTR rawPath{nullptr};
    HRESULT result = SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &rawPath);

    std::filesystem::path path{};
    if ((result == 0) && rawPath)
        path = rawPath;

    CoTaskMemFree(rawPath);
    return path;
#else
    return {};
#endif

}

std::filesystem::path Paths::GetRootPath()
{
    std::filesystem::path base{GetRoamingAppData()};
    if (base.empty())
        return {};

    return base / kAppName;
}

std::filesystem::path Paths::GetSettingsPath()
{
    std::filesystem::path base{GetRootPath()};
    if (base.empty())
        return {};

    return base / kSettingsFileName;
}

void Paths::GenerateRootDir()
{
    if (!RootExists())
    {
        std::filesystem::create_directory(GetRootPath());
    }
}

bool Paths::RootExists()
{
    std::filesystem::path root{GetRootPath()};

    return std::filesystem::exists(root) && std::filesystem::is_directory(root);
}
