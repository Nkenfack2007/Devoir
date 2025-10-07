#pragma once 
#include "Core/Application.h" 
#include "Core/Math/Random.h" 
#include "Core/Math/Vector2.h" 
#include "Core/Events/Mouse.h"
      
 
namespace nkentseu { 
    class DemoRandomWalk : public Application { 
    private: 
        math::Vector2 position; 
         
    public: 
        DemoRandomWalk(const ApplicationProperties& props); 
         
    protected: 
        void Setup() override; 
        void Update(float deltaTime) override; 
        void Draw() override; 
    }; 
} 