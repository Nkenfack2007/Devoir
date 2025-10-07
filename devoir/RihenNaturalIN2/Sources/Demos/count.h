#include "Core/Application.h" 



namespace nkentseu {
class count : public nkentseu::Application {
    private:
    math::Vector2 position;
    float Gravity =9.81;
    float r= 100.f;
    float friction = 50;
    public:
        count(const ApplicationProperties& props);
    
    protected:
    void Setup() override;
    void Update(float deltaTime) override;
    void Draw() override;
    
};

}