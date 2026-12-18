// No Restricted Areas (Kerosene addon): the host layer (see host.h).
#include "host.h"

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace host {
namespace {
const KeroseneApiV1* g_api = nullptr;
HMODULE g_module = nullptr;

FARPROC viceHook(const char* name) {
    const HMODULE vh = GetModuleHandleW(L"ViceHook.dll");
    return vh ? GetProcAddress(vh, name) : nullptr;
}
}  // namespace

void attach(const KeroseneApiV1* api) { g_api = api; }
void detach() { g_api = nullptr; }
const KeroseneApiV1* api() { return g_api; }
double now() { return double(GetTickCount64()) / 1000.0; }
HMODULE module() { return g_module; }
void setModule(HMODULE m) { g_module = m; }

bool onUnload(void (*handler)()) {
    using Register = void (*)(HMODULE, void (*)());
    const auto add = reinterpret_cast<Register>(reinterpret_cast<void*>(viceHook("unloadHandlerRegister")));
    if (!add || !g_module) return false;
    add(g_module, handler);
    return true;
}

// worldGetAll (ViceHook 0.14.0 and later), looked up for the same reason.
int worldPeds(Entity* out, int cap) {
    using GetAll = int (*)(int, Entity*, int);
    static const auto getAll = reinterpret_cast<GetAll>(reinterpret_cast<void*>(viceHook("worldGetAll")));
    return getAll ? getAll(VH_WORLD_PEDS, out, cap) : -1;
}
}  // namespace host

namespace util {
namespace {
std::string vfmt(const char* f, va_list ap) {
    char buf[1024];
    const int n = vsnprintf(buf, sizeof buf, f, ap);
    return n < 0 ? std::string() : std::string(buf);
}
}  // namespace

void log(const char* f, ...) {
    va_list ap;
    va_start(ap, f);
    const std::string s = vfmt(f, ap);
    va_end(ap);
    if (const KeroseneApiV1* a = host::api()) a->log(a->context, KEROSENE_LOG_INFO, s.c_str());
}

void notify(const char* f, ...) {
    va_list ap;
    va_start(ap, f);
    const std::string s = vfmt(f, ap);
    va_end(ap);
    if (const KeroseneApiV1* a = host::api()) {
        a->notify(a->context, s.c_str());
        a->log(a->context, KEROSENE_LOG_INFO, s.c_str());
    }
}

std::string fmt(const char* f, ...) {
    va_list ap;
    va_start(ap, f);
    const std::string s = vfmt(f, ap);
    va_end(ap);
    return s;
}

uint32_t joaat(const char* s) {  // Jenkins one-at-a-time, as the game hashes names
    uint32_t h = 0;
    for (; *s; ++s) {
        const char c = (*s >= 'A' && *s <= 'Z') ? char(*s + 32) : *s;
        h += uint8_t(c);
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    return h;
}
}  // namespace util

namespace game {
Ped me() { return PLAYER::PLAYER_PED_ID(); }
bool exists(const Entity& e) { return e.valid() && ENTITY::DOES_ENTITY_EXIST(e); }
Vector3 coords(const Entity& e) { return ENTITY::GET_ENTITY_COORDS(e, FALSE); }

Entity aimedEntity() {
    Entity target{};
    if (!PLAYER::GET_ENTITY_PLAYER_IS_FREE_AIMING_AT(PLAYER::GET_PLAYER_INDEX(), reinterpret_cast<Any>(&target)))
        return Entity{};
    return target;
}

std::vector<Ped> nearbyPeds(float radius, int max) {
    std::vector<Ped> out;
    const Ped self = me();
    if (!self.valid() || max <= 0) return out;
    static Entity s_all[1024];
    const int n = host::worldPeds(s_all, int(sizeof s_all / sizeof s_all[0]));
    if (n <= 0) return out;
    const Vector3 c = coords(self);
    const int count = n < int(sizeof s_all / sizeof s_all[0]) ? n : int(sizeof s_all / sizeof s_all[0]);
    for (int i = 0; i < count && int(out.size()) < max; ++i) {
        const Entity& e = s_all[i];
        if (!e.valid() || e == self || !ENTITY::DOES_ENTITY_EXIST(e) || PED::IS_PED_A_PLAYER(e)) continue;
        const Vector3 p = coords(e);
        const float dx = p.x - c.x, dy = p.y - c.y, dz = p.z - c.z;
        if (dx * dx + dy * dy + dz * dz <= radius * radius) out.push_back(e);
    }
    return out;
}

bool nativeOk(uint64_t id) { return nativeExists(id) != FALSE; }

namespace {
// The resolver the ped natives use (16-byte script reference -> CPed*), as No Restricted Areas checks it.
constexpr uint32_t kResolvePed = 0x0526E340;
const uint8_t kResolveSig[] = {0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8, 0x86, 0x8F};

bool sigOk(uintptr_t at) {
    __try {
        return std::memcmp(reinterpret_cast<const void*>(at), kResolveSig, sizeof kResolveSig) == 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
uint64_t resolve(uintptr_t fn, const Entity* handle) {
    __try {
        return reinterpret_cast<uint64_t (*)(const Entity*)>(fn)(handle);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}
}  // namespace

uint64_t pedObject(const Ped& p) {
    static const uintptr_t base = reinterpret_cast<uintptr_t>(getGameBase());
    static const bool ok = base && getGameVersion() == KEROSENE_GAME_BUILD && sigOk(base + kResolvePed);
    if (!ok || !exists(p)) return 0;
    Entity h = p;
    return resolve(base + kResolvePed, &h);
}
}  // namespace game
