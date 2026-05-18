#include "Engine.hpp"
#include "Collision.hpp"
#include "ecs/core/Registry.hpp"
#include "ecs/components/Transform.hpp"
#include "ecs/components/Velocity.hpp"
#include "ecs/components/Health.hpp"
#include <iostream>
#include <cassert>
#include <memory>

void test_engine_creation();
void test_ecs_registry();
void test_entity_creation();
void test_component_management();
void test_collision_utils();
void test_transform_component();
void test_health_component();

void test_engine_creation() {
    Engine engine;
    assert(!engine.isRunning());
    std::cout << "✓ Engine creation test passed" << std::endl;
}

void test_ecs_registry() {
    ecs::Registry registry;

    auto entity = registry.createEntity();
    assert(entity != 0);
    assert(registry.isEntityValid(entity));

    assert(registry.getEntityCount() == 1);
    
    std::cout << "✓ ECS Registry test passed" << std::endl;
}

void test_entity_creation() {
    ecs::Registry registry;
    
    auto entity = registry.createEntity();
    assert(registry.isEntityValid(entity));

    ecs::Transform transform{10.0f, 20.0f, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f};
    registry.addComponent<ecs::Transform>(entity, transform);
    
    auto* t = registry.getComponent<ecs::Transform>(entity);
    assert(t != nullptr);
    assert(t->x == 10.0f);
    assert(t->y == 20.0f);
    assert(t->width == 32.0f);
    assert(t->height == 32.0f);
    
    std::cout << "✓ Entity creation test passed" << std::endl;
}

void test_component_management() {
    ecs::Registry registry;
    auto entity = registry.createEntity();

    registry.addComponent<ecs::Transform>(entity, {100.0f, 200.0f});
    registry.addComponent<ecs::Velocity>(entity, {50.0f, -25.0f});

    assert(registry.hasComponent<ecs::Transform>(entity));
    assert(registry.hasComponent<ecs::Velocity>(entity));
    assert(!registry.hasComponent<ecs::Health>(entity));

    auto* transform = registry.getComponent<ecs::Transform>(entity);
    auto* velocity = registry.getComponent<ecs::Velocity>(entity);
    
    assert(transform->x == 100.0f);
    assert(transform->y == 200.0f);
    assert(velocity->vx == 50.0f);
    assert(velocity->vy == -25.0f);
    
    std::cout << "✓ Component management test passed" << std::endl;
}

void test_collision_utils() {
    ecs::Transform t1{0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f};
    ecs::Transform t2{16.0f, 16.0f, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f};
    ecs::Transform t3{100.0f, 100.0f, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f};

    assert(ecs::CollisionUtils::checkAABB(t1, t2)); 
    assert(!ecs::CollisionUtils::checkAABB(t1, t3)); 
    
    std::cout << "✓ Collision utils test passed" << std::endl;
}

void test_transform_component() {
    ecs::Transform transform{50.0f, 75.0f, 0.0f, 1.0f, 1.0f, 64.0f, 48.0f};

    auto center = transform.getCenter();
    assert(center.x == 82.0f); 
    assert(center.y == 99.0f); 

    auto bounds = transform.getBounds();
    assert(bounds.left == 50.0f);
    assert(bounds.top == 75.0f);
    assert(bounds.width == 64.0f);
    assert(bounds.height == 48.0f);
    
    std::cout << "✓ Transform component test passed" << std::endl;
}

void test_health_component() {
    ecs::Health health{100, 100, true, false};

    assert(health.alive);
    assert(health.current == 100);
    assert(health.maximum == 100);
    assert(!health.invulnerable);

    bool damaged = health.takeDamage(30);
    assert(damaged);
    assert(health.current == 70);
    assert(health.alive);

    health.takeDamage(80);
    assert(health.current == 0);
    assert(!health.alive);
    
    std::cout << "✓ Health component test passed" << std::endl;
}

int main() {
    std::cout << "Running R-Type ECS Engine Tests..." << std::endl;
    
    try {
        test_engine_creation();
        test_ecs_registry();
        test_entity_creation();
        test_component_management();
        test_collision_utils();
        test_transform_component();
        test_health_component();
        
        std::cout << "All ECS tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
} 