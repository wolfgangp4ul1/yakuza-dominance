#include "simulation_core.hpp"

namespace godot
{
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