#include "guilib.hpp"
#include "raylib.h"
using namespace std;

int main() {
  const int WIN_X {600};
  const int WIN_Y {400};
  gui::Window window(WIN_X, WIN_Y, "Navigate");

  // Ball 
  int posX {(window.width() - 10) / 2};
  int posY {(window.height() - 10)/ 2};

  while(window.isOpen()) {
    auto render = window.startRender(WHITE);
  
    DrawRectangleLinesEx({10, 10, 580, 380}, 2, RED);
    DrawCircle(posX, posY, 15, ORANGE);
  }

  return 0;
}
