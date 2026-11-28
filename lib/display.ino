#ifndef DISPLAY_INO
#define DISPLAY_INO

#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <Wire.h>
#include <string>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

class Oled{
  public:
    Oled() {
      screen = new Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
    }

    bool begin() {
      if (!screen->begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed"));
        return false;
      }
      screen->clearDisplay();
      screen->setTextSize(1);
      screen->setTextColor(SSD1306_WHITE);
      screen->setCursor(0, 0);
      print("Starting...", "Hello World!");
      return true;
    }

    ~Oled(){
      delete screen;
    }

    void setFontSize(size_t size){
      screen->setTextSize(size);
    }

    void flush(){
      screen->display(); 
    }

    void print(String line1, String line2){
      screen->clearDisplay();
      screen->setCursor(0, 0);
      screen->println(line1);
      screen->setCursor(0,10);
      screen->println(line2);
      flush();
    }

  private:
    Adafruit_SSD1306* screen;
};

#endif
