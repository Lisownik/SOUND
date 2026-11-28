#include <Arduino.h>

class Button{
  public:
    Button(size_t pin, long reboundTime): pin_(pin), reboundTime_(reboundTime){

    }

    bool loop(long deltaTime){
      if (time_ > 0) {
        time_ -= deltaTime;
        return false;
      }

      int buttonState = digitalRead(pin_);
      
      if (buttonState == HIGH)
      {
        Serial.println("Button pressed!");
        time_ = reboundTime_;
        return true;
      } else {
      }

      return false;
    }

  private:
    size_t pin_;
    long time_ = 0;
    long reboundTime_;
};
