# Weapon pipeline brief: Carl Gustav m/45 (updated 2026-11-29)

**STATUS: INCOMPLETE. The official wiki (main source) still refuses requests (HTTP 403; category page retried after
the m/45 update), and docs.blender.org refused earlier ones.** Milestone 1 below is observation and testing and can
start once the decisions for it are made. The redesign steps after it are not ready to carry out.

Labels:
- **[C]** read by this agent in the named source.
- **[S]** reported by main session, read on disk; not checked by this agent (folders not yet approved).
- **[R]** practice of the Blender add-on author, not official Bohemia rules.
- **[U]** unverified general knowledge. Confirm on screen or in the wiki before acting.

Repository files were read through a summarizing tool; check exact values against the source file.

## Goal

Get the existing Carl Gustav m/45 (9x19 submachine gun) working correctly with its own ammo, magazine well, names,
indicator and animations, then available in arsenal and Game Master. Reader: intermediate.
First milestone done: the m/45 **as it is now** has been opened and tried in game, with every fault recorded.
Nothing is redesigned before that.

## Facts

### Existing m/45 work [S]

- Addon "Skovmark weapon assets", GUID `68AD38C66EA2B080`.
- Weapon: `Prefabs/Weapons/SMGs/CarlGustavM45/SMG_CarlGustavM45_base.et`
  - Parent: `{1FA22B1F5E7BC80B}Prefabs/Weapons/Rifles/AK74/Rifle_AK74_short_base.et`
  - Mesh: `{267A35B13B9CCC4D}Assets/Weapons/SMGs/CarlGustavM45/CarlGustavM45.xob`
  - Borrowed: AKS74U IK pose, anim graph, anim instances, display names
  - Set: `Muzzle_M9` effect, `Casing_9x19` casing, magazine offset `0 0 0.083`
- Magazine: `Prefabs/Weapons/Magazines/Magazine_19x9_M45_30rnd_base.et`
  - Parent: `{F9E1A46E3ABA116F}Prefabs/Weapons/Core/Magazine_Base.et`; custom mesh
  - Still wrong for 9x19: `MagazineWellAK545`, `Configs/Weapons/Ammo/Ammo_545x39.conf`, AK74 indicator, AK74 names
- Addon "Carl Gustav M45" (older): only an incomplete GenericEntity prefab.
- Blender sources: `CarlGustavM45.blend`, `CarlGustavM45.fbx` (2026-07-12), `9mm_39B.fbx` (magazine).
- Naming oddities: `19x9` in the magazine name and `9mm_39B`; rename only in Workbench, if at all.

### This addon [C]

- `addon.gproj` lines 2-7: GUID `6AEB520BBF23BED9`; its only dependency is `58D0FB3206B6F859`. It does **not** depend
  on `68AD38C66EA2B080`, so it does not currently declare the addon holding the m/45.
- No prefab, config or asset files. Files outside `.claude`: `addon.gproj`, `_Layers/default.layer`, `resourceDatabase.rdb`.
- `resourceDatabase.rdb` lists folders `Handguns`, `MachineGuns`, `Rifles` and others under `Prefabs/Weapons`, and also
  `Launchers`, `Shotguns` under `Assets/Weapons`. It lists no `SMGs` folder, which the existing m/45 paths use.
- Also: `Anims/Workspaces`, `Configs/{Ammo,Weapons}`, `Language`, `Particles/{Impacts,MuzzleFlash,Weapons}`,
  `Sounds/{Handling,Reload,Weapons}`, `PrefabsEditable`, `Scripts/Game`, and `UI` (on disk). `Worlds` and
  `Configs/EntityCatalog` do not exist. Conformity with documented conventions: not found.

### Add-ons: what helps replace the AKS74U animations

https://github.com/steffenbk/bk-reforger-blender-addons [C] for what it says. Paths below are under `plugins/`,
readable at https://raw.githubusercontent.com/steffenbk/bk-reforger-blender-addons/main/plugins/ .

- README: Blender **4.2+**; install `bk_reforger_addons.zip` (Releases) via Preferences > Add-ons > Install from Disk,
  restart. Latest release shown v1.5.0 ("02 Apr", year not shown), from the `/releases` page.
- License: none stated repo-wide; `LICENSE` on `main` gave 404. `GPL-2.0-or-later` headers in exporter, rig replacer,
  NLA automation and weight gradient. No header seen in `bk_animation_export_profile/__init__.py`.
- No add-on found creates new reload animations or links them to a game prefab. They prepare, name, retarget and export.

| Add-on | Use for the m/45 |
|---|---|
| BK Arma Tools 3.1 | Rig, sockets, colliders, cleanup; Weapon mode |
| BK Weapon Rig Replacer 1.0 | Put the m/45 and its magazine into an existing animation scene |
| BK NLA Automation 2.2.5 | Name and manage actions; v1.5.0 adds a Secondary Rig picker syncing weapon with player |
| BK Animation Export Profile 1.2.0 | Make `.apr` profiles; Movement Bone empty for weapons (README) |
| BK Asset Exporter 1.4 | Model FBX export and checks; metadata says Blender 4.0, use 4.2+ |
| Selective Location Copy, Weight Gradient 2.2.3 | Occasional |
| Building Destruction/Tools, Crater Generator | Not relevant |

Rig Replacer details (README; `bk_weapon_rig_replacer/utils.py`):
- Weapon Replacement > Browse to a `.blend` > Replace Weapon; Magazine Replacement works the same way.
- It finds the old rig by "weapon" in the armature name, else by `w_root`, `w_bolt`, `w_trigger` or `w_fire_mode`, else by a
  constraint to `RightHandProp`, else by any armature not named rig/character/metarig.
  The magazine is the first object whose name contains "magazine", then "mag".
- It **deletes** the old object hierarchy. Constraint backup keeps only name, type, influence, target and subtarget;
  other constraint settings are lost. Imported objects with names already in the scene are skipped.
  Work only on a copy of the `.blend` and recheck every constraint afterwards.
- You need a suitable starting animation scene. None is confirmed to exist.

### Animation list and profiles [R]

Source: https://raw.githubusercontent.com/steffenbk/bk-reforger-blender-addons/main/guides/arma_animation_helper.html
- **No SMG entry or SMG profile exists in the guide.** Closest are the generic weapon profiles.
- BoltPose: first frame closed bolt, last frame open. Pair player/weapon frame counts; `erc` standing, `pne` prone.
- Player reload profile `252_UpperbodyADD_ArmsABS`, IK pose `501_IK`, right-hand IK `502_IK_RightHand`,
  bolt `724_Weapon_Bolt`, empty side `999_Empty`. Bolt rack candidates: `727_Weapon_Bolt_rack`, `740_Rifle_Bolt_Rack`.
- The "Animation IK Pose" is set in `SCR_WeaponAttachmentsStorageComponent`, Item Animation Attributes.
  This is the only component name found in an approved source.
- Conflict inside the guide: `724_Weapon_Bolt_Trigger` versus `726_Weapon_Bolt_trigger`.

Source: https://raw.githubusercontent.com/steffenbk/bk-reforger-blender-addons/main/guides/arma_export_profile_guide.html
- Bolt and magazine release `TRA`; trigger and sight `RA`; parent `w_root`. Leave `#defaultFn` empty in Blender.

### Model checklist values [R]

- Root `w_root`. Weapon preset bones: `w_trigger`, `w_bolt`, `w_charging_handle`, `w_fire_mode`, `w_safety`,
  `w_mag_release`, `w_sight`. Keep only those the real gun has.
- Preset sockets: `slot_magazine`, `slot_optics`, `slot_barrel_muzzle`, `snap_hand_right`, `snap_hand_left`, `eye`,
  `barrel_chamber`, `barrel_muzzle`. Source for both: `bk_arma_tools/operators/presets.py`.
- The preset uses socket names as they are. The separate socket operator (`operators/sockets.py`) has no weapon branch
  and names results `SOCKET_<type>_01` unless a custom name is typed.
- Colliders: `UBX_ UCX_ UTM_ USP_ UCS_ UCL_`, at most 65535 vertices; tools name weapon fire geometry `UTM_weapon`, with
  `usage` = `WeaponFire`. The exporter's 23 accepted presets do **not** include `WeaponFire`, so a warning from it may be
  false; confirm the preset in Workbench. Sources: `bk_fbx_exporter/validators.py`, `bk_arma_tools/operators/collisions.py`.
- LODs: `_LOD0`, `_LOD1`, upper case, no gaps; no `.001` suffixes (`validators.py`).
- FBX: forward `Y`, up `Z`, no leaf bones, primary bone axis `Y`, secondary `X`, smoothing `FACE`
  (`bk_fbx_exporter/operators/export.py`). Full Scene exports everything in the scene. Scale is not checked.

### What the sources say on the focus questions

| Question | Answer found |
|---|---|
| 9x19 ammo config, magazine well class, indicator, names | None. Wrong values known from [S]; correct replacements unknown |
| SMG fire modes and rate of fire | None |
| Replacing AKS74U animations/IK in Blender | [R], above; in-game linking not found beyond the IK pose location |
| Rig, sockets, colliders | [R], above; official requirements not found |
| Move resources keeping GUIDs, or depend on other addon | None |
| Arsenal, Game Master, localization, sounds, publishing | None |

## Steps for the worker

### Decisions first (user)

1. **[Decision]** Approve working in/opening "Skovmark weapon assets". The worker normally stays inside this addon.
2. **[Decision]** Which addon to open for testing, and where a throwaway test world may be saved (prefer outside both addons).
3. **[Decision, later]** Final home of the m/45: see "Where the m/45 should live".
4. **[Decision, later]** Magazine capacity, fire modes, rate of fire. The prefab says 30 rounds; [U] the real m/45 is commonly
   described as 36 rounds, about 600 rounds/min, open bolt, automatic only. Not checked; the user decides.

### Milestone 1: verify the m/45 in game, change nothing (Workbench labels are [U])

If a window or menu differs, stop and report.

1. Back up both sibling addon folders (user approves location).
2. Workbench: open "Skovmark weapon assets" directly; this addon does not depend on it. Screenshot the log before testing.
3. Resource Browser: open both prefabs from Facts. Confirm parents, mesh, and each borrowed value. Screenshot component lists.
   Expand inherited values for: muzzle, fire modes, magazine well, ammo/projectile, indicator, names, attachment slots,
   animation and IK, sounds. Record class names and GUIDs exactly as displayed. Look only; do not save.
4. Open the `.xob`: check size, facing, materials, bones, colliders, LODs and sockets against the checklist. Record differences.
5. World Editor: place weapon and magazine in the throwaway world; enter play mode.
6. Fill this table, with screenshot and log line for each failure:

| Check | Expect now |
|---|---|
| Appears, correct size and facing | unknown |
| Pick up, equip, hand placement | AKS74U pose; hands likely off [U] |
| m/45 magazine fits and sits straight (offset `0 0 0.083`) | likely fits, because of the borrowed well [U] |
| AKS74U 5.45 magazine also fits | possible fault: shared `MagazineWellAK545` [U] |
| Fires, damage/tracer/casing | [U] 5.45 ballistics likely from the magazine's ammo config, 9x19 casing effect |
| Fire modes, rate of fire, sound | AK74-family values likely inherited [U] |
| Reload, bolt motion | AKS74U animation; bolt may not match [U] |
| Aim/sights, muzzle flash position | unknown |
| Inventory name, magazine name, HUD indicator | AKS74U/AK74 shown (from [S]) |

7. Close without saving. Report. The information agent then updates this brief from observation.

### Route B after milestone 1 (blocked until values are observed or the wiki is readable; all [U] unless marked)

Change one item at a time, retest each time.

1. **9x19 ammo.** In Resource Browser find the ammo config/magazine used by a base-game 9x19 weapon (the M9 is the obvious
   lead, since its muzzle effect is already used). Record path and GUID; then point the m/45 magazine at matching ammo.
2. **Magazine well.** A 9x19 pistol's well should not simply be reused: its magazines might then fit. A unique well probably
   needs a small new class in `Scripts/Game`; get the documented pattern first. Change weapon and magazine together.
3. **Names and indicator.** Replace the AKS74U/AK74 strings and the magazine indicator. Plain text for the test, localized later.
4. **Fire mode and rate.** After decision 4, edit the m/45's inherited muzzle fire-mode entries. Expect list inheritance
   surprises: make sure old modes are gone, not only added to.
5. **Parent review.** AK74 short brings 5.45 defaults, animations and attachment slots. If too many overrides are needed,
   consider a different base; changing the parent later can break overrides.
6. **Model fixes** found in milestone 1: copy `CarlGustavM45.blend`; fix rig/sockets/colliders; run exporter validation and
   quality check [R]; export over a copy first. Keep the existing `.xob` GUID by reimporting the same resource, not a new one.
7. **Animation**, last: first adjust the IK pose only (`501_IK` [R]); then bolt/trigger/fire; then magazine and bolt-rack
   pairs. Rig Replacer on a copied animation scene, then NLA Automation, Export Profile, Workbench import.
   Connecting new graphs/instances to the prefab needs a source.
8. Sounds, icon, arsenal/entity catalog, Game Master entry, localization, publishing. No source yet; publishing needs approval.

### Where the m/45 should live [Decision; all [U]]

- **Depend on the assets addon:** least change; GUIDs remain in one place; that addon must be available to players too.
  Its dependency must be added through Workbench project settings. Best default while testing.
- **Move into this pack:** one release. Resource and its `.meta` must travel together to keep the GUID; references may be
  checked and repaired in Workbench. Do not leave copies with the same GUID in two addons that are loaded together.
- **Copy as new resources:** new GUIDs, all references must be repointed. Most work.
- Do not move anything before milestone 1 passes and there is a backup plus a documented procedure.

### Route A (fallback, short)

If the m/45 cannot load, inherit an unchanged base-game weapon into this addon, test, change one value. [U]

## Do not touch

- `resourceDatabase.rdb`, `addon.gproj`, `.meta` files, GUIDs: no hand edits.
- Original `.blend`/`.fbx` files: work on copies. Both sibling addons: no edits in milestone 1.
- Base-game prefabs. The older "Carl Gustav M45" addon: do not delete or merge without approval.
- No moves, renames, downloads, installs, or publishing without the user's approval.

## Missing or conflicting

- HTTP 403: `https://community.bistudio.com/wiki/Category:Arma_Reforger/Modding` (twice); `.../wiki/Arma_Reforger:Weapon_Creation`,
  `...:Weapon_Modding`, `...:Data_Modding_Basics` (guessed titles; may not exist); docs.blender.org
  `/manual/en/latest/` and `/manual/en/4.2/` `addons/import_export/scene_fbx.html`. Cause unknown; no mirror tried.
- Every row marked "None" above. Correct 9x19 resource paths/GUIDs are unknown.
- Whether the m/45 prefabs currently load; whether `.blend` is newer than the `.xob`/`.fbx`; dependencies of the assets addon.
- Who made the model and whether it may be redistributed (not stated).
- Installed Blender and Workbench versions: not checked.
- Conflicts: `WeaponFire` preset, 724/726 profile name, socket naming, 30 rounds versus [U] 36.

## Suggested sources

- Local folders for the user to add to `agent-sources.md`: "Skovmark weapon assets", "Carl Gustav M45", and the folder with
  the m/45 Blender files. Exact prefab contents could then be checked.
- Wiki pages saved from a browser (weapon creation, ammo/magazine well, animation, resource/GUID handling, entity catalog,
  publishing) in a listed local folder; Blender FBX manual page likewise.
- Base-game data visible in Workbench, especially the 9x19 pistol and its magazine; an official sample weapon mod if owned.
