#include "recruitment_manager.hpp"

namespace godot
{
    bool RecruitmentManager::issue_recruitment_order
    (
        const std::string& recruiter_character_id,
        const std::string& organization_id,
        int month,
        int year
    )
    {
        if(recruiter_character_id.empty())
        {
            return false;
        }

        if(organization_id.empty())
        {
            return false;
        }

        if(month<1||month>12||year<1)
        {
            return false;
        }

        for(const auto& entry:orders)
        {
            const RecruitmentOrderData& order=entry.second;

            if(order.recruiter_character_id!=recruiter_character_id)
            {
                continue;
            }
            
            if(order.status==RecruitmentOrderStatus::IN_PROGRESS)
            {
                return false;
            }
        }

        RecruitmentOrderData order;

        order.order_id="recruitment_"+std::to_string(next_order_id);
        order.recruiter_character_id=recruiter_character_id;
        order.organization_id=organization_id;
        order.order_month=month;
        order.order_year=year;

        auto result=orders.emplace(order.order_id,order);

        if(!result.second)
        {
            return false;
        }

        next_order_id++;

        return true;
    }

    const RecruitmentOrderData* RecruitmentManager::get_recruitment_order
    (
        const std::string& order_id
    ) const
    {
        auto order=orders.find(order_id);

        if(order==orders.end())
        {
            return nullptr;
        }

        return &order->second;
    }

    const RecruitmentOrderData* RecruitmentManager::get_recruitment_order_by_recruiter
    (
        const std::string& recruiter_character_id
    ) const
    {
        if(recruiter_character_id.empty())
        {
            return nullptr;
        }

        for(const auto& entry:orders)
        {
            const RecruitmentOrderData& order=entry.second;

            if(order.recruiter_character_id==recruiter_character_id)
            {
                if(order.status==RecruitmentOrderStatus::IN_PROGRESS)
                {
                    return &order;
                }
            }
        }

        return nullptr;
    }

    bool RecruitmentManager::add_candidate
    (
        const std::string& character_id,
        const std::string& recruitment_order_id,
        RecruitmentCandidateType type
    )
    {
        if(character_id.empty())
        {
            return false;
        }

        if(recruitment_order_id.empty())
        {
            return false;
        }

        auto order=orders.find(recruitment_order_id);

        if(order==orders.end())
        {
            return false;
        }

        if(order->second.status!=RecruitmentOrderStatus::IN_PROGRESS)
        {
            return false;
        }

        for(const RecruitmentCandidateData& candidate:candidates)
        {
            if(candidate.recruitment_order_id!=recruitment_order_id)
            {
                continue;
            }

            if(candidate.character_id==character_id)
            {
                return false;
            }
        }
        RecruitmentCandidateData candidate;

        candidate.character_id=character_id;
        candidate.recruitment_order_id=recruitment_order_id;
        candidate.type=type;

        candidates.push_back(candidate);

        return true;
    }
    
    std::vector<RecruitmentCandidateData> RecruitmentManager::get_candidates
    (
        const std::string& recruitment_order_id
    ) const
    {
        std::vector<RecruitmentCandidateData> result;

        for(const RecruitmentCandidateData& candidate:candidates)
        {
            if(candidate.recruitment_order_id==recruitment_order_id)
            {
                result.push_back(candidate);
            }
        }

        return result;
    }

    bool RecruitmentManager::complete_recruitment_order
    (
        const std::string& recruitment_order_id,
        int month,
        int year
    )
    {
        if(recruitment_order_id.empty())
        {
            return false;
        }

        if(month<1||month>12||year<1)
        {
            return false;
        }

        auto order=orders.find(recruitment_order_id);

        if(order==orders.end())
        {
            return false;
        }

        RecruitmentOrderData& data=order->second;

        if(data.status!=RecruitmentOrderStatus::IN_PROGRESS)
        {
            return false;
        }

        if(data.order_month!=month||data.order_year!=year)
        {
            return false;
        }

        data.status=RecruitmentOrderStatus::COMPLETED;
        data.completion_month=month;
        data.completion_year=year;

        return true;
    }

    bool RecruitmentManager::reject_candidate
    (
        const std::string& character_id,
        const std::string& recruitment_order_id
    )
    {
        if(character_id.empty())
        {
            return false;
        }
        
        if(recruitment_order_id.empty())
        {
            return false;
        }

        auto order=orders.find(recruitment_order_id);

        if(order==orders.end())
        {
            return false;
        }

        if(order->second.status!=RecruitmentOrderStatus::COMPLETED)
        {
            return false;
        }

        for(RecruitmentCandidateData& candidate:candidates)
        {
            if(candidate.character_id!=character_id)
            {
                continue;
            }

            if(candidate.recruitment_order_id!=recruitment_order_id)
            {
                continue;
            }

            if(candidate.status!=RecruitmentCandidateStatus::AVAILABLE)
            {
                return false;
            }

            candidate.status=RecruitmentCandidateStatus::REJECTED;

            return true;
        }

        return false;
    }

    bool RecruitmentManager::accept_candidate
    (
        const std::string& character_id,
        const std::string& recruitment_order_id
    )
    {
        if(character_id.empty())
        {
            return false;
        }

        if(recruitment_order_id.empty())
        {
            return false;
        }

        auto order=orders.find(recruitment_order_id);

        if((order==orders.end()))
        {
            return false;
        }

        if(order->second.status!=RecruitmentOrderStatus::COMPLETED)
        {
            return false;
        }

        for(RecruitmentCandidateData& candidate:candidates)
        {
            if(candidate.character_id!=character_id)
            {
                continue;
            }

            if(candidate.recruitment_order_id!=recruitment_order_id)
            {
                continue;
            }

            if(candidate.status!=RecruitmentCandidateStatus::AVAILABLE)
            {
                return false;
            }

            candidate.status=RecruitmentCandidateStatus::ACCEPTED;

            return true;
        }

        return false;
    }

    const RecruitmentCandidateData* RecruitmentManager::get_candidate
    (
        const std::string& character_id,
        const std::string& recruitment_order_id
    ) const
    {
        for(const RecruitmentCandidateData& candidate:candidates)
        {
            if
            (
                candidate.character_id==character_id&&
                candidate.recruitment_order_id==recruitment_order_id
            )
            {
                return &candidate;
            }
        }

        return nullptr;
    }

    std::vector<RecruitmentOrderData> RecruitmentManager::get_in_progress_orders
    (
        int month,
        int year
    ) const
    {
        std::vector<RecruitmentOrderData> result;

        if(month<1||month>12||year<1)
        {
            return result;
        }

        for(const auto& entry:orders)
        {
            const RecruitmentOrderData& order=entry.second;

            if(order.status!=RecruitmentOrderStatus::IN_PROGRESS)
            {
                continue;
            }

            if(order.order_month!=month||order.order_year!=year)
            {
                continue;
            }

            result.push_back(order);
        }

        return result;
    }
}