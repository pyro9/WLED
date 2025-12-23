#include <wled.h>

#define FGWHITE 0xFFFFFFFF

class FaeryGlitter: public Usermod
{
  private:
    static const char _name[];
    static const char _enabled[];
    volatile uint16_t sparkle[16];
    uint8_t scount=0;
    unsigned long next;
  public:
    bool enabled=false;
    bool initDone=false;

    void loop(void) override 
      {
        int i;
        int len = strip.getLengthTotal();

        if(millis()<next) return;

        DEBUG_PRINT("GLITTER LOOP: sparkles: ");
        if(enabled) {
          for(i=0;i<10;i++) {
            sparkle[i] = hw_random16(len);
            DEBUG_PRINT(sparkle[i]);
            DEBUG_PRINT(", ");
          }
        }
        DEBUG_PRINTLN(".");
        next=millis()+100;
        scount=1;
      }

    void handleOverlayDraw(void) override
    {
        int i;

        if(enabled && scount) {
          for(i=0; i<10; i++) {
            strip.setPixelColor(sparkle[i], FGWHITE);
            scount--;  
          }
        }
    }

    void setup(void) override 
      {
        initDone=true;
      };

    void addToJsonInfo(JsonObject& root) override
    {
      JsonObject user = root["u"];
      if (user.isNull()) user = root.createNestedObject("u");

      JsonArray infoArr = user.createNestedArray(FPSTR(_name));

      String uiDomString = F("<button class=\"btn btn-xs\" onclick=\"requestJson({");
        uiDomString += FPSTR(_name);
        uiDomString += F(":{");
        uiDomString += FPSTR(_enabled);
        uiDomString += enabled ? F(":false}});\">") : F(":true}});\">");
        uiDomString += F("<i class=\"icons");
        uiDomString += enabled ? F(" on") : F(" off");
        uiDomString += F("\">&#xe08f;</i>");
        uiDomString += F("</button>");

      infoArr.add(uiDomString);
  }

  void addToJsonState(JsonObject& root) override
  {
    if (!initDone) return;  // prevent crash on boot applyPreset()
    JsonObject usermod = root[FPSTR(_name)];
    if (usermod.isNull()) {
      usermod = root.createNestedObject(FPSTR(_name));
    }
    usermod["enabled"] = enabled;
    DEBUG_PRINTLN(F("Did addToJsonState"));
  }

  void readFromJsonState(JsonObject& root) override
    {
      if (!initDone) return;  // prevent crash on boot applyPreset()
      bool prevEnabled = enabled;
      JsonObject usermod = root[FPSTR(_name)];
      if (!usermod.isNull()) {
        if (usermod[FPSTR(_enabled)].is<bool>()) {
          enabled = usermod[FPSTR(_enabled)].as<bool>();
        }
      }
    }
};

const char FaeryGlitter::_name[] PROGMEM = "FaeryGlitter";
const char FaeryGlitter::_enabled[] PROGMEM = "enabled";

static FaeryGlitter fg_module;
REGISTER_USERMOD(fg_module);