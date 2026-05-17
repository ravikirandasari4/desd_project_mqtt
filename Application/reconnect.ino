

void reconnect(){
    while (!client.connected()) {
      Serial.println("Connecting to MQTT...");
      if (client.connect("ESP8266Client", mqttUser, mqttPassword )){
        Serial.println("connected");
        client.subscribe("esp8266");
//        client.subscribe("l1");
//        client.subscribe("l2");
        client.subscribe("secure");
        client.subscribe("fire");
        client.subscribe("sonic");
      } else {
        Serial.print("failed with state ");
        Serial.print(client.state());
        delay(2000);
      }
    }
}
