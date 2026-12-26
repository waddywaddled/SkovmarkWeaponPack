//! Range table shown while aiming a mortar. The base game expects a game mode with "additional settings" and stops with a script
//! error in a world that has none (such as our test world SKV_HandTest). There the table is set up without those settings.
modded class SCR_BallisticTableDisplay
{
	//------------------------------------------------------------------------------------------------
	override void DisplayStartDraw(IEntity owner)
	{
		if (SCR_AdditionalGameModeSettingsComponent.GetInstance())
		{
			super.DisplayStartDraw(owner);
			return;
		}

		m_TurretController = TurretControllerComponent.Cast(owner.FindComponent(TurretControllerComponent));
		if (!m_aBallisticConfigs || m_aBallisticConfigs.IsEmpty())
			return;

		SetupWidgets();
		ChangeShellType();

		foreach (SCR_BaseBallisticConfig config : m_aBallisticConfigs)
		{
			foreach (SCR_BaseBallisticConfig other : m_aBallisticConfigs)
			{
				if (config.GetProjectilePrefab() == other.GetProjectilePrefab() && config.GetProjectileInitSpeedCoef() != other.GetProjectileInitSpeedCoef())
					m_bHasDifferentChargeRingConfigs = true;
			}
		}

		SCR_MenuHelper.GetOnMenuClose().Insert(OnSettingsMenuClosed);
	}
}
