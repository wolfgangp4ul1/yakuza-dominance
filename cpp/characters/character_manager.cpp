#include "character_manager.hpp"

namespace godot
{
    bool CharacterManager::create_character(const CharacterData& character)
    {
        if(character.id.empty())
        {
            return false;
        }

        auto result=characters.emplace(character.id,character);

        return result.second;
    }

    const CharacterData* CharacterManager::get_character
    (
        const std::string& id
    ) const
    {
        auto character=characters.find(id);
        
        if(character==characters.end())    
        {
            return nullptr;
        }
        
        return &character->second;
    }

    std::size_t CharacterManager::get_character_count() const
    {
        return characters.size();
    }
}