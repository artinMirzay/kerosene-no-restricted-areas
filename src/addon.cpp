// No Restricted Areas: a Kerosene addon. Addons > Restricted Areas lifts the limits the neighbourhood around a story
// house and its rooms put on you (No Restricted Areas, restricted.cpp, with its own switches), and Sprint Indoors lets
// you run there (indoor_sprint.cpp, ACDevkit/Kerosene#296 by Daniel210191). Game build Xbox Series 1.0.2.1 only.
//
// The addon side: Kerosene's API (docs: https://kerosene.gg/docs/addons/, header: third_party/kerosene). Everything Kerosene
// calls runs on its UI fiber, where natives work and nothing may wait. Three ways out:
//   - kerosene_addon_shutdown (the addon switched off in Addons, or Unload Kerosene): both features off; the hooks
//     stay in place and pass straight through.
//   - ViceHook's unload handler (Insert reload; the script thread, natives work): both off, without Kerosene's API,
//     which may be going away too.
//   - DllMain detach: the game's bytes back (no natives, no Kerosene).
#include "host.h"

#include <cstdio>

namespace {
const KeroseneApiV1* g_api = nullptr;
bool g_undoOnUnload = false;  // ViceHook took the unload handler (DllMain)
bool g_inited = false;        // indoorSprint::init done

void KEROSENE_CALL onTick(void*, double) {
    const double now = host::now();
    restricted::tick(now);
    indoorSprint::tick(now);
}

// "Turn Everything Off": what this addon applies goes off, as Kerosene's own switches do.
void KEROSENE_CALL onEffectsOff(void*, const KeroEventV1*) {
    restricted::off();
    indoorSprint::off();
}

// ViceHook is about to unload this .asi (Insert reload): on the script thread, before DllMain detach.
void onUnload() {
    host::detach();  // Kerosene may be unloaded first: no more API calls
    restricted::unload();
    indoorSprint::release();
}
}  // namespace

// Read by Kerosene's Workshop tools without running the addon; the same values as kerosene_addon_info.
KEROSENE_ADDON_MANIFEST("io.github.artinmirzay.no-restricted-areas", "No Restricted Areas", "1.0.0", 1);

extern "C" {
KEROSENE_EXPORT int32_t KEROSENE_CALL kerosene_addon_info(KeroseneAddonInfoV1* out) {
    out->abi_major = KEROSENE_ADDON_ABI_MAJOR;
    out->abi_minor = 1;  // saved values, headings and events: Kerosene 0.10.0 and later
    out->flags = 0;
    snprintf(out->id, sizeof out->id, "%s", "io.github.artinmirzay.no-restricted-areas");  // never changes
    snprintf(out->name, sizeof out->name, "%s", "No Restricted Areas");
    snprintf(out->version, sizeof out->version, "%s", "1.0.0");
    return KEROSENE_OK;
}

KEROSENE_EXPORT int32_t KEROSENE_CALL kerosene_addon_init(const KeroseneApiV1* api) {
    if (api->abi_major != KEROSENE_ADDON_ABI_MAJOR || !KEROSENE_API_HAS(api, item_set_saved) ||
        !KEROSENE_API_HAS(api, add_header) || !KEROSENE_API_HAS(api, subscribe))
        return KEROSENE_UNSUPPORTED_ABI;
    g_api = api;
    host::attach(api);
    if (!g_inited) {
        indoorSprint::init(g_undoOnUnload);
        g_inited = true;
    }
    void* c = api->context;
    api->register_tick(c, onTick, nullptr);
    api->subscribe(c, KEROSENE_EVENT_EFFECTS_OFF, onEffectsOff, nullptr);
    // The first page is the entry on Kerosene's Addons page. Its title keys the saved values: don't rename it.
    const KeroMenu page = api->menu_create(c, "Restricted Areas");
    if (!page) return KEROSENE_ERROR;
    restricted::addItems(page);
    indoorSprint::addItems(page);
    restricted::addStatus(page);  // the very bottom
    if (api->game_build != KEROSENE_GAME_BUILD)
        util::log("game build %u isn't " KEROSENE_GAME_BUILD_STR ": both switches will say they aren't available",
                  api->game_build);
    return KEROSENE_OK;
}

KEROSENE_EXPORT void KEROSENE_CALL kerosene_addon_shutdown(void) {
    if (!g_api) return;
    restricted::stop();
    indoorSprint::stop();
    host::detach();
    g_api = nullptr;
}
}  // extern "C"

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(module);
        host::setModule(module);
        g_undoOnUnload = host::onUnload(onUnload);  // ViceHook allows this from DllMain
        break;
    case DLL_PROCESS_DETACH:
        host::detach();  // never call Kerosene from DllMain
        restricted::shutdown(reserved != nullptr);
        break;
    }
    return TRUE;
}
