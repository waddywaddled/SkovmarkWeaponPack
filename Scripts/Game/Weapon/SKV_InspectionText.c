//! Weapon inspection: item names that are plain text (all Skovmark items) are put into the game's own
//! "Detach: %1" and "Attach: %1" lines. The game only joins the two texts, which works for its own
//! translated names but showed "#AR-UserAction_DetachMag M/63 ..." for ours.
class SKV_InspectionText
{
	//------------------------------------------------------------------------------------------------
	static string Fix(UIInfo actionInfo, string text)
	{
		if (!actionInfo)
			return text;

		string key = actionInfo.GetName();
		int keyLength = key.Length();
		if (keyLength < 2 || text.Length() <= keyLength || !key.StartsWith("#") || !text.StartsWith(key))
			return text;

		string itemName = text.Substring(keyLength, text.Length() - keyLength);
		if (itemName.StartsWith("#"))
			return text;

		return WidgetManager.Translate(key, itemName);
	}
}

modded class SCR_DetachMagazineUserAction
{
	//------------------------------------------------------------------------------------------------
	override bool GetActionNameScript(out string outName)
	{
		bool result = super.GetActionNameScript(outName);
		if (result)
			outName = SKV_InspectionText.Fix(GetUIInfo(), outName);

		return result;
	}
}

modded class SCR_AttachementAction
{
	//------------------------------------------------------------------------------------------------
	override bool GetActionNameScript(out string outName)
	{
		bool result = super.GetActionNameScript(outName);
		if (result)
			outName = SKV_InspectionText.Fix(GetUIInfo(), outName);

		return result;
	}
}

modded class SCR_AttachItemFromInventoryAction
{
	//------------------------------------------------------------------------------------------------
	override bool GetActionNameScript(out string outName)
	{
		bool result = super.GetActionNameScript(outName);
		if (result)
			outName = SKV_InspectionText.Fix(GetUIInfo(), outName);

		return result;
	}
}
