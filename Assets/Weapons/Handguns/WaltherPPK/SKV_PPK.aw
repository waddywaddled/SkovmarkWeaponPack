BaseSource {
 AnimSetTemplate "{18F60A9C02AA456B}Assets/Weapons/Handguns/workspaces/PM.ast"
 AnimSetInstances {
  "{C7A3E1F45B2D6A90}Assets/Weapons/Handguns/WaltherPPK/SKV_PPK_weapon.asi"
  "{664133AD19737D97}Assets/Weapons/Handguns/workspaces/PM_player.asi"
 }
 AnimGraph "{0A046C9C356F9198}Assets/Weapons/Handguns/workspaces/PM.agr"
 PreviewModels {
  AnimSrcWorkspacePreviewModel "{7943064D0A77ADDD}" {
   Model "{0E8463BF1249B50E}Assets/Weapons/Handguns/WaltherPPK/Walther PPK.xob"
  }
  AnimSrcWorkspacePreviewModel "{5FEECA308AD1C209}" {
   Model "{7297BDBDE223627F}Assets/Characters/Animation/AnimTestChar_USSR_01.xob"
  }
 }
 ChildPreviewModels {
  AnimSrcWorkspaceChildPreviewModel "{C6EB0EA79524C1C0}" {
   Enabled 1
   Model "{AA665A35ECC501ED}Assets/Weapons/Handguns/SKV_PPK/SKV_PPK_Magazine.xob"
   Bone "slot_magazine"
   Parent "{7943064D0A77ADDD}"
  }
  AnimSrcWorkspaceChildPreviewModel "{99853D15DA844AED}" {
   Enabled 1
   Model "{0E8463BF1249B50E}Assets/Weapons/Handguns/WaltherPPK/Walther PPK.xob"
   Bone "RightHandProp"
   Parent "{5FEECA308AD1C209}"
  }
  AnimSrcWorkspaceChildPreviewModel "{5CC21577AB3BFD85}" {
   Enabled 1
   Model "{AA665A35ECC501ED}Assets/Weapons/Handguns/SKV_PPK/SKV_PPK_Magazine.xob"
   Bone "LeftHandProp"
   Parent "{5FEECA308AD1C209}"
  }
 }
 AudioTesting AnimSrcWorkspaceAudioTesting "{748FEC22E332D100}" {
  AudioProjects {
   AnimSrcWorkspaceAudioProject "{EA52076E2D730AE8}" {
    ProjectFile "{67007BA2E4D81B0D}Sounds/Character/Character_Movement_Foley_Additive.acp"
   }
  }
 }
 IkTesting AnimSrcWorkspaceIkTesting "{B80EF648B5335BDD}" {
 }
}