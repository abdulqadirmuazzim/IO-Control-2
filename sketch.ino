// output pins
const int A = 5;
const int B = 4;
const int C = 3;
const int D = 2;

// input pins
const int S = A0;
const int L = A1;
const int R = A2;
const int M = A3;

const int inputs[] = {S, L, R, M};
const int outputs[] = {A, B, C, D};


void setup() {

  for (int i=0; i<4; i++){
    pinMode(inputs[i], INPUT_PULLUP);
    pinMode(outputs[i], OUTPUT);
  }

}

void loop() {
  int M_btn = digitalRead(M);
  int S_btn = digitalRead(S);
  int L_btn = digitalRead(L);
  int R_btn = digitalRead(R);


  if (M_btn == LOW){
    for (int i=0; i<4; i++){
    digitalWrite(outputs[i], HIGH);
    }
  }

  else if (S_btn==LOW){
    for (int i=0; i<4; i++){
    digitalWrite(outputs[i], LOW);
    }
  }
  
  else if (L_btn==LOW){
    for (int i=0; i<4; i++){
    digitalWrite(outputs[i], i % 2 == 0 ? HIGH: LOW);
    }
  }

  else if (R_btn==LOW){
    for (int i=0; i<4; i++){
    digitalWrite(outputs[i], i % 2 == 0 ? LOW: HIGH);
    }
  }

}
