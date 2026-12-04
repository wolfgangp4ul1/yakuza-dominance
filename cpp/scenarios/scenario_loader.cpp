#include "scenario_loader.hpp"

#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/json.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace godot
{
    ScenarioData ScenarioLoader::load_scenario(const String& file_path)
    {
        ScenarioData scenario;

        Ref<FileAccess> file=FileAccess::open(
            file_path,
            FileAccess::READ
        );

        if(file.is_null())
        {
            UtilityFunctions::printerr("Failed to open scenario file: ", file_path);
            return scenario;
        }

        String json_text=file->get_as_text();

        Variant parsed_data=JSON::parse_string(json_text);

        if(parsed_data.get_type()!=Variant::DICTIONARY)
        {
            UtilityFunctions::printerr("Invalid scenario JSON: ",file_path);
            return scenario;
        }

        Dictionary data=parsed_data;

        scenario.id=String(data["id"]).utf8().get_data();
        scenario.name=String(data["name"]).utf8().get_data();
        scenario.starting_year=int(data["starting_year"]);
        scenario.starting_month=int(data["starting_month"]);
        scenario.city_name=String(data["city_name"]).utf8().get_data();
        scenario.district_name=String(data["district_name"]).utf8().get_data();
        scenario.description=String(data["description"]).utf8().get_data();

        return scenario;
    }
}