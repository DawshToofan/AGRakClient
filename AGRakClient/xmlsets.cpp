#include "main.h"
#include <string>

stSettings settings {};
TiXmlDocument xmlSettings;

int LoadSettings()
{
	settings.iClassID = 19;
	settings.iUpdateStats = 1;
	strcpy(settings.server.szAddr, "127.0.0.1");
	settings.server.iPort = 7777;

	if (!settings.haveParentProcess)
	{
		// load xml
		if (!xmlSettings.LoadFile("AGRakClient.xml"))
		{
			std::string error = "Failed to load the config file.\n\nError Description:\n";
			error += xmlSettings.ErrorDesc();
			MessageBox(NULL, error.c_str(), "Error", MB_ICONERROR);
			ExitProcess(0);
		}

		TiXmlElement* settingsElement = xmlSettings.FirstChildElement("settings");
		if (settingsElement)
		{
			int consoleMode = 0;
			settingsElement->QueryIntAttribute("consoleMode", &consoleMode);
			if (consoleMode) settings.isConsole = true;
		}

		// optional: <server address="..." port="7777" />
		TiXmlElement* serverElement = xmlSettings.FirstChildElement("server");
		if (serverElement)
		{
			const char* addr = serverElement->Attribute("address");
			if (addr) strncpy_s(settings.server.szAddr, addr, _TRUNCATE);
			serverElement->QueryIntAttribute("port", &settings.server.iPort);
		}

		TiXmlElement* userElement = xmlSettings.FirstChildElement("user");
		if (userElement)
		{
			const char* name = userElement->Attribute("username");
			const char* pass = userElement->Attribute("password");
			if (name && *name && pass)
			{
				settings.bHaveUser = true;
				strncpy_s(settings.userName, name, _TRUNCATE);
				strncpy_s(settings.userPassword, pass, _TRUNCATE);
			}
		}

		xmlSettings.Clear();
		if (!settings.bHaveUser)
		{
			MessageBox(NULL, "Failed to load users info", "Error", MB_ICONERROR);
			ExitProcess(0);
		}
	}
	return 1;
}
