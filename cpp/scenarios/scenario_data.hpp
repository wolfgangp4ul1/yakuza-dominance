#pragma once

#include <string>

namespace godot
{
    struct ScenarioData
    {
        std::string id;
        std::string name;

        int starting_year=0;
        int starting_month=0;

        std::string city_name;
        std::string district_name;
        std::string description;
    };
}