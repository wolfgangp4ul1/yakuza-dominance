#include "simulation_core.hpp"

namespace godot
{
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

    bool SimulationCore::set_superior_member
    (
        const String& character_id,
        const String& superior_character_id
    )
    {
        std::string char_id=character_id.utf8().get_data();
        std::string superior_id=superior_character_id.utf8().get_data();

        return membership_manager.set_superior_member
        (
            char_id,
            superior_id
        );
    }

    String SimulationCore::get_superior_member
    (
        const String& character_id
    ) const
    {
        std::string char_id=character_id.utf8().get_data();
        std::string superior_id=membership_manager.get_superior_member(char_id);

        return String(superior_id.c_str());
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
}