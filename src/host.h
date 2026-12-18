// No Restricted Areas (Kerosene addon): what the features need from their host.
//
// Inside Kerosene these came from Kerosene's own helpers; here they are this addon's own, on top of the Kerosene addon
// API (the table Kerosene gives kerosene_addon_init) and the ViceHook SDK (natives, the game's base and build). Every
// function here runs on Kerosene's UI fiber unless it says otherwise.
#pragma once
#define NOMINMAX  // windows.h (through the SDK) would turn std::min and std::max into macros
#include "kerosene_addon.h"
#include "natives.h"  // ViceHook SDK: the natives, and main.h (getGameBase, getGameVersion, nativeExists)

#include <cstdint>
#include <string>
#include <vector>

// The one game build the features are written for: game_scarlett_master.exe's PE timestamp.
#define KEROSENE_GAME_BUILD 1794606036u  // Xbox Series 1.0.2.1
#define KEROSENE_GAME_BUILD_STR "Xbox Series 1.0.2.1"

namespace host {
void attach(const KeroseneApiV1* api);  // kerosene_addon_init
void detach();                          // kerosene_addon_shutdown: the API isn't called any more
const KeroseneApiV1* api();             // null while the addon is stopped
double now();                           // seconds, monotonic
HMODULE module();                       // this .asi
void setModule(HMODULE m);              // DllMain
// ViceHook's unloadHandlerRegister (0.10.0 and later), looked up so an older ViceHook still loads the addon. False when
// this ViceHook doesn't have it.
bool onUnload(void (*handler)());
}  // namespace host

namespace util {
void log(const char* f, ...);     // ViceHook.log, tagged with the addon's id
void notify(const char* f, ...);  // a corner message (and a log line)
std::string fmt(const char* f, ...);
uint32_t joaat(const char* s);    // the game's hash of a name (ASCII lower-cased)
}  // namespace util

namespace game {
Ped me();
bool exists(const Entity& e);
Vector3 coords(const Entity& e);
Entity aimedEntity();                                // what you free-aim at, or none
// Every ped's handle from the game's pool (ViceHook's worldGetAll, 0.14.0 and later; no natives): up to CAP into OUT,
// and how many there are (more than CAP when OUT was too small). -1 without worldGetAll.
int allPeds(Entity* out, int cap);
bool nativeOk(uint64_t id);                          // this game has the native
uint64_t pedObject(const Ped& p);                    // the ped's CPed*, or 0 (the game's resolver, its first bytes checked)
}  // namespace game

// No Restricted Areas (restricted.cpp): its switches, ticked every frame.
namespace restricted {
void addItems(KeroMenu page);   // its switches
void addStatus(KeroMenu page);  // its Status row (the page's last)
void tick(double now);
void off();                       // Turn Everything Off: switched off, its row too
void stop();                      // the addon stops: switched off (no menu calls)
void unload();                    // ViceHook's unload handler: muted peds may speak again (natives, no menu calls)
void shutdown(bool processExit);  // DllMain detach: the stubs straight through, the game's bytes back (no natives)
}  // namespace restricted

// Sprint Indoors (indoor_sprint.cpp): ACDevkit/Kerosene#296 by Daniel210191.
namespace indoorSprint {
void init(bool undoOnUnload);  // once: whether this game and ViceHook can have it
void addItems(KeroMenu page);
void tick(double now);
void off();      // Turn Everything Off: switched off, its row too
void stop();     // the addon stops: switched off (no menu calls)
void release();  // the game's own movement back (natives: UI fiber or ViceHook's unload handler; no menu calls)
}  // namespace indoorSprint
