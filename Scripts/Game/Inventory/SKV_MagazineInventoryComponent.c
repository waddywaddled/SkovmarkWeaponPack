//! Skovmark magazines: after the game drops one on the ground, give it a random turn and a short
//! random distance (never inside another item), then rest it exactly on the surface.
class SKV_MagazineInventoryComponentClass : InventoryMagazineComponentClass
{
}

class SKV_MagazineInventoryComponent : InventoryMagazineComponent
{
	//------------------------------------------------------------------------------------------------
	override protected void OnPlacedOnGround()
	{
		IEntity owner = GetOwner();
		if (!owner || owner.GetParent())
			return;

		SKV_DropScatter scatter = new SKV_DropScatter();
		scatter.Run(owner);
		SKV_WeaponsGroundSnap.Snap(owner);
	}
}
