enum GOL_SettingType
{
	BOOL,
	INT,
	STRING
};

class GOL_SettingEntry
{
	string Name;
	GOL_SettingType Type;
	string StringValue;

	/**
	 * @brief Creates a typed settings entry.
	 * @param name Unique settings key.
	 * @param type Value type used for validation.
	 * @param value Serialized default/current value.
	 */
	void GOL_SettingEntry(string name, GOL_SettingType type, string value)
	{
		Name = name;
		Type = type;
		StringValue = value;
	}
}

class GOL_SettingsRegistry
{
	protected ref map<string, ref GOL_SettingEntry> m_Entries;

	void GOL_SettingsRegistry()
	{
		m_Entries = new map<string, ref GOL_SettingEntry>();
	}

	/** @brief Registers a boolean setting if missing. */
	void RegisterBool(string name, bool defaultValue)
	{
		RegisterInternal(name, GOL_SettingType.BOOL, defaultValue.ToString());
	}

	/** @brief Registers an integer setting if missing. */
	void RegisterInt(string name, int defaultValue)
	{
		RegisterInternal(name, GOL_SettingType.INT, defaultValue.ToString());
	}

	/** @brief Registers a string setting if missing. */
	void RegisterString(string name, string defaultValue)
	{
		RegisterInternal(name, GOL_SettingType.STRING, defaultValue);
	}

	/** @brief Sets a boolean setting value. */
	bool SetBool(string name, bool value)
	{
		return SetInternal(name, GOL_SettingType.BOOL, value.ToString());
	}

	/** @brief Sets an integer setting value. */
	bool SetInt(string name, int value)
	{
		return SetInternal(name, GOL_SettingType.INT, value.ToString());
	}

	/** @brief Sets a string setting value. */
	bool SetString(string name, string value)
	{
		return SetInternal(name, GOL_SettingType.STRING, value);
	}

	/**
	 * @brief Reads a boolean setting.
	 * @param name Settings key.
	 * @param fallback Returned when key/type is invalid.
	 */
	bool GetBool(string name, bool fallback = false)
	{
		GOL_SettingEntry entry = m_Entries.Get(name);
		if (!entry || entry.Type != GOL_SettingType.BOOL)
			return fallback;

		return (entry.StringValue == "true");
	}

	/**
	 * @brief Reads an integer setting.
	 * @param name Settings key.
	 * @param fallback Returned when key/type is invalid.
	 */
	int GetInt(string name, int fallback = 0)
	{
		GOL_SettingEntry entry = m_Entries.Get(name);
		if (!entry || entry.Type != GOL_SettingType.INT)
			return fallback;

		return entry.StringValue.ToInt();
	}

	/**
	 * @brief Reads a string setting.
	 * @param name Settings key.
	 * @param fallback Returned when key/type is invalid.
	 */
	string GetString(string name, string fallback = "")
	{
		GOL_SettingEntry entry = m_Entries.Get(name);
		if (!entry || entry.Type != GOL_SettingType.STRING)
			return fallback;

		return entry.StringValue;
	}

	/**
	 * @brief Internal setting registration with type check metadata.
	 */
	protected void RegisterInternal(string name, GOL_SettingType type, string value)
	{
		if (name.IsEmpty())
			return;

		if (m_Entries.Contains(name))
			return;

		m_Entries.Insert(name, new GOL_SettingEntry(name, type, value));
	}

	/**
	 * @brief Internal typed setter used by public SetX wrappers.
	 */
	protected bool SetInternal(string name, GOL_SettingType type, string value)
	{
		if (!m_Entries.Contains(name))
			return false;

		GOL_SettingEntry entry = m_Entries.Get(name);
		if (!entry || entry.Type != type)
			return false;

		entry.StringValue = value;
		return true;
	}
}
