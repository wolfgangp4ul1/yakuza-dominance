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

            std::string get_character_family_name
            (
                const std::string& character_id
            ) const;

            std::string get_character_given_name
            (
                const std::string& character_id
            ) const;

            int get_character_birth_month(const std::string& character_id) const;
            int get_character_birth_year(const std::string& character_id) const;

            std::string get_character_location_id(const std::string& character_id) const;

            int get_character_yubitsume_count(const std::string& character_id) const;

            bool is_character_alive(const std::string& character_id) const;
            bool has_character_retired(const std::string& character_id) const;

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