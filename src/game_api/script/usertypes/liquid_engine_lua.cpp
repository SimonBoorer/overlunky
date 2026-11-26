#include "liquid_engine_lua.hpp"

#include "heap_base.hpp"
#include "liquid_engine.hpp" // for LiquidPhysicsEngine

namespace NLiquidEngine
{
void register_usertypes(sol::state& lua)
{
    /// Used in LiquidPool
    lua.new_usertype<LiquidPhysicsEngine>(
        "LiquidPhysicsEngine",
        "pause",
        &LiquidPhysicsEngine::pause_physics,
        "gravity",
        &LiquidPhysicsEngine::gravity,
        "cohesion",
        &LiquidPhysicsEngine::cohesion,
        "elasticity",
        &LiquidPhysicsEngine::agitation,
        "size",
        &LiquidPhysicsEngine::blob_size,
        "weight",
        &LiquidPhysicsEngine::weight,
        "count",
        &LiquidPhysicsEngine::entity_count,
        "physics_tick_timer",
        &LiquidPhysicsEngine::physics_tick_timer,
        "unknown12",
        &LiquidPhysicsEngine::unknown12,
        "unknown15",
        &LiquidPhysicsEngine::unknown15,
        "unknown95",
        &LiquidPhysicsEngine::unknown95,
        "unknown96",
        &LiquidPhysicsEngine::unknown96,
        "unknown97a",
        &LiquidPhysicsEngine::unknown97a,
        "unknown98a",
        &LiquidPhysicsEngine::unknown98a,
        "unknown98b",
        &LiquidPhysicsEngine::unknown98b,
        "unknown99a",
        &LiquidPhysicsEngine::unknown99a,
        "unknown99b",
        &LiquidPhysicsEngine::unknown99b,
        "unknown100a",
        &LiquidPhysicsEngine::unknown100a,
        "unknown100b",
        &LiquidPhysicsEngine::unknown100b,
        "unknown101a",
        &LiquidPhysicsEngine::unknown101a,
        "unknown101b",
        &LiquidPhysicsEngine::unknown101b,
        "unknown102a",
        &LiquidPhysicsEngine::unknown102a,
        "unknown102b",
        &LiquidPhysicsEngine::unknown102b,
        "unknown103a",
        &LiquidPhysicsEngine::unknown103a,
        "unknown103b",
        &LiquidPhysicsEngine::unknown103b,
        "unknown104a",
        &LiquidPhysicsEngine::unknown104a,
        "unknown104b",
        &LiquidPhysicsEngine::unknown104b,
        "unknown105a",
        &LiquidPhysicsEngine::unknown105a,
        "unknown105b",
        &LiquidPhysicsEngine::unknown105b);

    /// Used in LiquidPool
    lua.new_usertype<LiquidPhysicsParams>(
        "LiquidPhysicsParams",
        "gravity",
        &LiquidPhysicsParams::gravity,
        "cohesion",
        &LiquidPhysicsParams::cohesion,
        "elasticity",
        &LiquidPhysicsParams::agitation,
        "unknown3",
        &LiquidPhysicsParams::unknown3,
        "unknown6",
        &LiquidPhysicsParams::unknown6,
        "unknown7",
        &LiquidPhysicsParams::unknown7,
        "unknown9",
        &LiquidPhysicsParams::unknown9,
        "unknown10",
        &LiquidPhysicsParams::unknown10,
        "unknown11",
        &LiquidPhysicsParams::unknown11,
        "unknown12",
        &LiquidPhysicsParams::unknown12,
        "unknown13",
        &LiquidPhysicsParams::unknown13,
        "unknown14",
        &LiquidPhysicsParams::unknown14,
        "unknown15",
        &LiquidPhysicsParams::unknown15,
        "unknown16",
        &LiquidPhysicsParams::unknown16,
        "unknown17",
        &LiquidPhysicsParams::unknown17,
        "unknown18",
        &LiquidPhysicsParams::unknown18,
        "unknown19",
        &LiquidPhysicsParams::unknown19,
        "unknown20",
        &LiquidPhysicsParams::unknown20,
        "unknown21",
        &LiquidPhysicsParams::unknown21,
        "unknown22",
        &LiquidPhysicsParams::unknown22,
        "unknown23",
        &LiquidPhysicsParams::unknown23,
        "unknown24",
        &LiquidPhysicsParams::unknown24);

    /// Used in LiquidPhysics
    lua.new_usertype<LiquidPool>(
        "LiquidPool",
        "default",
        &LiquidPool::physics_defaults,
        "engine",
        &LiquidPool::physics_engine);

    /// Use LIQUID_POOL enum for the index<br/>
    /// Used in StateMemory
    lua.new_usertype<LiquidPhysics>(
        "LiquidPhysics",
        "pools",
        &LiquidPhysics::pools);

    lua.create_named_table(
        "LIQUID_POOL",
        "WATER",
        1,
        "COARSE_WATER",
        2,
        "LAVA",
        3,
        "COARSE_LAVA",
        4,
        "STAGNANT_LAVA",
        5);
    /// Removes all liquid that is about to go out of bounds, this would normally crash the game, but playlunky/overlunky patch this bug.
    /// The patch however does not destroy the liquids that fall pass the level bounds,
    /// so you may still want to use this function if you spawn a lot of liquid that may fall out of the level
    lua["fix_liquid_out_of_bounds"] = []()
    { HeapBase::get().liquid_physics()->remove_liquid_oob() /**/; };

    /// Updates the floor collisions used by the liquids, set add to false to remove tile of collision, set to true to add one
    /// optional `layer` parameter to be used when liquid was moved to back layer using [set_liquid_layer](#set_liquid_layer)
    lua["update_liquid_collision_at"] = update_liquid_collision_at;

    /// Optimized function to check for the amount of liquids at a certain position, by accessing a 2d array of liquids by third of a tile. Try the `liquids.lua` example to know better how it works.
    /// Returns a pair of water and lava, in that order.
    /// Water blobs increase the number by 2 on the grid, while lava blobs increase it by 3. The maximum is usually 6.
    /// Coarse water increase the number by 3, coarse and stagnant lava by 6. Combinations of both normal and coarse can make the number higher than 6.
    lua["get_liquids_at"] = get_liquids_at;

    /// Get the current layer that the liquid is spawn in. Related function [set_liquid_layer](#set_liquid_layer)
    lua["get_liquid_layer"] = get_liquid_layer;

    /// Attach liquid collision to entity by uid (this is what the push blocks use)
    /// Collision is based on the entity's hitbox, collision is removed when the entity is destroyed (bodies of killed entities will still have the collision)
    /// Use only for entities that can move around, (for static prefer [update_liquid_collision_at](#update_liquid_collision_at) )
    /// If entity is in back layer and liquid in the front, there will be no collision created, also collision is not destroyed when entity changes layers, so you have to handle that yourself
    lua["add_entity_to_liquid_collision"] = add_entity_to_liquid_collision;
}
} // namespace NLiquidEngine
