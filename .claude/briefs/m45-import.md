# m/45 import brief

Written by the main session. For this task it replaces the steps in weapon-pipeline.md.

## Goal

Two FBX files registered and imported as new resources in SkovmarkWeaponsPack, with the mesh visible in Workbench:
- Assets/Weapons/SMGs/CarlGustavM45/CarlGustavM45.fbx (weapon)
- Assets/Weapons/SMGs/CarlGustavM45/9mm_39B.fbx (magazine)

Done when a .xob and .xob.meta exist for each, with GUIDs Workbench created, and each has been viewed.

## Facts

- The user approved importing these two files in Workbench.
- Workbench (ArmaReforgerWorkbenchSteamDiag.exe) was running with the title "Enfusion Workbench - SkovmarkWeaponsPack".
- The old addon's weapon .xob.meta had `ExportSkinning 1` and `ExportSceneHierarchy 1`, with mesh parts including Body, Bolt and Bolt_Spring. Its magazine parts were Bullets and Magazine.
- Both meshes use one source material, "CarlGustavM45".
- The old GUIDs must NOT be reused: 267A35B13B9CCC4D, 6CCD42C0A096F685, 21BBD44C8C314790.

## Steps (Workbench labels are unverified; follow what is on screen)

1. Request access to Arma Reforger Tools only. Screenshot and confirm the window title shows SkovmarkWeaponsPack. If another project is open, stop.
2. If there are unsaved changes, or a dialog asks to save or discard, do not answer it. Stop and report.
3. In the Resource Browser go to Assets/Weapons/SMGs/CarlGustavM45. If the FBX files are not listed, refresh.
4. Register and import each FBX, weapon first. Use the model import type.
5. For the weapon, set skinning and scene hierarchy export to match the old settings, if those options are shown, then reimport. For the magazine use defaults.
6. Open each .xob and take a screenshot. Note the parts, bones, colliders, LODs, scale and orientation shown, and any log errors or warnings.
7. Accept an automatically generated default material. Do not build the final material.

## Do not touch

Other addons, Blender, textures (including Textures/Source), prefabs, configs, project settings, base-game resources, resourceDatabase.rdb by hand. Do not delete anything, overwrite existing files other than reimporting these two new models, publish, or close Workbench.

## Missing

- No official import documentation was readable. If an option is unclear, keep its default and report it.
- Colliders, sockets and bones in this FBX have not been checked.
