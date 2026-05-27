#include <Arduino.h>
#include "WifiServerConfiguration.h"

void setup()
{
  Serial.begin(115200);
  inicializar_motor(ENA, IN1, IN2, CHA, frequency, resolution);
  delay(500);
  inicializar_motor(ENB, IN3, IN4, CHB, frequency, resolution);
  delay(500);
  initSPIFFS();
  init_Wifi_AP();
  init_Server();
}

void loop()
{
  server.handleClient();
  delay(10);
}
