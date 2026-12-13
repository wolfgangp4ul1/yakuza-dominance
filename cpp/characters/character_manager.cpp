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

    bool CharacterManager::set_character_skill
    (
        const std::string& character_id,
        const std::string& skill_name,
        int value
    )
    {
        auto character=characters.find(character_id);

        if(character==characters.end())
        {
            return false;
        }

        if(value<0||value>100)
        {
            return false;
        }

        CharacterSkills& skills=character->second.skills;

        if(skill_name=="INTELLIGENCE")
        {
            skills.intelligence=value;
        }
        else if(skill_name=="ORGANIZATION")
        {
            skills.organization=value;
        }
        else if(skill_name=="MANAGEMENT")
        {
            skills.management=value;
        }
        else if(skill_name=="CHARISMA")
        {
            skills.charisma=value;
        }
        else if(skill_name=="INTIMIDATION")
        {
            skills.intimidation=value;
        }
        else if(skill_name=="COMBAT")
        {
            skills.combat=value;
        }
        else
        {
            return false;
        }

        return true;
    }

    int CharacterManager::get_character_skill
    (
        const std::string& character_id,
        const std::string& skill_name
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return -1;
        }
        
        const CharacterSkills& skills=character->skills;

        if(skill_name=="INTELLIGENCE")
        {
            return skills.intelligence;
        }
        else if(skill_name=="ORGANIZATION")
        {
            return skills.organization;
        }
        else if(skill_name=="MANAGEMENT")
        {
            return skills.management;
        }
        else if(skill_name=="CHARISMA")
        {
            return skills.charisma;
        }
        else if(skill_name=="INTIMIDATION")
        {
            return skills.intimidation;
        }
        else if(skill_name=="COMBAT")
        {
            return skills.combat;
        }

        return -1;
    }

    bool CharacterManager::set_character_attribute
    (
        const std::string& character_id,
        const std::string& attribute_name,
        bool value   
    )
    {
        auto character=characters.find(character_id);

        if(character==characters.end())
        {
            return false;
        }

        CharacterAttributes& attributes=character->second.attributes;

        if(attribute_name=="ANALYTICAL")
        {
            attributes.analytical=value;
        }
        else if(attribute_name=="METHODICAL")
        {
            attributes.methodical=value;
        }
        else if(attribute_name=="DECISIVE")
        {
            attributes.decisive=value;
        }
        else if(attribute_name=="CHARISMATIC")
        {
            attributes.charismatic=value;
        }
        else if(attribute_name=="INTIMIDATING")
        {
            attributes.intimidating=value;
        }
        else if(attribute_name=="AGILE")
        {
            attributes.agile=value;
        }
        else
        {
            return false;
        }

        return true;
    }

    bool CharacterManager::has_character_attribute
    (
        const std::string& character_id,
        const std::string& attribute_name
    )const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return false;
        }

        const CharacterAttributes& attributes=character->attributes;

        if(attribute_name=="ANALYTICAL")
        {
            return attributes.analytical;
        }
        else if(attribute_name=="METHODICAL")
        {
            return attributes.methodical;
        }
        else if(attribute_name=="DECISIVE")
        {
            return attributes.decisive;
        }
        else if(attribute_name=="CHARISMATIC")
        {
            return attributes.charismatic;
        }
        else if(attribute_name=="INTIMIDATING")
        {
            return attributes.intimidating;
        }
        else if(attribute_name=="AGILE")
        {
            return attributes.agile;
        }

        return false;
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