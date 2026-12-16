#pragma once

#include "organization_data.hpp"

#include <unordered_map>
#include <string>
#include <cstddef>
#include <vector>

namespace godot
{
    class OrganizationManager
    {
        private:
            std::unordered_map<std::string,OrganizationData> organizations;
        public:
            bool create_organization(const OrganizationData& organization);

            const OrganizationData* get_organization(const std::string& id) const;

            size_t get_organization_count() const;

            bool set_organization_leader
            (
                const std::string& organization_id,
                const std::string& character_id
            );

            std::string get_organization_leader_id
            (
                const std::string& organization_id
            ) const;

            std::string get_parent_organization_id(const std::string& id) const;

            std::vector<std::string> get_direct_subsidiaries
            (
                const std::string& id
            ) const;

            std::string get_ultimate_boss_house_id(const std::string& id) const;

            std::vector<std::string> get_all_descendants(const std::string& id) const;

            std::vector<std::string> get_ancestors(const std::string& id) const;

            bool submit_to_house
            (
                const std::string& organization_id,
                const std::string& new_parent_id
            );

            bool transfer_allegiance
            (
                const std::string& organization_id,
                const std::string& new_parent_id
            );
            bool declare_independence(const std::string& organization_id);
    };
}