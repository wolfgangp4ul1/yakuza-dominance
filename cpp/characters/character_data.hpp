#pragma once

#include <string>

namespace godot
{
    struct CharacterPersonality
    {
        bool brave=false;
        bool cowardly=false;
        bool ambitious=false;
        bool loyal=false;
        bool stubborn=false;
        bool greedy=false;
        bool aggressive=false;
        bool cautious=false;
    };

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
        bool intimidating=false;
        bool agile=false;
    };

    struct CharacterData
    {
        CharacterPersonality personality;
        CharacterSkills skills;
        CharacterAttributes attributes;

        CharacterSkills get_effective_skills() const
        {
            CharacterSkills effective_skills = skills;

            if(attributes.analytical)
            {
                effective_skills.intelligence+=10;
            }
            if(attributes.methodical)
            {
                effective_skills.organization+=10;
            }
            if(attributes.decisive)
            {
                effective_skills.management+=10;
            }
            if(attributes.charismatic)
            {
                effective_skills.charisma+=10;
            }
            if(attributes.intimidating)
            {
                effective_skills.intimidation+=10;
            }
            if(attributes.agile)
            {
                effective_skills.combat+=10;
            }
            
            return effective_skills;
        }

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