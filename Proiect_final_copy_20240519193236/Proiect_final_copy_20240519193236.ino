#include <math.h> 

const int SD1 = A0; //left front sensor
const int SD2 = A1; //right front sensor

//Battery Voltage input
const int battery = 4;

//IndicatorLED
//const int led = 13;

//Fan output
const int fanmotor =  12;      // the number of the LED pin

// Motor1 Right
const int motor1Pin1 = 3;
const int motor1Pin2 = 5;

// Motor2 Left
const int motor2Pin1 = 6;
const int motor2Pin2 = 9;

//Bumper
const int bumper1 = 10;
const int bumper2 = 11;

///////////////Constants////////////////
const float voltageBatCharged = 12; // Voltage measured when battery fully charged //Change this
//PWM for the micro metal motors
const int pwmMax = 160;// for 12V  pwmMAx = 170, for 10V output  pwmMax = 140
const int pwmMin = 70;;// for 9V  pwmMin = 128
//Mínimun distance of the sensor
const int minSharp = 30;

// Variables will change:
int bumperState = 0;  // variable for reading the pushbutton status
boolean control = true;
int counter = 0; //   Prevents from being stuck

//////////////CODE/////////////
void setup() {
  pinMode(fanmotor, OUTPUT);

  //Motor1
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  //Motor2
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);
  //LED
  //pinMode(led, OUTPUT);
  //INPUTS
  // initialize the pushbutton inputs 
  //Bumper
  //pinMode(bumper1, INPUT_PULLUP); 
  //pinMode(bumper2, INPUT_PULLUP); 
  //Sensor
  pinMode(SD1, INPUT);
  pinMode(SD2, INPUT);
  //pinMode(SD3, INPUT);
  //pinMode(SD4, INPUT);
  //Batt
  pinMode(battery, INPUT);
  // Initialize serial
  Serial.begin(9600);    
  ///////////////////////////////Wait////////////////////////////////////////
  //Wait about 5 s and initialize fan if voltage ok
 
} 
//////////Functions To Use //////////
void waitBlinking(int n, int frequency){
  //blink for n seconds at frequency hz
  for (int i=1; i <= n; i++){
    for(int j=1; j<=frequency; j++){
      //digitalWrite(led, HIGH);   
      delay((1000/frequency)/2);   //Half time on            
      //digitalWrite(led, LOW);   
      delay((1000/frequency)/2);   //Half time off
    }
   } 
}
double sdSHARP(int Sensor){
  //Returns the distance in cm // x to power of y
  return analogRead(Sensor);
  delay(20);
}
void backwardMotors(int moveTime){  
  //Manipulate direction according the desired movement of the motors
   analogWrite(motor1Pin1, pwmMin); 
   analogWrite(motor1Pin2, 0); //PWM value wher 0 = 0% and 255 = 100%
   analogWrite(motor2Pin1, pwmMin); 
   analogWrite(motor2Pin2, 0); 
   delay(moveTime);
}
void leftMotors(int moveTime){ 
   analogWrite(motor1Pin1, 0); 
   analogWrite(motor1Pin2, pwmMax-40); 
   analogWrite(motor2Pin1, pwmMax-40);
   analogWrite(motor2Pin2, 0); 

   delay(moveTime);
}
void rightMotors(int moveTime){ 
   analogWrite(motor1Pin1, pwmMax-40); 
   analogWrite(motor1Pin2, 0); 
   analogWrite(motor2Pin1, 0);
   analogWrite(motor2Pin2, pwmMax-40); 
   delay(moveTime);
}
void forwardMotors(int moveTime){
   analogWrite(motor1Pin1, 0); 
   analogWrite(motor1Pin2, pwmMax);
   analogWrite(motor2Pin1, 0); 
   analogWrite(motor2Pin2, pwmMax); 
   delay(moveTime);
}
void stopMotors(){ 
   analogWrite(motor1Pin1, 0);
   analogWrite(motor1Pin2, 0); 
   analogWrite(motor2Pin1, 0); 
   analogWrite(motor2Pin2, 0); 
}



/////////////////////////////////////////////////MAIN CODE//////////////////////////////

int c=1;
int blocaj=0;
int time =3100;
void loop() {
  forwardMotors(0);
  delay(50);
  if((sdSHARP(SD1)<1000 && sdSHARP(SD2)<1000)||(sdSHARP(SD1)<1000 && sdSHARP(SD2)<1000)){
    forwardMotors(220);
    Serial.print("fata ");
    stopMotors();
    backwardMotors(200);Serial.print("spate ");
    stopMotors();
    leftMotors(700);
    Serial.print("stanga ");
    if(sdSHARP(SD1)>1000 && sdSHARP(SD2)>1000)
    {
      Serial.print("if ");
      forwardMotors(1);
    }
  } 
  else if((sdSHARP(SD1)<1000 && sdSHARP(SD2)>1000) || (sdSHARP(SD1)<1000 && sdSHARP(SD2)>1000))
  {
    stopMotors();
    backwardMotors(200);
    leftMotors(700);
    if(sdSHARP(SD1)>1000 && sdSHARP(SD2)>1000)
    {
      
      
      Serial.print("if ");
      forwardMotors(1);
    }
  } else if((sdSHARP(SD1)<1000 && sdSHARP(SD2)<1000)||(sdSHARP(SD1)<1000 && sdSHARP(SD2)<1000)){
    
      stopMotors();
      backwardMotors(500);
      rightMotors(700);
      if(sdSHARP(SD1)>1000 && sdSHARP(SD2)>1000)
    {
      Serial.print("if ");
      forwardMotors(1);
    
    }
  } else{
    forwardMotors(0);
  }
}