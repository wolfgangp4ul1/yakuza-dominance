#include "scenario_loader.hpp"

#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/json.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <cmath>
#include <limits>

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

        if
        (
            !data.has("id") ||
            !data.has("name") ||
            !data.has("starting_year") ||
            !data.has("starting_month") ||
            !data.has("city_name") ||
            !data.has("district_name") ||
            !data.has("description")
        )
        {
            UtilityFunctions::printerr("Scenario JSON is missing required fields: ",file_path);
            return scenario;
        }

        if
        (
            data["id"].get_type()!=Variant::STRING ||
            data["name"].get_type()!=Variant::STRING ||
            data["starting_year"].get_type()!=Variant::FLOAT ||
            data["starting_month"].get_type()!=Variant::FLOAT ||
            data["city_name"].get_type()!=Variant::STRING ||
            data["district_name"].get_type()!=Variant::STRING ||
            data["description"].get_type()!=Variant::STRING
        )
        {
            UtilityFunctions::printerr("Scenario JSON contains fields with invalid types: ",file_path);
            return scenario;
        }

        double starting_year_value=double(data["starting_year"]);
        double starting_month_value=double(data["starting_month"]);

        if
        (
            String(data["id"]).is_empty() ||
            String(data["name"]).is_empty() ||

            !std::isfinite(starting_year_value) ||
            std::floor(starting_year_value)!=starting_year_value ||
            starting_year_value<1 ||
            starting_year_value>std::numeric_limits<int>::max() ||

            !std::isfinite(starting_month_value) ||
            std::floor(starting_month_value)!=starting_month_value ||
            starting_month_value<1 ||
            starting_month_value>12 ||

            String(data["city_name"]).is_empty() ||
            String(data["district_name"]).is_empty()
        )
        {
            UtilityFunctions::printerr("Scenario JSON contains invalid values: ",file_path);
            return scenario;
        }

        scenario.id=String(data["id"]).utf8().get_data();
        scenario.name=String(data["name"]).utf8().get_data();
        scenario.starting_year=static_cast<int>(data["starting_year"]);
        scenario.starting_month=static_cast<int>(data["starting_month"]);
        scenario.city_name=String(data["city_name"]).utf8().get_data();
        scenario.district_name=String(data["district_name"]).utf8().get_data();
        scenario.description=String(data["description"]).utf8().get_data();

        return scenario;
    }
}