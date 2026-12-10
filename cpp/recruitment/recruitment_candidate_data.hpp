#pragma once

#include <string>

namespace godot
{
    enum class RecruitmentCandidateType
    {
        NEWCOMER,
        FORMER_YAKUZA,
        ELITE_FORMER_YAKUZA
    };

    enum class RecruitmentCandidateStatus
    {
        AVAILABLE,
        ACCEPTED,
        REJECTED
    };

    struct RecruitmentCandidateData
    {
        std::string character_id;
        std::string recruitment_order_id;

        RecruitmentCandidateType type=RecruitmentCandidateType::NEWCOMER;
        RecruitmentCandidateStatus status=RecruitmentCandidateStatus::AVAILABLE;
    };
}