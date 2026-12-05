#include "organization_manager.hpp"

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
        auto i= organizations.find(id);

        if(i==organizations.end())
        {
            return nullptr;
        }

        return &i->second;
    }

    size_t OrganizationManager::get_organization_count() const
    {
        return organizations.size();
    }

    std::string OrganizationManager::get_parent_organization_id(const std::string& id) const
    {
        auto i=organizations.find(id);

        if(i==organizations.end())
        {
            return "";
        }
        return i->second.parent_organization_id;
    }

    std::vector<std::string> OrganizationManager::get_direct_subsidiaries
    (
        const std::string& id
    ) const
    {
        std::vector<std::string> direct_subsidiaries;
        
        for(const auto& i:organizations)
        {
            if(i.second.parent_organization_id==id)
            {
                direct_subsidiaries.push_back(i.first);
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
            auto i=organizations.find(current_id);

            if(i==organizations.end())
            {
                return "";
            }
            
            if(i->second.parent_organization_id=="")
            {
                return current_id;
            }

            current_id=i->second.parent_organization_id;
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
            auto i=organizations.find(current_id);
            
            if(i==organizations.end())
            {
                return ancestors;
            }

            if(i->second.parent_organization_id=="")
            {
                return ancestors;
            }
            current_id=i->second.parent_organization_id;
            ancestors.push_back(current_id);
        }
    }

}