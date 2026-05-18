#pragma once

#include <cstdint>
#include <limits>

namespace ecs {

using EntityId = std::uint32_t;

constexpr EntityId INVALID_ENTITY = std::numeric_limits<EntityId>::max();

using ComponentTypeId = std::size_t;

constexpr std::size_t MAX_COMPONENTS = 64;

namespace EntityUtils {
    
    inline bool isValid(EntityId id) {
        return id != INVALID_ENTITY;
    }
    
    inline EntityId createInvalid() {
        return INVALID_ENTITY;
    }
}

} 