
#include "count.h"


namespace nkentseu {

    count::count(const ApplicationProperties & props): Application(props){
      
    }
     
    void count::Setup(){
        position.x = 100;
        position = GetWindowHeight()/2;
   } 

    void count::Update(float deltaTime){
      position.y += Gravity*deltaTime;
    if (position.y >=GetWindowHeight() - r) {
     position.y -= friction* deltaTime;
    }
   }
     void count::Draw(){
      Fill(graphics::Color::Blue);
     Circle(position, r); 
   }
}