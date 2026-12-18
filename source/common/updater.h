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
#define wiiupdate_popup         wiiuupdate_popup
#elif defined(PLATFORM_SWITCH)
#include <nxupdate.h>
#define UPD(x)                  NXUPDATE_##x
#define wiiupdate_install_state nxupdate_install_state
#define wiiupdate_popup         nxupdate_popup
#else
#include <3dsupdate.h>
#define UPD(x)                  CTRUPDATE_##x
#define wiiupdate_install_state ctrupdate_install_state
#define wiiupdate_popup         ctrupdate_popup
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
#define WIIUPDATE_Popup               UPD(Popup)
#define WIIUPDATE_POPUP_CLOSED        UPD(POPUP_CLOSED)
#define WIIUPDATE_POPUP_OPEN          UPD(POPUP_OPEN)
#define WIIUPDATE_POPUP_EXIT          UPD(POPUP_EXIT)
#endif

/* The popup takes the buttons in its console's own bits: the Wii's are BTN_A and BTN_B (WPAD), and the 3DS and Switch
 * libraries use bit 0 for A and bit 1 for B, like BTN_A and BTN_B do there; the Wii U's are the GamePad's. */
#if defined(PLATFORM_WIIU)
#define UPD_KEYS(down) ((((down) & BTN_A) ? 0x8000u : 0u) | (((down) & BTN_B) ? 0x4000u : 0u))
#else
#define UPD_KEYS(down) (down)
#endif

#endif
