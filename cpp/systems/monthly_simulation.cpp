#include "monthly_simulation.hpp"
#include "recruitment/recruitment_manager.hpp"

#include <vector>

namespace godot
{
    bool MonthlySimulationSystem::process_month
    (
        RecruitmentManager& recruitment_manager,
        int month,
        int year
    )
    {
        if(month<1||month>12||year<1)
        {
            return false;
        }

        std::vector<RecruitmentOrderData> orders=recruitment_manager.get_in_progress_orders(month,year);

        for(const RecruitmentOrderData& order:orders)
        {
            continue;
        }

        return true;
    }
}