BaseSource {
 AnimSetTemplate "{B8895766BD44EE7D}Assets/Weapons/Rifles/workspaces/aks74u.ast"
 AnimSetInstances {
  "{BF4B269065049F04}Assets/Weapons/Rifles/workspaces/SKV_LAR_Late_weapon.asi"
  "{75F2C76322289304}Assets/Weapons/Rifles/workspaces/SKV_LAR_Late_player.asi"
 }
 AnimGraph "{AA7B31668A813A8E}Assets/Weapons/Rifles/workspaces/aks74u.agr"
 PreviewModels {
  AnimSrcWorkspacePreviewModel "{D90D07B36DFB6DC6}" {
   Model "{DC7D2CD03A69C434}Assets/Weapons/Rifles/SKV_LAR_Late/SKV_LAR_Late.xob"
  }
  AnimSrcWorkspacePreviewModel "{EDCE799003F2F880}" {
   Model "{7297BDBDE223627F}Assets/Characters/Animation/AnimTestChar_USSR_01.xob"
  }
 }
 ChildPreviewModels {
  AnimSrcWorkspaceChildPreviewModel "{3588268884877DC0}" {
   Enabled 1
   Model "{35ADE9607781C780}Assets/Weapons/Rifles/SKV_LAR/SKV_LAR_Magazine.xob"
   Bone "slot_magazine"
   Parent "{D90D07B36DFB6DC6}"
  }
  AnimSrcWorkspaceChildPreviewModel "{2E7553B57867A521}" {
   Enabled 1
   Model "{DC7D2CD03A69C434}Assets/Weapons/Rifles/SKV_LAR_Late/SKV_LAR_Late.xob"
   Bone "RightHandProp"
   Parent "{EDCE799003F2F880}"
  }
  AnimSrcWorkspaceChildPreviewModel "{9FFC219E08046F55}" {
   Enabled 1
   Model "{35ADE9607781C780}Assets/Weapons/Rifles/SKV_LAR/SKV_LAR_Magazine.xob"
   Bone "LeftHandProp"
   Parent "{EDCE799003F2F880}"
  }
 }
 AudioTesting AnimSrcWorkspaceAudioTesting "{E3A4186251D9B6E9}" {
  AudioProjects {
   AnimSrcWorkspaceAudioProject "{83411F5008A5342A}" {
    ProjectFile "{67007BA2E4D81B0D}Sounds/Character/Character_Movement_Foley_Additive.acp"
   }
   AnimSrcWorkspaceAudioProject "{6AD2FEA36FB84FD1}" {
    ProjectFile "{F6F479AE77E7A573}Sounds/Weapons/Rifles/M21/Weapons_Rifles_M21_Handling.acp"
   }
  }
 }
 IkTesting AnimSrcWorkspaceIkTesting "{DC57044B41CB9CBD}" {
 }
}