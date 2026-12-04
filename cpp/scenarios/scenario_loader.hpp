#pragma once

#include "scenario_data.hpp"

#include <godot_cpp/variant/string.hpp>

namespace godot
{
    class ScenarioLoader
    {
        public:
            ScenarioData load_scenario(const String& file_path);
    };
}