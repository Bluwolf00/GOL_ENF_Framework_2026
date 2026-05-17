class GOL_FrameworkEntrypoint
{
	protected static ref GOL_FrameworkBootstrap s_Bootstrap;

	/**
	 * @brief Starts the framework bootstrap.
	 */
	static void StartFramework()
	{
		if (!s_Bootstrap)
			s_Bootstrap = new GOL_FrameworkBootstrap();

		s_Bootstrap.Bootstrap();
	}

	/**
	 * @brief Starts framework and tags runtime with a scenario identifier.
	 * @param scenarioId Scenario-specific id/name for diagnostics and state tracking.
	 */
	static void StartFrameworkForScenario(string scenarioId)
	{
		StartFramework();
		GOL_FrameworkContext context = GetContext();
		if (context)
			context.ReplicatedState.SetString("runtime.scenarioId", scenarioId);
	}

	/**
	 * @brief Returns initialized context when available.
	 */
	static GOL_FrameworkContext GetContext()
	{
		if (!s_Bootstrap)
			return null;

		return s_Bootstrap.GetContext();
	}
}
