#pragma once

#include <vector>
#include "json.hpp"

using json = nlohmann::json;

struct HotKey
{
	std::vector<int> keys; // Список клавиш для комбинации
};


class Config
{
public:
	bool Load(const std::string& path);
	bool Save(const std::string& path);

	float zoom1_5x;
	float zoom2_0x;
	float zoom3_0x;
	float zoom4_0x;

};