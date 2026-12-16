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

        if
        (
            active_memberships.find(character_id)!=
            active_memberships.end()
        )
        {
            return false;
        }

        MembershipData membership;

        membership.membership_id="membership_"+std::to_string(next_membership_id);
        membership.character_id=character_id;
        membership.organization_id=organization_id;

        auto result=memberships.emplace
        (
            membership.membership_id,
            membership
        );

        if(!result.second)
        {
            return false;
        }

        active_memberships.emplace
        (
            character_id,
            membership.membership_id
        );

        next_membership_id++;

        return true;
    }

    bool MembershipManager::create_former_member_membership
    (
        const std::string& character_id,
        const std::string& organization_id
    )
    {
        if(character_id.empty()||organization_id.empty())
        {
            return false;
        }

        if
        (
            active_memberships.find(character_id)!=
            active_memberships.end()
        )
        {
            return false;
        }

        MembershipData membership;

        membership.membership_id="membership_"+std::to_string(next_membership_id);
        membership.character_id=character_id;
        membership.organization_id=organization_id;
        membership.rank=MembershipRank::WAKASHU;
        membership.lineage=MembershipLineage::CHILD;
        membership.associate_status=AssociateStatus::PROVEN;

        auto result=memberships.emplace
        (
            membership.membership_id,
            membership
        );

        if(!result.second)
        {
            return false;
        }

        active_memberships.emplace
        (
            character_id,
            membership.membership_id
        );

        next_membership_id++;

        return true;

    }

    const MembershipData* MembershipManager::get_membership
    (
        const std::string& character_id
    ) const
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return nullptr;
        }
        
        auto membership=memberships.find(active->second);

        if(membership==memberships.end())
        {
            return nullptr;
        }
        
        return &membership->second;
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

        for(const auto& entry:active_memberships)
        {
            auto membership=memberships.find(entry.second);

            if(membership==memberships.end())
            {
                continue;
            }

            if(membership->second.organization_id==organization_id)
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
        return active_memberships.find(character_id)!=active_memberships.end();
    }

    bool MembershipManager::set_superior_member
    (
        const std::string& character_id,
        const std::string& superior_character_id
    )
    {
        if
        (
            character_id.empty()||
            superior_character_id.empty()||
            character_id==superior_character_id
        )
        {
            return false;
        }

        auto member=active_memberships.find(character_id);
        auto superior=active_memberships.find(superior_character_id);

        if
        (
            member==active_memberships.end()||
            superior==active_memberships.end()
        )
        {
            return false;
        }

        auto membership=memberships.find(member->second);

        if(membership==memberships.end())
        {
            return false;
        }

        membership->second.superior_character_id=superior_character_id;

        return true;
    }

    std::string MembershipManager::get_superior_member
    (
        const std::string& character_id
    ) const
    {
        const MembershipData* membership=get_membership(character_id);

        if(membership==nullptr)
        {
            return "";
        }

        return membership->superior_character_id;
    }

    bool MembershipManager::mark_associate_proven
    (
        const std::string& character_id,
        int month,
        int year
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.rank!=MembershipRank::ASSOCIATE)
        {
            return false;
        }

        if(membership.associate_status!=AssociateStatus::PROBATIONARY)
        {
            return false;
        }
        
        if
        (
            month<1 ||
            month>12 ||
            year <1
        )
        {
            return false;
        }

        membership.associate_status=AssociateStatus::PROVEN;
        membership.proven_month=month;
        membership.proven_year=year;

        return true;
    }

    bool MembershipManager::initiate_associate
    (
        const std::string& character_id
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.rank!=MembershipRank::ASSOCIATE)
        {
            return false;
        }

        if(membership.associate_status!=AssociateStatus::PROVEN)
        {
            return false;
        }

        membership.rank=MembershipRank::WAKASHU;
        membership.lineage=MembershipLineage::CHILD;

        return true;
    }

    bool MembershipManager::promote_linear_rank
    (
        const std::string& character_id
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.lineage!=MembershipLineage::CHILD)
        {
            return false;
        }

        switch(membership.rank)
        {
            case MembershipRank::WAKASHU:
            {
                membership.rank=MembershipRank::KANBU;
                return true;    
            }
            case MembershipRank::KANBU:
            {
                membership.rank=MembershipRank::SENIOR_KANBU;
                return true;
            }
            default:
                return false;
        }

    }

    bool MembershipManager::conduct_brother_cup
    (
        const std::string& character_id
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.rank!=MembershipRank::SENIOR_KANBU)
        {
            return false;
        }

        if(membership.lineage!=MembershipLineage::CHILD)
        {
            return false;
        }

        membership.rank=MembershipRank::SHATEI;
        membership.lineage=MembershipLineage::BROTHER;

        return true;
    }

    bool MembershipManager::appoint_special_rank
    (
        const std::string& character_id,
        MembershipRank new_rank
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        switch(membership.lineage)
        {
            case MembershipLineage::CHILD:
            {
                if
                (
                    membership.rank!=MembershipRank::SENIOR_KANBU &&
                    membership.rank!=MembershipRank::FUKU_HONBUCHO &&
                    membership.rank!=MembershipRank::WAKA_HOSA &&
                    membership.rank!=MembershipRank::WAKAGASHIRA 
                )
                {
                    return false;
                }

                switch(new_rank)
                {
                    case MembershipRank::FUKU_HONBUCHO:
                    case MembershipRank::WAKA_HOSA:
                    case MembershipRank::WAKAGASHIRA:
                        membership.rank=new_rank;
                        return true;
                    default:
                        return false;
                }
            }
            
            case MembershipLineage::BROTHER:
            {
                if
                (
                    membership.rank!=MembershipRank::SHATEI &&
                    membership.rank!=MembershipRank::HONBUCHO &&
                    membership.rank!=MembershipRank::SHATEIGASHIRA &&
                    membership.rank!=MembershipRank::KOMON &&
                    membership.rank!=MembershipRank::SENIOR_KOMON &&
                    membership.rank!=MembershipRank::KAIKEI &&
                    membership.rank!=MembershipRank::SHINGIIN
                )
                {
                    return false;
                }

                switch(new_rank)
                {
                    case MembershipRank::HONBUCHO:
                    case MembershipRank::SHATEIGASHIRA:
                    case MembershipRank::KOMON:
                    case MembershipRank::SENIOR_KOMON:
                    case MembershipRank::KAIKEI:
                    case MembershipRank::SHINGIIN:
                        membership.rank=new_rank;
                        return true;
                    default:
                        return false;
                }
            }
            default:
                return false;
        }
    }
    
    bool MembershipManager::request_leave
    (
        const std::string& character_id,
        long long tribute,
        int month,
        int year
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.membership_status!=MembershipStatus::ACTIVE)
        {
            return false;
        }

        if
        (
            membership.leave_request_status==LeaveRequestStatus::PENDING ||
            membership.leave_request_status==LeaveRequestStatus::APPROVED
        )
        {
            return false;
        }

        if(tribute<=0)
        {
            return false;
        }

        if(month<1 || month>12 || year<1)
        {
            return false;
        }

        membership.leave_request_status=LeaveRequestStatus::PENDING;
        membership.leave_request_month=month;
        membership.leave_request_year=year;
        membership.retirement_tribute=tribute;

        return true;
    }

    bool MembershipManager::resolve_leave_request
    (
        const std::string& character_id,
        LeaveDecision decision,
        int month,
        int year
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.membership_status!=MembershipStatus::ACTIVE)
        {
            return false;
        }
        
        if(membership.leave_request_status!=LeaveRequestStatus::PENDING)
        {
            return false;
        }

        if(month<1 || month>12 || year<1)
        {
            return false;
        }

        switch(decision)
        {
            case LeaveDecision::ACCEPT_TRIBUTE:
            {
                membership.leave_decision_month=month;
                membership.leave_decision_year=year;
                membership.leave_request_status=LeaveRequestStatus::APPROVED;
                membership.leave_decision=decision;
                membership.tribute_accepted=true;
                return true;
            }
            case LeaveDecision::DEMAND_YUBITSUME:
            {
                membership.leave_decision_month=month;
                membership.leave_decision_year=year;
                membership.leave_request_status=LeaveRequestStatus::APPROVED;
                membership.leave_decision=decision;
                membership.yubitsume_required=true;
                return true;
            }
            case LeaveDecision::DEMAND_BOTH:
            {
                membership.leave_decision_month=month;
                membership.leave_decision_year=year;
                membership.leave_request_status=LeaveRequestStatus::APPROVED;
                membership.leave_decision=decision;
                membership.tribute_accepted=true;
                membership.yubitsume_required=true;
                return true;
            }
            case LeaveDecision::PUNISH_FOR_REQUEST:
            {
                membership.leave_decision_month=month;
                membership.leave_decision_year=year;
                membership.leave_request_status=LeaveRequestStatus::DENIED;
                membership.leave_decision=decision;
                membership.yubitsume_required=true;
                return true;
            }
            case LeaveDecision::REFUSE:
            {
                membership.leave_decision_month=month;
                membership.leave_decision_year=year;
                membership.leave_request_status=LeaveRequestStatus::DENIED;
                membership.leave_decision=decision;
                return true;
            }
            default:
                return false;
        }
    }

    bool MembershipManager::mark_yubitsume_completed
    (
        const std::string& character_id
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.membership_status!=MembershipStatus::ACTIVE)
        {
            return false;
        }

        if(!membership.yubitsume_required)
        {
            return false;
        }

        if(membership.yubitsume_completed)
        {
            return false;
        }

        membership.yubitsume_completed=true;
        membership.yubitsume_required=false;

        return true;
    }

    bool MembershipManager::finalize_retirement
    (
        const std::string& character_id,
        int month,
        int year
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);

        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.membership_status!=MembershipStatus::ACTIVE)
        {
            return false;
        }

        if(membership.leave_request_status!=LeaveRequestStatus::APPROVED)
        {
            return false;
        }

        if
        (
            month>12||
            month<1||
            year<1
        )
        {
            return false;
        }

        if
        (
            membership.leave_decision!=LeaveDecision::ACCEPT_TRIBUTE&&
            membership.leave_decision!=LeaveDecision::DEMAND_YUBITSUME&&
            membership.leave_decision!=LeaveDecision::DEMAND_BOTH
        )
        {
            return false;
        }

        if(membership.yubitsume_required)
        {
            return false;
        }

        if
        (
            (
                membership.leave_decision==LeaveDecision::DEMAND_YUBITSUME||
                membership.leave_decision==LeaveDecision::DEMAND_BOTH
            ) && 
            !membership.yubitsume_completed
        )
        {
            return false;
        }

        membership.membership_status=MembershipStatus::LEFT;
        membership.departure_month=month;
        membership.departure_year=year;

        active_memberships.erase(active);

        return true;
    }

    bool MembershipManager::expel_member
    (
        const std::string& character_id,
        int month,
        int year
    )
    {
        auto active=active_memberships.find(character_id);

        if(active==active_memberships.end())
        {
            return false;
        }

        auto member=memberships.find(active->second);
        
        if(member==memberships.end())
        {
            return false;
        }

        MembershipData& membership=member->second;

        if(membership.membership_status!=MembershipStatus::ACTIVE)
        {
            return false;
        }

        if(month<1||month>12||year<1)
        {
            return false;
        }

        membership.membership_status=MembershipStatus::EXPELLED;
        membership.departure_month=month;
        membership.departure_year=year;

        active_memberships.erase(active);

        return true;

    }

    bool MembershipManager::was_expelled_from_organization
    (
        const std::string& character_id,
        const std::string& organization_id
    ) const
    {
        for(const auto& entry:memberships)
        {
            const MembershipData& membership=entry.second;

            if(membership.character_id!=character_id)
            {
                continue;
            }

            if(membership.organization_id!=organization_id)
            {
                continue;
            }

            if(membership.membership_status==MembershipStatus::EXPELLED)
            {
                return true;
            }
        }

        return false;
    }
}