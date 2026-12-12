#pragma once

namespace godot
{
    class RecruitmentManager;

    class MonthlySimulationSystem
    {
        public:
            bool process_month
            (
                RecruitmentManager& recruitment_manager,
                int month,
                int year
            );
    };
}