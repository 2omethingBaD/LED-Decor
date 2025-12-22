#define photo_pin A4


void setup() 
{
  Serial.begin(9600);
}


void loop() 
{
  int photo_val = analogRead(photo_pin);
  int brightness = map(photo_val, 75, 30, 255, 0);
  brightness = constrain(brightness, 255, 0);

  Serial.println("Raw: " + String(photo_val));
  Serial.println("Maped: " + String(brightness));

  delay(1000);
}
