// output pins
const int A = 5;
const int B = 4;
const int C = 3;
const int D = 2;



const int outputs[] = {A, B, C, D};
// functions
void onAll();
void offAll();

void setup() {
  Serial.begin(9600);

  for (int i=0; i<4; i++){
    pinMode(outputs[i], OUTPUT);
  }

}

void loop() {
  if (Serial.available()){
    char message = Serial.read();

    switch(message){
      case 'M':
        onAll();
        break;

      case 'S':
        offAll();
        break;
        
      case 'L':
        offAll();
        digitalWrite(A, HIGH);
        digitalWrite(C, HIGH);
        break;
        
      case 'R':
        offAll();
        digitalWrite(B, HIGH);
        digitalWrite(D, HIGH);
        break;
    }
  }  

}

void onAll(){
  for (int a=0; a<4; a++){
    digitalWrite(outputs[a], HIGH);
  }
}

void offAll(){
  for (int a=0; a<4; a++){
    digitalWrite(outputs[a], LOW);
  }
}