#include <3ds.h>
#include "platform.h"
#include "updater.h"
#include "version.h"

void Platform_Init(int argc, char **argv)
{
    gfxInitDefault();
    WIIUPDATE_SetAppPath(argc > 0 ? argv[0] : NULL);
    WIIUPDATE_Start("quatric", "FidgetWii", FIDGET_VERSION);
}

double Platform_Now(void)
{
    return svcGetSystemTick() / (double)SYSCLOCK_ARM11;
}

int Platform_ExitRequested(void)
{
    return aptMainLoop() ? 0 : 1;
}

void Platform_RequestExit(int request)
{
}

void Platform_Shutdown(void)
{
    // let the update check finish before the network goes away
    WIIUPDATE_Cancel();
    WIIUPDATE_Wait(5000);
    gfxExit();
}
