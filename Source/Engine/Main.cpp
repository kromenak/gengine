//
// Clark Kromenaker
//
// Program point of entry for all platforms.
//
#include <cstdio>

#include <SDL.h>

#include "BuildEnv.h"
#include "FileSystem.h"
#include "GEngine.h"
#include "Log.h"
#include "Paths.h"
#include "TextEncode.h"

int main(int argc, char* argv[])
{
    // Take care of any runtime configuration to ensure the program supports UTF-8.
    Utf8::Enable();
    
    // The log writes next to the exe by default.
    // This doesn't work on some platforms (e.g. a bundled Mac app), so we need to set a valid path early on.
    SetLogFilePath(Path::Combine({ Paths::GetUserDataPath(), "GK3.log" }).c_str());

    // Output version info.
    Log("--------------------");
    Logf("G-Engine v%s", PROJECT_VERSION);
    Log("--------------------");

    // Create the engine.
    GEngine engine;

    // If init succeeds, we can "run" the engine.
    // If init fails, the program ends immediately. Failing code will output an error of some kind.
    bool initSucceeded = engine.Initialize();
    if(initSucceeded)
    {
        engine.Run();
    }

    // Do the opposite of init and shut...it...down.
    engine.Shutdown();
    return 0;
}
