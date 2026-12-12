#pragma once

#include <RED4ext/CName.hpp>
#include <RED4ext/Common.hpp>
#include <RED4ext/Handle.hpp>
#include <RED4ext/ISerializable.hpp>
#include <RED4ext/RTTISystem.hpp>
#include <RED4ext/Scripting/Natives/Generated/physics/CustomFilterData.hpp>
#include <RED4ext/Scripting/Natives/Generated/physics/QueryFilter.hpp>
#include <RED4ext/Scripting/Natives/Generated/physics/SimulationFilter.hpp>

#include <cstdint>

namespace RED4ext
{
namespace physics
{
struct FilterData : ISerializable, IHookable
{
    static constexpr const char* NAME = "physicsFilterData";
    static constexpr const char* ALIAS = NAME;

    RED4EXT_IMPL_NATIVE_TYPE();

    // physics::FilterData::ApplyPreset, inlined in 2.51: the preset's override from the collision filter resource
    // (CollisionFilterResource::GetOverride, also inlined), then UpdateFiltersBasedOnPreset
    void LoadPreset(CName name) {
        // the physics system's global; +0x50 is its CollisionFilterResource, whose +0x88 holds the overrides
        auto system = UniversalRelocPtr<uint8_t*>(1726031921).operator uint8_t*();
        auto resource = *reinterpret_cast<uint8_t**>(system + 0x50);
        auto overrides = *reinterpret_cast<uint8_t**>(resource + 0x88);
        if (overrides) {
            auto entry = *reinterpret_cast<CName**>(overrides + 0x30);
            auto end = entry + 2 * *reinterpret_cast<uint32_t*>(overrides + 0x3C);
            for (; entry != end; entry += 2) {
                if (entry[0] == name) {
                    name = entry[1];
                    break;
                }
            }
        }
        preset = name;
        // void physics::FilterData::UpdateFiltersBasedOnPreset() const
        UniversalRelocFunc<void (*)(FilterData*)>(1303975057)(this);
    }

    // the FilterData constructor, inlined in 2.51: runs the class's native constructor on the memory
    static void * Init(FilterData * filterData) {
        CRTTISystem::Get()->GetClass(NAME)->ConstructCls(filterData);
        return filterData;
    }

    QueryFilter queryFilter;                   // 30
    SimulationFilter simulationFilter;         // 40
    CName preset;                              // 50
    Handle<CustomFilterData> customFilterData; // 58
};
RED4EXT_ASSERT_SIZE(FilterData, 0x68);
} // namespace physics
using physicsFilterData = physics::FilterData;
} // namespace RED4ext
