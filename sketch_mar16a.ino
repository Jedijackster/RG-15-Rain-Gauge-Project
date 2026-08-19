#include <Arduino.h>
#include <SoftwareSerial.h>

SoftwareSerial rgSerial(2, 3);

String lastValid = "No Data Yet";



void setup() {
  Serial.begin(9600);
  rgSerial.begin(9600);

  Serial.println("=== RG-15 Reset + Start ===");

  delay(3000); // let sensor fully boot

  // HARD RESET
  rgSerial.print("k\r");   // kill/reset
  delay(1000);

  rgSerial.print("p\r");   // polling mode
  delay(500);
  rgSerial.print("i\r");   // inches
  delay(500);
  rgSerial.print("h\r");   // high resolution
  delay(500);

  rgSerial.print("o\r");   // reset totals
  delay(1000);

  Serial.println("Sensor reset complete\n");
}

// -----------------------------
void loop() {

  // request data
  rgSerial.print("R\r");

  delay(200); 

  if (rgSerial.available()) {
    String response = rgSerial.readStringUntil('\n');

    // saves valid outputs
    if (response.indexOf("Acc") != -1) {
      lastValid = response;
    }
  }

  // print every second no matter what
  unsigned long t = millis() / 1000;

  Serial.print(t);
  Serial.print("s | ");
  Serial.println(lastValid);

  delay(800); // ~1 second loop
}