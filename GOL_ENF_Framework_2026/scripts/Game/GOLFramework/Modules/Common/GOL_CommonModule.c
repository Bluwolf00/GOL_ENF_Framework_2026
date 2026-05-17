class GOL_CommonModule : GOL_FrameworkModule
{
	/** @inheritdoc */
	override string GetModuleName()
	{
		return "Common";
	}

	/** @inheritdoc */
	override array<string> GetDependencies()
	{
		array<string> deps = {};
		deps.Insert("Core");
		return deps;
	}

	/** @inheritdoc */
	override void OnRegister(GOL_FrameworkContext context)
	{
		context.Settings.RegisterBool("common.spawnQueueEnabled", true);
		context.Settings.RegisterBool("common.aiSnapshotEnabled", true);
		context.Settings.RegisterString("common.aiDefaultPrefab", "AI_DefaultPrefab");
	}

	/** @inheritdoc */
	override void OnInitialize(GOL_FrameworkContext context)
	{
		context.ReplicatedState.SetBool("common.spawnActive", false);
		context.ReplicatedState.SetString("common.aiSnapshotState", "ready");
	}
}
