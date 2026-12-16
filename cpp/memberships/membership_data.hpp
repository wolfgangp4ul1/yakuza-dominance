#pragma once

#include <string>

namespace godot
{
    enum class MembershipRank
    {
        ASSOCIATE,//probationary members
        
        WAKASHU,//linear promotions, newly intiated child
        KANBU,//junior brother
        SENIOR_KANBU,//senior brother

        FUKU_HONBUCHO,//able to work on field leading the HQ but cant form his own crew and house as hes the HQ commander
        WAKA_HOSA,//3 SEATS
        WAKAGASHIRA, //heir and captain and underboss

        SHATEI,//brother line promotion from seniorkanbu after drinking brother cup
        HONBUCHO,//honbucho helps increases the organization HQ's direct manpower 
        SHATEIGASHIRA, //eldest brother appointment
        KOMON, //3 SEATS, advisory ranks appointments available for shatei's
        SENIOR_KOMON, //senior most advisor
        KAIKEI,//advisor to the accountant retainer and reponsible for counsel on law and politics
        SHINGIIN,//advisor to the lawyer retainer and reponsible for treasury and finances
         
    };

    enum class MembershipLineage
    {
        NONE,
        CHILD,
        BROTHER
    };

    enum class AssociateStatus
    {
        PROBATIONARY,
        PROVEN
    };

    enum class MembershipStatus
    {
        ACTIVE,
        LEFT,
        EXPELLED,
        DECEASED,
    };

    enum class LeaveRequestStatus
    {
        NONE,
        PENDING,
        APPROVED,
        DENIED
    };

    enum class LeaveDecision
    {
        NONE,
        ACCEPT_TRIBUTE,
        DEMAND_YUBITSUME,
        DEMAND_BOTH,
        PUNISH_FOR_REQUEST,
        REFUSE
    };

    struct MembershipData
    {
        std::string membership_id;
        std::string character_id;
        std::string organization_id;
        std::string superior_character_id;

        MembershipRank rank= MembershipRank::ASSOCIATE;
        MembershipLineage lineage=MembershipLineage::NONE;
        AssociateStatus associate_status= AssociateStatus::PROBATIONARY;
        MembershipStatus membership_status=MembershipStatus::ACTIVE;

        LeaveRequestStatus leave_request_status=LeaveRequestStatus::NONE;
        LeaveDecision leave_decision=LeaveDecision::NONE;

        int completed_jobs=0;

        int proven_month=0;
        int proven_year=0;

        int leave_request_month=0;
        int leave_request_year=0;

        int leave_decision_month=0;
        int leave_decision_year=0;

        int departure_month=0;
        int departure_year=0;

        long long retirement_tribute=0;

        bool tribute_accepted=false;
        bool yubitsume_required=false;
        bool yubitsume_completed=false;
    };
}