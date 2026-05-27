#include <WebServer.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include "SPIFFS.h"
#include "DC_Motors.h"

#define servername "robolol"

const char *ssid = "Wifi_Robot";
const char *password = "0123456789";

WebServer server(80);

// Manipulador para páginas não encontradas
void handleNotFound()
{
  server.send(404, "text/plain", "Página não encontrada");
}
void initSPIFFS()
{
  if (!SPIFFS.begin())
  {
    Serial.println("An error has occurred while mounting SPIFFS");
  }
  else
  {
    Serial.println("SPIFFS mounted successfully");
  }
}
// Pegar dados do SPIFFS
bool loadFromSPIFFS(String path, String dataType)
{
  Serial.print("Requested page -> ");
  Serial.println(path);
  if (SPIFFS.exists(path))
  {
    File dataFile = SPIFFS.open(path, "r");
    if (!dataFile)
    {
      handleNotFound();
      return false;
    }

    if (server.streamFile(dataFile, dataType) != dataFile.size())
    {
      Serial.println("Sent less data than expected!");
    }
    else
    {
      Serial.println("Page served!");
    }

    dataFile.close();
  }
  else
  {
    handleNotFound();
    return false;
  }
  return true;
}
// Iniciar Wifi no Modo Acess Point
void init_Wifi_AP()
{
  Serial.println("Configuring access point...");
  delay(1);
  if (!WiFi.softAP(ssid, password))
  {
    log_e("Soft AP creation failed.");
    while (1)
      ;
  }
  // Set your preferred server name, if you use "" the address would be http:///
  if (!MDNS.begin(servername))
  {
    Serial.println(F("Error setting up MDNS responder!"));
    ESP.restart();
  }

  Serial.println("MDNS started");

  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);
}
// Rota da Tela Inicial
void handleRoot()
{
  loadFromSPIFFS("/index.html", "text/html");
}
void controle_remoto()
{
  String message = "";

  if (server.arg("direcao") == "")
  { // Parameter not found

    message = "Argument not found";
  }
  else
  {                                   // Parameter found
    message += server.arg("direcao"); // Gets the value of the query parameter
    if (message == "Frente")
    {
      Para_Frente(IN1, IN2, IN3, IN4, CHA, CHB, VELOCIDADE);
    }
    else if (message == "Voltar")
    {
      Para_Tras(IN1, IN2, IN3, IN4, CHA, CHB, VELOCIDADE);
    }
    else if (message == "Esquerda")
    {
      Para_Esq(IN1, IN2, IN3, IN4, CHA, CHB, VELOCIDADE);
    }
    else if (message == "Direita")
    {
      Para_Dir(IN1, IN2, IN3, IN4, CHA, CHB, VELOCIDADE);
    }
    else if (message == "Parar")
    {
      Stop(IN1, IN2, IN3, IN4);
    }
    else
    {
      server.send(400, "text / plain", "Erro");
    }
  }

  server.send(200, "text / plain", "OK"); // Returns the HTTP response
}
void handle_velocidade()
{
   String message = "";

  if (server.arg("value") == "")
  { // Parameter not found

    message = "Argument not found";
  }
  else{
     message += server.arg("value");
     VELOCIDADE = message.toInt();
     Serial.println("Velocidade dos Motores Mudou");
     Serial.println(VELOCIDADE);
  }
 
  server.send(200, "text / plain", "OK"); // Returns the HTTP response

}
void handleFrente()
{
  loadFromSPIFFS("/icons/frente.png", "image/png");
}
void handleParar()
{
  loadFromSPIFFS("/icons/stop.png", "image/png");
}
void handleEsquerda()
{
  loadFromSPIFFS("/icons/esquerda.png", "image/png");
}
void handleDireita()
{
  loadFromSPIFFS("/icons/direita.png", "image/png");
}
void handleVoltar()
{
  loadFromSPIFFS("/icons/inferior.png", "image/png");
}


// subir o server
void init_Server()
{
  server.on("/", HTTP_GET, handleRoot);
  server.on("/controle", HTTP_GET, controle_remoto);
  server.on("/esquerda.png", HTTP_GET, handleEsquerda);
  server.on("/direita.png", HTTP_GET, handleDireita);
  server.on("/frente.png", HTTP_GET, handleFrente);
  server.on("/inferior.png", HTTP_GET, handleVoltar);
  server.on("/stop.png", HTTP_GET, handleParar);
  server.on("/slider",HTTP_GET,handle_velocidade);
  server.onNotFound(handleNotFound);
  // Inicia o servidor
  server.begin();
  Serial.println("Server started");
}