#include "frame.h"
// roulette function when the user win
int roulette()
{

  display.clearDisplay();
  display.drawBitmap(0, 0, rouletteFrame, 128, 64, WHITE);
  display.setCursor(10, 60);
  display.setTextSize(1);
  display.print("Go!");
  display.display();
  if (stateMiddleButton)
  {
    int tirage = random(1, 13);
    int result = (tirage % 4) + 1;
    for (int i = 1; i < tirage; i++)
    {
      display.setRotation(1);
      delay(1000);
    }
    switch (result)
    {
    case 1:
      gain += 15;
      break;
    case 2:
      gain += 30;
      break;
    case 3:
      gain += 15;
      break;
    case 4:
      gain += 30;
      break;
    default:
      break;
    }
  }
  delay(100);
  return 0;
}
