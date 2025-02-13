// Method to Control Solenoid Valve
// Method to Calculate Flow

void controlValve() {
  resetDailyFlow();
   int dailyLimit=(totalMilliLitres[8]/7);// per 7 days 
  if ( totalMilliLitres[7] >= dailyLimit) {
    digitalWrite(SOLENOID_PIN, LOW);  // Close solenoid
    Serial.println("Daily limit reached. Solenoid closed.");
  } else {
    digitalWrite(SOLENOID_PIN, HIGH); // Open solenoid
    Serial.print("Flowing: ");
    Serial.print(totalMilliLitres[8]);
    Serial.println(" L");
  }
}

// Method to Reset Daily Counter
void resetDailyFlow() {
  if(reset_daily_solenoild&&!check_reset_daily_solenoid){
  mySerial2.print("reset_daily = ");
   mySerial2.print( reset_daily_solenoild);
   mySerial2.print( ";");
  }else if (check_reset_daily_solenoid){
  reset_daily_solenoild=false;
  }
  if (RTC.getHours() == 0 && RTC.getMinutes() == 0 && RTC.getSeconds() == 0) {
    if(check_reset_daily_solenoid){
    reset_daily_solenoild=true; 
    mySerial2.print("reset_daily = ");
     mySerial2.print( reset_daily_solenoild);
       mySerial2.print( ";");
    }
    Serial.println("New day started. Daily counter reset.");
      }
  }

