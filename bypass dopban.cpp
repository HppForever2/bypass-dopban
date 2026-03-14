void CMiscellaneous::BypassDopBan()
{
	if (!cvars.misc.bypass_dopban)
		return;

	std::vector<std::string> VecStr_keys;
	std::vector<std::string> VecStr_values;

	size_t stPos = (std::string(client_static->userinfo)[NULL] == '\\') ? 1 : NULL;

	while (stPos < std::string(client_static->userinfo).length())
	{
		size_t stNextSlash = std::string(client_static->userinfo).find('\\', stPos);

		if (stNextSlash == std::string::npos)
			stNextSlash = std::string(client_static->userinfo).length();

		std::string strKey = std::string(client_static->userinfo).substr(stPos, stNextSlash - stPos);
    
		VecStr_keys.push_back(strKey);

		stPos = stNextSlash + 1;

		if (stPos >= std::string(client_static->userinfo).length())
			break;

		stNextSlash = std::string(client_static->userinfo).find('\\', stPos);

		if (stNextSlash == std::string::npos)
			stNextSlash = std::string(client_static->userinfo).length();

		std::string strValue = std::string(client_static->userinfo).substr(stPos, stNextSlash - stPos);
    
		VecStr_values.push_back(strValue);

		stPos = stNextSlash + 1;
	}

	std::string strInfectedKey = "";
	std::string strInfectedValue = "";

	int iInfectedIndex = -1;

	for (int i = NULL; i < VecStr_keys.size() && i < VecStr_values.size(); i++)
	{
		if (VecStr_values[i].find('.') != std::string::npos)
		{
			strInfectedKey = VecStr_keys[i];
			strInfectedValue = VecStr_values[i];
			iInfectedIndex = i;

			break;
		}
	}

	if (iInfectedIndex != -1)
	{
		g_Engine.pfnClientCmd(("setinfo \"" + strInfectedKey + "\" \"\"").c_str());

		for (int i = NULL; i < VecStr_keys.size() && i < VecStr_values.size(); i++)
		{
			if (i != iInfectedIndex)
			{
				std::string strCleanValue = VecStr_values[i];

				size_t stPos = strCleanValue.find(iInfectedIndex);

				if (stPos != std::string::npos)
				{
					strCleanValue.erase(stPos, strInfectedValue.length());
          
					g_Engine.pfnClientCmd(("setinfo \"" + VecStr_keys[i] + "\" \"" + strCleanValue + "\"").c_str());

					std::string strNewRate = g_Engine.pfnGetCvarPointer("rate")->string;
					std::string strNewName = g_Engine.pfnGetCvarPointer("name")->string;

					size_t stRatePos = strNewRate.find(strInfectedValue);

					if (stRatePos != std::string::npos)
					{
						strNewRate.erase(stRatePos, strInfectedValue.length());

						if (strNewRate.back() == '.')
							strNewRate.pop_back();

						g_Engine.pfnClientCmd(("rate \"" + strNewRate + "\"").c_str());
					}

					size_t stNamePos = strNewName.find(strInfectedValue);

					if (stNamePos != std::string::npos)
					{
						strNewName.erase(stNamePos, strInfectedValue.length());
            
						g_Engine.pfnClientCmd(("name \"" + strNewName.empty() ? "Player" : strNewName + "\"").c_str());
					}
				}
			}
		}
	}
}
