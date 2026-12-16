#pragma once
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>

#include "systems/time_system.hpp"
#include "scenarios/scenario_loader.hpp"
#include "organizations/organization_manager.hpp"
#include "characters/character_manager.hpp"
#include "memberships/membership_manager.hpp"
#include "recruitment/recruitment_manager.hpp"

namespace godot
{
    class SimulationCore : public RefCounted
    {
        GDCLASS(SimulationCore,RefCounted)

        private:
            TimeSystem time_system;

            OrganizationManager organization_manager;
            
            CharacterManager character_manager;

            MembershipManager membership_manager;

            RecruitmentManager recruitment_manager;

            ScenarioLoader scenario_loader;

        protected:
            static void _bind_methods();

        public:
            String get_status_message() const;

            bool load_scenario(const String& file_path);

            bool intialize(int month, int year);

            void advance_month();

            int get_current_year() const;

            int get_current_month() const;

            int get_turn_number() const;

            bool create_organization(
                const String& id,
                const String& name,
                const String& type,
                const String& structure,
                const String& parent_organization_id
            );

            int get_organization_count() const;

            String get_organization_name(const String& id) const;

            String get_parent_organization_id(const String& id) const;

            bool set_organization_leader
            (
                const String& organization_id,
                const String& character_id
            );

            String get_organization_leader_id
            (
                const String& organization_id
            ) const;

            PackedStringArray get_direct_subsidiaries(const String& id) const;

            String get_ultimate_boss_house_id(const String& id) const;

            PackedStringArray get_all_descendants(const String& id) const;

            PackedStringArray get_ancestors(const String& id) const;

            bool submit_to_house
            (
                const String& organization_id,
                const String& new_parent_id 
            );

            bool transfer_allegiance
            (
                const String& organization_id,
                const String& new_parent_id 
            );

            bool declare_independence(const String& organization_id);

            bool create_character
            (
                const String & id,
                const String & family_name,
                const String & given_name,
                int birth_month,
                int birth_year,
                const String& location_id
            );

            bool set_character_personality
            (
                const String& character_id,
                const String& trait_name,
                bool value
            );

            bool has_character_personality
            (
                const String& character_id,
                const String& trait_name
            ) const;

            bool set_character_skill
            (
                const String& character_id,
                const String& skill_name,
                int value
            );

            int get_character_skill
            (
                const String& character_id,
                const String& skill_name
            ) const;

            bool set_character_attribute
            (
                const String& character_id,
                const String& attribute_name,
                bool value
            );

            bool has_character_attribute
            (
                const String& character_id,
                const String& attribute_name
            ) const;

            int get_effective_character_skill
            (
                const String& character_id,
                const String& skill_name
            ) const;

            int get_character_count() const;

            String get_character_name(const String& id) const;

            String get_character_family_name(const String& character_id) const;

            String get_character_given_name(const String& character_id) const;

            int get_character_birth_month(const String& character_id) const;

            int get_character_birth_year(const String& character_id) const;

            String get_character_location_id(const String& character_id) const;

            int get_character_yubitsume_count(const String& character_id) const;

            bool is_character_alive(const String& character_id) const;

            bool has_character_retired(const String& character_id) const;

            bool recruit_character
            (
                const String& character_id,
                const String& organization_id
            );

            bool recruit_former_member
            (
                const String& character_id,
                const String& organization_id
            );

            int get_membership_count() const;

            int get_organization_member_count
            (
                const String& organization_id
            ) const;

            String get_member_organization_id
            (
                const String& character_id
            ) const;

            bool set_superior_member
            (
                const String& character_id,
                const String& superior_character_id
            );

            String get_superior_member
            (
                const String& character_id
            ) const;

            bool mark_associate_proven
            (
                const String& character_id,
                int month,
                int year
            );

            bool initiate_associate
            (
                const String& character_id
            );

            bool promote_linear_rank
            (
                const String& character_id
            );

            bool conduct_brother_cup
            (
                const String& character_id
            );

            bool appoint_special_rank
            (
                const String& character_id,
                const String& new_rank
            );

            bool request_leave
            (
                const String& character_id,
                long long tribute,
                int month,
                int year
            );

            bool resolve_leave_request
            (
                const String& character_id,
                const String& decision,
                int month,
                int year
            );
            
            bool complete_yubitsume
            (
                const String& character_id,
                int month,
                int year
            );

            bool finalize_retirement
            (
                const String& character_id,
                int month,
                int year
            );

            bool expel_member
            (
                const String& character_id,
                int month,
                int year
            );

            bool issue_recruitment_order
            (
                const String& recruiter_character_id,
                const String& organization_id
            );

            String get_recruitment_order_id
            (
                const String& recruiter_character_id
            );

            bool add_recruitment_candidate
            (
                const String& character_id,
                const String& recruitment_order_id,
                const String& candidate_type
            );

            PackedStringArray get_recruitment_candidates
            (
                const String& recruitment_order_id
            );

            bool complete_recruitment_order
            (
                const String& character_id,
                const String& recruitment_order_id
            );

            bool reject_recruitment_candidate
            (
                const String& recruiter_character_id,
                const String& candidate_character_id,
                const String& recruitment_order_id
            );

            bool accept_recruitment_candidate
            (
                const String& recruiter_character_id,
                const String& candidate_character_id,
                const String& recruitment_order_id
            );
    };
}