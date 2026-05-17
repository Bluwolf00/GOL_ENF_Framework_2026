class GOL_FrameworkBootstrap
{
	protected ref GOL_FrameworkContext m_Context;
	protected ref GOL_ModuleManifest m_Manifest;
	protected ref array<ref GOL_FrameworkModule> m_StartOrder;
	protected bool m_Bootstrapped;

	/** @brief Initializes bootstrap internals and shared context. */
	void GOL_FrameworkBootstrap()
	{
		m_Context = new GOL_FrameworkContext();
		m_Manifest = new GOL_ModuleManifest();
		m_StartOrder = {};
		m_Bootstrapped = false;
	}

	/**
	 * @brief Executes framework startup once.
	 * Registration -> initialization -> lifecycle events -> module start.
	 */
	void Bootstrap()
	{
		if (m_Bootstrapped)
			return;

		RegisterModules();
		m_StartOrder = m_Manifest.ResolveStartOrder();

		foreach (GOL_FrameworkModule module : m_StartOrder)
			module.OnRegister(m_Context);

		foreach (GOL_FrameworkModule moduleInit : m_StartOrder)
			moduleInit.OnInitialize(m_Context);

		EmitCoreLifecycleEvents();

		foreach (GOL_FrameworkModule moduleStart : m_StartOrder)
			moduleStart.OnStart(m_Context);

		m_Bootstrapped = true;
	}

	/**
	 * @brief Gets the initialized framework context.
	 */
	GOL_FrameworkContext GetContext()
	{
		return m_Context;
	}

	/**
	 * @brief Registers the active module set for Phase 1 scope.
	 */
	protected void RegisterModules()
	{
		m_Manifest.Register(new GOL_CoreModule());
		m_Manifest.Register(new GOL_CommonModule());
		m_Manifest.Register(new GOL_GearModule());
		m_Manifest.Register(new GOL_MHQModule());
	}

	/**
	 * @brief Emits core lifecycle events to match SQF-style readiness flow.
	 */
	protected void EmitCoreLifecycleEvents()
	{
		m_Context.EventBus.Emit(new GOL_FrameworkEvent(GOL_FrameworkEventType.MAP_LOADED, "mapLoaded"));
		m_Context.EventBus.Emit(new GOL_FrameworkEvent(GOL_FrameworkEventType.MISSION_LOADED, "missionLoaded"));
		m_Context.EventBus.Emit(new GOL_FrameworkEvent(GOL_FrameworkEventType.MISSION_STARTED, "missionStarted"));
		m_Context.EventBus.Emit(new GOL_FrameworkEvent(GOL_FrameworkEventType.SERVER_READY, "serverReady"));
		m_Context.EventBus.Emit(new GOL_FrameworkEvent(GOL_FrameworkEventType.PLAYER_READY, "playerReady"));
	}
}
