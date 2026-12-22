BaseSource {
 AnimSetTemplate "{B8895766BD44EE7D}Assets/Weapons/Rifles/workspaces/aks74u.ast"
 AnimSetInstances {
  "{B62B8B7C5B41A430}Assets/Weapons/Rifles/workspaces/SKV_CarlGustavM45_weapon.asi"
  "{4D751A4DC340C0DC}Assets/Weapons/Rifles/workspaces/SKV_CarlGustavM45_player.asi"
 }
 AnimGraph "{AA7B31668A813A8E}Assets/Weapons/Rifles/workspaces/aks74u.agr"
 PreviewModels {
  AnimSrcWorkspacePreviewModel "{0A0E520CA40CEFCD}" {
   Model "{EFC78EF5D6100B81}Assets/Weapons/SMGs/SKV_CarlGustavM45/SKV_CarlGustavM45.xob"
  }
  AnimSrcWorkspacePreviewModel "{299E24F203483132}" {
   Model "{7297BDBDE223627F}Assets/Characters/Animation/AnimTestChar_USSR_01.xob"
  }
 }
 ChildPreviewModels {
  AnimSrcWorkspaceChildPreviewModel "{56BADBAC602607A3}" {
   Enabled 1
   Model "{0776F7A35BBF30F3}Assets/Weapons/SMGs/SKV_CarlGustavM45/SKV_CarlGustavM45_Magazine.xob"
   Bone "slot_magazine"
   Parent "{0A0E520CA40CEFCD}"
  }
  AnimSrcWorkspaceChildPreviewModel "{D3CBCB30E2DB99C6}" {
   Enabled 1
   Model "{EFC78EF5D6100B81}Assets/Weapons/SMGs/SKV_CarlGustavM45/SKV_CarlGustavM45.xob"
   Bone "RightHandProp"
   Parent "{299E24F203483132}"
  }
  AnimSrcWorkspaceChildPreviewModel "{65060A02F9FBA1BF}" {
   Enabled 1
   Model "{0776F7A35BBF30F3}Assets/Weapons/SMGs/SKV_CarlGustavM45/SKV_CarlGustavM45_Magazine.xob"
   Bone "LeftHandProp"
   Parent "{299E24F203483132}"
  }
 }
 AudioTesting AnimSrcWorkspaceAudioTesting "{3BB47A85340EAAE1}" {
  AudioProjects {
   AnimSrcWorkspaceAudioProject "{0EA87E3935D0BF6A}" {
    ProjectFile "{67007BA2E4D81B0D}Sounds/Character/Character_Movement_Foley_Additive.acp"
   }
   AnimSrcWorkspaceAudioProject "{8F5F7D1698552A16}" {
    ProjectFile "{1A15B9A1B0C17E1B}Sounds/Weapons/Rifles/AK-74/Weapons_Rifles_AK-74_Handling.acp"
   }
  }
 }
 IkTesting AnimSrcWorkspaceIkTesting "{8765312E23086F5E}" {
 }
}