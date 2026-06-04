#include <Arduino.h>

#define AP_SSID "HUB"
#define AP_PASS "12345678"
#define LED_PIN 4
//#define GH_INCLUDE_PORTAL
#include <GyverHub.h>
GyverHub hub;

#include <PairsFile.h>
PairsFile data(&GH_FS, "/data.dat", 3000);

#include <WS2812FX.h>
WS2812FX* ws2812fx;

#include <WiFiMulti.h>
WiFiMulti wifiMulti;

gh::Color color;
gh::Timer tmr;


void updateLed() {
  delete ws2812fx;
  switch ((int)data["ledType"]) {
    case 1:
      ws2812fx = new WS2812FX(data["ledAmount"], LED_PIN, NEO_RGB + NEO_KHZ800);
      break;
    case 2:
      ws2812fx = new WS2812FX(data["ledAmount"], LED_PIN, NEO_RGBW + NEO_KHZ800);
      break;
    default:
      ws2812fx = new WS2812FX(data["ledAmount"], LED_PIN, NEO_GRB + NEO_KHZ800);
      break;
  }
  ws2812fx->init();
  ws2812fx->start();
  delay(500);
  setBrightness();
  setSpeed();
  setColor();
  setMode();
}

void setBrightness() {
  if ((bool)data["power"])
    ws2812fx->setBrightness((int)data["brightness"]);
  else
    ws2812fx->setBrightness(0);
  Serial.print("Brightness: ");
  Serial.println(data["brightness"]);
}

void setSpeed() {
  ws2812fx->setSpeed((int)(1000 / (((double)data["speed"]) * ((double)data["speed"]) * ((double)data["speed"]))));
  Serial.print("Speed: ");
  Serial.println(data["speed"]);
}

void setColor() {
  uint32_t c = color.getHEX();
  data["color"] = c;
  Serial.print("Color: ");
  Serial.println(data["color"]);
  uint32_t c1 = 0;
  uint8_t* c2 = (uint8_t*)&c1;
  uint8_t* c3 = (uint8_t*)&c;
  c2[0] = c3[2];
  c2[1] = c3[1];
  c2[2] = c3[0];
  ws2812fx->setColor(c1);
}

void setMode() {
  ws2812fx->setMode((int)data["mode"]);
  Serial.print("Mode: ");
  Serial.println(data["mode"]);
}

void updateTmr() {
  tmr = gh::Timer(((int)data["autoChangeTime"]) * 1000);
  Serial.print("AutoChangeTime: ");
  Serial.println(data["autoChangeTime"]);
}

void build(gh::Builder& b) {
  b.Label().value("Гирлянда");
  {
    gh::Row r(b);
    b.Switch_("power", &data).label("Питание").size(25).attach(setBrightness);
    b.Slider_("brightness", &data).label("Яркость").size(75).range(1, 255, 1).attach(setBrightness);
  }
  {
    gh::Row r(b);
    b.Select_("ledType", &data).text("GRB;RGB;RGBW").label("Тип Ленты");
    b.Spinner_("ledAmount", &data).label("Кол-во светодиодов").range(1, 1000, 1);
    b.Button().attach(updateLed).label("Обновить настройки");
  }
  {
    gh::Row r(b);
    b.Select_("mode", &data).size(4).text("Режим № 1: Static;Режим № 2: Blink;Режим № 3: Breath;Режим № 4: Color Wipe;Режим № 5: Color Wipe Inverse;Режим № 6: Color Wipe Reverse;Режим № 7: Color Wipe Reverse Inverse;Режим № 8: Color Wipe Random;Режим № 9: Random Color;Режим № 10: Single Dynamic;Режим № 11: Multi Dynamic;Режим № 12: Rainbow;Режим № 13: Rainbow Cycle;Режим № 14: Scan;Режим № 15: Dual Scan;Режим № 16: Fade;Режим № 17: Theater Chase;Режим № 18: Theater Chase Rainbow;Режим № 19: Running Lights;Режим № 20: Twinkle;Режим № 21: Twinkle Random;Режим № 22: Twinkle Fade;Режим № 23: Twinkle Fade Random;Режим № 24: Sparkle;Режим № 25: Flash Sparkle;Режим № 26: Hyper Sparkle;Режим № 27: Strobe;Режим № 28: Strobe Rainbow;Режим № 29: Multi Strobe;Режим № 30: Blink Rainbow;Режим № 31: Chase White;Режим № 32: Chase Color;Режим № 33: Chase Random;Режим № 34: Chase Rainbow;Режим № 35: Chase Flash;Режим № 36: Chase Flash Random;Режим № 37: Chase Rainbow White;Режим № 38: Chase Blackout;Режим № 39: Chase Blackout Rainbow;Режим № 40: Color Sweep Random;Режим № 41: Running Color;Режим № 42: Running Red Blue;Режим № 43: Running Random;Режим № 44: Larson Scanner;Режим № 45: Comet;Режим № 46: Fireworks;Режим № 47: Fireworks Random;Режим № 48: Merry Christmas;Режим № 49: Fire Flicker;Режим № 50: Fire Flicker (soft);Режим № 51: Fire Flicker (intense);Режим № 52: Circus Combustus;Режим № 53: Halloween;Режим № 54: Bicolor Chase;Режим № 55: Tricolor Chase;Режим № 56: TwinkleFOX;Режим № 57: Rain;Режим № 58: Block Dissolve;Режим № 59: ICU;Режим № 60: Dual Larson;Режим № 61: Running Random2;Режим № 62: Filler Up;Режим № 63: Rainbow Larson;Режим № 64: Rainbow Fireworks;Режим № 65: Trifade;Режим № 66: VU Meter;Режим № 67: Heartbeat;Режим № 68: Bits;Режим № 69: Multi Comet;Режим № 70: Flipbook;Режим № 71: Popcorn;Режим № 72: Oscillator;Режим № 73: Custom 0;Режим № 74: Custom 1;Режим № 75: Custom 2;Режим № 76: Custom 3;Режим № 77: Custom 4;Режим № 78: Custom 5;Режим № 79: Custom 6;Режим № 80: Custom 7").label("Эффект").attach(setMode);
    b.Button().label("Случайный").size(1).attach([]() {
      data["mode"] = random(71);
      setMode();
      hub.sendRefresh();
    });
    b.Color(&color).size(1).attach(setColor).label("цвет");
  }
  b.Slider_("speed", &data).size(2).label("Скорость эффекта").range(0.1, 2, 0.01).attach(setSpeed);
  {
    gh::Row r(b);
    b.Switch_("autoChange", &data).label("Автоизменение");
    b.Switch_("autoChangeRandom", &data).label("Случайно");
    b.Time_("autoChangeTime", &data).label("Время").attach(updateTmr);
  }
}

void setup() {
  Serial.begin(115200);

#ifdef GH_ESP_BUILD
  // подключение к роутеру
Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_AP_STA);

  // 2. Запускаем свою точку доступа
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("My AP IP: ");
  Serial.println(WiFi.softAPIP());

  // Добавляем список известных сетей
  wifiMulti.addAP("YAROSLAVA", "Belle1979");
  wifiMulti.addAP("VILLA", "DAG2020VILLA");
  wifiMulti.addAP("Welcome", "WLC202!d");
  wifiMulti.addAP("HUB", "12345678"); // Можно добавить много сетей

  Serial.println("Connecting WiFi...");

  // Пытаемся подключиться к лучшей из доступных сетей
  // Ждем подключения (например, 10 секунд)
  if (wifiMulti.run() == WL_CONNECTED) {
    Serial.println("");
    Serial.println("WiFi connected");
    Serial.print("SSID: ");
    Serial.println(WiFi.SSID()); // Покажет, к какой именно сети подключился
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi failed");
  }
#endif

  hub.config(F("EspIlyaDevices"), F("ESP"));
  hub.onBuild(build);
  hub.begin();
  data.begin();
  hub.onUpload([](String& path) {
    Serial.print("Uploaded: ");
    Serial.println(path);
    if (path == "/data.dat") data.begin();  // refresh from file
  });

  color.setHEX((uint32_t)data["color"]);
  updateLed();
  updateTmr();
}

void loop() {
  data.tick();
  hub.tick();
  ws2812fx->service();
  if ((bool)tmr && (bool)data["autoChange"]) {
    if ((bool)data["autoChangeRandom"])
      data["mode"] = random(71);
    else
      data["mode"] = (((int)data["mode"]) + 1) % 72;
    setMode();
    hub.sendUpdate("mode");
  }
}
