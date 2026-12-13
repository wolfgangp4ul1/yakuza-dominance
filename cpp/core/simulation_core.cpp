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

    bool SimulationCore::create_organization
    (
        const String& id,
        const String& name,
        const String& type,
        const String& structure,
        const String& parent_organization_id
    )
    {
        OrganizationData organization;

        organization.id=id.utf8().get_data();
        organization.name=name.utf8().get_data();
        organization.parent_organization_id=parent_organization_id.utf8().get_data();

        if(type=="YAKUZA")
        {
            organization.type=OrganizationType::YAKUZA;
        }
        else if(type=="BOSOZOKU")
        {
            organization.type=OrganizationType::BOSOZOKU;
        }
        else
        {
            return false;
        }

        if(structure=="BOSS_HOUSE")
        {
            organization.structure=OrganizationStructure::BOSS_HOUSE;
        }
        else if(structure=="VASSAL_HOUSE")
        {
            organization.structure=OrganizationStructure::VASSAL_HOUSE;
        }
        else if(structure=="VASSAL_CREW")
        {
            organization.structure=OrganizationStructure::VASSAL_CREW;
        }
        else
        {
            return false;
        }

        return organization_manager.create_organization(organization);
    }

    int SimulationCore::get_organization_count() const
    {
        return static_cast<int>(organization_manager.get_organization_count());
    }

    String SimulationCore::get_organization_name
    (
        const String& id
    ) const
    {
        std::string organization_id=id.utf8().get_data();

        const OrganizationData* organization=organization_manager.get_organization(organization_id);

        if(organization==nullptr)
        {
            return "";
        }
        return String(organization->name.c_str());
    }

    String SimulationCore::get_parent_organization_id
    (
        const String& id
    ) const
    {
        std::string parent_id=organization_manager.get_parent_organization_id
        (
            id.utf8().get_data()
        );
        return String(parent_id.c_str());
    }

    PackedStringArray SimulationCore::get_direct_subsidiaries
    (
        const String& id
    ) const
    {
        PackedStringArray result;

        std::vector<std::string> direct_subsidiaries=organization_manager.get_direct_subsidiaries
        (
            id.utf8().get_data()
        );

        for(const auto& subsidiary_id:direct_subsidiaries)
        {
            result.append(String(subsidiary_id.c_str()));
        }
        return result;
    }

    String SimulationCore::get_ultimate_boss_house_id
    (
        const String& id
    ) const
    {
        std::string ultimate_boss_house_id=organization_manager.get_ultimate_boss_house_id
        (
            id.utf8().get_data()
        );
        return String(ultimate_boss_house_id.c_str());
    }

    PackedStringArray SimulationCore::get_all_descendants
    (
        const String& id
    ) const
    {
        PackedStringArray result;

        std::vector<std::string> all_descendants=organization_manager.get_all_descendants
        (
            id.utf8().get_data()
        );
        
        for(const auto& descendant_id:all_descendants)
        {
            result.append(String(descendant_id.c_str()));
        }
        return result;
    }

    PackedStringArray SimulationCore::get_ancestors
    (
        const String& id
    ) const
    {
        PackedStringArray result;

        std::vector<std::string> ancestors=organization_manager.get_ancestors
        (
            id.utf8().get_data()
        );

        for(const auto& ancestor_id:ancestors)
        {
            result.append(String(ancestor_id.c_str()));
        }
        return result;
    }

    bool SimulationCore::submit_to_house
    (
        const String& organization_id,
        const String& new_parent_id 
    )
    {
        std::string organization=organization_id.utf8().get_data();
        std::string new_parent=new_parent_id.utf8().get_data();

        return organization_manager.submit_to_house(organization,new_parent);
    }

    bool SimulationCore::transfer_allegiance
    (
        const String& organization_id,
        const String& new_parent_id 
    )
    {
        std::string organization=organization_id.utf8().get_data();
        std::string new_parent=new_parent_id.utf8().get_data();

        return organization_manager.transfer_allegiance(organization,new_parent);
    }

    bool SimulationCore::declare_independence(const String& organization_id)
    {
        std::string organization=organization_id.utf8().get_data();

        return organization_manager.declare_independence(organization);
    }

    bool SimulationCore::create_character
    (
        const String & id,
        const String & family_name,
        const String & given_name,
        int birth_month,
        int birth_year,
        const String& location_id
    )
    {
        if
        (
            birth_month<1 ||
            birth_month>12 ||
            birth_year<1
        )
        {
            return false;
        }

        CharacterData character;

        character.id= id.utf8().get_data();
        character.family_name=family_name.utf8().get_data();
        character.given_name=given_name.utf8().get_data();
        
        character.birth_month=birth_month;
        character.birth_year=birth_year;

        character.location_id=location_id.utf8().get_data();

        return character_manager.create_character(character);
    }

    bool SimulationCore::set_character_personality
    (
        const String& character_id,
        const String& trait_name,
        bool value
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string trait=trait_name.utf8().get_data();

        return character_manager.set_character_personality
        (
            char_id,
            trait,
            value
        );
    }

    bool SimulationCore::has_character_personality
    (
        const String& character_id,
        const String& trait_name
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string trait=trait_name.utf8().get_data();

        return character_manager.has_character_personality
        (
            char_id,
            trait
        );
    }

    bool SimulationCore::set_character_skill
    (
        const String& character_id,
        const String& skill_name,
        int value
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string skill=skill_name.utf8().get_data();

        return character_manager.set_character_skill
        (
            char_id,
            skill,
            value
        );
    }

    int SimulationCore::get_character_skill
    (
        const String& character_id,
        const String& skill_name
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string skill=skill_name.utf8().get_data();

        return character_manager.get_character_skill
        (
            char_id,
            skill
        );
    }

    bool SimulationCore::set_character_attribute
    (
        const String& character_id,
        const String& attribute_name,
        bool value
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string attribute=attribute_name.utf8().get_data();

        return character_manager.set_character_attribute
        (
            char_id,
            attribute,
            value
        );
    }

    bool SimulationCore::has_character_attribute
    (
        const String& character_id,
        const String& attribute_name
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string attribute=attribute_name.utf8().get_data();

        return character_manager.has_character_attribute
        (
            char_id,
            attribute
        );
    }

    int SimulationCore::get_effective_character_skill
    (
        const String& character_id,
        const String& skill_name
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string skill=skill_name.utf8().get_data();

        return character_manager.get_effective_character_skill
        (
            char_id,
            skill
        );
    }

    int SimulationCore::get_character_count() const
    {
        return static_cast<int>(character_manager.get_character_count());
    }

    String SimulationCore::get_character_name(const String& id) const
    {
        std::string character_id= id.utf8().get_data();

        const CharacterData* character=character_manager.get_character(character_id);

        if(character==nullptr)
        {
            return "";
        }

        std::string full_name=character->family_name+" "+character->given_name;
        
        return String(full_name.c_str());
    }

    bool SimulationCore::recruit_character
    (
        const String& character_id,
        const String& organization_id
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string org_id=organization_id.utf8().get_data();

        const CharacterData* character=character_manager.get_character(char_id);

        if
        (
            character==nullptr || 
            !character->is_alive ||
            character->has_retired
        )
        {
            return false;
        }

        if(organization_manager.get_organization(org_id)==nullptr)
        {
            return false;
        }

        if(membership_manager.has_membership(char_id))
        {
            return false;
        }

        return membership_manager.create_membership
        (
            char_id,
            org_id
        );
    }

    bool SimulationCore::recruit_former_member
    (
        const String& character_id,
        const String& organization_id
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string org_id=organization_id.utf8().get_data();

        const CharacterData* character=character_manager.get_character(char_id);

        if(character==nullptr)
        {
            return false;
        }

        if(!character->is_alive)
        {
            return false;
        }

        if(character->has_retired)
        {
            return false;
        }

        if(organization_manager.get_organization(org_id)==nullptr)
        {
            return false;
        }

        if
        (
            membership_manager.was_expelled_from_organization
            (
                char_id,
                org_id
            )
        )
        {
            return false;
        }

        if(membership_manager.has_membership(char_id))
        {
            return false;
        }
        
        return membership_manager.create_former_member_membership
        (
            char_id,
            org_id
        );

    }

    String SimulationCore::get_member_organization_id
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();

        const MembershipData* membership=membership_manager.get_membership(char_id);

        if(membership==nullptr)
        {
            return "";
        }

        return String(membership->organization_id.c_str());
    }

    int SimulationCore::get_membership_count() const
    {
        return membership_manager.get_membership_count();
    }

    int SimulationCore::get_organization_member_count
    (
        const String& organization_id
    ) const
    {
        std::string org_id=organization_id.utf8().get_data();

        return membership_manager.get_organization_member_count(org_id);
    }

    bool SimulationCore::mark_associate_proven
    (
            const String& character_id,
            int month,
            int year
    )
    {
        std::string char_id=character_id.utf8().get_data();

        return membership_manager.mark_associate_proven
        (
            char_id,
            month,
            year
        );
    }

    bool SimulationCore::initiate_associate
    (
        const String& character_id
    )
    {
        std::string char_id=character_id.utf8().get_data();

        return membership_manager.initiate_associate(char_id);
    }

    bool SimulationCore::promote_linear_rank
    (
        const String& character_id
    )
    {
        std::string char_id=character_id.utf8().get_data();

        return membership_manager.promote_linear_rank(char_id);
    }

    bool SimulationCore::conduct_brother_cup
    (
        const String& character_id
    )
    {
        std::string char_id=character_id.utf8().get_data();

        return membership_manager.conduct_brother_cup(char_id);
    }

    bool SimulationCore::appoint_special_rank
    (
        const String& character_id,
        const String& new_rank
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string n_rank=new_rank.utf8().get_data();

        MembershipRank rank;

        if(n_rank=="FUKU_HONBUCHO")
        {
            rank=MembershipRank::FUKU_HONBUCHO;
        }
        else if(n_rank=="WAKA_HOSA")
        {   
            rank=MembershipRank::WAKA_HOSA;
        }
        else if(n_rank=="WAKAGASHIRA")
        {
            rank=MembershipRank::WAKAGASHIRA;
        }
        else if(n_rank=="HONBUCHO")
        {
            rank=MembershipRank::HONBUCHO;
        }
        else if(n_rank=="SHATEIGASHIRA")
        {
            rank=MembershipRank::SHATEIGASHIRA;
        }
        else if(n_rank=="KOMON")
        {
            rank=MembershipRank::KOMON;
        }
        else if(n_rank=="SENIOR_KOMON")
        {
            rank=MembershipRank::SENIOR_KOMON;
        }
        else if(n_rank=="KAIKEI")
        {
            rank=MembershipRank::KAIKEI;
        }
        else if(n_rank=="SHINGIIN")
        {
            rank=MembershipRank::SHINGIIN;
        }
        else
        {
            return false;
        }

        return membership_manager.appoint_special_rank(char_id,rank);
    }

    bool SimulationCore::request_leave
    (
        const String& character_id,
        long long tribute,
        int month,
        int year
    )
    {
        std::string char_id=character_id.utf8().get_data();

        return membership_manager.request_leave
        (
            char_id,
            tribute,
            month,
            year
        );
    }

    bool SimulationCore::resolve_leave_request
    (
        const String& character_id,
        const String& decision,
        int month,
        int year
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string decision_value=decision.utf8().get_data();

        LeaveDecision leave_decision;

        if(decision_value=="ACCEPT_TRIBUTE")
        {
            leave_decision=LeaveDecision::ACCEPT_TRIBUTE;
        }
        else if(decision_value=="DEMAND_YUBITSUME")
        {
            leave_decision=LeaveDecision::DEMAND_YUBITSUME;
        }
        else if(decision_value=="DEMAND_BOTH")
        {
            leave_decision=LeaveDecision::DEMAND_BOTH;
        }
        else if(decision_value=="PUNISH_FOR_REQUEST")
        {
            leave_decision=LeaveDecision::PUNISH_FOR_REQUEST;
        }
        else if(decision_value=="REFUSE")
        {
            leave_decision=LeaveDecision::REFUSE;
        }
        else
        {
            return false;
        }


        return membership_manager.resolve_leave_request
        (
            char_id,
            leave_decision,
            month,
            year
        );
    }

    bool SimulationCore::complete_yubitsume
    (
        const String& character_id,
        int month,
        int year
    )
    {
        std::string char_id=character_id.utf8().get_data();

        const MembershipData* membership=membership_manager.get_membership(char_id);

        if(membership==nullptr)
        {
            return false;
        }

        if(membership->membership_status!=MembershipStatus::ACTIVE)
        {
            return false;
        }

        if(!membership->yubitsume_required)
        {
            return false;
        }

        if(membership->yubitsume_completed)
        {
            return false;
        }

        if
        (
            !character_manager.complete_yubitsume
            (
                char_id,
                month,
                year
            )
        )
        {
            return false;
        }

        return membership_manager.mark_yubitsume_completed
        (
            char_id
        );
    }

    bool SimulationCore::finalize_retirement
    (
        const String& character_id,
        int month,
        int year
    )
    {
        std::string char_id=character_id.utf8().get_data();

        const CharacterData* character=character_manager.get_character(char_id);

        if
        (
            character==nullptr ||
            !character->is_alive ||
            character->has_retired
        )
        {
            return false;
        }

        if
        (
            !membership_manager.finalize_retirement
            (
                char_id,
                month,
                year
            )
        )
        {
            return false;
        }

        return character_manager.mark_character_retired(char_id);

    }

    bool SimulationCore::expel_member
    (
        const String& character_id,
        int month,
        int year
    )
    {
        std::string char_id=character_id.utf8().get_data();

        const CharacterData* character=character_manager.get_character(char_id);

        if
        (
            character==nullptr ||
            !character->is_alive ||
            character->has_retired
        )
        {
            return false;
        }

        return membership_manager.expel_member
        (
            char_id,
            month,
            year
        );
    }

    String SimulationCore::get_recruitment_order_id
    (
        const String& recruiter_character_id
    )
    {
        std::string recruiter_id=recruiter_character_id.utf8().get_data();

        const RecruitmentOrderData* order=recruitment_manager.get_recruitment_order_by_recruiter
        (
            recruiter_id
        );

        if(order==nullptr)
        {
            return "";
        }

        return String(order->order_id.c_str());

    }

    bool SimulationCore::issue_recruitment_order
    (
        const String& recruiter_character_id,
        const String& organization_id
    )
    {
        std::string recruiter_id=recruiter_character_id.utf8().get_data();
        std::string org_id=organization_id.utf8().get_data();

        const CharacterData* character=character_manager.get_character(recruiter_id);

        if
        (
            character==nullptr||
            !character->is_alive||
            character->has_retired
        )
        {
            return false;
        }

        if(organization_manager.get_organization(org_id)==nullptr)
        {
            return false;
        }

        const MembershipData* membership=membership_manager.get_membership(recruiter_id);

        if(membership==nullptr)
        {
            return false;
        }

        if
        (
            membership->membership_status!=MembershipStatus::ACTIVE||
            membership->organization_id!=org_id
        )
        {
            return false;
        }

        return recruitment_manager.issue_recruitment_order
        (
            recruiter_id,
            org_id,
            time_system.get_current_month(),
            time_system.get_current_year()
        );
    }

    bool SimulationCore::add_recruitment_candidate
    (
        const String& character_id,
        const String& recruitment_order_id,
        const String& candidate_type
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string order_id=recruitment_order_id.utf8().get_data();
        std::string type=candidate_type.utf8().get_data();

        const CharacterData* character=character_manager.get_character(char_id);

        if
        (
            character==nullptr||
            !character->is_alive||
            character->has_retired
        )
        {
            return false;
        }

        if(membership_manager.has_membership(char_id))
        {
            return false;
        }

        RecruitmentCandidateType recruitment_type;

        if(type=="NEWCOMER")
        {
            recruitment_type=RecruitmentCandidateType::NEWCOMER;
        }
        else if(type=="FORMER_YAKUZA")
        {
            recruitment_type=RecruitmentCandidateType::FORMER_YAKUZA;
        }
        else if(type=="ELITE_FORMER_YAKUZA")
        {
            recruitment_type=RecruitmentCandidateType::ELITE_FORMER_YAKUZA;
        }
        else
        {
            return false;
        }

        return recruitment_manager.add_candidate(char_id,order_id,recruitment_type);
    }

    PackedStringArray SimulationCore::get_recruitment_candidates
    (
        const String& recruitment_order_id
    )
    {
        std::string order_id=recruitment_order_id.utf8().get_data();

        PackedStringArray candidates;

        std::vector<RecruitmentCandidateData> recruitment_candidates=recruitment_manager.get_candidates(order_id);

        for(const RecruitmentCandidateData& candidate:recruitment_candidates)
        {
            candidates.append(String(candidate.character_id.c_str()));
        }
        
        return candidates;
    }

    bool SimulationCore::complete_recruitment_order
    (
        const String& character_id,
        const String& recruitment_order_id
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string order_id=recruitment_order_id.utf8().get_data();

        const RecruitmentOrderData* order=recruitment_manager.get_recruitment_order(order_id);

        if(order==nullptr)
        {
            return false;
        }

        if(order->recruiter_character_id!=char_id)
        {
            return false;
        }

        return recruitment_manager.complete_recruitment_order
        (
            order_id,
            time_system.get_current_month(),
            time_system.get_current_year()
        );
    }

    bool SimulationCore::reject_recruitment_candidate
    (
        const String& recruiter_character_id,
        const String& candidate_character_id,
        const String& recruitment_order_id
    )
    {
        std::string recruiter_id=recruiter_character_id.utf8().get_data();
        std::string candidate_id=candidate_character_id.utf8().get_data();
        std::string order_id=recruitment_order_id.utf8().get_data();

        const RecruitmentOrderData* order=recruitment_manager.get_recruitment_order(order_id);

        if(order==nullptr)
        {
            return false;
        }

        if(order->recruiter_character_id!=recruiter_id)
        {
            return false;
        }

        return recruitment_manager.reject_candidate
        (
            candidate_id,
            order_id
        );
    }

    bool SimulationCore::accept_recruitment_candidate
    (
        const String& recruiter_character_id,
        const String& candidate_character_id,
        const String& recruitment_order_id
    )
    {
        std::string recruiter_id=recruiter_character_id.utf8().get_data();
        std::string candidate_id=candidate_character_id.utf8().get_data();
        std::string order_id=recruitment_order_id.utf8().get_data();

        const RecruitmentOrderData* order=recruitment_manager.get_recruitment_order(order_id);

        if(order==nullptr)
        {
            return false;
        }

        if
        (
            order->recruiter_character_id!=recruiter_id||
            order->status!=RecruitmentOrderStatus::COMPLETED
        )
        {
            return false;
        }

        const RecruitmentCandidateData* candidate=recruitment_manager.get_candidate(candidate_id,order_id);

        if
        (
            candidate==nullptr||
            candidate->status!=RecruitmentCandidateStatus::AVAILABLE
        )
        {
            return false;
        }

        bool recruited=false;

        switch(candidate->type)
        {
            case RecruitmentCandidateType::NEWCOMER:
            {
                recruited=recruit_character
                (
                    String(candidate_id.c_str()),
                    String(order->organization_id.c_str())
                );
                break;
            }
            case RecruitmentCandidateType::FORMER_YAKUZA:
            case RecruitmentCandidateType::ELITE_FORMER_YAKUZA:
            {
                recruited=recruit_former_member
                (
                    String(candidate_id.c_str()),
                    String(order->organization_id.c_str())
                );
                break;
            }
            default:
                return false;
        }

        if(!recruited)
        {
            return false;
        }

        return recruitment_manager.accept_candidate(candidate_id,order_id);
    }

}