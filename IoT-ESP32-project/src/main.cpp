#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"

WebServer sandra(80);
const int ledPin = 2;
String ledStatus = "OFF";

String loadWebpage(){
  int foundNetworks = WiFi.scanComplete();
  String rowData = "";

  if (foundNetworks == WIFI_SCAN_RUNNING) {
    rowData = "<p style='color: #FFFFFF;'>Scanning... Please wait.</p>";
  } else if (foundNetworks > 0) {
    for (int i = 0; i < foundNetworks; i++) {
      rowData += "<div class='network-item'><span>" + String(i + 1) + ": " + WiFi.SSID(i) + "</span><span>" + String(WiFi.RSSI(i)) + " dBm</span></div>";
    }
  } else if (foundNetworks == 0) {
    rowData = "<p style='color: #888888;'>No networks found. Click scan below.</p>";
  } else {
    rowData = "<p style='color: #888888;'>Scan not started. Click scan below.</p>";
  }

  return "<!DOCTYPE html><html><head><title>ESP32 Control</title>"
  "<style>"
  "body{background-color: #000000; font-family: sans-serif; color: #FFFFFF; margin: 0; padding: 40px 20px;}"
  "h1{text-align: center; color: #FFFFFF; font-size: 36px; margin-bottom: 40px; font-weight: bold;}"
  ".container{display: flex; justify-content: center; flex-wrap: wrap; gap: 30px; max-width: 900px; margin: 0 auto;}"
  ".card{background-color: #161616; border: 2px solid #FFFFFF; border-radius: 4px; padding: 25px; width: 320px; min-height: 300px; text-align: center; box-sizing: border-box; display: flex; flex-direction: column; justify-content: space-between;}"
  ".network-box{text-align: left; font-size: 14px; overflow-y: auto; max-height: 140px; margin: 15px 0; border-bottom: 1px solid #FFFFFF; border-top: 1px solid #FFFFFF; padding: 10px 0; color: #FFFFFF;}"
  ".network-item{display: flex; justify-content: space-between; margin: 8px 0;}"
  ".instruction-text{font-size: 14px; color: #FFFFFF; margin-bottom: 15px; line-height: 1.4;}"
  "input[type='text']{background-color: #000000; color: #FFFFFF; border: 1px solid #FFFFFF; padding: 10px; border-radius: 4px; width: 85%; text-align: center; font-size: 16px; margin-bottom: 15px;}"
  "button, input[type='submit']{background-color: #D4AF37; color: #000000; border: none; padding: 12px 24px; font-weight: bold; font-size: 15px; border-radius: 4px; cursor: pointer; width: 65%; margin: 5px auto; text-transform: uppercase;}"
  ".status{font-size: 20px; font-weight: bold; margin-bottom: 10px; color: #FFFFFF;}"
  "</style></head><body>"

  "<h1>ESP Info</h1>"

  "<div class='container'>"

  "<div class='card'>"
  "<div>"
  "<h3 style='color: #FFFFFF; margin-top:0; font-size: 18px;'>Wi-Fi networks (strongest to weakest)</h3>"
  "<div class='network-box'>"
  + rowData +
  "</div>"
  "</div>"
  "<form action='/scan' method='POST'><button type='submit'>Scan network</button></form>"
  "</div>"

  "<div class='card'>"
  "<div>"
  "<h3 style='color: #FFFFFF; margin-top:0; text-transform: lowercase;'>form</h3>"
  "<p class='instruction-text'>Enter \"off\" to turn the LED off and \"on\" to turn the LED on.</p>"
  "<form action='/send' method='POST'>"
  "<input type='text' name='ledState' placeholder='type on or off' required><br>"
  "<input type='submit' value='Send'>"
  "</form>"
  "</div>"
  "<p class='status'>LED IS " + ledStatus + "!</p>"
  "</div>"

  "</div>"
  "</body></html>";
}

void homePage(){
  sandra.send(200, "text/html", loadWebpage());
}

void switchLed(){
  if (sandra.hasArg("ledState")) {
    String userInput = sandra.arg("ledState");
    userInput.toLowerCase();
    userInput.trim();

    if (userInput == "on") {
      digitalWrite(ledPin, HIGH);
      ledStatus = "ON";
    } else if (userInput == "off") {
      digitalWrite(ledPin, LOW);
      ledStatus = "OFF";
    }
  }
  sandra.sendHeader("Location", "/");
  sandra.send(303, "text/plain", "");
}

void refreshScan() {
  if (WiFi.scanComplete() != WIFI_SCAN_RUNNING) {
    WiFi.scanDelete();
    WiFi.scanNetworks(true, false);
  }
  sandra.sendHeader("Location", "/");
  sandra.send(303, "text/plain", "");
}

void setup(){
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(wifiName, wifiPassword);
  WiFi.scanNetworks(true, false);

  Serial.print("AP IP Address: ");
  Serial.println(WiFi.softAPIP());

  sandra.on("/", homePage);
  sandra.on("/send", HTTP_POST, switchLed);
  sandra.on("/scan", HTTP_POST, refreshScan);
  sandra.begin();
}

void loop() {
  sandra.handleClient();
}