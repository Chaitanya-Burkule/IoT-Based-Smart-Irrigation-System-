// ============================================================
//           IoT Based Smart Irrigation System
//        Using Arduino UNO + GSM + Soil Sensor
// ============================================================

// ============================================================
//                    PIN CONNECTIONS
// ============================================================

// Soil moisture sensor connected to Analog Pin A0
int soilSensorPin = A0;


// Relay module connected to Digital Pin 7
int relayPin = 7;


// LED indicator connected to Pin 13
// LED glows when pump is ON
int ledPin = 13;


// ============================================================
//                 VARIABLES USED IN PROGRAM
// ============================================================

// Variable to store soil moisture value
int moistureValue = 0;


// Threshold value for dry soil detection
// Higher value = drier soil
int moistureThreshold = 500;


// ============================================================
//                     SETUP FUNCTION
// ============================================================

void setup()
{
  // Start serial communication at 9600 baud rate
  // Used for:
  // 1. GSM communication
  // 2. Serial Monitor debugging
  Serial.begin(9600);


  // Set relay pin as OUTPUT
  pinMode(relayPin, OUTPUT);

  // Set LED pin as OUTPUT
  pinMode(ledPin, OUTPUT);

  // Initially keep water pump OFF
  // Relay module is ACTIVE LOW
  digitalWrite(relayPin, HIGH);

  // Turn OFF LED initially
  digitalWrite(ledPin, LOW);

  // Startup message on Serial Monitor
  Serial.println("====================================");
  Serial.println(" IoT Smart Irrigation System Started ");
  Serial.println("====================================");
}

// ============================================================
//                      MAIN LOOP FUNCTION
// ============================================================

void loop()
{
  // Read soil moisture sensor value
  // 0 = wet soil
  // 1023 = dry soil
  moistureValue = analogRead(soilSensorPin);


  // Display moisture value on Serial Monitor
  Serial.print("Soil Moisture Value: ");
  Serial.println(moistureValue);

  // ==========================================================
  //                 CONDITION : SOIL IS DRY
  // ==========================================================

  if (moistureValue > moistureThreshold)
  {
    // Turn ON relay
    digitalWrite(relayPin, LOW);

    // Turn ON LED indicator
    digitalWrite(ledPin, HIGH);


    // Display messages on Serial Monitor
    Serial.println("------------------------------------");
    Serial.println("Soil Condition : DRY");
    Serial.println("Water Pump : ON");
    Serial.println("Irrigation Started");
    Serial.println("------------------------------------");

    // Send SMS notification
    sendPumpOnSMS();

    // ========================================================
    //      CONTINUOUS IRRIGATION UNTIL SOIL BECOMES WET
    // ========================================================

    // Keep irrigation ON until moisture value
    // becomes 20 or less

    while (moistureValue > 20)
    {
      // Read updated moisture sensor value
      moistureValue = analogRead(soilSensorPin);

      // Display updated value on Serial Monitor
      Serial.print("Updated Moisture Value: ");
      Serial.println(moistureValue);

      // Delay for stable sensor reading
      delay(20000);
    }

    // ========================================================
    //            STOP PUMP WHEN SOIL BECOMES WET
    // ========================================================

    // Turn OFF relay
    digitalWrite(relayPin, HIGH);

    // Turn OFF LED
    digitalWrite(ledPin, LOW);

    // Display completion message
    Serial.println("Target Moisture Level Reached");
    Serial.println("Water Pump OFF");


    // Send SMS notification
    sendPumpOffSMS();
  }

  // ==========================================================
  //                 CONDITION : SOIL IS WET
  // ==========================================================

  else
  {

    // Display messages on Serial Monitor
    Serial.println("------------------------------------");
    Serial.println("Soil Condition : WET");
    Serial.println("Water Pump     : OFF");
    Serial.println("Soil Moisture Sufficient");
    Serial.println("------------------------------------");
  }

  // Wait 20 sec before next reading
  delay(20000);
}


// ============================================================
//             FUNCTION TO SEND PUMP ON SMS
// ============================================================

void sendPumpOnSMS()
{
  // Set GSM module to SMS text mode
  Serial.println("AT+CMGF=1");

  delay(1000);

  // Enter receiver mobile number
  Serial.println("AT+CMGS=\"+919999999999\"");

  delay(1000);

  // SMS content
  Serial.println("Alert: Soil is dry. Water pump turned ON.");

  delay(1000);

  // CTRL + Z sends SMS
  Serial.write(26);

  delay(3000);
}


// ============================================================
//            FUNCTION TO SEND PUMP OFF SMS
// ============================================================

void sendPumpOffSMS()
{	
  // Set GSM module to SMS text mode
  Serial.println("AT+CMGF=1");

  delay(1000);

  // Enter receiver mobile number
  Serial.println("AT+CMGS=\"+919999999999\"");

  delay(1000);

  // SMS content
  Serial.println("Update: Soil moisture restored. Pump OFF.");

  delay(1000);

  // CTRL + Z sends SMS
  Serial.write(26);

  delay(3000);
}
