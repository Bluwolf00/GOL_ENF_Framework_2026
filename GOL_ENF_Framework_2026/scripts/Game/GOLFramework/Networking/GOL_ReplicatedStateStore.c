class GOL_ReplicatedStateStore
{
	protected ref map<string, string> m_State;

	/** @brief Creates the in-memory shared state dictionary. */
	void GOL_ReplicatedStateStore()
	{
		m_State = new map<string, string>();
	}

	/**
	 * @brief Writes a raw string value into shared state.
	 * @param key State key.
	 * @param value Serialized value.
	 */
	void SetString(string key, string value)
	{
		if (key.IsEmpty())
			return;

		m_State.Set(key, value);
	}

	/** @brief Writes a boolean as serialized text. */
	void SetBool(string key, bool value)
	{
		SetString(key, value.ToString());
	}

	/** @brief Writes an integer as serialized text. */
	void SetInt(string key, int value)
	{
		SetString(key, value.ToString());
	}

	/** @brief Reads a string value from shared state. */
	string GetString(string key, string fallback = "")
	{
		if (!m_State.Contains(key))
			return fallback;

		return m_State.Get(key);
	}

	/** @brief Reads a boolean value from shared state. */
	bool GetBool(string key, bool fallback = false)
	{
		if (!m_State.Contains(key))
			return fallback;

		return m_State.Get(key) == "true";
	}

	/** @brief Reads an integer value from shared state. */
	int GetInt(string key, int fallback = 0)
	{
		if (!m_State.Contains(key))
			return fallback;

		return m_State.Get(key).ToInt();
	}
}
