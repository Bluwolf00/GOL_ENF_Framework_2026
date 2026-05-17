class GOL_GearService
{
	protected ref map<string, ref GOL_GearRoleDefinition> m_Roles;
	protected ref map<IEntity, ref GOL_GearAssignment> m_EntityAssignments;

	/** @brief Initializes role and assignment containers. */
	void GOL_GearService()
	{
		m_Roles = new map<string, ref GOL_GearRoleDefinition>();
		m_EntityAssignments = new map<IEntity, ref GOL_GearAssignment>();
	}

	/**
	 * @brief Registers one role definition.
	 * @param role Role metadata to add/replace.
	 */
	void RegisterRole(GOL_GearRoleDefinition role)
	{
		if (!role)
			return;
		if (role.RoleKey.IsEmpty())
			return;

		m_Roles.Set(role.RoleKey, role);
	}

	/**
	 * @brief Registers baseline role catalog matching current framework conventions.
	 */
	void RegisterDefaultRoles()
	{
		RegisterRole(new GOL_GearRoleDefinition("sl", "Squad Leader", "GOL_Loadout_SL"));
		RegisterRole(new GOL_GearRoleDefinition("ftl", "Fireteam Leader", "GOL_Loadout_FTL"));
		RegisterRole(new GOL_GearRoleDefinition("r", "Rifleman", "GOL_Loadout_R"));
		RegisterRole(new GOL_GearRoleDefinition("g", "Grenadier", "GOL_Loadout_G"));
		RegisterRole(new GOL_GearRoleDefinition("ar", "Automatic Rifleman", "GOL_Loadout_AR"));
		RegisterRole(new GOL_GearRoleDefinition("sm", "Squad Medic", "GOL_Loadout_SM"));
		RegisterRole(new GOL_GearRoleDefinition("ag", "Assistant Gunner", "GOL_Loadout_AG"));
		RegisterRole(new GOL_GearRoleDefinition("crew", "Crewman", "GOL_Loadout_CREW"));
		RegisterRole(new GOL_GearRoleDefinition("p", "Pilot", "GOL_Loadout_PILOT"));
	}

	/**
	 * @brief Gets available role keys for player or AI context.
	 * @param forPlayers True to filter by player eligibility, false for AI.
	 */
	array<string> GetAvailableRoleKeys(bool forPlayers = true)
	{
		array<string> output = {};
		foreach (string key, GOL_GearRoleDefinition role : m_Roles)
		{
			if (!role)
				continue;
			if (forPlayers && !role.AllowPlayers)
				continue;
			if (!forPlayers && !role.AllowAI)
				continue;

			output.Insert(key);
		}
		return output;
	}

	/**
	 * @brief Applies a role assignment to an entity.
	 * @param entity Target entity.
	 * @param roleKey Role key to apply.
	 * @param factionKey Optional faction override.
	 * @return True when role exists and assignment succeeds.
	 */
	bool ApplyRoleToEntity(IEntity entity, string roleKey, string factionKey = "")
	{
		if (!entity)
			return false;
		if (!m_Roles.Contains(roleKey))
			return false;

		GOL_GearRoleDefinition role = m_Roles.Get(roleKey);
		if (!role)
			return false;

		// TODO: Replace this with native inventory/loadout API application.
		m_EntityAssignments.Set(entity, new GOL_GearAssignment(entity, roleKey, factionKey));
		return true;
	}

	/**
	 * @brief Entry point for automatic assignment on entity creation.
	 * @param entity Newly created entity.
	 * @param isPlayer True when player-controlled.
	 * @param defaultPlayerRole Role key for player default.
	 * @param defaultAIRole Role key for AI default.
	 * @param factionKey Optional faction key.
	 */
	void OnEntityCreated(IEntity entity, bool isPlayer, string defaultPlayerRole = "r", string defaultAIRole = "r", string factionKey = "")
	{
		if (!entity)
			return;

		string roleKey = defaultAIRole;
		if (isPlayer)
			roleKey = defaultPlayerRole;

		ApplyRoleToEntity(entity, roleKey, factionKey);
	}

	/**
	 * @brief Applies a player-selected role from gearbox UI.
	 * @return True when role exists and is player-allowed.
	 */
	bool SelectRoleFromGearbox(IEntity playerEntity, string requestedRole, string factionKey = "")
	{
		if (!playerEntity)
			return false;
		if (!m_Roles.Contains(requestedRole))
			return false;

		GOL_GearRoleDefinition role = m_Roles.Get(requestedRole);
		if (!role || !role.AllowPlayers)
			return false;

		return ApplyRoleToEntity(playerEntity, requestedRole, factionKey);
	}
}
