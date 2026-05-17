class GOL_ScenarioRuntime
{
	static bool s_Started;
	static string s_ScenarioId;

	/**
	 * @brief Boots framework once and binds a scenario identifier.
	 * @param scenarioId Arbitrary scenario name/id chosen by the mission author.
	 */
	static void BootstrapForScenario(string scenarioId)
	{
		if (!s_Started)
		{
			GOL_FrameworkEntrypoint.StartFramework();
			s_Started = true;
		}

		s_ScenarioId = scenarioId;
		GOL_FrameworkContext context = GOL_FrameworkEntrypoint.GetContext();
		if (context)
			context.ReplicatedState.SetString("runtime.scenarioId", scenarioId);
	}

	/**
	 * @brief Returns the most recently registered scenario id.
	 */
	static string GetScenarioId()
	{
		return s_ScenarioId;
	}
}
