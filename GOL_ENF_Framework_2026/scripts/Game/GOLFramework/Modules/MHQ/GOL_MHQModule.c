class GOL_MHQModule : GOL_FrameworkModule
{
	/** @inheritdoc */
	override string GetModuleName()
	{
		return "MHQ";
	}

	/** @inheritdoc */
	override array<string> GetDependencies()
	{
		array<string> deps = {};
		deps.Insert("Core");
		deps.Insert("Common");
		return deps;
	}

	/** @inheritdoc */
	override void OnRegister(GOL_FrameworkContext context)
	{
		context.Settings.RegisterInt("mhq.respawnDelaySeconds", 120);
		context.Settings.RegisterInt("mhq.safeZoneMeters", 50);
		context.Settings.RegisterBool("mhq.allowActivate", true);
		context.Settings.RegisterBool("mhq.allowAssemble", true);
	}

	/** @inheritdoc */
	override void OnInitialize(GOL_FrameworkContext context)
	{
		context.ReplicatedState.SetString("mhq.state", "inactive");
		context.ReplicatedState.SetBool("mhq.assembled", false);
		context.ReplicatedState.SetBool("mhq.active", false);
	}
}
