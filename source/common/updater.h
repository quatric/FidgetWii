// The update library of the console this is built for, under libwiiupdate's names.
#ifndef UPDATER_H
#define UPDATER_H

#if defined(PLATFORM_WII)
#include <wiiupdate.h>
#else
#if defined(PLATFORM_WIIU)
#include <wiiuupdate.h>
#define UPD(x)                  WIIUUPDATE_##x
#define wiiupdate_install_state wiiuupdate_install_state
#elif defined(PLATFORM_SWITCH)
#include <nxupdate.h>
#define UPD(x)                  NXUPDATE_##x
#define wiiupdate_install_state nxupdate_install_state
#else
#include <3dsupdate.h>
#define UPD(x)                  CTRUPDATE_##x
#define wiiupdate_install_state ctrupdate_install_state
#endif
#define WIIUPDATE_SetAppPath          UPD(SetAppPath)
#define WIIUPDATE_Start               UPD(Start)
#define WIIUPDATE_Cancel              UPD(Cancel)
#define WIIUPDATE_Wait                UPD(Wait)
#define WIIUPDATE_TakeNotice          UPD(TakeNotice)
#define WIIUPDATE_InstallState        UPD(InstallState)
#define WIIUPDATE_CanInstall          UPD(CanInstall)
#define WIIUPDATE_Install             UPD(Install)
#define WIIUPDATE_Url                 UPD(Url)
#define WIIUPDATE_Message             UPD(Message)
#define WIIUPDATE_Latest              UPD(Latest)
#define WIIUPDATE_InstallError        UPD(InstallError)
#define WIIUPDATE_Progress            UPD(Progress)
#define WIIUPDATE_INSTALL_IDLE        UPD(INSTALL_IDLE)
#define WIIUPDATE_INSTALL_DOWNLOADING UPD(INSTALL_DOWNLOADING)
#define WIIUPDATE_INSTALL_EXTRACTING  UPD(INSTALL_EXTRACTING)
#define WIIUPDATE_INSTALL_DONE        UPD(INSTALL_DONE)
#define WIIUPDATE_INSTALL_FAILED      UPD(INSTALL_FAILED)
#endif

#endif
