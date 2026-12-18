#include <3ds.h>
#include "platform.h"
#include "updater.h"
#include "version.h"

// Crash reports go here, only if the user presses A after a crash
#define CRASH_DSN "https://ac24f995e3ead85b0770dfeb05cb92ed@o107347.ingest.us.sentry.io/4512624638099456"

void Platform_Init(int argc, char **argv)
{
    gfxInitDefault();
    WIIUPDATE_SetAppPath(argc > 0 ? argv[0] : NULL);
    WIIUPDATE_Start("quatric", "FidgetWii", FIDGET_VERSION);
    CTRUPDATE_CrashInit("FidgetWii", FIDGET_VERSION, CRASH_DSN, NULL); // the popup asks before sending
}

double Platform_Now(void)
{
    return svcGetSystemTick() / (double)SYSCLOCK_ARM11;
}

int Platform_ExitRequested(void)
{
    return aptMainLoop() ? 0 : 1;
}

void Platform_RequestExit(int request) {}

void Platform_Shutdown(void)
{
    // let the update check finish before the network goes away
    WIIUPDATE_Cancel();
    WIIUPDATE_Wait(5000);
    gfxExit();
}
