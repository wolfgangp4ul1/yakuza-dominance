#pragma once

#include <string>

namespace godot
{
    enum class RecruitmentOrderStatus
    {
        IN_PROGRESS,
        COMPLETED,
        CANCELLED
    };

    struct RecruitmentOrderData
    {
        std::string order_id;
        std::string recruiter_character_id;
        std::string organization_id;

        int order_month=0;
        int order_year=0;

        int completion_month=0;
        int completion_year=0;

        RecruitmentOrderStatus status=RecruitmentOrderStatus::IN_PROGRESS;
    };
}