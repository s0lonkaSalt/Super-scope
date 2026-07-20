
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

	zoom1_5x = j["zoom"]["zoom1_5x"].get<float>();
	zoom2_0x = j["zoom"]["zoom2_0x"].get<float>();
	zoom3_0x = j["zoom"]["zoom3_0x"].get<float>();
	zoom4_0x = j["zoom"]["zoom4_0x"].get<float>();

	return true;
}
bool Config::Save(const std::string& path) 
{
	json j;

	std::string head = "zoom";

	j[head]["zoom1_5x"] = zoom1_5x;
	j[head]["zoom2_0x"] = zoom2_0x;
	j[head]["zoom3_0x"] = zoom3_0x;
	j[head]["zoom4_0x"] = zoom4_0x;

	std::ofstream file(path); 
	if (!file.is_open()) {
		return false;
	}

	file << j.dump(4); // Записываем JSON в файл с отступами для читаемости
	file.close();

	return true;
}