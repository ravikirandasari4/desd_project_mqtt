#include <ESP8266WiFi.h>
#include <PubSubClient.h>

#include "DHT.h"                // including the library of DHT11 temperature and humidity sensor
#define DHTTYPE DHT11           // DHT 11
#define BUTTON D8               //D7
#define SonicLED D4             //D4
#define dht_dpin D3             //D3
const int trigPin = D2;         //D2
const int echoPin = D1;         //D1
//int light1 = 06;                //GPIO6
//int light2 = 07;                //GPIO7
int smokePin = A0;              //Smoke sensor analog
int pirPin = D7;                //D6 PIR Out pin 
int ledPIR = D0;                //D0 LED for PIR sensor
float smokeVal;                 //variable val for smoke
volatile int pirGlobal = 0;
volatile int pirAlarmStat = 0;
volatile int sonicGlobal = 0;
DHT dht(dht_dpin, DHTTYPE);

int pirStat = 0;                 // PIR status
volatile int ledState = 0;       //LED Status
long duration;
int distance;
int dist;
int Ccase;

//=====================|--Millis for PIR Sensor--|=========================//
unsigned long currentMillis = 0;    // stores the value of millis() in each iteration of loop()
unsigned long previousMillis_pir = 0;   // will store last time the PIR was updated
const int duration_pir = 1000;          // number of millisecs that PIR ON
const int interval_pir = 500;           // number of milisecs when the PIR is off
//=====================|--Millis for Temp Sensor--|=========================//
unsigned long currentMillis_temp = 0;
unsigned long previousMillis_temp = 0;
const int duration_temp = 200000;
const int interval_temp = 2000;
//=====================|--Millis for Sonic Sensor--|=========================//
unsigned long currentMillis_sonic = 0;
unsigned long previousMillis_sonic = 0;
const int duration_sonic = 1500;
const int interval_sonic = 1000;
//=====================|--Millis for Smoke Sensor--|=========================//
unsigned long currentMillis_smoke = 0;
unsigned long previousMillis_smoke = 0;
const int duration_smoke = 3000;
const int interval_smoke = 700;

const char* ssid = "OnePlus 3T";                   // wifi ssid
const char* password =  "only4you";         // wifi password
const char* mqttServer = "192.168.43.211";    // IP adress Raspberry Pi
const int mqttPort = 1883;
const char* mqttUser = "pi";      // if you don't have MQTT Username, no need input
const char* mqttPassword = "pi";  // if you don't have MQTT Password, no need input

//*****************************************************************************************//

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON,INPUT);
  dht.begin();
  pinMode(ledPIR, OUTPUT); 
//  pinMode(light1, OUTPUT);    //light1 as output
//  pinMode(light2, OUTPUT);    //light2 as output
  pinMode(pirPin, INPUT); 
  pinMode(SonicLED,OUTPUT);
  pinMode(trigPin, OUTPUT);   // Sets the trigPin as an Output
  pinMode(echoPin, INPUT);    // Sets the echoPin as an Input
  pinMode(smokePin,INPUT);    // smoke sensor pin as input
  
  digitalWrite(ledPIR,LOW);
//  digitalWrite(light1,LOW);
//  digitalWrite(light2,LOW);
  digitalWrite(SonicLED,LOW);

  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi..");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to the WiFi network");

  client.setServer(mqttServer, mqttPort);
  client.setCallback(callback);
//  client.publish("esp8266", "Hello Raspberry Pi");
//  client.subscribe("esp8266");
//  client.subscribe("secure");
}

//____________________________________________________________________________//


void callback(char* topic, byte* payload, unsigned int length) {
  char b[15]="sonic_hi";
  char c[15]="sonic_lo";
  char e[5] = "pir";
  char f[] = "on";    //sonic bt ON
  char g[] = "off";
  char d[15];
  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  Serial.print("Message:");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
    d[i]=(char)payload[i];
  }
//========================================================================================

  if(strcmp(b,d)==0){
    digitalWrite(SonicLED,LOW);
    ledState = 1;
    Serial.println("*********************************Sonic Bt ON");
  }
  if (strcmp(c,d)==0){
    digitalWrite(SonicLED,HIGH);
    ledState = 0;
    Serial.println("*********************************Sonic Bt OFF");
  }

  if (strcmp(e,d)==0){
      pirGlobal = 1; 
      Serial.println("*********************************PIR Bt ON");
  } else {
      pirGlobal = 0;
      digitalWrite(ledPIR, HIGH);
      client.publish("pir", "___");
      pirAlarmStat = 0;
  }
  if (strcmp(f,d)==0){
      sonicGlobal = 1; 
      Serial.println("sonicGlobal = 1");
      Serial.println("*********************************Sonic Bt ON");
      Serial.println(d);
  } else if(strcmp(g,d)==0){
      sonicGlobal = 0;
      Serial.println("sonicGlobal = 0");
      Serial.println(d);
  }

}
//====================================================================================================//
//____________________________________________________________________________________________________//


void loop() {
  if (!client.connected()) {
    reconnect();       // call function to recconect to MQTT Broker 
  }
//  currentMillis = millis();   // capture the latest value of millis()
  if(sonicGlobal == 1){
//    if(currentMillis - previousMillis_sonic >= duration_sonic){
//      previousMillis_sonic += interval_sonic;
      sonic(); 
//    }
  } 
  //currentMillis_temp = millis();
//  if(currentMillis - previousMillis_temp >= duration_temp){
//    previousMillis_temp += interval_temp;
    dht_temp();
//  }
  if(pirGlobal == 1){ 
      pir();
  }
  smoke();
  delay(1000);
  client.loop();
}
  
