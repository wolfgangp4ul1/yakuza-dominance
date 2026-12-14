#pragma once

#include "character_data.hpp"

#include <unordered_map>
#include <string>
#include <cstddef>

namespace godot
{
    class CharacterManager
    {
        private:
            std::unordered_map<std::string,CharacterData> characters;
        
        public:
            bool create_character(const CharacterData& character);

            const CharacterData* get_character(const std::string& id) const;

            bool set_character_personality
            (
                const std::string& character_id,
                const std::string& trait_name,
                bool value
            );

            bool has_character_personality
            (
                const std::string& character_id,
                const std::string& trait_name
            ) const;

            bool set_character_skill
            (
                const std::string& character_id,
                const std::string& skill_name,
                int value
            );

            int get_character_skill
            (
                const std::string& character_id,
                const std::string& skill_name
            )const;

            bool set_character_attribute
            (
                const std::string& character_id,
                const std::string& attribute_name,
                bool value
            );

            bool has_character_attribute
            (
                const std::string& character_id,
                const std::string& attribute_name
            ) const;

            int get_effective_character_skill
            (
                const std::string& character_id,
                const std::string& skill_name
            ) const;

            std::size_t get_character_count() const;

            bool complete_yubitsume
            (
                const std::string& character_id,
                int month,
                int year
            );

            bool mark_character_retired(const std::string& character_id);
    };
}