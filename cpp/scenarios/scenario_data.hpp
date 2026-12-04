#pragma once

#include <string>

namespace godot
{
    struct ScenarioData
    {
        std::string id;
        std::string name;

        int starting_year;
        int starting_month;

        std::string city_name;
        std::string district_name;
        std::string description;
    };
}