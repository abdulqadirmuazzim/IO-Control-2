# IO Control with Arduino

This project demonstrates how push buttons can control four LEDs as a simple model of the directional controls for a radio-controlled (RC) car. The LEDs represent the car's wheel or motor outputs. The project contains two implementations:

1. A single-Arduino version where the buttons and LEDs connect to the same board.
2. A two-Arduino version where one board reads the buttons and sends commands to a second board, which controls the LEDs.

The simulations use Wokwi for Project 1 and Proteus Professional for Project 2.

## Project 1: Single-Arduino LED control

In the first project, one Arduino reads four buttons and controls four LEDs. The buttons represent Stop, Left, Right, and Move. The LEDs are assigned outputs A, B, C, and D.

| Button | Meaning | A | B | C | D |
| --- | --- | ---: | ---: | ---: | ---: |
| S | Stop | 0 | 0 | 0 | 0 |
| L | Left | 1 | 0 | 1 | 0 |
| R | Right | 0 | 1 | 0 | 1 |
| M | Move | 1 | 1 | 1 | 1 |

Here, `1` means the LED is on and `0` means the LED is off. The Left pattern turns on LEDs A and C. The Right pattern turns on LEDs B and D.

### Pin assignments

| Signal | Arduino pin |
| --- | --- |
| LED A | Digital 5 |
| LED B | Digital 4 |
| LED C | Digital 3 |
| LED D | Digital 2 |
| Stop button S | A0 |
| Left button L | A1 |
| Right button R | A2 |
| Move button M | A3 |

The button pins use `INPUT_PULLUP`. A button is considered pressed when its input reads `LOW`.

### How the code works

The sketch configures the four button pins as pull-up inputs and the four LED pins as outputs. In each loop, it checks the buttons in this order: Move, Stop, Left, then Right. When it detects a pressed button, it writes the corresponding pattern to the LEDs. If no button is pressed, the last LED pattern remains displayed. If multiple buttons are held, the first matching button in that order takes priority.

### Source code: [sketch.ino](sketch.ino)

```cpp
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
```

### Wokwi simulation media

The first project was simulated in Wokwi. The screenshots show the LED pattern for each button. The video shows the simulation.

| Button state | Screenshot |
| --- | --- |
| Stop | ![Project 1 Stop mode](static/project1/S-mode.png) |
| Left | ![Project 1 Left mode](static/project1/L-mode.png) |
| Right | ![Project 1 Right mode](static/project1/R-mode.png) |
| Move | ![Project 1 Move mode](static/project1/M-mode.png) |

<video controls width="640" poster="static/project1/S-mode.png">
  <source src="static/project1/sketch.mp4" type="video/mp4">
  Your browser does not support embedded video. <a href="static/project1/sketch.mp4">Open the Project 1 simulation video</a>.
</video>

## Project 2: Two-Arduino serial control

The second project separates the controller from the LED outputs:

- The transmitter Arduino connects to the buttons, reads the selected command, and sends one character over serial.
- The receiver Arduino reads the character and sets the LEDs to the matching pattern.

For the Proteus Professional simulation, the boards communicate over a UART serial connection instead of a wireless transmitter and receiver. Connect the transmitter's TX pin to the receiver's RX pin. Both boards must use the same serial baud rate, which is `9600` in these sketches. A shared ground is also required for a reliable serial signal. The physical pin used by `Serial` depends on the Arduino board model.

### Pin assignments

The button and LED pins use the same assignments as Project 1. The transmitter reads buttons S, L, R, and M from A0, A1, A2, and A3. The receiver drives LEDs A, B, C, and D from digital pins 5, 4, 3, and 2.

### Transmitter code

The transmitter configures the buttons as pull-up inputs and starts serial communication at 9600 baud. It checks the buttons in the order Move, Stop, Left, then Right. When a button is pressed, it sends the corresponding character (`M`, `S`, `L`, or `R`) and waits 200 milliseconds before checking again. As with Project 1, the first matching button in the check order takes priority if more than one is held.

#### Source code: [transmitter.ino](transmitter.ino)

```cpp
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
```

### Receiver code

The receiver starts serial communication at the same baud rate and configures the LED pins as outputs. When a character arrives, a `switch` statement chooses the matching behavior: `M` turns on all LEDs, `S` turns them all off, `L` turns on A and C, and `R` turns on B and D. The receiver turns off all LEDs before applying either directional pattern so that LEDs from the previous pattern do not remain on. If no new serial character arrives, the current LED pattern remains.

#### Source code: [receiver.ino](receiver.ino)

```cpp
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
```

### Proteus Professional simulation media

The second project was simulated in Proteus Professional. The available screenshots show the circuit setup and the Left, Right, and Move patterns. The video shows the serial simulation.

| Simulation state | Screenshot |
| --- | --- |
| Circuit setup | ![Project 2 setup](static/project2/setup.png) |
| Left pressed | ![Project 2 Left pressed](static/project2/L_pressed.png) |
| Right pressed | ![Project 2 Right pressed](static/project2/R_pressed.png) |
| Move pressed | ![Project 2 Move pressed](static/project2/M_pressed.png) |

<video controls width="640" poster="static/project2/setup.png">
  <source src="static/project2/Arduino%20serial.mp4" type="video/mp4">
  Your browser does not support embedded video. <a href="static/project2/Arduino%20serial.mp4">Open the Project 2 simulation video</a>.
</video>

## Notes for building or simulating

- The two sketches for Project 2 must be uploaded to separate Arduino boards.
- Connect transmitter TX to receiver RX and connect the grounds of both boards.
- Keep the baud rate the same on both boards. The current sketches use 9600 baud.
- The button wiring must work with `INPUT_PULLUP`, so each pressed button should pull its input to ground.
- The LEDs should have suitable current-limiting resistors in a physical circuit. Confirm the resistor values and board pin limits for the hardware being used.
- The LED outputs represent control states in a demonstration. They do not drive RC car motors.