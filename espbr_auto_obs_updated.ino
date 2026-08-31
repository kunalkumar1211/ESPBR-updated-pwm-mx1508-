#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

#define in1 16
#define in2 17
#define in3 18
#define in4 19
#define trig 23

const int freq = 250;
const int resolution = 10;

bool autoFlag = 0;

int speedRobot  = 700;

char cmnd = ' ' ;

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESPBR"); //Bluetooth device name
  Serial.println("ESPBR started, now you can pair it with bluetooth!");

   pinMode(in1,OUTPUT);
  pinMode(in2,OUTPUT);
  pinMode(in3,OUTPUT);
  pinMode(in4,OUTPUT);
  pinMode(trig,INPUT_PULLUP);

  ledcAttach(in1 , freq , resolution );
  ledcAttach(in2 , freq , resolution );
  ledcAttach(in3 , freq , resolution );
  ledcAttach(in4 , freq , resolution );

} 

void loop() {
   if (SerialBT.available()) {
    char latestCmd = cmnd;
    // Fast-forward through the buffer to grab the newest command
    while (SerialBT.available()) {
      latestCmd = (char)SerialBT.read();
    }
    cmnd = latestCmd; // Save the newest command
  }
  
  if(digitalRead(trig)==LOW) avoid();
  if( cmnd == 'U') forward();
  else if( cmnd == 'D') backward();
  else if( cmnd == 'L') left();
  else if( cmnd == 'R') right();
  else if( cmnd == 'S') stopRobot();
  else if( cmnd == 'X') autoMode();
  /*else if( cmnd == 'Y') specialTwo();
  else if( cmnd == 'Z') specialThree();*/
  else if( cmnd == 'a') speedRobot = 400;
  else if( cmnd == 'b') speedRobot = 460;
  else if( cmnd == 'c') speedRobot = 520;
  else if( cmnd == 'd') speedRobot = 580;
  else if( cmnd == 'e') speedRobot = 640;
  else if( cmnd == 'f') speedRobot = 700;
  else if( cmnd == 'g') speedRobot = 760;
  else if( cmnd == 'h') speedRobot = 820;
  else if( cmnd == 'i') speedRobot = 880;
  else if( cmnd == 'j') speedRobot = 940;
  else if( cmnd == 'k') speedRobot = 1023;
  else if(autoFlag==1) forward();
  else stopRobot();
  cmnd = ' ';
  delay(75);
}

void avoid()
{
    backward();
    delay(750);
    left();
    delay(750);
    stopRobot();
}

void autoMode()
{ if(autoFlag==0) autoFlag=1;
  else autoFlag=0;

 if(autoFlag==1) forward();

  }

void backward()
{
  ledcWrite(in1 , speedRobot);
  ledcWrite(in2 , 0);
  
  ledcWrite(in3 , speedRobot);
  ledcWrite(in4 , 0);
  Serial.println("Forward");

}

void forward()
{
  ledcWrite(in1 , 0);
  ledcWrite(in2 , speedRobot);
  
  ledcWrite(in3 , 0);
  ledcWrite(in4 , speedRobot);
  Serial.println("Backward");

}

void right()
{  ledcWrite(in1 , 0);
  ledcWrite(in2 , speedRobot);

  ledcWrite(in3 , speedRobot);
  ledcWrite(in4 , 0);

  Serial.println("Left");
  
}

void left()
{ ledcWrite(in1 , speedRobot);
  ledcWrite(in2, 0);

  ledcWrite(in3 , 0);
  ledcWrite(in4 , speedRobot);

  Serial.println("Right");
}

void stopRobot()
{ ledcWrite(in1 , LOW);
  ledcWrite(in2 , LOW);
  
  ledcWrite(in3 , LOW);
  ledcWrite(in4 , LOW);

  Serial.println("Stopped");
}
