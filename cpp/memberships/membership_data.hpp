#pragma once

#include <string>

namespace godot
{
    enum class MembershipRank
    {
        ASSOSCIATE
    };

    struct MembershipData
    {
        std::string character_id;
        std::string organization_id;

        MembershipRank rank= MembershipRank::ASSOSCIATE;

        int completed_jobs=0;
        bool is_proven=false;

        int proven_month=0;
        int proven_year=0;
    };
}