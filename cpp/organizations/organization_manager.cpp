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

    const OrganizationData* OrganizationManager::get_organization(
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

}