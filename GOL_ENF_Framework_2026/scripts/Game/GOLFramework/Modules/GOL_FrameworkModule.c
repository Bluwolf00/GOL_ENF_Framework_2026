class GOL_FrameworkContext;

// Base module contract.
// Each framework feature module should override lifecycle methods as needed.
class GOL_FrameworkModule
{
	/**
	 * @brief Returns unique module name used by dependency resolution.
	 */
	string GetModuleName()
	{
		return "Unnamed";
	}

	/**
	 * @brief Returns module dependency names that must initialize first.
	 */
	array<string> GetDependencies()
	{
		array<string> deps = {};
		return deps;
	}

	/**
	 * @brief Called during bootstrap registration phase.
	 * @param context Shared framework context and service container.
	 */
	void OnRegister(GOL_FrameworkContext context)
	{
	}

	/**
	 * @brief Called after all modules have registered.
	 * @param context Shared framework context and service container.
	 */
	void OnInitialize(GOL_FrameworkContext context)
	{
	}

	/**
	 * @brief Called after core lifecycle events are emitted.
	 * @param context Shared framework context and service container.
	 */
	void OnStart(GOL_FrameworkContext context)
	{
	}
}
