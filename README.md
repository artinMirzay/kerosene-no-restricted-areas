# No Restricted Areas

<img width="1459" height="721" alt="image" src="https://github.com/user-attachments/assets/b2f74380-631b-4f4a-a75b-0dd0c756b8fb" /><img width="593" height="904" alt="image" src="https://github.com/user-attachments/assets/c6cd861d-a634-469c-921a-f7c3615c893e" />

A [Kerosene](https://kerosene.gg) addon. In some places (the neighbourhood around a story house, its rooms, in nightclubs, etc)
the game keeps you from most of what you can do elsewhere: your gun is put away and can't be drawn or aimed (an X or a
blue crosshair), tenants, story characters and the house can't be shot or fought, nothing can be thrown, cars nearby
can't be stolen ("too close to the neighbourhood"), and in the rooms you can only walk. This addon lifts those limits,
for you only.

It is Kerosene's World > Restricted Areas (ACDevkit/Kerosene#290) as an addon, with Sprint Indoors (Daniel210191's
ACDevkit/Kerosene#296) on the same page.

## Requirements

- Game build **Xbox Series 1.0.2.1** only. On any other build both switches say they aren't available.
- Kerosene 0.10.0 or later (addon API 1.1), 64-bit, under ViceHook.
- Sprint Indoors needs ViceHook 0.10.0 or later (it gives the game's movement back when ViceHook reloads its
  plugins). Muting hurt tenants (below) needs ViceHook 0.14.0 or later; with an older one only the ped you aim at is
  muted.

## Install

1. Copy `NoRestrictedAreas.asi` into the game's `mods` folder, beside `Kerosene.asi` (not inside `mods\Kerosene\`).
2. Start the game, or press Insert to reload ViceHook's plugins. Kerosene finds the addon at start, then again after 5 s,
   30 s and every 2 minutes.
3. Open Kerosene > **Addons > Restricted Areas**.

The switches are saved between sessions in `mods\Kerosene\addons\io.github.artinmirzay.no-restricted-areas\values.ini`
(unless *Addon Settings > Save Addon Values* is off).

## The page

| Row | Default | What it does |
| --- | --- | --- |
| **No Restricted Areas** (EXP) | off | Lifts the limits; each part has its own switch below. The first time it goes on, the game's checks are hooked; off, they pass straight through. |
| **Use Weapons** | on | Draw, aim, fire and throw where the game puts your weapons away: no forced holster, no X crosshair; automatic fire and quick equip work. |
| **Attack Anyone** | on | Tenants and story characters can be shot, fought and killed, and the house shot. Off: the game keeps protecting them. |
| **Spare Story Characters** | on | Jason or Lucia (whoever you aren't) and your group keep their protection, so the story can't end in Wasted. |
| **Steal Cars** | on | Take cars near the neighbourhood, where the game says you're too close to it. |
| **Sprint Indoors** | off | Under *Movement*: the game's normal outdoor movement and speed in rooms and walk-only areas, with your own sprint binding and stick. Scripted actions can still restrict movement. |
| **Status** | | At the bottom: whether the game's checks are lifted, and how often they've been since the game started. |

Kerosene's *Turn Everything Off* switches both off.

## How it works

No Restricted Areas detours the game's own checks (35 routines and 12 IsFriendly calls, every routine's first bytes
checked before anything is changed) and answers "not restricted" when the question is about you; everyone else gets
the game's own answer. The detailed list is at the top of [src/restricted.cpp](src/restricted.cpp). Switched off, the
hooks stay and pass straight through; an Insert reload puts the game's bytes back.

Sprint Indoors sets the game's own "use the default gait" ped flag (535) on you and gives you the outdoor speed curve
while you are inside or in a walk-only zone (not during a shop robbery), and gives both back as you leave. See
[src/indoor_sprint.cpp](src/indoor_sprint.cpp).

## With a Kerosene build that has its own

If your Kerosene already has World > Restricted Areas (a build with #290 merged) or Player > Movement > Sprint Indoors
(#296), keep only one of each on. Nothing is hooked twice: whichever No Restricted Areas goes on second finds the
game's code already changed, skips those checks and names them in ViceHook.log. Two Sprint Indoors leave the flag and
speed curve to whichever set them first.

## Known limits

- 1.0.2.1 only. Tried in game around a story house, its rooms and stairs, and in nightclubs; shops and other venues
  not yet (a venue's own script may still take your gun away). The addon's last change (a muted ped's later lines cut,
  and a cheaper search for it) isn't tried in game yet.
- While Use Weapons is on, every limit of the player's area-lock words is lifted, not only the combat ones. While
  Attack Anyone is on, peds can be hurt by anyone, not only by you (their immunity checks don't say who the attacker
  is). A ped you aim at or shoot loses its protections for good (the game may set them again later), even after the
  option is off.
- Spare Story Characters spares the other lead and your group, not every mission ally. Throwing can start slowly in a
  room, and a tenant can take more shots than a passer-by.
- A tenant or story character you hurt or kill is muted (its lines were written for a friendly scene): the line it is
  saying is cut, and so is any line it starts while muted; street peds aren't. Each cut comes up to a tenth of a second
  late, so the start of a line can still be heard. Whether this also silences a hurt ped's pain sounds isn't known yet.
- Fighting them: attack without locking on. Locking on still gives the game's social options (taunt, defuse), as with
  any ped that isn't hostile. With Spare Story Characters off, the other lead (Jason or Lucia) can be shot, hit by a
  thrown knife and fought, except while they're with you through the game's meet-up: then they can't be punched or
  fought (shooting and knives still work). Tried with Jason.
- The parts' switches are split by what each check was seen doing; each one alone isn't tried in game yet. With Use
  Weapons off and Attack Anyone on, guns may stay put away in the rooms.
- Another mod that hooks the same routines (bbc-mods' Free Combat, or Kerosene's own No Restricted Areas) changes
  their first bytes: those checks are skipped and ViceHook.log names them.
- Sprint Indoors in Kerosene pauses while Kerosene's Freeze Player, Noclip or a teleport runs. An addon can't see
  those, so here it doesn't pause for them (it still does while the screen is faded out, during a character switch, in
  a scenario, when you are dead or dying, and when you aren't on foot).

## Building

Visual Studio 2022 or later with *Desktop development with C++* (or the Build Tools), then run `build.bat`. It finds the
compiler with vswhere, makes `ViceHook.lib` from the SDK's export list and writes `build\NoRestrictedAreas.asi`
(64-bit; a 32-bit build doesn't load).

The Kerosene addon header (`third_party/kerosene`, API 1.3, Kerosene 0.13.5-alpha) and the ViceHook SDK
(`third_party/vicehook`, 0.15.0) are included, unchanged. To build against another ViceHook SDK, set `VICEHOOK_SDK` to
the folder that has `inc\natives.h`.

## Credits

- Sprint Indoors: [Daniel210191](https://github.com/Daniel210191), ACDevkit/Kerosene#296 (MIT).
- No Restricted Areas was researched from the game code with the published findings of
  [bbc-mods](https://github.com/fxceless/bbc-mods)' Classic Mode by fxceless (GPL-3.0). No code of theirs is in it.
- [Kerosene](https://github.com/ACDevkit/Kerosene) (MIT) for the addon API, and [ViceHook](https://github.com/0x000NULL/vicehook)
  (MIT) for the SDK.

Details and licence texts: [THIRD-PARTY.md](THIRD-PARTY.md).

## Licence

MIT: see [LICENSE](LICENSE).
