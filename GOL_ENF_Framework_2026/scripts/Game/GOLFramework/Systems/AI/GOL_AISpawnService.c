class GOL_AISpawnSnapshot
{
	string SnapshotId;
	string Prefab;
	vector Position;
	vector Orientation;
	ref map<string, string> Attributes;

	/**
	 * @brief Serialized AI spawn template captured from editor or runtime.
	 */
	void GOL_AISpawnSnapshot(string snapshotId, string prefab, vector position, vector orientation)
	{
		SnapshotId = snapshotId;
		Prefab = prefab;
		Position = position;
		Orientation = orientation;
		Attributes = new map<string, string>();
	}
}

class GOL_AISpawnService
{
	protected ref map<string, ref GOL_AISpawnSnapshot> m_Snapshots;

	/** @brief Initializes snapshot storage. */
	void GOL_AISpawnService()
	{
		m_Snapshots = new map<string, ref GOL_AISpawnSnapshot>();
	}

	/**
	 * @brief Captures a snapshot from a placed source entity.
	 * @param snapshotId Unique id for later lookup.
	 * @param entity Source entity to capture.
	 * @param prefabName Optional explicit prefab reference.
	 * @return True when snapshot was stored.
	 */
	bool SaveSnapshotFromPlacedEntity(string snapshotId, IEntity entity, string prefabName = "")
	{
		if (snapshotId.IsEmpty() || !entity)
			return false;

		vector position = entity.GetOrigin();
		vector orientation = entity.GetAngles();

		string prefab = prefabName;
		if (prefab.IsEmpty())
			prefab = "AI_DefaultPrefab";

		GOL_AISpawnSnapshot snapshot = new GOL_AISpawnSnapshot(snapshotId, prefab, position, orientation);

		// TODO: Pull native faction/behavior/loadout attributes from the entity here.
		snapshot.Attributes.Set("faction", "opfor");
		snapshot.Attributes.Set("role", "r");
		snapshot.Attributes.Set("stance", "stand");

		m_Snapshots.Set(snapshotId, snapshot);
		return true;
	}

	/**
	 * @brief Saves a snapshot from explicit parameters.
	 * @param snapshotId Unique id for later lookup.
	 * @param prefab Prefab path/name used for spawn.
	 * @param position World position.
	 * @param orientation World orientation.
	 * @param attributes Optional attribute dictionary.
	 */
	bool SaveSnapshotDirect(string snapshotId, string prefab, vector position, vector orientation, map<string, string> attributes = null)
	{
		if (snapshotId.IsEmpty() || prefab.IsEmpty())
			return false;

		GOL_AISpawnSnapshot snapshot = new GOL_AISpawnSnapshot(snapshotId, prefab, position, orientation);
		if (attributes)
		{
			foreach (string key, string value : attributes)
				snapshot.Attributes.Set(key, value);
		}

		m_Snapshots.Set(snapshotId, snapshot);
		return true;
	}

	/**
	 * @brief Spawns one entity from a stored snapshot id.
	 * @param snapshotId Snapshot lookup id.
	 * @param parent Optional parent entity.
	 * @return Spawned entity or null.
	 */
	IEntity SpawnFromSnapshot(string snapshotId, IEntity parent = null)
	{
		if (!m_Snapshots.Contains(snapshotId))
			return null;

		GOL_AISpawnSnapshot snapshot = m_Snapshots.Get(snapshotId);
		if (!snapshot)
			return null;

		EntitySpawnParams spawnParams = EntitySpawnParams();
		spawnParams.TransformMode = ETransformMode.WORLD;
		spawnParams.Transform[3] = snapshot.Position;
		spawnParams.Parent = parent;

		// TODO: Replace this with proper prefab resource loading in Workbench.
		IEntity spawned = GetGame().SpawnEntityPrefab(Resource.Load(snapshot.Prefab), GetGame().GetWorld(), spawnParams);
		if (!spawned)
			return null;

		spawned.SetAngles(snapshot.Orientation);
		ApplySnapshotAttributes(spawned, snapshot);
		return spawned;
	}

	/**
	 * @brief Spawns multiple snapshots in sequence.
	 * @param snapshotIds Snapshot id list.
	 * @param parent Optional parent entity.
	 * @return List of successfully spawned entities.
	 */
	array<IEntity> SpawnBatch(array<string> snapshotIds, IEntity parent = null)
	{
		array<IEntity> spawned = {};
		foreach (string snapshotId : snapshotIds)
		{
			IEntity entity = SpawnFromSnapshot(snapshotId, parent);
			if (entity)
				spawned.Insert(entity);
		}
		return spawned;
	}

	/**
	 * @brief Applies stored snapshot attributes to a spawned entity.
	 */
	protected void ApplySnapshotAttributes(IEntity entity, GOL_AISpawnSnapshot snapshot)
	{
		if (!entity || !snapshot)
			return;

		// TODO: Apply faction/behavior attributes once AI component wiring is added.
	}
}
