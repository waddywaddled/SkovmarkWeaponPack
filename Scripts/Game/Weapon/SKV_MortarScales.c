//! Number scales of the M2 60 mm mortar (turn below, elevation on the left).
//! The game spaces the marks by the zoom of a scope. The M2 has an open sight, so without zoom the marks
//! had no room: they were squashed, slid away from the arrow or disappeared. Here the spacing is fixed.
class SKV_MortarScaleSpacing
{
	static const float TOLERANCE = 1.5;

	//------------------------------------------------------------------------------------------------
	//! Field of view that makes the game's own calculation end up with the wanted spacing.
	//! The game adds its correction once between the marks and half on each side, so it counts twice.
	static float GetFOV(float spacing, float defaultSize)
	{
		WorkspaceWidget workspace = GetGame().GetWorkspace();
		float width, height;
		workspace.GetScreenSize(width, height);
		return workspace.DPIUnscale(height) * workspace.GetUserDPIScale() / (defaultSize + (spacing - defaultSize) * 0.5);
	}
}

class SKV_MortarAzimuthDisplay : SCR_MortarAzimuthDisplay
{
	[Attribute("50", UIWidgets.Slider, "Distance between two degrees, same as in the scope of the big mortars", "30 100 1")]
	protected float m_fSpacing;

	//------------------------------------------------------------------------------------------------
	override protected void UpdateFOV(float fov)
	{
		// Not measured yet, or already right (the zoom does not matter here)
		if (m_fDegreeWidgetDefaultSize <= 0 || Math.AbsFloat(m_fDegreeWidgetSize - m_fSpacing) <= SKV_MortarScaleSpacing.TOLERANCE)
			return;

		super.UpdateFOV(SKV_MortarScaleSpacing.GetFOV(m_fSpacing, m_fDegreeWidgetDefaultSize));
	}

	//------------------------------------------------------------------------------------------------
	override void DisplayUpdate(IEntity owner, float timeSlice)
	{
		// Apply again until the marks really have the wanted distance (takes a few frames after opening)
		if (Math.AbsFloat(m_fDegreeWidgetSize - m_fSpacing) > SKV_MortarScaleSpacing.TOLERANCE)
			m_fCurrentFOV = 0;

		super.DisplayUpdate(owner, timeSlice);
	}
}

class SKV_MortarElevationDisplay : SCR_MortarElevationDisplay
{
	[Attribute("50", UIWidgets.Slider, "Distance between two degrees, same as in the scope of the big mortars", "30 100 1")]
	protected float m_fSpacing;

	//------------------------------------------------------------------------------------------------
	override protected void UpdateFOV(float fov)
	{
		// Not measured yet, or already right (the zoom does not matter here)
		if (m_fDegreeWidgetDefaultSize <= 0 || Math.AbsFloat(m_fDegreeWidgetSize - m_fSpacing) <= SKV_MortarScaleSpacing.TOLERANCE)
			return;

		super.UpdateFOV(SKV_MortarScaleSpacing.GetFOV(m_fSpacing, m_fDegreeWidgetDefaultSize));
	}

	//------------------------------------------------------------------------------------------------
	override void DisplayUpdate(IEntity owner, float timeSlice)
	{
		// Apply again until the marks really have the wanted distance (takes a few frames after opening)
		if (Math.AbsFloat(m_fDegreeWidgetSize - m_fSpacing) > SKV_MortarScaleSpacing.TOLERANCE)
			m_fCurrentFOV = 0;

		super.DisplayUpdate(owner, timeSlice);
	}
}
