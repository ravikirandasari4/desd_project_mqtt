

void dht_temp(){
    float h = dht.readHumidity();
    float t = dht.readTemperature();         
//    Serial.print("Current humidity = ");
//    Serial.print(h);
//    Serial.print("%  ");
//    Serial.print("temperature = ");
//    Serial.print(t); 
//    Serial.println("C  ");

    char strFromFloat[10];
    char msgToPublish[60];
    int currentTemp = t;
    int previousTemp = 0;

    if(currentTemp != previousTemp){
      dtostrf(t,4,2,strFromFloat);
      sprintf(msgToPublish, "%s", strFromFloat);
      client.publish("temp", msgToPublish);
    }

    previousTemp = currentTemp;
    delay(100);
}
