#pragma once

#include <string>

namespace godot
{
    struct CharacterData
    {
        std::string id;
        std::string family_name;
        std::string given_name;

        int birth_month=0;
        int birth_year=0;
        
        std::string location_id;

        int yubitsume_count=0;

        bool has_retired=false;
        bool is_alive=true;
    };
}