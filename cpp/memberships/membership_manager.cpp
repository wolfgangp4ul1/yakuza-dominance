#include "membership_manager.hpp"

namespace godot 
{
    bool MembershipManager::create_membership
    (
        const std::string& character_id,
        const std::string& organization_id
    )
    {
        if(character_id.empty()||organization_id.empty())
        {
            return false;
        }

        MembershipData membership;

        membership.character_id=character_id;
        membership.organization_id=organization_id;

        auto result=memberships.emplace
        (
            character_id,
            membership
        );

        return result.second;
    }

    const MembershipData* MembershipManager::get_membership
    (
        const std::string& character_id
    ) const
    {
        auto member=memberships.find(character_id);

        if(member==memberships.end())
        {
            return nullptr;
        }
        
        return &member->second;
    }

    int MembershipManager::get_membership_count() const
    {
        return static_cast<int>(memberships.size());        
    }

    int MembershipManager::get_organization_member_count
    (
        const std::string& organization_id
    ) const
    {
        int count=0;

        for(const auto& [character_id,membership]:memberships)
        {
            if(membership.organization_id==organization_id)
            {
                count++;
            }
        }
        
        return count;
    }

    bool MembershipManager::has_membership
    (
        const std::string& character_id
    ) const
    {
        return memberships.find(character_id)!=memberships.end();
    }
}