// SDL2 platform glue for Wii U and Switch.

#include <SDL.h>
#ifdef PLATFORM_SWITCH
#include <switch.h>
#endif
#include "platform.h"
#include "updater.h"
#include "version.h"

// Crash reports go here, only if the user presses A after a crash (the Switch library has none yet)
#define CRASH_DSN "https://ac24f995e3ead85b0770dfeb05cb92ed@o107347.ingest.us.sentry.io/4512624638099456"

static volatile int exit_request;

void Platform_Init(int argc, char **argv)
{
    // libwiiuinput / libswitchinput read the controllers; SDL's joystick layer would compete for the same queues.
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    WIIUPDATE_SetAppPath(argc > 0 ? argv[0] : NULL);
    WIIUPDATE_Start("quatric", "FidgetWii", FIDGET_VERSION);
#ifdef PLATFORM_WIIU
    WIIUUPDATE_CrashInit("FidgetWii", FIDGET_VERSION, CRASH_DSN, NULL); // the popup asks before sending
#endif
}

double Platform_Now(void)
{
    return SDL_GetPerformanceCounter() / (double)SDL_GetPerformanceFrequency();
}

int Platform_ExitRequested(void)
{
    return exit_request;
}

void Platform_RequestExit(int request)
{
    exit_request = request;
}

void Platform_Shutdown(void)
{
    // let the update check finish before the network and video go away
    WIIUPDATE_Cancel();
    WIIUPDATE_Wait(5000);
    SDL_Quit();
}
