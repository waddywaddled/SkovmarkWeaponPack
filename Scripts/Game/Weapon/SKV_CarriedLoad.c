[ComponentEditorProps(category: "SKV/Weapons", description: "For a load carried in a weapon slot: hangs higher on the back so parts that stick out clear the shoulder, and is never raised or aimed like a gun.")]
class SKV_CarriedLoadComponentClass : ScriptComponentClass
{
}

class SKV_CarriedLoadComponent : ScriptComponent
{
	[Attribute("0 0 0", desc: "Offset on the back, in the weapon's own axes (right, up, forward) [m]")]
	protected vector m_vOffset;

	[Attribute("0.25", desc: "Time to move between the two positions [s]")]
	protected float m_fBlendTime;

	[Attribute("1", desc: "Keep it low in the hands: no raising to the shoulder and no aiming. Striking still works.")]
	protected bool m_bKeepLow;

	protected static const float IN_HANDS_SQ = 0.0001;

	protected IEntity m_Parent;
	protected EntitySlotInfo m_Slot;
	protected CharacterControllerComponent m_Controller;
	protected float m_fBlend;

	//------------------------------------------------------------------------------------------------
	bool IsKeptLow()
	{
		return m_bKeepLow;
	}

	//------------------------------------------------------------------------------------------------
	override void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);

		// only for looks, a dedicated server does not need it
		if (System.IsConsoleApp() || !GetGame().InPlayMode())
			return;

		SetEventMask(owner, EntityEvent.FRAME);
	}

	//------------------------------------------------------------------------------------------------
	override void EOnFrame(IEntity owner, float timeSlice)
	{
		IEntity parent = owner.GetParent();
		if (parent != m_Parent)
		{
			m_Parent = parent;
			m_Slot = null;
			m_Controller = null;
			m_fBlend = 0;
			ChimeraCharacter character = ChimeraCharacter.Cast(parent);
			if (character)
			{
				m_Controller = character.GetCharacterController();
				m_Slot = EntitySlotInfo.GetSlotInfo(owner);
			}
		}

		// a soldier who has just come into view may have the parent set before the slot is ready
		if (m_Controller && !m_Slot)
			m_Slot = EntitySlotInfo.GetSlotInfo(owner);

		if (!m_Slot || !m_Controller)
			return;

		if (m_Slot.GetAttachedEntity() != owner)
		{
			// moved to another slot of the same character
			m_Slot = EntitySlotInfo.GetSlotInfo(owner);
			m_fBlend = 0;
			return;
		}

		// In the hands the game holds the weapon at the hand itself (no offset): leave it alone there,
		// setting anything on the slot would throw it back to its place on the back.
		vector local[4];
		owner.GetLocalTransform(local);
		if (local[3].LengthSq() < IN_HANDS_SQ)
		{
			m_fBlend = 0;
			return;
		}

		float target = 1;
		if (m_Controller.GetCurrentItemInHands() == owner)
			target = 0;

		if (m_fBlend == target)
			return;

		float step = 1;
		if (m_fBlendTime > 0)
			step = timeSlice / m_fBlendTime;

		if (target > m_fBlend)
			m_fBlend = Math.Min(target, m_fBlend + step);
		else
			m_fBlend = Math.Max(target, m_fBlend - step);

		vector mat[4];
		Math3D.MatrixIdentity4(mat);
		mat[3] = m_vOffset * m_fBlend;
		m_Slot.SetAdditiveTransformLS(mat);
	}
}

modded class SCR_CharacterControllerComponent
{
	protected IEntity m_SKV_LastItem;
	protected bool m_bSKV_KeepLow;

	//------------------------------------------------------------------------------------------------
	override void OnPrepareControls(IEntity owner, ActionManager am, float dt, bool player)
	{
		super.OnPrepareControls(owner, am, dt, player);
		SKV_KeepLow();
	}

	//------------------------------------------------------------------------------------------------
	protected override void OnApplyControls(IEntity owner, float timeSlice)
	{
		SKV_KeepLow();
		super.OnApplyControls(owner, timeSlice);
	}

	//------------------------------------------------------------------------------------------------
	override void ActionWeaponRaised(float value = 0.0, EActionTrigger trigger = 0)
	{
		if (!m_bSKV_KeepLow)
			super.ActionWeaponRaised(value, trigger);
	}

	//------------------------------------------------------------------------------------------------
	//! A carried load in the hands is never raised or aimed
	//! \return true while such a load is in the hands
	bool SKV_KeepLow()
	{
		IEntity item = GetCurrentItemInHands();
		if (item != m_SKV_LastItem)
		{
			m_SKV_LastItem = item;
			m_bSKV_KeepLow = false;
			if (item)
			{
				SKV_CarriedLoadComponent load = SKV_CarriedLoadComponent.Cast(item.FindComponent(SKV_CarriedLoadComponent));
				m_bSKV_KeepLow = load && load.IsKeptLow();
			}
		}

		if (!m_bSKV_KeepLow)
			return false;

		CharacterInputContext context = GetInputContext();
		if (context)
		{
			if (context.WeaponIsRaised())
				context.SetRaiseWeapon(false);

			if (context.IsWeaponADS())
				context.SetWeaponADS(false);
		}

		// the aim button, also when it only needs a tap
		if (GetWeaponADSInput())
			SetWeaponADSInput(false);

		// still up from the weapon carried before
		if (IsWeaponADS())
			SetWeaponADS(false);

		if (IsWeaponRaised())
			SetWeaponRaised(false);

		return true;
	}
}

modded class SCR_CharacterCameraHandlerComponent
{
	//------------------------------------------------------------------------------------------------
	//! The aim button can reach the camera before the controls are cleaned up: no aiming camera with a carried load
	override int CameraSelector()
	{
		SCR_CharacterControllerComponent controller;
		if (m_OwnerCharacter)
			controller = SCR_CharacterControllerComponent.Cast(m_OwnerCharacter.GetCharacterController());

		bool keepLow = controller && controller.SKV_KeepLow();
		int camera = super.CameraSelector();
		if (!keepLow || camera != CharacterCameraSet.CHARACTERCAMERA_ADS)
			return camera;

		if (IsInThirdPerson())
			return CharacterCameraSet.CHARACTERCAMERA_3RD_ERC;

		return CharacterCameraSet.CHARACTERCAMERA_1ST;
	}
}

modded class CharacterCameraADS
{
	//------------------------------------------------------------------------------------------------
	//! The base game expects every weapon to have a muzzle. Without one: plain view from the head,
	//! for the moment the aiming camera of the weapon before still fades out.
	override protected void SolveNewMethod(ADSCameraData cameraData, out ScriptedCameraItemResult pOutResult, float pDt, bool allowInterpolation)
	{
		BaseWeaponComponent weapon = m_WeaponManager.GetCurrent();
		if (!weapon || weapon.GetCurrentMuzzle())
		{
			super.SolveNewMethod(cameraData, pOutResult, pDt, allowInterpolation);
			return;
		}

		Math3D.AnglesToMatrix(cameraData.m_vLookAngles, pOutResult.m_CameraTM);
		pOutResult.m_CameraTM[3] = vector.Zero;
		pOutResult.m_fFOV = cameraData.m_fFOV;
		pOutResult.m_fDistance = 0;
		pOutResult.m_fNearPlane = 0.0125;
		pOutResult.m_bAllowInterpolation = true;
		pOutResult.m_bUpdateWhenBlendOut = true;
		pOutResult.m_iDirectBone = GetCameraBoneIndex();
		pOutResult.m_iDirectBoneMode = EDirectBoneMode.RelativePosition;
	}
}
