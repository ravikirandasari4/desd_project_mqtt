

void pir(){
    pirStat = digitalRead(pirPin); 
    delay(150);
    if(pirAlarmStat == 1){
      digitalWrite(ledPIR, LOW);  // turn LED ON
      Serial.println("Hey I got you....~~~~~~~~~~~~~~....!!!!!!");
      client.publish("pir", "ALARM");
      return;
    }
    if (pirStat == HIGH) {            // if motion detected
      pirAlarmStat = 1;
    }
    else {
      digitalWrite(ledPIR, HIGH); // turn LED OFF if we have no motion
      Serial.println("No detection!");
      client.publish("pir", "___");
    }
    pirStat = 0;
}
