#include <Servo.h> // servo library
#include <SoftwareSerial.h> //

SoftwareSerial link(2,4); //creates serial port called link where pin 2 recieves data from esp TX and pin 4 sends data to espRX

Servo myServo; //Importing servo library
Servo servoB;

enum State { OFF, ON}; //creates user-defined variable regarding state
State state = OFF; 

const int SERVO_ON = 87; //Servo on angle

const int SERVO_OFF = 180; //Servo off angle

const int NEUTRAL = 0;

String buf = "";

void apply(State s){

  if(s == ON){
    myServo.write(SERVO_ON);
    delay(500);
    myServo.write(NEUTRAL);
  }
  else{
    servoB.write(SERVO_OFF);
    delay(500);
    servoB.write(NEUTRAL);
  }
}

void setup() {
  myServo.attach(8); // Attached to digital pin 8 (servo motor)
  servoB.attach(7);
  apply(OFF);
  Serial.begin(9600); // PC debug
  link.begin(9600); // ESP link

}

void loop() {

  while(link.available()){
    char c = link.read();

    if (c =='\n' || c =='\r'){
      buf.trim(); //Cleans whitespace and the command

      if (buf.length() > 0) {
        Serial.print("CMD = ");
        Serial.println(buf);

        if (buf == "ON") {
          apply(ON);
        }
        else {
          apply(OFF);
        }

        buf = ""; // clear for next command
      }
    
    }
    else {
      buf += c;
      if (buf.length() > 32) buf = "";
    }
  }
}
