class GOL_FrameworkAPI
{
	/** @brief Internal helper to access the framework context. */
	protected static GOL_FrameworkContext GetContext()
	{
		return GOL_FrameworkEntrypoint.GetContext();
	}

	// Gear
	/**
	 * @brief Applies default role logic when an entity is created.
	 * @param entity Newly created entity.
	 * @param isPlayer True if the entity is controlled by a player.
	 * @param factionKey Optional faction key used by gear assignment logic.
	 */
	static void OnEntityCreated(IEntity entity, bool isPlayer, string factionKey = "")
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.Gear)
			return;

		string defaultPlayerRole = context.Settings.GetString("gear.defaultPlayerRole", "r");
		string defaultAIRole = context.Settings.GetString("gear.defaultAIRole", "r");
		context.Gear.OnEntityCreated(entity, isPlayer, defaultPlayerRole, defaultAIRole, factionKey);
	}

	/**
	 * @brief Applies a user-selected role from gearbox UI.
	 * @param player Player entity.
	 * @param roleKey Requested role key (e.g. sl, r, medic).
	 * @param factionKey Optional faction key override.
	 * @return True if role assignment succeeded.
	 */
	static bool SelectRoleFromGearbox(IEntity player, string roleKey, string factionKey = "")
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.Gear)
			return false;

		return context.Gear.SelectRoleFromGearbox(player, roleKey, factionKey);
	}

	/**
	 * @brief Returns list of role keys available in gearbox UI.
	 */
	static array<string> GetGearboxRoleKeys()
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.Gear)
			return {};

		return context.Gear.GetAvailableRoleKeys(true);
	}

	// AI snapshots
	/**
	 * @brief Captures an AI snapshot from a placed source entity.
	 * @param snapshotId Unique snapshot id.
	 * @param sourceEntity Source entity to capture from.
	 * @param prefabName Optional explicit prefab path/name.
	 * @return True when snapshot storage succeeds.
	 */
	static bool SaveAISnapshotFromEntity(string snapshotId, IEntity sourceEntity, string prefabName = "")
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.AISpawns)
			return false;

		return context.AISpawns.SaveSnapshotFromPlacedEntity(snapshotId, sourceEntity, prefabName);
	}

	/**
	 * @brief Spawns an AI entity from a stored snapshot id.
	 * @param snapshotId Snapshot id created by SaveAISnapshotFromEntity.
	 * @param parent Optional parent entity.
	 * @return Spawned entity or null.
	 */
	static IEntity SpawnAISnapshot(string snapshotId, IEntity parent = null)
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.AISpawns)
			return null;

		return context.AISpawns.SpawnFromSnapshot(snapshotId, parent);
	}

	// MHQ
	/**
	 * @brief Registers a vehicle as an MHQ instance.
	 * @return True when registration succeeds.
	 */
	static bool RegisterMHQ(IEntity vehicle, IEntity spawnFlagpole, IEntity mhqFlagpole, string assemblePrefab)
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.MHQ)
			return false;

		return context.MHQ.RegisterMHQ(vehicle, spawnFlagpole, mhqFlagpole, assemblePrefab);
	}

	/**
	 * @brief Activates or deactivates MHQ teleport availability.
	 */
	static bool SetMHQActive(IEntity vehicle, bool active)
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.MHQ)
			return false;

		return context.MHQ.ActivateMHQ(vehicle, active);
	}

	/**
	 * @brief Assembles or disassembles the MHQ prefab composition.
	 */
	static bool SetMHQAssembled(IEntity vehicle, bool assembled)
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.MHQ)
			return false;

		return context.MHQ.AssembleMHQ(vehicle, assembled);
	}

	/**
	 * @brief Teleports a player between spawn and MHQ flagpoles.
	 * @param vehicle Registered MHQ vehicle.
	 * @param player Player entity to teleport.
	 * @param toMHQ True for spawn->MHQ, false for MHQ->spawn.
	 */
	static bool TeleportViaMHQ(IEntity vehicle, IEntity player, bool toMHQ)
	{
		GOL_FrameworkContext context = GetContext();
		if (!context || !context.MHQ)
			return false;

		return context.MHQ.TeleportPlayerViaMHQ(vehicle, player, toMHQ);
	}
}
