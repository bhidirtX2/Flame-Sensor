/*---------------------------------------------------------------+
  Flame Alarm                                                    |
  Made by ArduinoIn Jember                                       |
  14 Jul 2024                                                    |
-----------------------------------------------------------------+
*/

#define BLYNK_TEMPLATE_ID "TMPL652mJLK2T"
#define BLYNK_TEMPLATE_NAME "fire alarm"
#define BLYNK_AUTH_TOKEN "z3tEwX_0SupsmvtI02wCOV1Elh3dHqYZ"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "WIFI_NAME";
char pass[] = "WIFI_PASS";

int flamePin = D5;     
int relay = D6;   

void setup() {
  Serial.begin(9600);

  pinMode(flamePin, INPUT);
  pinMode(relay, OUTPUT);
  digitalWrite(relay, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  int flameValue = digitalRead(flamePin);

  if (flameValue == LOW) {  
   
    Serial.println("API TERDETEKSI!");
    digitalWrite(relay, LOW);  
    Blynk.virtualWrite(V0, "Flame Detected");
    Blynk.logEvent("flame_alarm", "Api terdeteksi !!");

  } else {
    Serial.println("- - - -");
    digitalWrite(relay, HIGH);  
    Blynk.virtualWrite(V0, "AMAN");
  }

  delay(200);
}
