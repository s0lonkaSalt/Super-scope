
#include "config.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

bool Config::Load(const std::string& path)
{
	std::ifstream file(path);
	if (!file.is_open()) {
		return false;
	}

	json j;
	file >> j;

	std::string zoom = "zoom";
	std::string hotkeys = "hotkeys";

	zoom1_5x = j[zoom]["1_5x"].get<float>();
	zoom2_0x = j[zoom]["2_0x"].get<float>();
	zoom3_0x = j[zoom]["3_0x"].get<float>();
	zoom4_0x = j[zoom]["4_0x"].get<float>();

	Htoggle.keys = j[hotkeys]["toggle"].get<std::vector<int>>();
	Huse.keys = j[hotkeys]["use"].get<std::vector<int>>();
	Hzoom1_5x.keys = j[hotkeys]["zoom1_5"].get<std::vector<int>>();
	Hzoom2_0x.keys = j[hotkeys]["zoom2_0"].get<std::vector<int>>();
	Hzoom3_0x.keys = j[hotkeys]["zoom3_0"].get<std::vector<int>>();
	Hzoom4_0x.keys = j[hotkeys]["zoom4_0"].get<std::vector<int>>();
	Hexit.keys = j[hotkeys]["exit"].get<std::vector<int>>();

	return true;
}


bool Config::Save(const std::string& path) 
{
	json j;

	std::string zoom = "zoom";
	std::string hotkeys = "hotkeys";

	j[zoom]["1_5x"] = zoom1_5x;
	j[zoom]["2_0x"] = zoom2_0x;
	j[zoom]["3_0x"] = zoom3_0x;
	j[zoom]["4_0x"] = zoom4_0x;

	j[hotkeys]["toggle"] = Htoggle.keys;
	j[hotkeys]["use"] = Huse.keys;
	j[hotkeys]["zoom1_5"] = Hzoom1_5x.keys;
	j[hotkeys]["zoom2_0"] = Hzoom2_0x.keys;
	j[hotkeys]["zoom3_0"] = Hzoom3_0x.keys;
	j[hotkeys]["zoom4_0"] = Hzoom4_0x.keys;
	j[hotkeys]["exit"] = Hexit.keys;

	std::ofstream file(path); 
	if (!file.is_open()) {
		return false;
	}

	file << j.dump(4);

	return true;
}