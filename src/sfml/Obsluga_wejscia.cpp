#include "Obsluga_wejscia.h"
#include <SFML/Window/Keyboard.hpp>

stan_sterowania Obsluga_wejscia::odczytaj(){
    stan_sterowania sterowanie;
    
   
   if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)){
        sterowanie.lewo = true;
   }
     if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)){
        sterowanie.prawo = true;
   }
   return sterowanie;
   
}