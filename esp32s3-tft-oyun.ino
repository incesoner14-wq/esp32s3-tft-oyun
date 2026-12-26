#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// ESP32-S3 Pinleri (SDO/MISO boş)
#define TFT_CS   10
#define TFT_DC   13
#define TFT_RST  14
#define TFT_MOSI 11
#define TFT_SCLK 12

// Dahili BOOT butonu
#define BTN_PIN  0

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

const int SCREEN_W = 320;
const int SCREEN_H = 240;
const int GROUND_Y = 195;

int playerX = 40;
float playerY = 171;
float velocityY = 0;
const int playerSize = 24;
bool isJumping = false;
float gravity = 0.9;
float jumpPower = -13.0;

int obsX = 320;
int obsW = 16;
int obsH = 30;
int obsSpeed = 6;

int score = 0;
int highScore = 0;
bool gameOver = false;
unsigned long lastFrame = 0;

int prevPlayerY = 171;
int prevObsX = 320;

void resetGame();
void updateScore();
void triggerGameOver();

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  tft.begin();
  tft.setRotation(1); // Yatay 320x240
  resetGame();
}

void loop() {
  if (millis() - lastFrame < 33) return;
  lastFrame = millis();

  bool btnPressed = (digitalRead(BTN_PIN) == LOW);

  if (gameOver) {
    if (btnPressed) {
      delay(200);
      resetGame();
    }
    return;
  }

  if (btnPressed && !isJumping) {
    velocityY = jumpPower;
    isJumping = true;
  }

  // Eski çizimleri temizle
  tft.fillRect(playerX, prevPlayerY, playerSize, playerSize, ILI9341_BLACK);
  tft.fillRect(prevObsX, GROUND_Y - obsH, obsW, obsH, ILI9341_BLACK);

  // Fizik
  if (isJumping) {
    playerY += velocityY;
    velocityY += gravity;
    if (playerY >= GROUND_Y - playerSize) {
      playerY = GROUND_Y - playerSize;
      velocityY = 0;
      isJumping = false;
    }
  }

  // Engel hareketi
  obsX -= obsSpeed;
  if (obsX < -obsW) {
    obsX = SCREEN_W;
    obsH = random(24, 52);
    score++;
    updateScore();
    if (score % 5 == 0 && obsSpeed < 14) {
      obsSpeed++;
    }
  }

  // Çarpışma
  if (playerX + playerSize > obsX && playerX < obsX + obsW &&
      playerY + playerSize > GROUND_Y - obsH) {
    triggerGameOver();
    return;
  }

  // Yeni konumları çiz
  tft.fillRect(playerX, (int)playerY, playerSize, playerSize, ILI9341_CYAN);
  tft.fillRect(obsX, GROUND_Y - obsH, obsW, obsH, ILI9341_RED);

  prevPlayerY = (int)playerY;
  prevObsX = obsX;
}

void resetGame() {
  tft.fillScreen(ILI9341_BLACK);
  tft.drawFastHLine(0, GROUND_Y, SCREEN_W, ILI9341_GREEN);
  tft.drawFastHLine(0, GROUND_Y + 1, SCREEN_W, ILI9341_GREEN);
  
  playerY = GROUND_Y - playerSize;
  prevPlayerY = (int)playerY;
  velocityY = 0;
  isJumping = false;
  
  obsX = SCREEN_W;
  prevObsX = obsX;
  obsH = 30;
  obsSpeed = 6;
  
  score = 0;
  gameOver = false;
  updateScore();
}

void updateScore() {
  tft.fillRect(0, 0, SCREEN_W, 28, ILI9341_BLACK);
  tft.setCursor(10, 8);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.print("SKOR: ");
  tft.print(score);
  
  tft.setCursor(175, 8);
  tft.setTextColor(ILI9341_YELLOW);
  tft.print("EN IYI: ");
  tft.print(highScore);
}

void triggerGameOver() {
  gameOver = true;
  if (score > highScore) {
    highScore = score;
  }
  
  tft.fillRect(45, 70, 230, 85, ILI9341_BLUE);
  tft.drawRect(45, 70, 230, 85, ILI9341_WHITE);
  
  tft.setCursor(90, 88);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.print("OYUN BITTI!");
  
  tft.setCursor(65, 120);
  tft.setTextColor(ILI9341_YELLOW);
  tft.print("BOOT ile tekrar");
}
