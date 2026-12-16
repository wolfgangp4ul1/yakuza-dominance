#include "organization_manager.hpp"
#include <algorithm>

namespace godot
{
    bool OrganizationManager::create_organization(
        const OrganizationData& organization
    )
    {
        if(organization.id.empty())
        {
            return false;
        }

        if(
            organization.parent_organization_id.empty()&&
            organization.structure!=OrganizationStructure::BOSS_HOUSE
        )
        {
            return false;
        }

        if(!organization.parent_organization_id.empty())
        {
            if(organizations.find(organization.parent_organization_id)==organizations.end())
            {
                return false;
            }

            const OrganizationData& parent=organizations.find(organization.parent_organization_id)->second;

            if(parent.structure==OrganizationStructure::VASSAL_CREW)
            {
                return false;
            }

            if(organization.structure==OrganizationStructure::BOSS_HOUSE)
            {
                return false;
            }
            
            if(parent.structure==OrganizationStructure::VASSAL_HOUSE)
            {
                if(
                    organization.structure!=OrganizationStructure::VASSAL_HOUSE&&
                    organization.structure!=OrganizationStructure::VASSAL_CREW)
                    {
                        return false;
                    }
            }
        }

        int parent_house_depth=0;

        std::string current_parent_id=organization.parent_organization_id;

        while(!current_parent_id.empty())
        {
            auto current_parent=organizations.find(current_parent_id);

            if(current_parent==organizations.end())
            {
                return false;
            }

            if(current_parent->second.structure!=OrganizationStructure::VASSAL_CREW)
            {
                parent_house_depth++;
            }

            current_parent_id=current_parent->second.parent_organization_id;
        }

        if
        (
            organization.structure==OrganizationStructure::VASSAL_HOUSE&&parent_house_depth>=3
        )
        {
            return false;
        }

        auto result=organizations.emplace(
            organization.id,
            organization
        );
        
        return result.second;
    }

    const OrganizationData* OrganizationManager::get_organization
    (
        const std::string& id
    ) const
    {
        auto organization= organizations.find(id);

        if(organization==organizations.end())
        {
            return nullptr;
        }

        return &organization->second;
    }

    size_t OrganizationManager::get_organization_count() const
    {
        return organizations.size();
    }

    bool OrganizationManager::set_organization_leader
    (
        const std::string& organization_id,
        const std::string& character_id
    )
    {
        auto organization=organizations.find(organization_id);

        if
        (
            organization==organizations.end()||
            character_id.empty()
        )
        {
            return false;
        }

        organization->second.leader_character_id=character_id;

        return true;
    }

    std::string OrganizationManager::get_organization_leader_id
    (
        const std::string& organization_id
    ) const
    {
        auto organization=organizations.find(organization_id);

        if(organization==organizations.end())
        {
            return "";
        }

        return organization->second.leader_character_id;
    }

    std::string OrganizationManager::get_parent_organization_id(const std::string& id) const
    {
        auto organization=organizations.find(id);

        if(organization==organizations.end())
        {
            return "";
        }
        return organization->second.parent_organization_id;
    }

    std::vector<std::string> OrganizationManager::get_direct_subsidiaries
    (
        const std::string& id
    ) const
    {
        std::vector<std::string> direct_subsidiaries;
        
        for(const auto& organization:organizations)
        {
            if(organization.second.parent_organization_id==id)
            {
                direct_subsidiaries.push_back(organization.first);
            }
        }
        return direct_subsidiaries;
    }

    std::string OrganizationManager::get_ultimate_boss_house_id
    (
        const std::string& id
    ) const
    {
        std::string current_id=id;

        while(true)
        {
            auto organization=organizations.find(current_id);

            if(organization==organizations.end())
            {
                return "";
            }
            
            if(organization->second.parent_organization_id=="")
            {
                return current_id;
            }

            current_id=organization->second.parent_organization_id;
        }
    }

    std::vector<std::string> OrganizationManager::get_all_descendants
    (
        const std::string& id
    ) const
    {
        std::vector<std::string> descendants;
        
        for(const auto& descendant:get_direct_subsidiaries(id))
        {
            descendants.push_back(descendant);

            std::vector<std::string> nested_descendants=get_all_descendants(descendant);

            descendants.insert
            (
                descendants.end(),
                nested_descendants.begin(),
                nested_descendants.end()
            );
        }
        return descendants;
    }

    std::vector<std::string> OrganizationManager::get_ancestors
    (
        const std::string& id
    ) const
    {
        std::vector<std::string> ancestors;
        std::string current_id=id;

        while(true)
        {
            auto organization=organizations.find(current_id);
            
            if(organization==organizations.end())
            {
                return ancestors;
            }

            if(organization->second.parent_organization_id=="")
            {
                return ancestors;
            }
            current_id=organization->second.parent_organization_id;
            ancestors.push_back(current_id);
        }
    }

    bool OrganizationManager::submit_to_house
    (
        const std::string& organization_id,
        const std::string& new_parent_id
    )
    {
        auto organization=organizations.find(organization_id);
        auto new_parent=organizations.find(new_parent_id);

        if 
        (
            organization==organizations.end() ||
            new_parent==organizations.end() ||
            organization->second.structure!=OrganizationStructure::BOSS_HOUSE ||
            new_parent->second.structure==OrganizationStructure::VASSAL_CREW ||
            organization_id==new_parent_id 
        )
        {
            return false;
        }

        std::vector<std::string> descendants=get_all_descendants(organization_id);

        if
        (
            std::find
            (
                descendants.begin(),
                descendants.end(),
                new_parent_id
            ) != descendants.end()
        )
        {
            return false;
        }

        organization->second.structure=OrganizationStructure::VASSAL_HOUSE;
        organization->second.parent_organization_id=new_parent_id;
        return true;
    }

    bool OrganizationManager::transfer_allegiance
    (
        const std::string& organization_id,
        const std::string& new_parent_id
    )
    {
        auto organization=organizations.find(organization_id);
        auto new_parent=organizations.find(new_parent_id);

        if 
        (
            organization==organizations.end() ||
            new_parent==organizations.end() ||
            organization->second.structure==OrganizationStructure::BOSS_HOUSE ||
            new_parent->second.structure==OrganizationStructure::VASSAL_CREW ||
            organization_id==new_parent_id ||
            organization->second.parent_organization_id==new_parent_id
        )
        {
            return false;
        }

        std::vector<std::string> descendants=get_all_descendants(organization_id);

        if
        (
            std::find
            (
                descendants.begin(),
                descendants.end(),
                new_parent_id
            ) != descendants.end()
        )
        {
            return false;
        }

        organization->second.parent_organization_id=new_parent_id;
        return true;
    }

    bool OrganizationManager::declare_independence(const std::string& organization_id)
    {
        auto organization=organizations.find(organization_id);
        if
        (
            organization==organizations.end() ||
            organization->second.structure==OrganizationStructure::BOSS_HOUSE ||
            organization->second.structure==OrganizationStructure::VASSAL_CREW
        )
        {
            return false;
        }

        organization->second.structure=OrganizationStructure::BOSS_HOUSE;
        organization->second.parent_organization_id="";

        return true;
        
    }

}