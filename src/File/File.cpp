#include "File.h"

static fs::path s_GetRoamingPath() {
    PWSTR path = nullptr;

    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 9, nullptr, &path))) {
        std::wstring result(path);
        CoTaskMemFree(path);
        return fs::path(result);
    }

    return fs::path();
}

bool File::Init() {
    fs::path roamingPath = s_GetRoamingPath();
    const fs::path dataFolder = roamingPath / "xhair";

    if (!fs::create_directory(dataFolder)) {
        return false;
    }

    const fs::path configsFolder = dataFolder / "Configs";
    if (!fs::exists(configsFolder)) {
        if (!fs::create_directory(configsFolder))
            return false;
    }

    const fs::path settingsFile = dataFolder / "Settings.json";
    if (!fs::exists(settingsFile)) {
        std::ofstream(settingsFile);
    }

    return true;
}

bool File::Save() {
    return true;
}

bool File::SaveAs() {

    return true;
}

bool File::Load() {

    return true;
}