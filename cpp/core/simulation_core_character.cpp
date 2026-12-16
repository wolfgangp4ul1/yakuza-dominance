#include "simulation_core.hpp"

namespace godot
{
    bool SimulationCore::create_character
    (
        const String & id,
        const String & family_name,
        const String & given_name,
        int birth_month,
        int birth_year,
        const String& location_id
    )
    {
        if
        (
            birth_month<1 ||
            birth_month>12 ||
            birth_year<1
        )
        {
            return false;
        }

        CharacterData character;

        character.id= id.utf8().get_data();
        character.family_name=family_name.utf8().get_data();
        character.given_name=given_name.utf8().get_data();
        
        character.birth_month=birth_month;
        character.birth_year=birth_year;

        character.location_id=location_id.utf8().get_data();

        return character_manager.create_character(character);
    }

    bool SimulationCore::set_character_personality
    (
        const String& character_id,
        const String& trait_name,
        bool value
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string trait=trait_name.utf8().get_data();

        return character_manager.set_character_personality
        (
            char_id,
            trait,
            value
        );
    }

    bool SimulationCore::has_character_personality
    (
        const String& character_id,
        const String& trait_name
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string trait=trait_name.utf8().get_data();

        return character_manager.has_character_personality
        (
            char_id,
            trait
        );
    }

    bool SimulationCore::set_character_skill
    (
        const String& character_id,
        const String& skill_name,
        int value
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string skill=skill_name.utf8().get_data();

        return character_manager.set_character_skill
        (
            char_id,
            skill,
            value
        );
    }

    int SimulationCore::get_character_skill
    (
        const String& character_id,
        const String& skill_name
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string skill=skill_name.utf8().get_data();

        return character_manager.get_character_skill
        (
            char_id,
            skill
        );
    }

    bool SimulationCore::set_character_attribute
    (
        const String& character_id,
        const String& attribute_name,
        bool value
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string attribute=attribute_name.utf8().get_data();

        return character_manager.set_character_attribute
        (
            char_id,
            attribute,
            value
        );
    }

    bool SimulationCore::has_character_attribute
    (
        const String& character_id,
        const String& attribute_name
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string attribute=attribute_name.utf8().get_data();

        return character_manager.has_character_attribute
        (
            char_id,
            attribute
        );
    }

    int SimulationCore::get_effective_character_skill
    (
        const String& character_id,
        const String& skill_name
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string skill=skill_name.utf8().get_data();

        return character_manager.get_effective_character_skill
        (
            char_id,
            skill
        );
    }

    int SimulationCore::get_character_count() const
    {
        return static_cast<int>(character_manager.get_character_count());
    }

    String SimulationCore::get_character_name(const String& id) const
    {
        std::string character_id= id.utf8().get_data();

        const CharacterData* character=character_manager.get_character(character_id);

        if(character==nullptr)
        {
            return "";
        }

        std::string full_name=character->family_name+" "+character->given_name;
        
        return String(full_name.c_str());
    }

    String SimulationCore::get_character_family_name
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        std::string family_name=character_manager.get_character_family_name(char_id);

        return String(family_name.c_str());
    }

    String SimulationCore::get_character_given_name
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        std::string given_name=character_manager.get_character_given_name(char_id);

        return String(given_name.c_str());
    }

    int SimulationCore::get_character_birth_month
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        return character_manager.get_character_birth_month(char_id);
    }

    int SimulationCore::get_character_birth_year
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        return character_manager.get_character_birth_year(char_id);
    }

    String SimulationCore::get_character_location_id
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        std::string location_id=character_manager.get_character_location_id(char_id);

        return String(location_id.c_str());
    }

    int SimulationCore::get_character_yubitsume_count
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        return character_manager.get_character_yubitsume_count(char_id);
    }

    bool SimulationCore::is_character_alive
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        return character_manager.is_character_alive(char_id);
    }

    bool SimulationCore::has_character_retired
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        return character_manager.has_character_retired(char_id);
    }

    bool SimulationCore::finalize_retirement
    (
        const String& character_id,
        int month,
        int year
    )
    {
        std::string char_id=character_id.utf8().get_data();

        const CharacterData* character=character_manager.get_character(char_id);

        if
        (
            character==nullptr ||
            !character->is_alive ||
            character->has_retired
        )
        {
            return false;
        }

        if
        (
            !membership_manager.finalize_retirement
            (
                char_id,
                month,
                year
            )
        )
        {
            return false;
        }

        return character_manager.mark_character_retired(char_id);

    }
}