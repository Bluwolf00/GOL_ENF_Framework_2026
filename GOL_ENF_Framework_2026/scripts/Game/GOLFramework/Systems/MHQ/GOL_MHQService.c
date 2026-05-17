enum GOL_MHQState
{
	INACTIVE,
	ACTIVE,
	ASSEMBLED
};

class GOL_MHQRegistration
{
	IEntity Vehicle;
	IEntity SpawnFlagpole;
	IEntity MHQFlagpole;
	string AssemblePrefab;
	GOL_MHQState State;
	string LastUsedBy;

	/**
	 * @brief Stores one registered MHQ and associated teleport/assembly references.
	 */
	void GOL_MHQRegistration(IEntity vehicle, IEntity spawnFlagpole, IEntity mhqFlagpole, string assemblePrefab)
	{
		Vehicle = vehicle;
		SpawnFlagpole = spawnFlagpole;
		MHQFlagpole = mhqFlagpole;
		AssemblePrefab = assemblePrefab;
		State = GOL_MHQState.INACTIVE;
		LastUsedBy = "";
	}
}

class GOL_MHQService
{
	protected ref map<IEntity, ref GOL_MHQRegistration> m_Registry;
	protected ref map<IEntity, IEntity> m_AssembledPrefabs;

	/** @brief Initializes MHQ registry and assembled prefab tracking. */
	void GOL_MHQService()
	{
		m_Registry = new map<IEntity, ref GOL_MHQRegistration>();
		m_AssembledPrefabs = new map<IEntity, IEntity>();
	}

	/**
	 * @brief Registers a vehicle as an MHQ.
	 * @return True when registration is valid and stored.
	 */
	bool RegisterMHQ(IEntity vehicle, IEntity spawnFlagpole, IEntity mhqFlagpole, string assemblePrefab)
	{
		if (!vehicle || !spawnFlagpole || !mhqFlagpole)
			return false;
		if (assemblePrefab.IsEmpty())
			return false;

		m_Registry.Set(vehicle, new GOL_MHQRegistration(vehicle, spawnFlagpole, mhqFlagpole, assemblePrefab));
		return true;
	}

	/**
	 * @brief Activates/deactivates MHQ teleport availability.
	 */
	bool ActivateMHQ(IEntity vehicle, bool active)
	{
		if (!m_Registry.Contains(vehicle))
			return false;

		GOL_MHQRegistration data = m_Registry.Get(vehicle);
		if (!data)
			return false;

		if (active)
			data.State = GOL_MHQState.ACTIVE;
		else if (data.State == GOL_MHQState.ASSEMBLED)
			data.State = GOL_MHQState.ASSEMBLED;
		else
			data.State = GOL_MHQState.INACTIVE;

		return true;
	}

	/**
	 * @brief Assembles or disassembles the MHQ prefab around the vehicle.
	 */
	bool AssembleMHQ(IEntity vehicle, bool assembled)
	{
		if (!m_Registry.Contains(vehicle))
			return false;

		GOL_MHQRegistration data = m_Registry.Get(vehicle);
		if (!data)
			return false;

		if (!assembled)
		{
			RemoveAssembledPrefab(vehicle);
			if (data.State == GOL_MHQState.ASSEMBLED)
				data.State = GOL_MHQState.ACTIVE;
			return true;
		}

		IEntity assembledEntity = SpawnAssemblePrefab(data);
		if (!assembledEntity)
			return false;

		m_AssembledPrefabs.Set(vehicle, assembledEntity);
		data.State = GOL_MHQState.ASSEMBLED;
		return true;
	}

	/**
	 * @brief Teleports player between registered spawn and MHQ flagpoles.
	 * @param toMHQ True for spawn->MHQ, false for MHQ->spawn.
	 */
	bool TeleportPlayerViaMHQ(IEntity vehicle, IEntity player, bool toMHQ)
	{
		if (!player)
			return false;
		if (!m_Registry.Contains(vehicle))
			return false;

		GOL_MHQRegistration data = m_Registry.Get(vehicle);
		if (!data)
			return false;
		if (data.State == GOL_MHQState.INACTIVE)
			return false;

		IEntity destination = data.SpawnFlagpole;
		if (toMHQ)
			destination = data.MHQFlagpole;
		if (!destination)
			return false;

		player.SetOrigin(destination.GetOrigin());
		data.LastUsedBy = player.ToString();
		return true;
	}

	/**
	 * @brief Spawns assembly prefab at MHQ vehicle position.
	 */
	protected IEntity SpawnAssemblePrefab(GOL_MHQRegistration data)
	{
		if (!data || !data.Vehicle)
			return null;

		EntitySpawnParams params = EntitySpawnParams();
		params.TransformMode = ETransformMode.WORLD;
		params.Transform[3] = data.Vehicle.GetOrigin();

		// TODO: Replace with validated prefab references from config/data assets.
		return GetGame().SpawnEntityPrefab(Resource.Load(data.AssemblePrefab), GetGame().GetWorld(), params);
	}

	/**
	 * @brief Removes assembled prefab entity previously spawned for an MHQ.
	 */
	protected void RemoveAssembledPrefab(IEntity vehicle)
	{
		if (!m_AssembledPrefabs.Contains(vehicle))
			return;

		IEntity assembled = m_AssembledPrefabs.Get(vehicle);
		if (assembled)
			GetGame().GetWorld().DeleteEntity(assembled);

		m_AssembledPrefabs.Remove(vehicle);
	}
}
