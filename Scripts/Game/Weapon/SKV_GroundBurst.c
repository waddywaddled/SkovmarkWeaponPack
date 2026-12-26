//------------------------------------------------------------------------------------------------
//! Ground burst of the 60 mm mortar round.
//! The game picks the burst of its 81 mm mortar from the ground it hits (soil, stone, sand, snow, water).
//! This part asks for the same burst and shows our smaller version of it instead.
class SKV_GroundBurstComponentClass : ParticleContactComponentClass
{
	[Attribute("5", UIWidgets.EditBox, "Which burst of the ground material to follow (5 = mortar)")]
	int m_iBurstIndex;

	[Attribute("", UIWidgets.ResourceAssignArray, "Smaller bursts. The word after the last '_' in the file name must match the game's burst", "ptc")]
	ref array<ResourceName> m_aBursts;

	//------------------------------------------------------------------------------------------------
	//! 'Dirt' for '...Blast_Mortar_Dirt.ptc'
	static string Kind(ResourceName burst)
	{
		string file = FilePath.StripPath(FilePath.StripExtension(burst));
		int i = file.LastIndexOf("_");
		if (i < 0)
			return file;

		return file.Substring(i + 1, file.Length() - i - 1);
	}
}

class SKV_GroundBurstComponent : ParticleContactComponent
{
	protected bool m_bDone;

	//------------------------------------------------------------------------------------------------
	override void EOnContact(IEntity owner, IEntity other, Contact contact)
	{
		GameMaterial ground = contact.Material2;
		if (m_bDone || !ground)
			return;

		SKV_GroundBurstComponentClass data = SKV_GroundBurstComponentClass.Cast(GetComponentData(owner));
		ParticleEffectInfo info = ground.GetParticleEffectInfo();
		if (!data || !info || !data.m_aBursts)
			return;

		m_bDone = true;
		ResourceName normal = info.GetBlastResource(data.m_iBurstIndex);
		if (normal.IsEmpty())
			return;

		string kind = SKV_GroundBurstComponentClass.Kind(normal);
		foreach (ResourceName burst : data.m_aBursts)
		{
			if (SKV_GroundBurstComponentClass.Kind(burst) != kind)
				continue;

			ParticleEffectEntitySpawnParams params = new ParticleEffectEntitySpawnParams();
			params.TransformMode = ETransformMode.WORLD;
			Math3D.MatrixIdentity4(params.Transform);
			params.Transform[3] = contact.Position;
			ParticleEffectEntity.SpawnParticleEffect(burst, params);
			return;
		}
	}

	//------------------------------------------------------------------------------------------------
	override void OnPostInit(IEntity owner)
	{
		SetEventMask(owner, EntityEvent.CONTACT);
	}
}
