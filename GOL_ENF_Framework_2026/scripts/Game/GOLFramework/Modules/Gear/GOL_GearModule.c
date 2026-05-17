class GOL_GearModule : GOL_FrameworkModule
{
	/** @inheritdoc */
	override string GetModuleName()
	{
		return "Gear";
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
		context.Settings.RegisterString("gear.defaultBluforFaction", "NATO-W");
		context.Settings.RegisterString("gear.defaultOpforFaction", "CSAT-W");
		context.Settings.RegisterString("gear.defaultPlayerRole", "r");
		context.Settings.RegisterString("gear.defaultAIRole", "r");
		context.Settings.RegisterBool("gear.enableGearbox", true);
		context.Settings.RegisterBool("gear.staminaEnabled", true);
	}

	/** @inheritdoc */
	override void OnInitialize(GOL_FrameworkContext context)
	{
		context.Gear.RegisterDefaultRoles();
		context.ReplicatedState.SetString("gear.state", "initialized");
	}
}
