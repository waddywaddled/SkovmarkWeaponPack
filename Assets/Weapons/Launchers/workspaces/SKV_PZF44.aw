BaseSource {
 AnimSetTemplate "{ECE13DFFEBC0108E}Assets/Weapons/Launchers/workspaces/RPG7.ast"
 AnimSetInstances {
  "{9927342EA831860E}Assets/Weapons/Launchers/workspaces/SKV_PZF44_player.asi"
  "{6D3F1A2B8C4E5D76}Assets/Weapons/Launchers/workspaces/SKV_PZF44_weapon.asi"
 }
 AnimGraph "{FE135BFFDC05C47D}Assets/Weapons/Launchers/workspaces/RPG7.agr"
 PreviewModels {
  AnimSrcWorkspacePreviewModel "{6FD33DB564E955C2}" {
   Model "{5CFDB1E9BF841E03}Assets/Weapons/Launchers/SKV_PZF44/SKV_PZF44.xob"
  }
  AnimSrcWorkspacePreviewModel "{4EFE60BF398FB3A3}" {
   Model "{7297BDBDE223627F}Assets/Characters/Animation/AnimTestChar_USSR_01.xob"
  }
 }
 ChildPreviewModels {
  AnimSrcWorkspaceChildPreviewModel "{7844607B316AC57B}" {
   Enabled 1
   Model "{5CFDB1E9BF841E03}Assets/Weapons/Launchers/SKV_PZF44/SKV_PZF44.xob"
   Bone "RightHandProp"
   Parent "{4EFE60BF398FB3A3}"
  }
 }
 AudioTesting AnimSrcWorkspaceAudioTesting "{03009B9260A9FCD3}" {
  AudioProjects {
   AnimSrcWorkspaceAudioProject "{17100910D347B8D9}" {
    ProjectFile "{67007BA2E4D81B0D}Sounds/Character/Character_Movement_Foley_Additive.acp"
   }
   AnimSrcWorkspaceAudioProject "{FE2170A27803B68F}" {
    ProjectFile "{B359BCB5C00F9FFC}Sounds/Weapons/Launchers/RPG7/Weapons_Launchers_RPG7_Handling.acp"
   }
  }
 }
 IkTesting AnimSrcWorkspaceIkTesting "{164381AF16701BAC}" {
 }
}