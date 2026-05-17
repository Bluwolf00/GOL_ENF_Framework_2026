class GOL_CoreModule : GOL_FrameworkModule
{
	/** @inheritdoc */
	override string GetModuleName()
	{
		return "Core";
	}

	/** @inheritdoc */
	override void OnRegister(GOL_FrameworkContext context)
	{
		context.Settings.RegisterString("framework.version", "0.1.0-alpha");
		context.Settings.RegisterBool("framework.devBuild", false);
	}

	/** @inheritdoc */
	override void OnInitialize(GOL_FrameworkContext context)
	{
		context.ReplicatedState.SetString("core.machineRole", "server");
	}
}
