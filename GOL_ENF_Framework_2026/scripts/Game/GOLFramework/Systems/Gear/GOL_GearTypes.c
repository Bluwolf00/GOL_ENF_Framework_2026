class GOL_GearRoleDefinition
{
	string RoleKey;
	string DisplayName;
	string LoadoutTemplate;
	bool AllowPlayers;
	bool AllowAI;

	/**
	 * @brief Defines one role entry available to gear assignment logic.
	 * @param roleKey Stable short key used by scripts/UI.
	 * @param displayName Friendly role title for UI display.
	 * @param loadoutTemplate Identifier/prefab used by loadout application.
	 * @param allowPlayers True when visible in player gearbox.
	 * @param allowAI True when available for AI assignment.
	 */
	void GOL_GearRoleDefinition(string roleKey, string displayName, string loadoutTemplate, bool allowPlayers = true, bool allowAI = true)
	{
		RoleKey = roleKey;
		DisplayName = displayName;
		LoadoutTemplate = loadoutTemplate;
		AllowPlayers = allowPlayers;
		AllowAI = allowAI;
	}
}

class GOL_GearAssignment
{
	IEntity Entity;
	string RoleKey;
	string FactionKey;

	/**
	 * @brief Stores effective role/faction assignment for an entity.
	 */
	void GOL_GearAssignment(IEntity entity, string roleKey, string factionKey)
	{
		Entity = entity;
		RoleKey = roleKey;
		FactionKey = factionKey;
	}
}
