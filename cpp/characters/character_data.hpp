#pragma once

#include <string>

namespace godot
{
    struct CharacterSkills
    {
        int intelligence=0; // Advisory positions, strategic decisions, analysis and other intellectual work.
        int organization=0; // Running a family, commanding subordinates and maintaining organizational structure.
        int management=0; // Managing businesses, finances and commercial operations.
        int charisma=0; // Diplomacy, recruitment, negotiation and building relationships.
        int intimidation=0; // Collecting protection money, coercion and enforcing demands
        int combat=0; // Physical confrontations
    };

    struct CharacterAttributes
    {
        bool analytical=false;
        bool methodical=false;
        bool decisive=false;
        bool charismatic=false;
        bool intimdiating=false;
        bool agile=false;
    };

    struct CharacterData
    {
        CharacterSkills skills;
        CharacterAttributes attributes;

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