// Listener base class.
// Extend this and override OnFrameworkEvent to react to framework signals.
class GOL_FrameworkEventListener
{
	/**
	 * @brief Callback invoked when a subscribed framework event is emitted.
	 * @param eventData Emitted event payload.
	 */
	void OnFrameworkEvent(GOL_FrameworkEvent eventData)
	{
	}
}

// Simple typed event bus used by modules and services.
// Events are grouped by GOL_FrameworkEventType for fast fan-out.
class GOL_FrameworkEventBus
{
	// Key: GOL_FrameworkEventType cast to int
	// Value: listeners interested in that event type
	protected ref map<int, ref array<ref GOL_FrameworkEventListener>> m_Listeners;

	void GOL_FrameworkEventBus()
	{
		m_Listeners = new map<int, ref array<ref GOL_FrameworkEventListener>>();
	}

	/**
	 * @brief Subscribes a listener to a framework event type.
	 * @param eventType Event type to subscribe to.
	 * @param listener Listener instance that will receive callbacks.
	 */
	void Subscribe(GOL_FrameworkEventType eventType, GOL_FrameworkEventListener listener)
	{
		if (!listener)
			return;

		int key = eventType;
		if (!m_Listeners.Contains(key))
			m_Listeners.Insert(key, new array<ref GOL_FrameworkEventListener>());

		array<ref GOL_FrameworkEventListener> listeners = m_Listeners.Get(key);
		if (listeners.Find(listener) == -1)
			listeners.Insert(listener);
	}

	/**
	 * @brief Unsubscribes a listener from a framework event type.
	 * @param eventType Event type to unsubscribe from.
	 * @param listener Listener instance to remove.
	 */
	void Unsubscribe(GOL_FrameworkEventType eventType, GOL_FrameworkEventListener listener)
	{
		int key = eventType;
		if (!m_Listeners.Contains(key))
			return;

		array<ref GOL_FrameworkEventListener> listeners = m_Listeners.Get(key);
		int index = listeners.Find(listener);
		if (index != -1)
			listeners.Remove(index);
	}

	/**
	 * @brief Emits an event to all listeners subscribed to the event type.
	 * @param eventData Event instance to dispatch.
	 */
	void Emit(GOL_FrameworkEvent eventData)
	{
		if (!eventData)
			return;

		int key = eventData.Type;
		if (!m_Listeners.Contains(key))
			return;

		array<ref GOL_FrameworkEventListener> listeners = m_Listeners.Get(key);
		foreach (GOL_FrameworkEventListener listener : listeners)
		{
			if (listener)
				listener.OnFrameworkEvent(eventData);
		}
	}
}
