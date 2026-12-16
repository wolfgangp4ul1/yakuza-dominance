#include "simulation_core.hpp"

namespace godot
{
    void SimulationCore::_bind_methods()
    {
        ClassDB::bind_method
        (
            D_METHOD("get_status_message"),
            &SimulationCore::get_status_message
        );

        ClassDB::bind_method
        (
            D_METHOD("advance_month"),
            &SimulationCore::advance_month
        );

        ClassDB::bind_method
        (
            D_METHOD("get_current_year"),
            &SimulationCore::get_current_year
        );

        ClassDB::bind_method
        (
            D_METHOD("get_current_month"),
            &SimulationCore::get_current_month
        );

        ClassDB::bind_method
        (
            D_METHOD("get_turn_number"),
            &SimulationCore::get_turn_number
        );

        ClassDB::bind_method
        (
            D_METHOD("intialize","month","year"),
            &SimulationCore::intialize
        );

        ClassDB::bind_method
        (
            D_METHOD("load_scenario","file_path"),
            &SimulationCore::load_scenario
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "create_organization",
                "id",
                "name",
                "type",
                "structure",
                "parent_organization_id"
            ),
            &SimulationCore::create_organization
        );

        ClassDB::bind_method
        (
            D_METHOD("get_organization_count"),
            &SimulationCore::get_organization_count
        );

        ClassDB::bind_method
        (
            D_METHOD("get_organization_name","id"),
            &SimulationCore::get_organization_name
        );

        ClassDB::bind_method
        (
            D_METHOD("get_parent_organization_id","id"),
            &SimulationCore::get_parent_organization_id
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "set_organization_leader",
                "organization_id",
                "character_id"
            ),
            &SimulationCore::set_organization_leader
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "get_organization_leader_id",
                "organization_id"
            ),
            &SimulationCore::get_organization_leader_id
        );

        ClassDB::bind_method
        (
            D_METHOD("get_direct_subsidiaries","id"),
            &SimulationCore::get_direct_subsidiaries
        );

        ClassDB::bind_method
        (
            D_METHOD("get_ultimate_boss_house_id","id"),
            &SimulationCore::get_ultimate_boss_house_id
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_all_descendants","id"),
            &SimulationCore::get_all_descendants
        );

        ClassDB::bind_method
        (
            D_METHOD("get_ancestors","id"),
            &SimulationCore::get_ancestors
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "submit_to_house",
                "organization_id",
                "new_parent_id"
            ),
            &SimulationCore::submit_to_house
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "transfer_allegiance",
                "organization_id",
                "new_parent_id"
            ),
            &SimulationCore::transfer_allegiance
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "declare_independence",
                "organization_id"
            ),
            &SimulationCore::declare_independence
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "create_character",
                "id",
                "family_name",
                "given_name",
                "birth_month",
                "birth_year",
                "location_id"
            ),
            &SimulationCore::create_character
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "set_character_personality",
                "character_id",
                "trait_name",
                "value"
            ),
            &SimulationCore::set_character_personality
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "has_character_personality",
                "character_id",
                "trait_name"
            ),
            &SimulationCore::has_character_personality
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "set_character_skill",
                "character_id",
                "skill_name",
                "value"
            ),
            &SimulationCore::set_character_skill
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "get_character_skill",
                "character_id",
                "skill_name"
            ),
            &SimulationCore::get_character_skill
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "set_character_attribute",
                "character_id",
                "attibute_name",
                "value"
            ),
            &SimulationCore::set_character_attribute
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "has_character_attribute",
                "character_id",
                "attribute_name"
            ),
            &SimulationCore::has_character_attribute
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "get_effective_character_skill",
                "character_id",
                "skill_name"
            ),
            &SimulationCore::get_effective_character_skill
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_character_count"),
            &SimulationCore::get_character_count
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_character_name","id"),
            &SimulationCore::get_character_name
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_character_family_name","character_id"),
            &SimulationCore::get_character_family_name
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_character_given_name","character_id"),
            &SimulationCore::get_character_given_name
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_character_birth_month","character_id"),
            &SimulationCore::get_character_birth_month
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_character_birth_year","character_id"),
            &SimulationCore::get_character_birth_year
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_character_location_id","character_id"),
            &SimulationCore::get_character_location_id
        );

        ClassDB::bind_method
        (    
            D_METHOD("get_character_yubitsume_count","character_id"),
            &SimulationCore::get_character_yubitsume_count
        );

        ClassDB::bind_method
        (    
            D_METHOD("is_character_alive","character_id"),
            &SimulationCore::is_character_alive
        );

        ClassDB::bind_method
        (    
            D_METHOD("has_character_retired","character_id"),
            &SimulationCore::has_character_retired
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "recruit_character",
                "character_id",
                "organization_id"
            ),
            &SimulationCore::recruit_character
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "get_member_organization_id",
                "character_id"
            ),
            &SimulationCore::get_member_organization_id
        );

        ClassDB::bind_method
        (
            D_METHOD("get_membership_count"),
            &SimulationCore::get_membership_count
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "set_superior_member",
                "character_id",
                "superior_character_id"
            ),
            &SimulationCore::set_superior_member
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "get_superior_member",
                "character_id"
            ),
            &SimulationCore::get_superior_member
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "get_organization_member_count",
                "organization_id"
            ),
            &SimulationCore::get_organization_member_count
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "mark_associate_proven",
                "character_id",
                "month",
                "year"
            ),
            &SimulationCore::mark_associate_proven
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "initiate_associate",
                "character_id"
            ),
            &SimulationCore::initiate_associate
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "promote_linear_rank",
                "character_id"
            ),
            &SimulationCore::promote_linear_rank
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "conduct_brother_cup",
                "character_id"
            ),
            &SimulationCore::conduct_brother_cup
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "appoint_special_rank",
                "character_id",
                "new_rank"
            ),
            &SimulationCore::appoint_special_rank
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "request_leave",
                "character_id",
                "tribute",
                "month",
                "year"
            ),
            &SimulationCore::request_leave
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "resolve_leave_request",
                "character_id",
                "decision",
                "month",
                "year"
            ),
            &SimulationCore::resolve_leave_request
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "complete_yubitsume",
                "character_id",
                "month",
                "year"
            ),
            &SimulationCore::complete_yubitsume
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "finalize_retirement",
                "character_id",
                "month",
                "year"
            ),
            &SimulationCore::finalize_retirement
        );
        
        ClassDB::bind_method
        (
            D_METHOD
            (
                "expel_member",
                "character_id",
                "month",
                "year"
            ),
            &SimulationCore::expel_member
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "recruit_former_member",
                "character_id",
                "organization_id"
            ),
            &SimulationCore::recruit_former_member
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "issue_recruitment_order",
                "recruiter_character_id",
                "organization_id"
            ),
            &SimulationCore::issue_recruitment_order
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "get_recruitment_order_id",
                "recruiter_character_id"
            ),
            &SimulationCore::get_recruitment_order_id
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "add_recruitment_candidate",
                "character_id",
                "recruitment_order_id",
                "candidate_type"
            ),
            &SimulationCore::add_recruitment_candidate
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "get_recruitment_candidates",
                "recruitment_order_id"
            ),
            &SimulationCore::get_recruitment_candidates
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "complete_recruitment_order",
                "character_id",
                "recruitment_order_id"
            ),
            &SimulationCore::complete_recruitment_order
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "reject_recruitment_candidate",
                "recruiter_character_id",
                "candidate_character_id",
                "recruitment_order_id"

            ),
            &SimulationCore::reject_recruitment_candidate
        );

        ClassDB::bind_method
        (
            D_METHOD
            (
                "accept_recruitment_candidate",
                "recruiter_character_id",
                "candidate_character_id",
                "recruitment_order_id"
            ),
            &SimulationCore::accept_recruitment_candidate
        );

    }

    String SimulationCore::get_status_message() const
    {
        return "Yakuza:Dominance Simulation Core is Online!";
    }

    bool SimulationCore::load_scenario(const String& file_path)
    {
        ScenarioData scenario=scenario_loader.load_scenario(file_path);

        if
        (
            scenario.id.empty() ||
            scenario.starting_year<1 ||
            scenario.starting_month<1 ||
            scenario.starting_month>12 ||
            scenario.city_name.empty() ||
            scenario.district_name.empty()
        )
        {
            return false;
        }
        
        return time_system.set_starting_date
        (
            scenario.starting_month,
            scenario.starting_year
        );
    }

    bool SimulationCore::intialize(int month,int year)
    {
        return time_system.set_starting_date(month,year);
    }

    void SimulationCore::advance_month()
    {
        time_system.advance_month();
    }

    int SimulationCore::get_current_year()  const
    {
        return time_system.get_current_year();
    }

    int SimulationCore::get_current_month()  const
    {
        return time_system.get_current_month();
    }

    int SimulationCore::get_turn_number()  const
    {
        return time_system.get_turn_number();
    }
}