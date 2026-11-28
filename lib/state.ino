#include "display.ino"
#include "config.ino"
#include "reset.ino"

#include <format>


enum class menuState{
  DATA,
  AVG,
  CHANGE_CONFIG,
  RESET
};

class StateManager{
  public:
    StateManager(menuState state, size_t configIndex, int* data, int* avg): state_(state), configIndex_(configIndex), data_(data), avg_(avg) {
    }

    void changeState(menuState state){
      state_ = state;
      Serial.println("Zmieniono stan");
    }

    void nextState(){
      menuState newState = menuState::DATA;

      newState = static_cast<menuState>(
          (static_cast<int>(state_) + 1) % (static_cast<int>(menuState::RESET) + 1)
          );
      state_ = newState;
    }
    
    void clickOk(){
      switch(state_){
        case menuState::DATA:
          break;

        case menuState::AVG:
          break;

        case menuState::CHANGE_CONFIG:
          configIndex_ = (configIndex_ + 1) % configArrLength;
          break;

        case menuState::RESET:
          resetFunc();
          break;
      }
    }

    String getLine1(){
      String ret = "nothing...";

      switch(state_){
        case menuState::DATA:
          ret = "Pobierane dane dB"; 
          break;

        case menuState::AVG:
          ret = "Srednia danych";
          break;

        case menuState::CHANGE_CONFIG:
          ret = "Zmien konfiguracje";
          break;

        case menuState::RESET:
          ret = "Zrestartuj urzadzenie";
          break;
      }
      return ret;
    }

    String getLine2(){
      String ret = "nothing...";

      switch(state_){

        case menuState::DATA:
          ret = (String)(*data_); 
          break;

        case menuState::AVG:
          ret = (String)(*avg_);
          break;

        case menuState::CHANGE_CONFIG:
          ret = String(std::format("Config: {}\n Kliknij aby zmienic", configIndex_).c_str());
          break;

        case menuState::RESET:
          ret = "Kliknij OK, aby zresetowac";
          break;
      }
      return ret;
    }

    menuState getState(){
      return state_;
    }

    Configuration getConfig(){
      return config[configIndex_];
    }

  private:
    menuState state_ = menuState::DATA;
    size_t configIndex_ = 0;
    int* data_;
    int* avg_;
};
