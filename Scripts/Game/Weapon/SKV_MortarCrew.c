//! M2 60 mm mortar, two additions for the crew. Other mortars are left alone.
//! 1. The shot also reaches the gunner's animation graph, so the body gets jolted.
//!    The game itself only tells the mortar and the loader.
//! 2. The loader keeps the mortar's own movement after letting go of the shell.
//!    The game sees an item leave the left hand and plays "put the item away" on top, which
//!    swings that hand behind the hip while it should be on its way to the ear.
modded class SCR_MortarMuzzleComponent
{
	protected const string SKV_ITEM_AWAY_COMMAND = "CMD_Item_Change_Hide";
	protected const int SKV_ITEM_AWAY_STOP = -2; // the value the character graph takes as "stop this movement"
	protected const float SKV_ITEM_AWAY_TIME = 700; // ms, a little longer than that movement takes

	protected float m_fSkvItemAwayEnd;

	//------------------------------------------------------------------------------------------------
	override void OnWeaponFired(IEntity effectEntity, BaseMuzzleComponent muzzle, IEntity projectileEntity)
	{
		super.OnWeaponFired(effectEntity, muzzle, projectileEntity);

		if (!SKV_IsM2())
			return;

		BaseCompartmentManagerComponent compartments = BaseCompartmentManagerComponent.Cast(GetOwner().FindComponent(BaseCompartmentManagerComponent));
		if (!compartments)
			return;

		array<BaseCompartmentSlot> slots = {};
		compartments.GetCompartments(slots);
		foreach (BaseCompartmentSlot slot : slots)
		{
			IEntity gunner = slot.GetOccupant();
			if (!gunner)
				continue;

			SKV_SetGunnerFiring(gunner, true);
			GetGame().GetCallqueue().CallLater(SKV_SetGunnerFiring, 100, false, gunner, false);
		}
	}

	//------------------------------------------------------------------------------------------------
	//! Reached on every machine, so everybody sees the loader's movement undisturbed
	override void OnShellLoaded(IEntity item, int slotID)
	{
		super.OnShellLoaded(item, slotID);

		if (item)
			SKV_SkipItemAway();
	}

	//------------------------------------------------------------------------------------------------
	//! Reached only by the machine that controls the loader, a moment earlier
	override protected void TransferShellToMortar()
	{
		super.TransferShellToMortar();

		SKV_SkipItemAway();
	}

	//------------------------------------------------------------------------------------------------
	protected void SKV_SkipItemAway()
	{
		if (!m_CharController || !SKV_IsM2())
			return;

		m_fSkvItemAwayEnd = GetGame().GetWorld().GetWorldTime() + SKV_ITEM_AWAY_TIME;
		GetGame().GetCallqueue().Remove(SKV_StopItemAway);
		GetGame().GetCallqueue().CallLater(SKV_StopItemAway, 0, true);
		SKV_StopItemAway();
	}

	//------------------------------------------------------------------------------------------------
	protected void SKV_StopItemAway()
	{
		if (!m_CharController || GetGame().GetWorld().GetWorldTime() > m_fSkvItemAwayEnd)
		{
			GetGame().GetCallqueue().Remove(SKV_StopItemAway);
			return;
		}

		CharacterAnimationComponent animation = m_CharController.GetAnimationComponent();
		if (!animation)
			return;

		TAnimGraphCommand command = animation.BindCommand(SKV_ITEM_AWAY_COMMAND);
		if (command >= 0)
			animation.CallCommand(command, SKV_ITEM_AWAY_STOP, 0);
	}

	//------------------------------------------------------------------------------------------------
	protected bool SKV_IsM2()
	{
		IEntity mortar = GetOwner();
		return mortar && mortar.GetPrefabData() && mortar.GetPrefabData().GetPrefabName().Contains("SKV_Mortar_M2");
	}

	//------------------------------------------------------------------------------------------------
	protected void SKV_SetGunnerFiring(IEntity gunner, bool firing)
	{
		ChimeraCharacter character = ChimeraCharacter.Cast(gunner);
		if (!character || !character.GetCharacterController())
			return;

		CharacterAnimationComponent animation = character.GetCharacterController().GetAnimationComponent();
		if (!animation)
			return;

		TAnimGraphVariable variable = animation.BindVariableBool(ANIM_VARIABLE_FIRING);
		if (variable >= 0)
			animation.SetVariableBool(variable, firing);
	}
}
