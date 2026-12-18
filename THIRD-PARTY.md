# Third-party material

## Sprint Indoors: Daniel210191, ACDevkit/Kerosene#296 (MIT)

`src/indoor_sprint.cpp` and `src/indoor_gait.inl` are Sprint Indoors by [Daniel210191](https://github.com/Daniel210191),
from his pull request to Kerosene, https://github.com/ACDevkit/Kerosene/pull/296 ("Add Sprint Indoors for normal
movement in buildings and walk-only areas", head c5f356c). Kerosene is MIT-licensed, and so is what is contributed to
it. The movement code is his, unchanged; only its ties to Kerosene were changed for this addon (its switch, where the
ped's object comes from, and Kerosene's own Freeze Player, Noclip and teleport states, which an addon can't see), as
the head of `src/indoor_sprint.cpp` says. Licence: Kerosene's, below.

## Kerosene (MIT)

`third_party/kerosene/kerosene_addon.h` is Kerosene's addon API header (Kerosene 0.13.5-alpha, API 1.3), unchanged.
`build.bat` is adapted from Kerosene's `examples/chaos-addon/build.bat`. https://github.com/ACDevkit/Kerosene,
https://kerosene.gg. Licence: [third_party/kerosene/LICENSE](third_party/kerosene/LICENSE).

## ViceHook SDK (MIT; natives: CC BY 4.0)

`third_party/vicehook` is the ViceHook SDK 0.15.0 (https://github.com/0x000NULL/vicehook) as Kerosene ships it,
unchanged: [LICENSE](third_party/vicehook/LICENSE) and [NOTICE.md](third_party/vicehook/NOTICE.md), which covers
`inc/natives.h` (adapted from the GTA VI NativeDB, CC BY 4.0). Ship both files with the SDK.

## No Restricted Areas (used as research): bbc-mods (GPL-3.0)

The limits some places put on the player were researched from the game code with the published findings of
fxceless's bbc-mods Classic Mode "Free Combat" (GPL-3.0, https://github.com/fxceless/bbc-mods): the 1.0.2.1 addresses,
arguments and answers of the area, weapon, friendly, bullet and damage checks, the IsFriendly calls of aiming and
firing, the player's area-lock words and stored flags, and the ped protections and health locks. Each address was
found again in game_scarlett_master.exe 1.0.2.1 and is checked in the running game before use. No code of theirs is
in this addon: `src/restricted.cpp` is its own.
