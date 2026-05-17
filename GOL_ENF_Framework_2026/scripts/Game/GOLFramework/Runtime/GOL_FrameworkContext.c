class GOL_FrameworkContext
{
	ref GOL_FrameworkEventBus EventBus;
	ref GOL_SettingsRegistry Settings;
	ref GOL_ReplicatedStateStore ReplicatedState;
	ref GOL_GearService Gear;
	ref GOL_AISpawnService AISpawns;
	ref GOL_MHQService MHQ;

	/**
	 * @brief Creates all framework singleton-style services.
	 */
	void GOL_FrameworkContext()
	{
		EventBus = new GOL_FrameworkEventBus();
		Settings = new GOL_SettingsRegistry();
		ReplicatedState = new GOL_ReplicatedStateStore();
		Gear = new GOL_GearService();
		AISpawns = new GOL_AISpawnService();
		MHQ = new GOL_MHQService();
	}
}
