/*#include <Servo.h>          //HOME 001 4 WHEEL




const int trig =14;
const int echo = 15 ;
//const int rightForward = 10;
//const int leftForward = 6;
//const int rightBackward = 11;
//const int leftBackward = 9;

const int rightForward = 2;
const int leftForward = 3;
const int rightBackward = 1;
const int leftBackward = 4;

long duration = 0;
int distance = 0;
int a=0;
int b=0;
int rd=0;
int ld=0;
Servo servo;
int servoAngle = 0;

void setup() 
{
  pinMode(trig , OUTPUT);
  pinMode(echo , INPUT);
  pinMode(leftForward , OUTPUT);
  pinMode(leftBackward , OUTPUT);
  pinMode(rightForward , OUTPUT);
  pinMode(rightBackward , OUTPUT);
  servo.attach(10);
  Serial.begin(9600);
   servo.write(90);
  delay(1000);  
}

void loop()
{
servo.write(90);
do
{
digitalWrite(trig , HIGH);
delayMicroseconds(1000);
digitalWrite(trig , LOW);
duration = pulseIn(echo , HIGH);
distance = (duration/2) / 28.5 ;
Serial.println(distance);
}
while(distance<0);




if ( (distance > 30 || a==0))                          //FORWARD
  {
            
            
             digitalWrite(leftForward , HIGH);
            digitalWrite(leftBackward , LOW);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , LOW);
            Serial.println("Forward");
            Serial.println(distance);
            a=1;
  }
  else
  {
            digitalWrite(leftForward , LOW);    //STOP
            digitalWrite(leftBackward , LOW);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , LOW);
            delay(1000);
            digitalWrite(leftForward , LOW);    //MOVE BACKWARD
            digitalWrite(leftBackward , HIGH);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , HIGH);
            delay(500);
            digitalWrite(leftForward , LOW);    //STOP
            digitalWrite(leftBackward , LOW);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , LOW);
            delay(500);
            
            
            servo.write(0);                                           //RIGHT DISTANCE
            delay(2000);
            digitalWrite(trig , HIGH);
            delayMicroseconds(1000);
            digitalWrite(trig , LOW);
            duration = pulseIn(echo , HIGH);
            distance = (duration/2) / 28.5;
            rd=distance;
            Serial.println("RIGHT");
            Serial.println(distance);
            
            
            servo.write(180);                                         //LEFT DISTANCE
            delay(2000);
            digitalWrite(trig , HIGH);
            delayMicroseconds(1000);
            digitalWrite(trig , LOW);
            duration = pulseIn(echo , HIGH);
            distance = (duration/2) / 28.5;
            ld=distance;
            Serial.println("LEFT");
            Serial.println(distance);



            if(rd>=ld && rd > 30)     //IF RIGHT DISTANCE IS GREATER
            {
            servo.write(90);
            digitalWrite(leftForward , HIGH);
            digitalWrite(leftBackward , LOW);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , HIGH);
            delay(500);
            digitalWrite(leftForward , LOW);
            digitalWrite(leftBackward , LOW);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , LOW);
            }
            else if(ld>rd && ld>30)     //IF LEFT DISTANCE IS GREATER
            {
            servo.write(90);
            digitalWrite(leftForward , LOW);
            digitalWrite(leftBackward , HIGH);
            digitalWrite(rightForward , HIGH);
            digitalWrite(rightBackward , LOW);
            delay(500);
            digitalWrite(leftForward , LOW);
            digitalWrite(leftBackward , LOW);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , LOW);
            }
            else          // IF RIGHT LEFT DISTANCE LESSER THAN 30
            {
            servo.write(90);
            digitalWrite(leftForward , LOW);
            digitalWrite(leftBackward , HIGH);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , HIGH);
            delay(500);
            digitalWrite(leftForward , LOW);
            digitalWrite(leftBackward , LOW);
            digitalWrite(rightForward , LOW);
            digitalWrite(rightBackward , LOW);
            }
  }
}*/


#include <AFMotor.h>                              //Import library to control motor shield
#include <Servo.h>                                //Import library to control the servo

AF_DCMotor rightBack(2);                          //Create an object to control each motor
AF_DCMotor rightFront(3);
AF_DCMotor leftFront(1);
AF_DCMotor leftBack(4);
Servo servoLook;                                  //Create an object to control the servo

byte trig = A0;                                    //Assign the ultrasonic sensor pins
byte echo = A1;
//int maxDist = 50;                               //Maximum sensing distance (Objects further than this distance are ignored)
//byte stopDist = 10;                               //Minimum distance from an object to stop in cm
//float timeOut = 2*(maxDist+10)/100/340*1000000;   //Maximum time to wait for a return signal
int motorSpeed = 50;
unsigned long pulseTime;                          //Create a variable to store the pulse travel time
int distance;                                     //Create a variable to store the calculated distance
int a=0;

void setup() 
{
  rightBack.setSpeed(motorSpeed);                 //Set the motors to the motor speed
  rightFront.setSpeed(motorSpeed);
  leftFront.setSpeed(motorSpeed);
  leftBack.setSpeed(motorSpeed);
  //rightBack.run(RELEASE);                         //Ensure all motors are stopped
  //rightFront.run(RELEASE);
  //leftFront.run(RELEASE);
  //leftBack.run(RELEASE);
  servoLook.attach(10);                           //Assign the servo pin
  pinMode(trig,OUTPUT);                           //Assign ultrasonic sensor pin modes
  pinMode(echo,INPUT);

  servoLook.write(90);
  Serial.begin(9600);
}

void loop() 
{
    distance = getDistance();
    delay(100); // SR04 CONTINUE DELAY WORKING PROPERLY
    //Serial.println(distance);
    
    rightBack.run(FORWARD);
    rightFront.run(FORWARD);
    leftFront.run(FORWARD);
    leftBack.run(FORWARD);

    
    if (distance < 25)
    {
      servoLook.write(0);
      Serial.println(distance);
      delay(500);

      if (distance < 25)
      {
        servoLook.write(180);
        delay(1000);
        servoLook.write(90);

        rightBack.run(BACKWARD);
        rightFront.run(BACKWARD);
        leftFront.run(BACKWARD);
        leftBack.run(BACKWARD);

        delay(6000);
        delay(6000);
        delay(6000);
        delay(6000);

        rightBack.run(RELEASE);
        rightFront.run(RELEASE);
        leftFront.run(RELEASE);
        leftBack.run(RELEASE);
      }

      //else if (distance > 50 && distance < 120)
      //{
        //servoLook.write(180);
      //}

      //a = 1;
      //delay(1000);
    }
    
    /*else if (distance < 10 && a == 1)
    {
      servoLook.write(0);
      Serial.println(distance);
      delay(500);

      if (distance < 25)
      {
        servoLook.write(90);
      }

      else if (distance > 50 && distance < 120)
      {
        //servoLook.write(180);
      }

      a = 0;
    }*/
    
    delay(200);
}

/*void moveForward()                                //Set all motors to run forward
{
  rightBack.run(FORWARD);
  rightFront.run(FORWARD);
  leftFront.run(FORWARD);
  leftBack.run(FORWARD);
}

void stopMove()                                   //Set all motors to stop
{
  rightBack.run(RELEASE);
  rightFront.run(RELEASE);
  leftFront.run(RELEASE);
  leftBack.run(RELEASE);
}

void turnLeft(int duration)                                 //Set motors to turn left for the specified duration then stop
{
  rightBack.setSpeed(motorSpeed);                 //Set the motors to the motor speed
  rightFront.setSpeed(motorSpeed);
  leftFront.setSpeed(motorSpeed);
  leftBack.setSpeed(motorSpeed);
  rightBack.run(FORWARD);
  rightFront.run(FORWARD);
  leftFront.run(BACKWARD);
  leftBack.run(BACKWARD);
  delay(duration);
  
}

void turnRight(int duration)                                //Set motors to turn right for the specified duration then stop
{
  rightBack.setSpeed(motorSpeed);                 //Set the motors to the motor speed
  rightFront.setSpeed(motorSpeed);
  leftFront.setSpeed(motorSpeed);
  leftBack.setSpeed(motorSpeed);
  rightBack.run(BACKWARD);
  rightFront.run(BACKWARD);
  leftFront.run(FORWARD);
  leftBack.run(FORWARD);
  delay(duration);
}*/

int getDistance()                                   //Measure the distance to an object
{
  
  digitalWrite(trig, LOW);                         //Generate a 10 microsecond pulse
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  pulseTime = pulseIn(echo, HIGH);         //Measure the time for the pulse to return
  distance = (pulseTime/2) / 30;    //Calculate the object distance based on the pulse time
  return distance;
}

int checkDirection()                                            //Check the left and right directions and decide which way to turn
{

}
