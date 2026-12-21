#include "MeshLoader.h"

#include "BinLoader.h"
#include "Model.h"

#include "Log.h"

#include <filesystem>
#include <fstream>
#include <cassert>

void MeshLoader::Load(std::string const& path, Model& model)
{
    std::filesystem::path filePath(path);
    std::string extension = filePath.extension().string();

    BinLoader binLoader;
    if (IsBinFile(extension) && binLoader.Load(path, model)) return;

    LOG_WARNING_CAT("Resource", "Failed to load {} from binary", path);
}

bool MeshLoader::IsBinFile(std::string const& extension)
{
    std::vector<std::string> binExtensions = { ".mesh", ".anim" };

    for (std::string const& ext : binExtensions)
    {
        if (ext == extension) return true;
    }
    return false;
}