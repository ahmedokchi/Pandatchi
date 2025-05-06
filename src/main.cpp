#include "frame.h"

// const
const int leftButton = 17;
const int middleButton = 4;
const int rightButton = 16;
int stateLeftButton = 0;
int stateRightButton = 0;
int stateMiddleButton = 0;
// menu
bool menuOpened = false;
int menu = 0;
bool subMenuOpened = false;
bool homeOpened = false;
int iMenu = 0;
// notification
bool notificationOpened = false;
// game
#define SNAKE_SIZE 4
#define SNAKE_MAX_LENGTH 50
#define INIT_SNAKE_LENGTH 5
struct SnakeSegment
{
  int x;
  int y;
};
bool gameOpened = 0;
// Tableau pour stocker les segments du serpent
SnakeSegment snake[SNAKE_MAX_LENGTH];
int snakeLength = INIT_SNAKE_LENGTH;
int direction = 1; // 0: Haut, 1: Droite, 2: Bas, 3: Gauche
int foodX, foodY;
bool gameOver = false;
// stats
int gain = 100;
int hunger = 100;
int happiness = 100;
int health = 100;
int valueSleep = 100;
int life = 3;
int age = 0;
// status
bool isDead = false;
bool isSleeping = false;
// time
unsigned long now;
unsigned long debutHunger;
unsigned long dureeHunger = (debutHunger - now);
unsigned long debutHapinness;
unsigned long dureeHapiness = (debutHapinness - now);
unsigned long debutHealth;
unsigned long dureeHealth = (debutHealth - now);
unsigned long debutSleep;
unsigned long dureeSleep = (debutSleep - now);
unsigned long debutAge;
unsigned long dureeAge = (debutAge - now);
// index
int iFood = 0;
bool foodOpened = 0;
int iShop = 0;
bool shopOpened = 0;

void notification()
{
  if ((gain > 20) && (life == 0))
  {
    display.setCursor(3, 3);
    display.setTextSize(1);
    display.print("I'm dying =(");
  }
  else if (hunger < 20)
  {
    display.setCursor(3, 3);
    display.setTextSize(1);
    display.print("I'm hungry =(");
  }
  else if (happiness < 20)
  {
    display.setCursor(3, 3);
    display.setTextSize(1);
    display.print("I'm sad =(");
  }
  else if (health < 20)
  {

    display.setCursor(3, 3);
    display.setTextSize(1);
    display.print("I'm bad =(");
  }
}

void iconLife()
{
  int iLife = life;
  display.drawBitmap(94, 3, lifesFrame[iLife], 34, 8, WHITE);
}
// function for go to the home
void goHome()
{
  display.clearDisplay();
  display.drawBitmap(0, 16, homeFrame, 128, 48, WHITE);
  display.drawBitmap(54, 44, pandaFrame, 19, 19, WHITE);
  iconLife();
  notification();
  display.display();
  homeOpened = true;
  menuOpened = false;
}
int eat()
{
  hunger += 15;
  debutHunger = millis();
  display.clearDisplay();
  display.setCursor(42, 3);
  display.print("Miam !!");
  display.drawBitmap(54, 44, pandaFrame, 19, 19, WHITE);
  display.display();
  delay(800);
  display.clearDisplay();
  display.drawBitmap(0, 0, miam1Frame, 128, 64, WHITE);
  display.setCursor(42, 3);
  display.print("Miam !!");
  display.drawBitmap(54, 44, pandaFrame, 19, 19, WHITE);
  display.display();
  delay(900);
  display.clearDisplay();
  display.drawBitmap(0, 0, miam2Frame, 128, 64, WHITE);
  display.setCursor(42, 3);
  display.print("Miam !!");
  display.drawBitmap(54, 44, pandaFrame, 19, 19, WHITE);
  display.display();
  delay(900);
  goHome();
  return 0;
}

// confetti animation
void animConfetti()
{
  display.clearDisplay();
  display.setCursor(5, 30);
  display.print("Well done!");
  display.setCursor(0, 0);
  for (int i = 0; i < 3; i++)
  {
    display.drawBitmap(0, 0, confettiFrame[i], 128, 64, WHITE);
    display.display();
    delay(800);
  }
}

void goEat()
{
  if (foodOpened)
  {

    display.clearDisplay();
    display.drawBitmap(0, 0, foodFrame[iFood], 128, 64, WHITE);
    display.display();
    delay(200);
    if (!stateRightButton)
    {
      iFood++;
      if (iFood > 5)
      {
        iFood = 0;
      }
      display.clearDisplay();
      display.drawBitmap(0, 0, foodFrame[iFood], 128, 64, WHITE);
      display.display();
      delay(200);
    }
    else if (!stateLeftButton)
    {
      iFood--;
      if (iFood < 0)
      {
        iFood = 5;
      }
      display.clearDisplay();
      display.drawBitmap(0, 0, foodFrame[iFood], 128, 64, WHITE);
      display.display();
      delay(200);
    }
    else if (!stateMiddleButton)
    {
      foodOpened = 0;
      switch (iFood)
      {
      case 0:
        eat();
        break;
      case 1:
        eat();

        break;
      case 2:
        eat();

        break;
      case 3:
        eat();

        break;
      case 4:
        eat();

        break;
      case 5:
        eat();

        break;

      default:
        break;
      }
    }
  }
}

int sleeping()
{
  if (isSleeping)
  {
    unsigned long sleepTimer;
    sleepTimer = 0;
    sleepTimer = millis() / 1000;
    display.clearDisplay();
    display.drawBitmap(0, 0, sleepFrame, 128, 64, WHITE);
    display.display();
    if (!stateMiddleButton)
    {
      Serial.println(sleepTimer);
      isSleeping = 0;
      delay(200);
      stateMiddleButton = 1;
      goHome();
      if (sleepTimer > 300)
      {
        valueSleep += 30;
        if (valueSleep < 100)
        {
          valueSleep = 100;
        }
      }
      else if ((sleepTimer > 200) && (sleepTimer < 300))
      {
        valueSleep += 20;
        if (valueSleep < 100)
        {
          valueSleep = 100;
        }
      }
      else if ((sleepTimer > 100) && (sleepTimer < 200))
      {
        valueSleep += 10;
        if (valueSleep < 100)
        {
          valueSleep = 100;
        }
      }
    }
  }
  return 0;
}
int giveHappiness()
{
  display.clearDisplay();
  happiness += 15;
  debutHapinness = millis();
  if (happiness < 100)
  {
    happiness = 100;
  }
  for (int i = 0; i < 2; i++)
  {
    display.drawBitmap(0, 0, happyFrame[i], 128, 64, WHITE);
    display.display();
    delay(1000);
  }
  goHome();
  return 0;
}
int goShop()
{
  if (shopOpened)
  {
    display.clearDisplay();
    display.drawBitmap(0, 0, shopFrame[iShop], 128, 64, WHITE);
    display.display();
    delay(200);

    if (!stateRightButton)
    {
      iShop++;
      if (iShop > 2)
      {
        iShop = 0;
      }
      display.clearDisplay();
      display.drawBitmap(0, 0, shopFrame[iShop], 128, 64, WHITE);
      display.display();
      delay(200);
    }
    else if (!stateLeftButton)
    {
      iShop--;
      if (iShop < 0)
      {
        iShop = 2;
      }
      display.clearDisplay();
      display.drawBitmap(0, 16, shopFrame[iShop], 128, 48, WHITE);
      display.display();
      delay(200);
    }
    else if (!stateMiddleButton && shopOpened)
    {
      switch (iShop)
      {
      case 0:
        shopOpened = false;
        if (gain < 20)
        {
          display.clearDisplay();
          display.setCursor(5, 20);
          display.setTextSize(2);
          display.print(F("Not enough money!"));
          display.display();
          delay(1500);
        }
        else
        {
          gain -= 20;
          health = 30;
          debutHealth = millis();
        }
        goHome();
        break;
      case 1:
        shopOpened = false;
        stateMiddleButton = 1;
        if (gain < 20)
        {
          display.clearDisplay();
          display.setCursor(5, 20);
          display.setTextSize(2);
          display.print(F("Not enough money!"));
          display.display();
          delay(1500);
        }
        else
        {
          gain -= 20;
          life = 3;
        }
        goHome();
        break;
      }
    }
  }
  return 0;
}

void stats()
{
  display.clearDisplay();
  display.setCursor(42, 3);
  display.print("Stats");
  display.setCursor(7, 17);
  display.print("Hunger");
  display.setCursor(55, 17);
  display.print(hunger);
  display.setCursor(7, 27);
  display.print("Health");
  display.setCursor(55, 27);
  display.print(health);
  display.setCursor(7, 37);
  display.print("Sleep");
  display.setCursor(55, 37);
  display.print(valueSleep);
  display.setCursor(7, 47);
  display.print("Love");
  display.setCursor(55, 47);
  display.print(happiness);
  display.setCursor(7, 57);
  display.print("Coin $");
  display.setCursor(55, 57);
  display.print(gain);
  display.display();
  delay(3000);
  goHome();
}

int giveShower()
{
  display.clearDisplay();
  health += 15;
  debutHealth = millis();
  if (health < 100)
  {
    health = 100;
  }
  for (int i = 0; i < 3; i++)
  {
    display.drawBitmap(0, 0, showerFrame[i], 128, 64, WHITE);
    display.display();
    delay(800);
  }
  goHome();
  return 0;
}
void readButtons()
{
  static bool upDownPressed = false;

  if (digitalRead(!stateLeftButton))
  {
   
    direction = (direction + 3) % 4;
    delay(200); 
  }
  else if (digitalRead(!stateRightButton))
  {
    
    direction = (direction + 1) % 4;
    delay(200); 
  }
  else if (digitalRead(!stateMiddleButton))
  {
    if (!upDownPressed)
    {
      
      direction = (direction + 2) % 4;
      upDownPressed = true;
      delay(200); 
    }
  }
  else
  {
    upDownPressed = false;
  }
}

void placeFood()
{
  // Placer la nourriture à une position aléatoire sur l'écran
  foodX = random(SCREEN_WIDTH / SNAKE_SIZE);
  foodY = random(SCREEN_HEIGHT / SNAKE_SIZE);
}

void moveSnake()
{
  // Déplacer chaque segment du serpent vers l'emplacement du segment précédent
  for (int i = snakeLength - 1; i > 0; i--)
  {
    snake[i] = snake[i - 1];
  }

  // Déplacer la tête du serpent dans la direction actuelle
  switch (direction)
  {
  case 0:
    snake[0].y--;
    break; // Haut
  case 1:
    snake[0].x++;
    break; // Droite
  case 2:
    snake[0].y++;
    break; // Bas
  case 3:
    snake[0].x--;
    break; // Gauche
  }

  // Vérifier si le serpent a mangé la nourriture
  if (snake[0].x == foodX && snake[0].y == foodY)
  {
    if (snakeLength < SNAKE_MAX_LENGTH)
    {
      snakeLength++;
    }
    placeFood(); // Placer une nouvelle nourriture
  }
}

void checkCollision()
{
  // Vérifier les collisions avec les murs de l'écran
  if (snake[0].x < 0 || snake[0].x >= (SCREEN_WIDTH / SNAKE_SIZE) ||
      snake[0].y < 0 || snake[0].y >= (SCREEN_HEIGHT / SNAKE_SIZE))
  {
    gameOver = true;
  }

  // Vérifier les collisions avec le corps du serpent
  for (int i = 1; i < snakeLength; i++)
  {
    if (snake[0].x == snake[i].x && snake[0].y == snake[i].y)
    {
      gameOver = true;
    }
  }
}

void showGame()
{
  // Effacer l'écran
  display.clearDisplay();

  // Dessiner la nourriture
  display.fillRect(foodX * SNAKE_SIZE, foodY * SNAKE_SIZE, SNAKE_SIZE, SNAKE_SIZE, SSD1306_WHITE);

  // Dessiner chaque segment du serpent
  for (int i = 0; i < snakeLength; i++)
  {
    display.fillRect(snake[i].x * SNAKE_SIZE, snake[i].y * SNAKE_SIZE, SNAKE_SIZE, SNAKE_SIZE, SSD1306_WHITE);
  }

  // Mettre à jour l'afficheur avec ce qui a été dessiné
  display.display();
}

void resetGame()
{
  // Réinitialiser les variables du jeu
  snakeLength = INIT_SNAKE_LENGTH;
  direction = 1;
  gameOver = false;
  for (int i = 0; i < snakeLength; i++)
  {
    snake[i].x = 10 - i;
    snake[i].y = 10;
  }
  placeFood();
}

int isWin()
{
  if (snakeLength >= SNAKE_MAX_LENGTH)
  {
    gameOpened = 0;
    gain += 20;
    animConfetti();
    goHome();
  }
  return 0;
}

void game()
{
  if (gameOpened)
  {

    if (gameOver)
    {
      // Afficher "Game Over" si le jeu est terminé
      display.clearDisplay();
      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(10, 30);
      display.println("Game Over!");
      display.display();
      delay(2000); 
      gameOpened = 0;
      gameOver = 0;
      resetGame();
      goHome();
    }
    else
    {

      readButtons();

      moveSnake();

      checkCollision();

      showGame();

      isWin();

      delay(200);
    }
  }
}
void navMenu()
{
  if (menuOpened)
  {
    display.clearDisplay();
    display.drawBitmap(0, 16, menuFrame[iMenu], 128, 48, WHITE);
    display.display();
    delay(200);

    if (!stateRightButton)
    {
      iMenu++;
      if (iMenu > 7)
      {
        iMenu = 0;
      }
      display.clearDisplay();
      display.drawBitmap(0, 16, menuFrame[iMenu], 128, 48, WHITE);
      display.display();
      delay(200);
    }
    else if (!stateLeftButton)
    {
      iMenu--;
      if (iMenu < 0)
      {
        iMenu = 7;
      }
      display.clearDisplay();
      display.drawBitmap(0, 16, menuFrame[iMenu], 128, 48, WHITE);
      display.display();
      delay(200);
    }
    else if (!stateMiddleButton && menuOpened)
    {
      switch (iMenu)
      {
      case 0:
        menuOpened = false;
        goHome();
        break;
      case 1:
        menuOpened = false;
        stateMiddleButton = 1;
        foodOpened = 1;
        break;
      case 2:
        menuOpened = false;
        stateMiddleButton = 1;
        giveShower();
        break;
      case 3:
        menuOpened = false;
        stateMiddleButton = 1;
        isSleeping = 1;
        break;
      case 4:
        menuOpened = false;
        stateMiddleButton = 1;
        giveHappiness();
        break;
      case 5:
        menuOpened = false;
        stateMiddleButton = 1;
        shopOpened = 1;
        break;
      case 6:
        menuOpened = false;
        stateMiddleButton = 1;
        stats();
        break;
      case 7:
        menuOpened = false;
        stateMiddleButton = 1;
        gameOpened = 1;
        delay(200);
        break;
      }
    }
  }
}
int oneDeath()
{
  if (health == 0 | hunger == 0 | happiness == 0 | valueSleep == 0)
  {
    life -= 1;
    if (life < 0)
    {
      life = 0;
    }
  }
  return 0;
}
bool finalDead()
{
  if ((life == 0) && (gain < 20))
  {
    isDead = 1;
  }
  return 0;
}

int reduce()
{
  now = millis();
  if (dureeHapiness / 1000 > 300)
  {
    happiness -= 10;
    if (happiness < 0)
    {
      happiness = 0;
    }
  }
  if (dureeHunger / 1000 > 300)
  {
    hunger -= 10;
    if (hunger < 0)
    {
      hunger = 0;
    }
  }
  if (dureeHealth / 1000 > 300)
  {
    health -= 10;
    if (health < 0)
    {
      health = 0;
    }
  }
  if (valueSleep / 1000 > 300)
  {
    valueSleep -= 10;
    if (valueSleep < 0)
    {
      valueSleep = 0;
    }
  }
  return 0;
}

void setup()
{
  Serial.begin(9600);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  // sorties et entrées
  pinMode(rightButton, INPUT_PULLUP);
  pinMode(leftButton, INPUT_PULLUP);
  pinMode(middleButton, INPUT_PULLUP);

  // paramètres du texte
  display.setTextColor(WHITE);
  //  valeur aléatoire
  randomSeed(analogRead(0));
  // initialisation de l'écran oled
  for (int i = 0; i < snakeLength; i++)
  {
    snake[i].x = 10 - i;
    snake[i].y = 10;
  }
  goHome();
}
void loop()
{
  // déclaration des variables d'état des boutons
  stateLeftButton = digitalRead(leftButton);
  stateRightButton = digitalRead(rightButton);
  stateMiddleButton = digitalRead(middleButton);

  if (isDead)
  {
    int gain = 100;
    int hunger = 100;
    int happiness = 100;
    int health = 100;
    int valueSleep = 100;
    int life = 3;
    int age = 0;
  }

  // bouton du milieu appuyé
  if (!stateMiddleButton)
  {
    // fermer les notifications
    if (notificationOpened)
    {
      display.clearDisplay();
      display.drawBitmap(0, 0, homeFrame, 128, 64, WHITE);
      display.display();
      notificationOpened = false;
      delay(200);
    }
    // condition pour ouvrir le menu
    if (homeOpened)
    {
      menuOpened = true;
      homeOpened = false;
      display.clearDisplay();
      display.drawBitmap(0, 16, menuFrame[iMenu], 128, 48, WHITE);
      display.display();
      delay(200);
      stateMiddleButton = 1;
    }
  }
  oneDeath();
  finalDead();
  navMenu();
  goEat();
  sleeping();
  goShop();
  game();
  reduce();
} 