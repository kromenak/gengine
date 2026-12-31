#include "Paths.h"

#include <filesystem>

#include <SDL.h>

#include "FileSystem.h"

const std::string& Paths::GetUserDataPath()
{
    static std::string saveDataPath;
    if(saveDataPath.empty())
    {
        // This may be called very early in program execution, so make sure SDL is initialized before calling SDL_GetPrefPath.
        // Calling SDL_Init multiple times is allowed and after the first time it's a no-op.
        if(SDL_Init(0) == 0)
        {
            // Obtain writable preferences/savedata directory.
            char* path = SDL_GetPrefPath("Sierra On-Line", "Gabriel Knight 3");
            saveDataPath.assign(path);
            
            // SDL always returns paths with a trailing separator, but we don't want that.
            saveDataPath.pop_back();
            
            // Free char memory (pointer returned by GetPrefPath is owned by us).
            SDL_free(path);
        }
    }
    return saveDataPath;
}

std::string Paths::GetUserDataPath(const std::string& filename)
{
    return Path::Combine({ GetUserDataPath(), filename });
}

const std::string& Paths::GetDataPath()
{
    static std::string dataPath;
    if(dataPath.empty())
    {
        // When running from VS/Xcode or other IDEs, data files are assumed to be in the current working directory.
        //TODO: Checking "DEBUG" for this isn't the perfect solution since you can still create DEBUG builds running outside the IDE.
#if defined(DEBUG)
        std::filesystem::path workingDirectory = std::filesystem::current_path();
        dataPath = workingDirectory.string();
#else
        // This may be called very early in program execution, so make sure SDL is initialized before calling SDL_GetBasePath.
        // Calling SDL_Init multiple times is allowed and after the first time its a no-op.
        if(SDL_Init(0) == 0)
        {
            // Obtain read-only data path.
            char* path = SDL_GetBasePath();
            dataPath.assign(path);
            
            // SDL always returns paths with a trailing separator, but we don't want that.
            dataPath.pop_back();
            
            // Free char memory (pointer returned by GetPrefPath is owned by us).
            SDL_free(path);
        }
#endif
    }
    return dataPath;
}

std::string Paths::GetDataPath(const std::string& filename)
{
    return Path::Combine({ GetDataPath(), filename });
}
