class GOL_ModuleManifest
{
	protected ref map<string, ref GOL_FrameworkModule> m_Modules;

	/** @brief Initializes module registry storage. */
	void GOL_ModuleManifest()
	{
		m_Modules = new map<string, ref GOL_FrameworkModule>();
	}

	/**
	 * @brief Adds a module to the manifest.
	 * @param module Module instance to register.
	 * @return True if registration succeeded.
	 */
	bool Register(GOL_FrameworkModule module)
	{
		if (!module)
			return false;

		string moduleName = module.GetModuleName();
		if (moduleName.IsEmpty() || m_Modules.Contains(moduleName))
			return false;

		m_Modules.Insert(moduleName, module);
		return true;
	}

	/**
	 * @brief Resolves module startup order based on dependencies.
	 * @return Ordered list used by bootstrap lifecycle execution.
	 */
	array<ref GOL_FrameworkModule> ResolveStartOrder()
	{
		array<ref GOL_FrameworkModule> sortedModules = {};
		array<string> resolvedNames = {};
		array<string> pending = {};

		foreach (string moduleName, GOL_FrameworkModule module : m_Modules)
		{
			pending.Insert(moduleName);
		}

		while (pending.Count() > 0)
		{
			bool progressMade = false;
			for (int i = pending.Count() - 1; i >= 0; i--)
			{
				string pendingName = pending[i];
				GOL_FrameworkModule pendingModule = m_Modules.Get(pendingName);
				if (!HasAllDependenciesResolved(pendingModule, resolvedNames))
					continue;

				sortedModules.Insert(pendingModule);
				resolvedNames.Insert(pendingName);
				pending.RemoveOrdered(i);
				progressMade = true;
			}

			if (progressMade)
				continue;

			// Fallback to keep startup moving in development builds.
			string unresolvedName = pending[0];
			sortedModules.Insert(m_Modules.Get(unresolvedName));
			resolvedNames.Insert(unresolvedName);
			pending.RemoveOrdered(0);
		}

		return sortedModules;
	}

	/**
	 * @brief Checks whether all dependencies for a module are already resolved.
	 */
	protected bool HasAllDependenciesResolved(GOL_FrameworkModule module, array<string> resolvedNames)
	{
		if (!module)
			return true;

		array<string> deps = module.GetDependencies();
		foreach (string dependency : deps)
		{
			if (!m_Modules.Contains(dependency))
				return false;
			if (resolvedNames.Find(dependency) == -1)
				return false;
		}

		return true;
	}
}
