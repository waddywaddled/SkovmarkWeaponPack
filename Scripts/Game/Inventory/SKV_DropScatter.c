//! Skovmark: makes a dropped magazine or grenade land like it was let go by hand: a random turn and
//! a short random distance from the drop point, never inside another item lying on the ground.
//! The random numbers come from the drop position, so every machine works out the same result.
class SKV_DropScatter
{
	protected static const float SEARCH_RADIUS = 1.5;	//!< how far around to look for items on the ground (m)
	protected static const int TRIES = 24;				//!< spots tried per pass, each a little further out
	protected static const float FIRST_RADIUS = 0.04;	//!< spread of the first try (m)
	protected static const float RADIUS_STEP = 0.025;	//!< extra spread per further try (m)
	protected static const float GAP = 0.005;			//!< space kept between two items (m)
	protected static const float SMALL_ITEM = 0.5;		//!< items narrower than this count as small (m)

	protected IEntity m_Owner;
	protected ref array<IEntity> m_aFound = {};

	//------------------------------------------------------------------------------------------------
	//! Turn and move the item to a free random spot near where the game placed it
	void Run(IEntity owner)
	{
		if (!owner || owner.GetParent())
			return;

		BaseWorld world = owner.GetWorld();
		if (!world)
			return;

		m_Owner = owner;

		vector base[4];
		owner.GetWorldTransform(base);
		vector origin = base[3];

		m_aFound.Clear();
		world.QueryEntitiesBySphere(origin, SEARCH_RADIUS, CollectItem);

		float seed = origin[0] * 12.9898 + origin[2] * 78.233 + m_aFound.Count() * 3.17;

		vector t[4];
		vector mins, maxs;

		// pass 0 keeps clear of every item on the ground, pass 1 only of small ones (magazines, grenades)
		for (int pass = 0; pass < 2; pass++)
		{
			for (int i = 0; i < TRIES; i++)
			{
				int k = pass * TRIES + i;
				float radius = (FIRST_RADIUS + i * RADIUS_STEP) * (0.4 + 0.6 * Rand(seed, k * 3));
				float direction = Rand(seed, k * 3 + 1) * Math.PI2;
				float yaw = Rand(seed, k * 3 + 2) * Math.PI2;

				Yawed(base, yaw, t);
				t[3] = origin + Vector(Math.Cos(direction) * radius, 0, Math.Sin(direction) * radius);

				owner.SetWorldTransform(t);
				owner.Update();
				owner.GetWorldBounds(mins, maxs);

				if (!Overlaps(mins, maxs, pass == 1))
					return;
			}
		}
		// no free spot found: the last random spot is kept
	}

	//------------------------------------------------------------------------------------------------
	//! Pseudo-random number 0..1 from a seed and an index (same on every machine)
	protected static float Rand(float seed, int index)
	{
		float x = Math.Sin(seed + index * 12.9898) * 43758.5453;
		return x - Math.Floor(x);
	}

	//------------------------------------------------------------------------------------------------
	//! Copy of the transform turned around the world's up axis (the way the item rests is kept)
	protected static void Yawed(vector src[4], float yaw, out vector dst[4])
	{
		float c = Math.Cos(yaw);
		float s = Math.Sin(yaw);
		for (int i = 0; i < 3; i++)
		{
			vector v = src[i];
			dst[i] = Vector(v[0] * c + v[2] * s, v[1], -v[0] * s + v[2] * c);
		}
		dst[3] = src[3];
	}

	//------------------------------------------------------------------------------------------------
	//! Items lying loose on the ground nearby (not ones carried, held or inside something)
	protected bool CollectItem(IEntity e)
	{
		if (!e || e == m_Owner || e.GetParent() || ChimeraCharacter.Cast(e))
			return true;

		if (e.FindComponent(InventoryItemComponent))
			m_aFound.Insert(e);

		return true;
	}

	//------------------------------------------------------------------------------------------------
	//! Footprints touch (height ignored, so lying on top of another item counts too)
	protected bool Overlaps(vector mins, vector maxs, bool smallOnly)
	{
		vector oMins, oMaxs;
		foreach (IEntity other : m_aFound)
		{
			if (!other || other.IsDeleted())
				continue;

			other.GetWorldBounds(oMins, oMaxs);
			if (smallOnly && Math.Max(oMaxs[0] - oMins[0], oMaxs[2] - oMins[2]) > SMALL_ITEM)
				continue;

			if (mins[0] < oMaxs[0] + GAP && maxs[0] > oMins[0] - GAP
				&& mins[2] < oMaxs[2] + GAP && maxs[2] > oMins[2] - GAP)
				return true;
		}

		return false;
	}
}
