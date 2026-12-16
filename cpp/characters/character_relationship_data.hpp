#pragma once

#include <string>

namespace godot
{
    struct CharacterRelationshipData
    {
        std::string character_id;
        std::string other_character_id;

        int opinion=50;
        int loyalty=50;
    };
}