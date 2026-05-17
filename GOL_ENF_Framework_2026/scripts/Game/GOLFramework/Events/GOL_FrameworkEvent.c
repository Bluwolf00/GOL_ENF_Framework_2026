// Framework lifecycle and custom event identifiers.
// These mirror the high-level SQF readiness events so modules can be ported incrementally.
enum GOL_FrameworkEventType
{
	MAP_LOADED,
	MISSION_LOADED,
	MISSION_STARTED,
	SERVER_READY,
	PLAYER_READY,
	CUSTOM
};

class GOL_FrameworkEvent
{
	// Type is used for fast routing in GOL_FrameworkEventBus.
	GOL_FrameworkEventType Type;
	// Name is a human-readable label, useful for debugging/logging.
	string Name;
	// Payload map for lightweight string-based metadata.
	ref map<string, string> Data;

	/**
	 * @brief Creates a framework event.
	 * @param type Event routing type used by the event bus.
	 * @param name Optional human-readable event name for debugging.
	 */
	void GOL_FrameworkEvent(GOL_FrameworkEventType type, string name = "")
	{
		Type = type;
		Name = name;
		Data = new map<string, string>();
	}
}
