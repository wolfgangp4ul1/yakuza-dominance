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

    std::string CharacterManager::get_character_family_name
    (
        const std::string& character_id
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return "";
        }

        return character->family_name;
    }

    std::string CharacterManager::get_character_given_name
    (
        const std::string& character_id
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return "";
        }

        return character->given_name;
    }

    int CharacterManager::get_character_birth_month
    (
        const std::string& character_id
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return -1;
        }

        return character->birth_month;
    }

    int CharacterManager::get_character_birth_year
    (
        const std::string& character_id
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return -1;
        }

        return character->birth_year;
    }

    std::string CharacterManager::get_character_location_id
    (
        const std::string& character_id
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return "";
        }

        return character->location_id;
    }
    
    int CharacterManager::get_character_yubitsume_count
    (
        const std::string& character_id
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return -1;
        }

        return character->yubitsume_count;
    }

    bool CharacterManager::is_character_alive
    (
        const std::string& character_id
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return false;
        }

        return character->is_alive;
    }

    bool CharacterManager::has_character_retired
    (
        const std::string& character_id
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return false;
        }

        return character->has_retired;
    }

    bool CharacterManager::set_character_personality
    (
        const std::string& character_id,
        const std::string& trait_name,
        bool value
    )
    {
        auto character=characters.find(character_id);

        if(character==characters.end())
        {
            return false;
        }

        CharacterPersonality& personality=character->second.personality;

        if(trait_name=="BRAVE")
        {
            personality.brave=value;
        }
        else if(trait_name=="COWARDLY")
        {
            personality.cowardly=value;
        }
        else if(trait_name=="AMBITIOUS")
        {
            personality.ambitious=value;
        }
        else if(trait_name=="LOYAL")
        {
            personality.loyal=value;
        }
        else if(trait_name=="STUBBORN")
        {
            personality.stubborn=value;
        }
        else if(trait_name=="GREEDY")
        {
            personality.greedy=value;
        }
        else if(trait_name=="AGGRESSIVE")
        {
            personality.aggressive=value;
        }
        else if(trait_name=="CAUTIOUS")
        {
            personality.cautious=value;
        }
        else
        {
            return false;
        }

        return true;
    }

    bool CharacterManager::has_character_personality
    (
        const std::string& character_id,
        const std::string& trait_name
    ) const
    {
        const CharacterData* character=get_character(character_id);

        if(character==nullptr)
        {
            return false;
        }

        const CharacterPersonality& personality=character->personality;

        if(trait_name=="BRAVE")
        {
            return personality.brave;
        }
        else if(trait_name=="COWARDLY")
        {
            return personality.cowardly;
        }
        else if(trait_name=="AMBITIOUS")
        {
            return personality.ambitious;
        }
        else if(trait_name=="LOYAL")
        {
            return personality.loyal;
        }
        else if(trait_name=="STUBBORN")
        {
            return personality.stubborn;
        }
        else if(trait_name=="GREEDY")
        {
            return personality.greedy;
        }
        else if(trait_name=="AGGRESSIVE")
        {
            return personality.aggressive;
        }
        else if(trait_name=="CAUTIOUS")
        {
            return personality.cautious;
        }
        
        return false;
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

    int CharacterManager::get_effective_character_skill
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

        const CharacterSkills effective_skills=character->get_effective_skills();

        if(skill_name=="INTELLIGENCE")
        {
            return effective_skills.intelligence;
        }
        else if(skill_name=="ORGANIZATION")
        {
            return effective_skills.organization;
        }
        else if(skill_name=="MANAGEMENT")
        {
            return effective_skills.management;
        }
        else if(skill_name=="CHARISMA")
        {
            return effective_skills.charisma;
        }
        else if(skill_name=="INTIMIDATION")
        {
            return effective_skills.intimidation;
        }
        else if(skill_name=="COMBAT")
        {
            return effective_skills.combat;
        }

        return -1;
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