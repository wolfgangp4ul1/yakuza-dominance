#pragma once

#include "organization_data.hpp"

#include <unordered_map>
#include <string>
#include <cstddef>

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
    };
}