#pragma once

// clang-format off

// This file is generated from the Game's Reflection data

#include <cstdint>
#include <RED4ext/Common.hpp>
#include <RED4ext/Handle.hpp>
#include <RED4ext/Scripting/Natives/Generated/physics/ICollider.hpp>
#include <RED4ext/Relocation.hpp>
#include <RED4ext/RTTISystem.hpp>

namespace RED4ext
{
namespace physics
{
struct __declspec(align(0x10)) ColliderSphere : physics::ICollider
{
    static constexpr const char* NAME = "physicsColliderSphere";
    static constexpr const char* ALIAS = NAME;
    static constexpr const uint32_t VFT = 3014331173;

    virtual void * CreatePxShape(Vector3 * descUnk140, void * descUnkB0, bool one, void * descUnkC0);
    
    // CreateHandle<ColliderSphere>(float const &), inlined in 2.51: built through RTTI instead, with the game's
    // smallest size (physics::k_physicsAbsoluteMinSize) for a radius at or under 0.025
    static Handle<ColliderSphere> * createHandleWithRadius(Handle<ICollider> * handle, float * radius) {
        auto sphere = CRTTISystem::Get()->GetClass(NAME)->CreateInstance<ColliderSphere*>(true);
        sphere->radius = *radius > 0.025f ? *radius : 0.025f;
        *handle = Handle<ICollider>(sphere);
        return reinterpret_cast<Handle<ColliderSphere>*>(handle);
    }

    float radius; // 90
    uint8_t unk94[0xA0 - 0x94]; // 94
};
RED4EXT_ASSERT_SIZE(ColliderSphere, 0xA0);
} // namespace physics
using physicsColliderSphere = physics::ColliderSphere;
} // namespace RED4ext

// clang-format on
