#include "DemoRandomWalk.h" 
#include <vector>

#include <algorithm>
#include "../Core/Events/Mouse.h"

 
namespace nkentseu { 
    // Histogramme des visites par position X
    std::vector<int> histogram;

    DemoRandomWalk::DemoRandomWalk(const ApplicationProperties& props)  
        : Application(props) {
        histogram.resize((size_t)GetWindowWidth(), 0);
    }
     
    void DemoRandomWalk::Setup() { 
        position = math::Vector2(GetWindowWidth() / 2.0f, GetWindowHeight() / 
2.0f); 
        Background(graphics::Color::White); 
    } 
     
    void DemoRandomWalk::Update(float deltaTime) { 
        // La logique de mise à jour sera dans Draw pour cet exemple simple 
    } 
     
    void DemoRandomWalk::Draw() {
        // Dessiner le marcheur
        Fill(graphics::Color::Black);
        NoStroke();
        Circle(position, 4.0f);

        // Dessiner l'histogramme
        int maxCount = *std::max_element(histogram.begin(), histogram.end());
        for (size_t i = 0; i < histogram.size(); ++i) {
            int h = (int)(histogram[i] * 100.0f / (maxCount > 0 ? maxCount : 1)); // hauteur normalisée
            Fill(graphics::Color(180, 180, 180)); // gris clair
            NoStroke();
            // Dessine une barre verticale à la position i
            Rect(math::Vector2((float)i, (float)GetWindowHeight() - h), math::Vector2(1.0f, (float)h));
        }


         // Distribution non-uniforme: 40% droite, 20% autres directions 
        float r = math::Random::Value(); 
     
        if (r < 0.4f) { 
        position.x++;  // 40% droite 
        } else if (r < 0.6f) { 
        position.x--;  // 20% gauche 
         } else if (r < 0.8f) { 
        position.y++;  // 20% bas 
        } else { 
        position.y--;  // 20% haut 
        } 

        // Mouvement avec tendance vers la souris
        math::Vector2 mousePos = events::Mouse::GetPosition();
        float dx = mousePos.x - position.x;
        float dy = mousePos.y - position.y;
        float length = std::sqrt(dx * dx + dy * dy);
        float stepSize = 1.0f;
        float bias = 0.7f; // 70% de chance d'aller vers la souris, 30% aléatoire
        if (length > 0.0f && math::Random::Value() < bias) {
            // Avancer d'un pas vers la souris
            position.x += stepSize * dx / length;
            position.y += stepSize * dy / length;
        } else {
            // Mouvement aléatoire (8 directions)
            int choice = math::Random::Range(0, 7);
            switch (choice) {
                case 0: position.x++; break;
                case 1: position.x--; break;
                case 2: position.y++; break;
                case 3: position.y--; break;
                case 4: position.x++; position.y++; break;
                case 5: position.x++; position.y--; break;
                case 6: position.x--; position.y++; break;
                case 7: position.x--; position.y--; break;
            }
        }

        // Garder dans les limites de l'écran
        position.x = std::max(0.0f, std::min(position.x, (float)GetWindowWidth()));
        position.y = std::max(0.0f, std::min(position.y, (float)GetWindowHeight()));
    }
} 
 
// Fonction de création 
nkentseu::Application* CreateRandomWalkDemo(const 
nkentseu::ApplicationProperties& props) { 
    return new nkentseu::DemoRandomWalk(props); 
} 

/* void DemoRandomWalk::Draw() { 
    // Dessiner le marcheur 
    Fill(graphics::Color::Black); 
    NoStroke(); 
    Circle(position, 4.0f); 
     
    // Distribution non-uniforme: 40% droite, 20% autres directions 
    float r = math::Random::Value(); 
     
    if (r < 0.4f) { 
        position.x++;  // 40% droite 
    } else if (r < 0.6f) { 
        position.x--;  // 20% gauche 
    } else if (r < 0.8f) { 
        position.y++;  // 20% bas 
    } else { 
        position.y--;  // 20% haut 
    } 
     
    // Garder dans les limites 
    position.x = std::max(0.0f, std::min(position.x, 
(float)GetWindowWidth())); 
    position.y = std::max(0.0f, std::min(position.y, 
(float)GetWindowHeight())); 
} 

//  Marcheur avec tendance vers la souris
void MoveTowardsMouse(math::Vector2& position, float stepSize = 1.0f) {
    // GetMouseX() et GetMouseY() existent
    float mouseX = GetMouseX();
    float mouseY = GetMouseY();
    float dx = mouseX - position.x;
    float dy = mouseY - position.y;
    float length = std::sqrt(dx * dx + dy * dy);
    if (length > 0.0f) {
        position.x += stepSize * dx / length;
        position.y += stepSize * dy / length;
    }
    // Garder dans les limites de l'écran
    position.x = std::max(0.0f, std::min(position.x, (float)GetWindowWidth()));
    position.y = std::max(0.0f, std::min(position.y, (float)GetWindowHeight()));
}

void DemoRandomWalk::Draw() { 
        // Mouvement avec distribution gaussienne
        float stepX = math::Random::Gaussian(0.0f, 2.0f);
        float stepY = math::Random::Gaussian(0.0f, 2.0f);
        position.x += stepX;
        position.y += stepY;
        // Garder dans les limites
        position.x = std::max(0.0f, std::min(position.x, (float)GetWindowWidth()));
        position.y = std::max(0.0f, std::min(position.y, (float)GetWindowHeight()));

        // Enregistrer la visite
        int x = (int)position.x;
        if (x >= 0 && x < (int)histogram.size()) {
            histogram[x]++;
        }

        // Dessiner l'histogramme
        int maxCount = *std::max_element(histogram.begin(), histogram.end());
        for (size_t i = 0; i < histogram.size(); ++i) {
            int h = (int)(histogram[i] * 100.0f / (maxCount > 0 ? maxCount : 1)); // hauteur normalisée
            Fill(graphics::Color::LightGray);
            NoStroke();
            // Dessine une barre verticale à la position i
            Rect((float)i, (float)GetWindowHeight() - h, 1.0f, (float)h);
        }

        // Dessiner le marcheur
        Fill(graphics::Color::Black);
        NoStroke();
        Circle(position, 4.0f); 
}
 */


 /* dans mon projet, creer une class count qui herite l'application,  dans un nouveau fichier apppele count.cpp et count.h, surcharger  les methodes draw setup et update */