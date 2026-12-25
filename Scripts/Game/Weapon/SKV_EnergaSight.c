//! Energa rifle grenade sight.
//! - The leaf lies folded back on the barrel and is raised only while the grenade barrel of the rifle in hand is selected.
//! - A grenade on the muzzle has to come off before the rifle can fire: changing to the rifle takes it off first.
//!   It goes into the inventory, or to the ground when there is no room for it.
//! - A sight that is taken off the rifle never keeps a grenade.
[ComponentEditorProps(category: "Skovmark/Weapons", description: "Folding leaf and safe unloading of the Energa rifle grenade sight")]
class SKV_EnergaSightComponentClass : ScriptComponentClass
{
}

class SKV_EnergaSightComponent : ScriptComponent
{
	protected const string LEAF_VARIABLE = "SightElevation";
	protected const float LEAF_SECONDS = 0.3;
	protected const float DETACH_TIMEOUT = 6;
	protected const float STOW_TIMEOUT = 0.8;
	protected const float UNLOAD_TIMEOUT = 8;

	protected BaseMuzzleComponent m_Muzzle;
	protected UGLAnimationComponent m_Animation;
	protected int m_iLeaf = -1;
	protected float m_fLeaf;						// 0 folded, 1 raised
	protected bool m_bUnloading;
	protected float m_fUnloading;
	protected float m_fRetry;
	protected int m_iReturnMuzzle;
	protected InventoryStorageManagerComponent m_DetachManager;	// set while the sight is being taken off
	protected float m_fDetach;
	protected IEntity m_Removed;							// grenade on its way from the muzzle into the inventory
	protected float m_fRemoved;

	//------------------------------------------------------------------------------------------------
	override void OnPostInit(IEntity owner)
	{
		SetEventMask(owner, EntityEvent.INIT);
	}

	//------------------------------------------------------------------------------------------------
	override void EOnInit(IEntity owner)
	{
		m_Muzzle = BaseMuzzleComponent.Cast(owner.FindComponent(BaseMuzzleComponent));
		m_Animation = UGLAnimationComponent.Cast(owner.FindComponent(UGLAnimationComponent));
		if (m_Animation)
			m_iLeaf = m_Animation.BindFloatVariable(LEAF_VARIABLE);

		if (!m_Muzzle)
			return;

		// The prefab names the grenade so that resupply knows what to hand out, but the game also puts one on every new sight.
		// Only the sight itself is wanted.
		RplComponent rpl = RplComponent.Cast(owner.FindComponent(RplComponent));
		IEntity grenade = GetGrenade();
		if (grenade && (!rpl || rpl.Role() == RplRole.Authority))
			SCR_EntityHelper.DeleteEntityAndChildren(grenade);

		// Not by frame event: a sight sent by the server never gets one on the players' machines
		if (!SCR_Global.IsEditMode(owner))
			GetGame().GetCallqueue().CallLater(Update, 0, true, owner);
	}

	//------------------------------------------------------------------------------------------------
	override void OnDelete(IEntity owner)
	{
		if (GetGame() && GetGame().GetCallqueue())
			GetGame().GetCallqueue().Remove(Update);

		super.OnDelete(owner);
	}

	//------------------------------------------------------------------------------------------------
	bool IsLoaded()
	{
		return m_Muzzle && (m_Muzzle.GetMagazine() || m_Muzzle.IsCurrentBarrelChambered());
	}

	//------------------------------------------------------------------------------------------------
	//! Grenade on the muzzle, as an item
	IEntity GetGrenade()
	{
		if (!m_Muzzle || !m_Muzzle.GetMagazine())
			return null;

		return m_Muzzle.GetMagazine().GetOwner();
	}

	//------------------------------------------------------------------------------------------------
	//! Put the grenade into the inventory, or on the ground when it does not fit, without any animation
	static bool StowOrDrop(IEntity item, InventoryStorageManagerComponent manager)
	{
		if (!item || !manager)
			return false;

		InventoryItemComponent itemComponent = InventoryItemComponent.Cast(item.FindComponent(InventoryItemComponent));
		if (!itemComponent || !itemComponent.GetParentSlot())
			return false;

		BaseInventoryStorageComponent target = manager.FindStorageForItem(item, EStoragePurpose.PURPOSE_DEPOSIT);
		if (target && manager.TryMoveItemToStorage(item, target))
			return true;

		return manager.TryRemoveItemFromStorage(item, itemComponent.GetParentSlot().GetStorage());
	}

	//------------------------------------------------------------------------------------------------
	//! Take the sight off the rifle: first the grenade, and only when that is gone the sight itself
	void Detach(notnull InventoryStorageManagerComponent manager)
	{
		StowOrDrop(GetGrenade(), manager);
		m_DetachManager = manager;
		m_fDetach = 0;
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateDetach(IEntity owner, float timeSlice)
	{
		if (!m_DetachManager)
			return;

		m_fDetach += timeSlice;
		if (m_fDetach < DETACH_TIMEOUT)
		{
			// on a server the grenade is taken off by hand, which lasts as long as the animation
			CharacterControllerComponent controller = CharacterControllerComponent.Cast(m_DetachManager.GetOwner().FindComponent(CharacterControllerComponent));
			if (m_Muzzle.GetMagazine() || (controller && controller.IsReloading()))
				return;
		}

		StowOrDrop(owner, m_DetachManager);
		m_DetachManager = null;
	}

	//------------------------------------------------------------------------------------------------
	//! Taken off the rifle by way of the inventory screen with the grenade still on: the soldier carries them as two items
	protected void UpdateCarried(ChimeraCharacter character, float timeSlice)
	{
		m_fRetry -= timeSlice;
		if (!character || m_fRetry > 0 || !IsControlledHere(character))
			return;

		m_fRetry = 1;
		StowOrDrop(GetGrenade(), character.GetCharacterController().GetInventoryStorageManager());
	}

	//------------------------------------------------------------------------------------------------
	protected static ChimeraCharacter FindCharacter(IEntity entity)
	{
		while (entity)
		{
			ChimeraCharacter character = ChimeraCharacter.Cast(entity);
			if (character)
				return character;

			entity = entity.GetParent();
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	protected int GetMuzzleIndex(BaseWeaponComponent weapon, bool own)
	{
		array<BaseMuzzleComponent> muzzles = {};
		weapon.GetMuzzlesList(muzzles);
		foreach (int i, BaseMuzzleComponent muzzle : muzzles)
		{
			if ((muzzle == m_Muzzle) == own)
				return i;
		}

		return -1;
	}

	//------------------------------------------------------------------------------------------------
	protected void Update(IEntity owner)
	{
		if (!owner || !owner.GetWorld())
			return;

		float timeSlice = owner.GetWorld().GetTimeSlice();
		UpdateDetach(owner, timeSlice);

		BaseWeaponComponent weapon;
		if (owner.GetParent())
			weapon = BaseWeaponComponent.Cast(owner.GetParent().FindComponent(BaseWeaponComponent));

		CharacterControllerComponent controller;
		ChimeraCharacter character;
		if (weapon)
		{
			character = FindCharacter(owner.GetParent());
			if (character)
				controller = character.GetCharacterController();
		}

		bool inHand = controller && controller.GetWeaponManagerComponent() && controller.GetWeaponManagerComponent().GetCurrentWeapon() == weapon;
		bool selected = inHand && weapon.GetCurrentMuzzle() == m_Muzzle;

		if (inHand && !m_DetachManager && IsControlledHere(character))
			UpdateUnloading(weapon, controller, selected, timeSlice);
		else
			m_bUnloading = false;

		if (!weapon && !m_DetachManager && GetGrenade())
			UpdateCarried(FindCharacter(owner), timeSlice);

		UpdateLeaf(owner, selected || m_bUnloading, timeSlice);
	}

	//------------------------------------------------------------------------------------------------
	//! Only the machine that steers the soldier (the player's own, or the server for AI) gives the orders
	protected bool IsControlledHere(ChimeraCharacter character)
	{
		RplComponent rpl = RplComponent.Cast(character.FindComponent(RplComponent));
		return !rpl || rpl.IsOwner();
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateUnloading(BaseWeaponComponent weapon, CharacterControllerComponent controller, bool selected, float timeSlice)
	{
		if (!m_bUnloading)
		{
			if (selected || !IsLoaded())
				return;

			// the rifle was chosen with a grenade still on its muzzle
			m_bUnloading = true;
			m_fUnloading = 0;
			m_fRetry = 0;
			m_iReturnMuzzle = GetMuzzleIndex(weapon, false);
			m_fRemoved = 0;
			m_Removed = GetGrenade();
			if (m_Removed && !controller.GetInventoryStorageManager().FindStorageForItem(m_Removed, EStoragePurpose.PURPOSE_DEPOSIT))
				m_Removed = null;	// no room, it stays on the ground
		}

		controller.SetWeaponNoFireTime(0.3);
		m_fUnloading += timeSlice;
		m_fRetry -= timeSlice;
		bool busy = controller.IsReloading() || controller.IsChangingItem() || controller.IsChangingFireMode();

		if (IsLoaded())
		{
			if (busy || m_fRetry > 0)
				return;

			m_fRetry = 0.4;
			if (m_fUnloading > UNLOAD_TIMEOUT)
			{
				StowOrDrop(GetGrenade(), controller.GetInventoryStorageManager());
				return;
			}

			if (!selected)
				controller.SetMuzzle(GetMuzzleIndex(weapon, true));
			else if (!controller.DetachCurrentMagazine())
				StowOrDrop(GetGrenade(), controller.GetInventoryStorageManager());

			return;
		}

		if (busy || m_fRetry > 0)
			return;

		// With room for it, let the server put the grenade away before the next order: that one would interrupt it
		if (m_Removed && !m_Removed.GetParent())
		{
			m_fRemoved += timeSlice;
			if (m_fRemoved < STOW_TIMEOUT)
				return;

			controller.GetInventoryStorageManager().TryInsertItem(m_Removed, EStoragePurpose.PURPOSE_DEPOSIT);
		}

		m_Removed = null;
		if (selected && m_iReturnMuzzle != -1)
		{
			m_fRetry = 0.4;
			controller.SetMuzzle(m_iReturnMuzzle);
			return;
		}

		m_bUnloading = false;
	}

	//------------------------------------------------------------------------------------------------
	//! The launcher animation graph plays the folding clip by its SightElevation value: 0 folded, 1 upright
	protected void UpdateLeaf(IEntity owner, bool raised, float timeSlice)
	{
		if (!m_Animation || m_iLeaf == -1)
			return;

		float step = timeSlice / LEAF_SECONDS;
		if (raised)
			m_fLeaf = Math.Min(1, m_fLeaf + step);
		else
			m_fLeaf = Math.Max(0, m_fLeaf - step);

		m_Animation.SetFloatVariable(m_iLeaf, m_fLeaf * m_fLeaf * (3 - 2 * m_fLeaf));
	}
}

//! Inspection mode: take the grenade sight off the rifle. The grenade comes off first; without room for the sight it is laid on the ground.
class SKV_DetachGrenadeSightAction : SCR_AttachementAction
{
	//------------------------------------------------------------------------------------------------
	override bool CanBePerformedScript(IEntity user)
	{
		return m_InventoryManager && m_Attachment;
	}

	//------------------------------------------------------------------------------------------------
	override protected void PerformActionInternal(SCR_InventoryStorageManagerComponent manager, IEntity pOwnerEntity, IEntity pUserEntity)
	{
		SKV_EnergaSightComponent sight = SKV_EnergaSightComponent.Cast(pOwnerEntity.FindComponent(SKV_EnergaSightComponent));
		if (!sight)
			return;

		sight.Detach(manager);
		manager.PlayItemSound(pOwnerEntity, "SOUND_UNEQUIP");
	}
}
