BaseSource {
 AnimSetTemplate "{8A6E019F71E1D51C}Assets/Weapons/MachineGuns/workspaces/RPK74.ast"
 AnimSetInstances {
  "{F3CDF82A84782A5D}Assets/Weapons/Rifles/workspaces/SKV_KgM21_weapon.asi"
  "{0893691B1C794EB1}Assets/Weapons/Rifles/workspaces/SKV_KgM21_player.asi"
 }
 AnimGraph "{A35D93138E597399}Assets/Weapons/MachineGuns/SKV_KgM21/workspaces/SKV_KgM21.agr"
 PreviewModels {
  AnimSrcWorkspacePreviewModel "{5538B4BC9647608A}" {
   Model "{E2B9E3F6E7096267}Assets/Weapons/MachineGuns/SKV_KgM21/SKV_KgM21.xob"
  }
  AnimSrcWorkspacePreviewModel "{361A6E74735EB39E}" {
   Model "{7297BDBDE223627F}Assets/Characters/Animation/AnimTestChar_USSR_01.xob"
  }
 }
 ChildPreviewModels {
  AnimSrcWorkspaceChildPreviewModel "{C29C5FCAD4B4C037}" {
   Enabled 1
   Model "{C0A9A336C4867319}Assets/Weapons/MachineGuns/SKV_KgM21/SKV_KgM21_Magazine.xob"
   Bone "slot_magazine"
   Parent "{5538B4BC9647608A}"
  }
  AnimSrcWorkspaceChildPreviewModel "{65C65A4EB3E18C96}" {
   Enabled 1
   Model "{E2B9E3F6E7096267}Assets/Weapons/MachineGuns/SKV_KgM21/SKV_KgM21.xob"
   Bone "RightHandProp"
   Parent "{361A6E74735EB39E}"
  }
  AnimSrcWorkspaceChildPreviewModel "{3182C17FCF1A8A7E}" {
   Enabled 1
   Model "{C0A9A336C4867319}Assets/Weapons/MachineGuns/SKV_KgM21/SKV_KgM21_Magazine.xob"
   Bone "LeftHandProp"
   Parent "{361A6E74735EB39E}"
  }
 }
 AudioTesting AnimSrcWorkspaceAudioTesting "{5E807B0B68092D0F}" {
  AudioProjects {
   AnimSrcWorkspaceAudioProject "{14945793A8DC22F4}" {
    ProjectFile "{67007BA2E4D81B0D}Sounds/Character/Character_Movement_Foley_Additive.acp"
   }
   AnimSrcWorkspaceAudioProject "{D51BD977B64B6DB6}" {
    ProjectFile "{F6F479AE77E7A573}Sounds/Weapons/Rifles/M21/Weapons_Rifles_M21_Handling.acp"
   }
   AnimSrcWorkspaceAudioProject "{EBC3F2ACAFBDB729}" {
    ProjectFile "{523E3BE2CD3A1EF9}Sounds/Weapons/MachineGuns/SKV_KgM21/SKV_KgM21_Bipod.acp"
   }
   AnimSrcWorkspaceAudioProject "{554D87AD1D993D05}" {
    ProjectFile "{10C1421961C34D26}Sounds/Weapons/_SharedData/Weapons_Deployment.acp"
   }
  }
 }
 IkTesting AnimSrcWorkspaceIkTesting "{A6E4F4B1F52D4B1B}" {
 }
}