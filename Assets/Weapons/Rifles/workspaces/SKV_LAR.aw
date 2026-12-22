BaseSource {
 AnimSetTemplate "{B8895766BD44EE7D}Assets/Weapons/Rifles/workspaces/aks74u.ast"
 AnimSetInstances {
  "{CB12164ED2C881DB}Assets/Weapons/Rifles/workspaces/SKV_LAR_weapon.asi"
  "{304C877F4AC9E537}Assets/Weapons/Rifles/workspaces/SKV_LAR_player.asi"
 }
 AnimGraph "{AA7B31668A813A8E}Assets/Weapons/Rifles/workspaces/aks74u.agr"
 PreviewModels {
  AnimSrcWorkspacePreviewModel "{1C431655698D0323}" {
   Model "{9A363F93BC597CC5}Assets/Weapons/Rifles/SKV_LAR/SKV_LAR.xob"
  }
  AnimSrcWorkspacePreviewModel "{5BC791E432EDA41C}" {
   Model "{7297BDBDE223627F}Assets/Characters/Animation/AnimTestChar_USSR_01.xob"
  }
 }
 ChildPreviewModels {
  AnimSrcWorkspaceChildPreviewModel "{225AF0060A563CFE}" {
   Enabled 1
   Model "{35ADE9607781C780}Assets/Weapons/Rifles/SKV_LAR/SKV_LAR_Magazine.xob"
   Bone "slot_magazine"
   Parent "{1C431655698D0323}"
  }
  AnimSrcWorkspaceChildPreviewModel "{446A59700AEA18A5}" {
   Enabled 1
   Model "{9A363F93BC597CC5}Assets/Weapons/Rifles/SKV_LAR/SKV_LAR.xob"
   Bone "RightHandProp"
   Parent "{5BC791E432EDA41C}"
  }
  AnimSrcWorkspaceChildPreviewModel "{4286EB9A9AEF437D}" {
   Enabled 1
   Model "{35ADE9607781C780}Assets/Weapons/Rifles/SKV_LAR/SKV_LAR_Magazine.xob"
   Bone "LeftHandProp"
   Parent "{5BC791E432EDA41C}"
  }
 }
 AudioTesting AnimSrcWorkspaceAudioTesting "{EC35662F776CDD86}" {
  AudioProjects {
   AnimSrcWorkspaceAudioProject "{2E6D2570E6226D1B}" {
    ProjectFile "{67007BA2E4D81B0D}Sounds/Character/Character_Movement_Foley_Additive.acp"
   }
   AnimSrcWorkspaceAudioProject "{0BE37F0E2DA7250D}" {
    ProjectFile "{F6F479AE77E7A573}Sounds/Weapons/Rifles/M21/Weapons_Rifles_M21_Handling.acp"
   }
  }
 }
 IkTesting AnimSrcWorkspaceIkTesting "{B4BE557B10173936}" {
 }
}