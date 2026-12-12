#pragma once

#include "recruitment_candidate_data.hpp"
#include "recruitment_order_data.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace godot
{
    class RecruitmentManager
    {
        private:

            std::unordered_map<std::string,RecruitmentOrderData> orders;
            
            std::vector<RecruitmentCandidateData> candidates;

            int next_order_id=1;

        public:

            bool issue_recruitment_order
            (
                const std::string& recruiter_character_id,
                const std::string& organization_id,
                int month,
                int year
            );

            const RecruitmentOrderData* get_recruitment_order
            (
                const std::string& order_id
            ) const;

            const RecruitmentOrderData* get_recruitment_order_by_recruiter
            (
                const std::string& recruiter_character_id
            ) const;

            bool add_candidate
            (
                const std::string& character_id,
                const std::string& recruitment_order_id,
                RecruitmentCandidateType type
            );

            std::vector<RecruitmentCandidateData> get_candidates
            (
                const std::string& recruitment_order_id
            ) const;

            bool complete_recruitment_order
            (
                const std::string& recruitment_order_id,
                int month,
                int year
            );

            bool reject_candidate
            (
                const std::string& character_id,
                const std::string& recruitment_order_id
            );

            bool accept_candidate
            (
                const std::string& character_id,
                const std::string& recruitment_order_id
            );

            const RecruitmentCandidateData* get_candidate
            (
                const std::string& character_id,
                const std::string& recruitment_order_id
            ) const;

            std::vector<RecruitmentOrderData> get_in_progress_orders
            (
                int month,
                int year
            ) const;
    };
}