#pragma once

#include <string>

namespace godot
{
    enum class OrganizationType
    {
        YAKUZA,
        BOSOZOKU
    };

    enum class OrganizationStructure
    {
        BOSS_HOUSE,
        VASSAL_HOUSE,
        VASSAL_CREW
    };

    struct OrganizationData
    {
        std::string id;
        std::string name;
        std::string leader_character_id;
        std::string parent_organization_id;
        

        OrganizationType type;
        OrganizationStructure structure;

        int reputation=0;
    };
}