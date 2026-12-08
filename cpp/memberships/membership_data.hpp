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

    struct MembershipData
    {
        std::string character_id;
        std::string organization_id;

        MembershipRank rank= MembershipRank::ASSOCIATE;
        MembershipLineage lineage=MembershipLineage::NONE;
        AssociateStatus associate_status= AssociateStatus::PROBATIONARY;

        int completed_jobs=0;

        int proven_month=0;
        int proven_year=0;
    };
}