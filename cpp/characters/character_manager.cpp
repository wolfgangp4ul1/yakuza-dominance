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

    bool CharacterManager::complete_yubitsume
    (
        const std::string& character_id,
        int month,
        int year
    )
    {
        auto character=characters.find(character_id);

        if(character==characters.end())
        {
            return false;
        }

        CharacterData& data=character->second;

        if(month<1 || month>12 || year<1)
        {
            return false;
        }

        if(!data.is_alive)
        {
            return false;
        }

        if
        (
            data.yubitsume_count<0||
            data.yubitsume_count>=8
        )
        {
            return false;
        }

        data.yubitsume_count++;

        return true;
    }

    bool CharacterManager::mark_character_retired
    (
        const std::string& character_id
    )
    {
        auto character=characters.find(character_id);
       
        if(character==characters.end())
        {
            return false;
        }

        CharacterData& data=character->second;

        if(!data.is_alive)
        {
            return false;
        }
        if(data.has_retired)
        {
            return false;
        }

        data.has_retired=true;
        
        return true;
    }
}