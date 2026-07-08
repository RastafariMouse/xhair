#pragma once
#include <string>
#include <Windows.h>
#include <shlobj.h>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

namespace File {
    bool Init();

    bool Save();
    bool SaveAs();
    bool Load();
}