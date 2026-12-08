// input pins
const int S = A0;
const int L = A1;
const int R = A2;
const int M = A3;

const int inputs[] = {S, L, R, M};


void setup() {
  Serial.begin(9600);

  for (int i=0; i<4; i++){
    pinMode(inputs[i], INPUT_PULLUP);

  }

}

void loop() {
  int M_btn = digitalRead(M);
  int S_btn = digitalRead(S);
  int L_btn = digitalRead(L);
  int R_btn = digitalRead(R);


  if (M_btn == LOW){
    Serial.write('M');
    delay(200);
  }

  else if (S_btn==LOW){
    Serial.write('S');
    delay(200);
  }
  
  else if (L_btn==LOW){
    Serial.write('L');
    delay(200);
}

  else if (R_btn==LOW){
    Serial.write('R');
    delay(200);
  }
}
