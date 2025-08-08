const int button1 = 14;
const int button2 = 26;
const int button3 = 27;
const int button4 = 12;

const int led1 = 2;
const int led2 = 4;
const int led3 = 5;

unsigned long previousMillis1 = 0;
unsigned long previousMillis2 = 0;
const long interval = 500;

bool led1BlinkActive = false;
bool led2BlinkActive = false;
bool dortluBlinkActive = false;

bool lastButton1State = HIGH;
bool lastButton2State = HIGH;
bool lastButton4State = HIGH; 

void setup() {
  Serial.begin(115200);
  Serial.println("esp32 baslatildi");
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);
  pinMode(button4, INPUT_PULLUP);
 
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
}

void loop() {
  unsigned long currentMillis1 = millis();
  unsigned long currentMillis2 = millis();

  //Buton 1
  bool currentButton1State = digitalRead(button1);
  if (currentButton1State == LOW && lastButton1State == HIGH) {
    delay(800);
    led1BlinkActive = !led1BlinkActive;
    if (led1BlinkActive) {
      Serial.println("Sağ sinyal verildi.");
      led2BlinkActive = false;
      digitalWrite(led2, LOW);
    }
    else{
      Serial.println("Sağ sinyal kapandı.");
    }
  }
  lastButton1State = currentButton1State;

  //Buton 2
  bool currentButton2State = digitalRead(button2);
  if (currentButton2State == LOW && lastButton2State == HIGH) {
    delay(800);
    led2BlinkActive = !led2BlinkActive;
    if (led2BlinkActive) {
      Serial.println("Sol sinyal verildi.");
      led1BlinkActive = false;
      digitalWrite(led1, LOW);
    }
    else{
      Serial.println("Sol sinyal kapandı.");
    }
  }
  lastButton2State = currentButton2State;

  // BUTON3 LED3
  if (digitalRead(button3) == LOW) {
    digitalWrite(led3, HIGH);
  } else {
    digitalWrite(led3, LOW);
  }

//Buton 4
bool currentButton4State = digitalRead(button4);
if (currentButton4State == LOW && lastButton4State == HIGH) {
    led1BlinkActive = false;
    led2BlinkActive = false;
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    delay(800);
  dortluBlinkActive = !dortluBlinkActive;
  if (dortluBlinkActive) {
    Serial.println("Dörtlüler açıldı.");
    led1BlinkActive = true;
    led2BlinkActive = true;
  } else {
    Serial.println("Dörtlüler kapandı.");
    led1BlinkActive = false;
    led2BlinkActive = false;
  }
}
lastButton4State = currentButton4State;

  //LED1
  if (led1BlinkActive) {
    if (currentMillis1 - previousMillis1 >= interval + 400) {
      previousMillis1 = currentMillis1;
      digitalWrite(led1, HIGH);
    } else if (currentMillis1 - previousMillis1 >= 400) {
      digitalWrite(led1, LOW);
    }
  } else {
    digitalWrite(led1, LOW);
  }

  //LED2
  if (led2BlinkActive) {
    if (currentMillis2 - previousMillis2 >= interval + 400) {
      previousMillis2 = currentMillis2;
      digitalWrite(led2, HIGH);
    } else if (currentMillis2 - previousMillis2 >= 400) {
      digitalWrite(led2, LOW);
    }
  } else {
    digitalWrite(led2, LOW);
  }
}