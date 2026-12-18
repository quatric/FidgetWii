#include <gccore.h>
#include <ogc/lwp_watchdog.h>
#include <wiiuse/wpad.h>
#include <wiiupdate.h>
#include "platform.h"
#include "version.h"

static volatile int exit_request; // 1 = return to loader, 2 = power off

static void reset_cb(void)
{
    exit_request = 1;
}
static void power_cb(void)
{
    exit_request = 2;
}
static void wpad_power_cb(s32 chan)
{
    exit_request = 2;
}

// Crash reports go here, only if the user presses A after a crash
#define CRASH_DSN "https://ac24f995e3ead85b0770dfeb05cb92ed@o107347.ingest.us.sentry.io/4512624638099456"

void Platform_Init(int argc, char **argv)
{
    WIIUPDATE_SetAppPath(argc > 0 ? argv[0] : NULL);
    WIIUPDATE_Start("quatric", "FidgetWii", FIDGET_VERSION);
    WIIUPDATE_CrashInit("FidgetWii", FIDGET_VERSION, CRASH_DSN, NULL); // the popup asks before sending

    SYS_SetResetCallback(reset_cb);
    SYS_SetPowerCallback(power_cb);
    WPAD_SetPowerButtonCallback(wpad_power_cb);
}

double Platform_Now(void)
{
    return ticks_to_microsecs(gettime()) / 1000000.0;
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
    if (exit_request == 2) SYS_ResetSystem(SYS_POWEROFF, 0, 0);
}
