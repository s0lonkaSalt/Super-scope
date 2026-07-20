#pragma once

#include <vector>
#include "json.hpp"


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

	HotKey Htoggle;
	HotKey Huse;
	HotKey Hzoom1_5x;
	HotKey Hzoom2_0x;
	HotKey Hzoom3_0x;
	HotKey Hzoom4_0x;
	HotKey Hexit;

};