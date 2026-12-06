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
            std::size_t get_character_count() const;
    };
}