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

            std::unordered_map<std::string,std::string> active_memberships;

            int next_membership_id=1;

        public:
            bool create_membership
            (
                const std::string& character_id,
                const std::string& organization_id
            );

            bool create_former_member_membership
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

            bool set_superior_member
            (
                const std::string& character_id,
                const std::string& superior_character_id
            );

            std::string get_superior_member
            (
                const std::string& character_id
            ) const;

            bool mark_associate_proven
            (
                const std::string& character_id,
                int month,
                int year
            );

            bool initiate_associate
            (
                const std::string& character_id
            );

            bool promote_linear_rank
            (
                const std::string& character_id
            );

            bool conduct_brother_cup
            (
                const std::string& character_id
            );

            bool appoint_special_rank
            (
                const std::string& character_id,
                MembershipRank new_rank
            );

            bool request_leave
            (
                const std::string& character_id,
                long long tribute,
                int month,
                int year
            );

            bool resolve_leave_request
            (
                const std::string& character_id,
                LeaveDecision decision,
                int month,
                int year
            );

            bool mark_yubitsume_completed(const std::string& character_id);

            bool finalize_retirement
            (
                const std::string& character_id,
                int month,
                int year
            );

            bool expel_member
            (
                const std::string& character_id,
                int month,
                int year
            );

            bool was_expelled_from_organization
            (
                const std::string& character_id,
                const std::string& organization_id
            ) const;
    };
}