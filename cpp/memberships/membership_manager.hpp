#pragma once

#include "membership_data.hpp"

#include <string>
#include <unordered_map>

namespace godot
{
    class MembershipManager
    {
        private:
            std::unordered_map<std::string,MembershipData> memberships;
        
        public:
            bool create_membership
            (
                const std::string& character_id,
                const std::string& organization_id
            );

            const MembershipData* get_membership
            (
                const std::string& character_id
            ) const;

            int get_membership_count() const;

            int get_organization_member_count
            (
                const std::string& organization_id
            ) const;

            bool has_membership
            (
                const std::string& character_id
            ) const;
    };
}