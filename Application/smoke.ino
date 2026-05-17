

void smoke(){
  smokeVal = analogRead(smokePin);
  Serial.print("smokeVal: ");
  Serial.println(smokeVal);

  if(smokeVal > 760){
    Serial.println("Fire detected....!!!!~~~~~~!!!!!!");
    client.publish("fire", "FIRE");
    delay(20);
    client.publish("fire", "FirE");
  }
  else{
   //client.publish("fire", " _ "); 
  }
  smokeVal = 0.0;
}

