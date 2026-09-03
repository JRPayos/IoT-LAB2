enum Alert { A_NONE, A_CONFIRM, A_WARN, A_ALARM };
Alert alert = A_CONFIRM;
unsigned long tBuzz = 0;
int beep = 0;
const int BUZZ = 15;

void setup() {
Serial.begin(115200);

}

void serviceBuzzer() {

  unsigned long now = millis();
  switch (alert) {
    case A_NONE:
      digitalWrite(BUZZ, LOW);
      break;
    case A_CONFIRM: // one short beep, then stop
      if (beep == 0) { digitalWrite(BUZZ, HIGH); tBuzz = now; beep = 1; }
      else if (now - tBuzz > 120) { digitalWrite(BUZZ, LOW); alert = A_NONE; beep =
      0; }
      break;
    case A_WARN: // 200 ms on, 1800 ms off
      digitalWrite(BUZZ, (now % 2000) < 200);
      break;
    case A_ALARM: // 100 ms on, 100 ms off
      digitalWrite(BUZZ, (now % 200) < 100);
      break;
  }
}

void loop(){
  if (Serial.available() > 0) {
    int alert = Serial.parseInt();
  serviceBuzzer();
  }
}

