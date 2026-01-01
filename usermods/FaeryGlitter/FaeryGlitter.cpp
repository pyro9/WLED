#include <wled.h>

#define FGWHITE 0xFFFFFFFF
#define MAXSPARKLE 16

class FaeryGlitter: public Usermod
{
  private:
    static const char _name[];
    static const char _enabled[];
    static const char _duration[];
    static const char _count[];
    static const char _interval[];
    static const char _color[];
    static const char _threshold[];

    bool lightning;
    bool lightning_brite=false;
    uint8_t lightningCycles = 0;
    uint8_t lightningCycleCount=0;
    uint16_t sparkle[MAXSPARKLE];
    uint8_t sparkleNumber=10;
    uint8_t scount=0;
    uint16_t sparkleDuration=10;
    unsigned long next;
    uint16_t sparkleInterval=1000;
    unsigned long nextSparkle;
    uint16_t threshold = 1<<15;
//   uint16_t debug_overlays=0;
    uint8_t triggerFrames=0;
  public:
    uint32_t sparkleColor=0xffffffff;   // default full WRGB white
    bool enabled=false;
    bool initDone=false;

    void loop(void) override 
      {
        if(!enabled) return;
        unsigned long m = millis();
        if(m<next) return;

        int i;

        if(m>=nextSparkle) {
          int len = strip.getLengthTotal();

          for(i=0;i<sparkleNumber;i++) {
            sparkle[i] = hw_random16(len);
          }

          nextSparkle = m+sparkleInterval;
          scount=1;
        }

        next= m+sparkleDuration;
        if(threshold || scount || triggerFrames || lightningCycleCount)
          strip.show();
      }

    void handleOverlayDraw(void) override
    {
        int i;

        if(!enabled) return;

        if(scount) {
          for(i=0; i<sparkleNumber; i++) {
            strip.setPixelColor(sparkle[i], sparkleColor);
          }
          scount--;  
        }

//        debug_overlays++;

        if(threshold) {
          um_data_t *um_data;
          if (UsermodManager::getUMData(&um_data, USERMOD_ID_AUDIOREACTIVE)) {
              uint16_t *vol = (uint16_t *) um_data->u_data[1];  // volumeRaw
              if( *vol >= threshold) {
                triggerFrames++;
              }
          }
        }

        if(triggerFrames) {
          triggerFrames--;
          int len = strip.getLengthTotal();
          for(i=0; i<len/4; i++) {
            strip.setPixelColor(hw_random16(len), sparkleColor);
          }
        }

        if(lightningCycleCount) {
            DEBUG_PRINT("Lightning: ");
            DEBUG_PRINT( lightningCycleCount);
            DEBUG_PRINT(" ");
            DEBUG_PRINT( lightningCycles);
            DEBUG_PRINT(" ");

            DEBUG_PRINTLN( lightning_brite ? "1":"0");

            int len = strip.getLengthTotal();

            if (lightning_brite) {
                for(i=0; i<len; i++) {
                    strip.setPixelColor(i, sparkleColor);
                }
                if(!--lightningCycles) {
                    lightning_brite=false;
                    lightningCycles=5;
                }
            } else {
                if(!--lightningCycles) {
                    lightningCycleCount--;
                    lightningCycles=2;
                    lightning_brite=true;
                }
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

      JsonArray infoArr = user.createNestedArray(F("================"));

      infoArr = user.createNestedArray(FPSTR(_name));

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

      infoArr = user.createNestedArray(F("Sparkle Duration"));
        uiDomString = F("<div class=\"slider\"><div class=\"sliderwrap il\"><input class=\"noslide\" onchange=\"requestJson({");
        uiDomString += FPSTR(_name);
        uiDomString += F(":{");
        uiDomString += FPSTR(_duration);
        uiDomString += F(":parseInt(this.value)}});\" oninput=\"updateTrail(this);\" max=255 min=1 type=\"range\" value=");
        uiDomString += sparkleDuration;
        uiDomString += F(" /><div class=\"sliderdisplay\"></div></div></div>"); //<output class=\"sliderbubble\"></output>

        uiDomString += F("<input type=\"number\" name=\"duration\" step=\"any\" class=\"xxl\" value=");
        uiDomString += sparkleDuration;
        uiDomString += F(" onChange=\"requestJson({FaeryGlitter:{sparkleDuration:parseInt(this.value)}})\" />");
      infoArr.add(uiDomString);

      infoArr = user.createNestedArray(F("Sparkle Count"));
        uiDomString = F("<div class=\"slider\"><div class=\"sliderwrap il\"><input class=\"noslide\" onchange=\"requestJson({");
        uiDomString += FPSTR(_name);
        uiDomString += F(":{");
        uiDomString += FPSTR(_count);
        uiDomString += F(":parseInt(this.value)}});\" oninput=\"updateTrail(this);\" max=16 min=1 type=\"range\" value=");
        uiDomString += sparkleNumber;
        uiDomString += F(" /><div class=\"sliderdisplay\"></div></div></div>"); //<output class=\"sliderbubble\"></output>

        uiDomString += F("<input type=\"number\" class=\"xxl\" value=");
        uiDomString += sparkleNumber;
        uiDomString += F(" onChange=\"requestJson({FaeryGlitter:{sparkleNumber:parseInt(this.value)}})\" />");
      infoArr.add(uiDomString);

      infoArr = user.createNestedArray(F("Sparkle Interval"));
        uiDomString = F("<div class=\"slider\"><div class=\"sliderwrap il\"><input class=\"noslide\" onchange=\"requestJson({");
        uiDomString += FPSTR(_name);
        uiDomString += F(":{");
        uiDomString += FPSTR(_interval);
        uiDomString += F(":parseInt(this.value)}});\" oninput=\"updateTrail(this);\" max=10000 min=100 type=\"range\" value=");
        uiDomString += sparkleInterval;
        uiDomString += F(" /><div class=\"sliderdisplay\"></div></div></div>"); //<output class=\"sliderbubble\"></output>

        uiDomString += F("<input type=\"number\" class=\"xxl\" style=\"width: 70px\" value=");
        uiDomString += sparkleInterval;
        uiDomString += F(" onChange=\"requestJson({FaeryGlitter:{sparkleInterval:parseInt(this.value)}})\" />");
      infoArr.add(uiDomString);

      infoArr = user.createNestedArray(F("Sparkle Color"));
        uiDomString = F("<input class=\"xxl\" type=color onchange=\"requestJson({");
        uiDomString += FPSTR(_name);
        uiDomString += F(":{");
        uiDomString += FPSTR(_color);
        uiDomString += F(":this.value}});\" value=");

        {
          char sBuf[10] = "#";
          sprintf(sBuf+1, "%06x", sparkleColor & 0xFFFFFF);
          uiDomString += sBuf;
        }
        uiDomString += F(" />"); //<output class=\"sliderbubble\"></output>
      infoArr.add(uiDomString);

      infoArr = user.createNestedArray(F("Sparkle Threshold"));
        uiDomString = F("<div class=\"slider\"><div class=\"sliderwrap il\"><input class=\"noslide\" onchange=\"requestJson({");
        uiDomString += FPSTR(_name);
        uiDomString += F(":{");
        uiDomString += FPSTR(_threshold);
        uiDomString += F(":parseInt(this.value)}});\" oninput=\"updateTrail(this);\" max=10000 min=100 type=\"range\" value=");
        uiDomString += threshold;
        uiDomString += F(" /><div class=\"sliderdisplay\"></div></div></div>"); //<output class=\"sliderbubble\"></output>

        uiDomString += F("<input type=\"number\" class=\"xxl\" value=");
        uiDomString += threshold;
        uiDomString += F(" onChange=\"requestJson({FaeryGlitter:{threshold:parseInt(this.value)}})\" />");
      infoArr.add(uiDomString);

      // this may be a sort of abuse of the interface. Add a button that causes the current values to be configured.
      infoArr = user.createNestedArray(F("Configuration"));
        uiDomString = F("<INPUT value=\"save\" type=\"button\" class=\"btn ibtn\" onclick=\"requestJson({FaeryGlitter:{save:true}})\" />");
      infoArr.add(uiDomString);

      infoArr = user.createNestedArray(F("Trigger"));
        uiDomString = F("<INPUT value=\"trigget\" type=\"button\" class=\"btn ibtn\" onclick=\"requestJson({FaeryGlitter:{trigger:40}})\" />");
      infoArr.add(uiDomString);
  }

  void addToJsonState(JsonObject& root) override
  {
    if (!initDone) return;  // prevent crash on boot applyPreset()
    JsonObject usermod = root[FPSTR(_name)];
    if (usermod.isNull()) {
      usermod = root.createNestedObject(FPSTR(_name));
    };

    char sBuf[10] = "#";
    sprintf(sBuf+1, "%06x", sparkleColor);
    usermod["enabled"] = enabled;
    usermod["sparkleDuration"] = sparkleDuration;
    usermod["sparkleNumber"] = sparkleNumber;
    usermod["sparkleInterval"] = sparkleInterval;
    usermod["sparkleColor"] = sBuf;
    usermod["threshold"] = threshold;
    usermod["save"] = 0;
    usermod["trigger"] = triggerFrames;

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
        if (usermod[FPSTR(_duration)].is<int>()) {
          sparkleDuration = max(1, min( 255, usermod[FPSTR(_duration)].as<int>()));
        }
        if (usermod[FPSTR(_count)].is<int>()) {
          sparkleNumber = max( 1, min( MAXSPARKLE, usermod[FPSTR(_count)].as<int>() ));
        }
        if (usermod[FPSTR(_interval)].is<int>()) {
          sparkleInterval = max(100, min( 10000, usermod[FPSTR(_interval)].as<int>() ));
        }

        const char* tmp = usermod[FPSTR(_color)].as<const char*>();
        if(tmp && strlen(tmp)>1) {
          DEBUG_PRINTLN(tmp);
          DEBUG_PRINTLN(strlen(tmp));
          sparkleColor = strtol(usermod[FPSTR(_color)].as<const char*>()+1, NULL, 16);
        }
        if (usermod[FPSTR(_threshold)].is<int>()) {
          threshold = max(1, min( 1<<15, usermod[FPSTR(_threshold)].as<int>() ));
        }
        if (usermod["save"].is<bool>()) {
            configNeedsWrite=true;      // set global configNeedsWrite rather than attempting it direstly.
        }

        if (usermod["trigger"].is<int>()) {
            triggerFrames= usermod["trigger"].as<int>();
        }

        if (usermod["triggerLightning"].is<int>()) {
            if(usermod["triggerLightning"].as<int>()) {
                DEBUG_PRINTLN("triggerLightning");
                lightning_brite=true;
                lightningCycleCount=5;
                lightningCycles=10;
            }
        }
      }
    }

  void addToConfig(JsonObject& root) override
    {
      JsonObject top = root.createNestedObject(FPSTR(_name));
      top[FPSTR(_enabled)] = enabled;
      top[FPSTR(_duration)] = sparkleDuration;
      top[FPSTR(_count)] = sparkleNumber;
      top[FPSTR(_interval)] = sparkleInterval;
      top[FPSTR(_color)] = sparkleColor;
      top[FPSTR(_threshold)] = threshold;

    }

  bool readFromConfig(JsonObject& root) override
    {
      JsonObject top = root[FPSTR(_name)];
      bool configComplete = !top.isNull();
      bool oldEnabled = enabled;

      configComplete &= getJsonValue(top[FPSTR(_enabled)], enabled);
      configComplete &= getJsonValue(top[FPSTR(_duration)], sparkleDuration);
      configComplete &= getJsonValue(top[FPSTR(_count)], sparkleNumber);
      configComplete &= getJsonValue(top[FPSTR(_interval)], sparkleInterval);
      configComplete &= getJsonValue(top[FPSTR(_color)], sparkleColor);
      configComplete &= getJsonValue(top[FPSTR(_threshold)], threshold);

      return configComplete;
    }

};



const char FaeryGlitter::_name[] PROGMEM = "FaeryGlitter";
const char FaeryGlitter::_enabled[] PROGMEM = "enabled";
const char FaeryGlitter::_duration[] PROGMEM = "sparkleDuration";
const char FaeryGlitter::_count[] PROGMEM = "sparkleNumber";
const char FaeryGlitter::_interval[] PROGMEM = "sparkleInterval";
const char FaeryGlitter::_color[] PROGMEM = "sparkleColor";
const char FaeryGlitter::_threshold[] PROGMEM = "threshold";

static FaeryGlitter fg_module;
REGISTER_USERMOD(fg_module);