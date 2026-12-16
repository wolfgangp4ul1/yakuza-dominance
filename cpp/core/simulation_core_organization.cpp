#include "simulation_core.hpp"

namespace godot
{
    bool SimulationCore::create_organization
    (
        const String& id,
        const String& name,
        const String& type,
        const String& structure,
        const String& parent_organization_id
    )
    {
        OrganizationData organization;

        organization.id=id.utf8().get_data();
        organization.name=name.utf8().get_data();
        organization.parent_organization_id=parent_organization_id.utf8().get_data();

        if(type=="YAKUZA")
        {
            organization.type=OrganizationType::YAKUZA;
        }
        else if(type=="BOSOZOKU")
        {
            organization.type=OrganizationType::BOSOZOKU;
        }
        else
        {
            return false;
        }

        if(structure=="BOSS_HOUSE")
        {
            organization.structure=OrganizationStructure::BOSS_HOUSE;
        }
        else if(structure=="VASSAL_HOUSE")
        {
            organization.structure=OrganizationStructure::VASSAL_HOUSE;
        }
        else if(structure=="VASSAL_CREW")
        {
            organization.structure=OrganizationStructure::VASSAL_CREW;
        }
        else
        {
            return false;
        }

        return organization_manager.create_organization(organization);
    }

    int SimulationCore::get_organization_count() const
    {
        return static_cast<int>(organization_manager.get_organization_count());
    }

    String SimulationCore::get_organization_name
    (
        const String& id
    ) const
    {
        std::string organization_id=id.utf8().get_data();

        const OrganizationData* organization=organization_manager.get_organization(organization_id);

        if(organization==nullptr)
        {
            return "";
        }
        return String(organization->name.c_str());
    }

    String SimulationCore::get_parent_organization_id
    (
        const String& id
    ) const
    {
        std::string parent_id=organization_manager.get_parent_organization_id
        (
            id.utf8().get_data()
        );
        return String(parent_id.c_str());
    }

    bool SimulationCore::set_organization_leader
    (
        const String& organization_id,
        const String& character_id
    )
    {
        std::string org_id=organization_id.utf8().get_data();
        std::string char_id=character_id.utf8().get_data();

        const OrganizationData* organization=organization_manager.get_organization(org_id);

        if(organization==nullptr)
        {
            return false;
        }

        if(organization->structure==OrganizationStructure::VASSAL_CREW)
        {
            return false;
        }

        const MembershipData* membership=membership_manager.get_membership(char_id);

        if
        (
            membership==nullptr||
            membership->organization_id!=org_id
        )
        {
            return false;
        }

        return organization_manager.set_organization_leader
        (
            org_id,
            char_id
        );
    }

    String SimulationCore::get_organization_leader_id
    (
        const String& organization_id
    ) const
    {
        std::string leader_id=organization_manager.get_organization_leader_id
        (
            organization_id.utf8().get_data()
        );

        return String(leader_id.c_str());
    }

    PackedStringArray SimulationCore::get_direct_subsidiaries
    (
        const String& id
    ) const
    {
        PackedStringArray result;

        std::vector<std::string> direct_subsidiaries=organization_manager.get_direct_subsidiaries
        (
            id.utf8().get_data()
        );

        for(const auto& subsidiary_id:direct_subsidiaries)
        {
            result.append(String(subsidiary_id.c_str()));
        }
        return result;
    }

    String SimulationCore::get_ultimate_boss_house_id
    (
        const String& id
    ) const
    {
        std::string ultimate_boss_house_id=organization_manager.get_ultimate_boss_house_id
        (
            id.utf8().get_data()
        );
        return String(ultimate_boss_house_id.c_str());
    }

    PackedStringArray SimulationCore::get_all_descendants
    (
        const String& id
    ) const
    {
        PackedStringArray result;

        std::vector<std::string> all_descendants=organization_manager.get_all_descendants
        (
            id.utf8().get_data()
        );
        
        for(const auto& descendant_id:all_descendants)
        {
            result.append(String(descendant_id.c_str()));
        }
        return result;
    }

    PackedStringArray SimulationCore::get_ancestors
    (
        const String& id
    ) const
    {
        PackedStringArray result;

        std::vector<std::string> ancestors=organization_manager.get_ancestors
        (
            id.utf8().get_data()
        );

        for(const auto& ancestor_id:ancestors)
        {
            result.append(String(ancestor_id.c_str()));
        }
        return result;
    }

    bool SimulationCore::submit_to_house
    (
        const String& organization_id,
        const String& new_parent_id 
    )
    {
        std::string organization=organization_id.utf8().get_data();
        std::string new_parent=new_parent_id.utf8().get_data();

        return organization_manager.submit_to_house(organization,new_parent);
    }

    bool SimulationCore::transfer_allegiance
    (
        const String& organization_id,
        const String& new_parent_id 
    )
    {
        std::string organization=organization_id.utf8().get_data();
        std::string new_parent=new_parent_id.utf8().get_data();

        return organization_manager.transfer_allegiance(organization,new_parent);
    }

    bool SimulationCore::declare_independence(const String& organization_id)
    {
        std::string organization=organization_id.utf8().get_data();

        return organization_manager.declare_independence(organization);
    }
}