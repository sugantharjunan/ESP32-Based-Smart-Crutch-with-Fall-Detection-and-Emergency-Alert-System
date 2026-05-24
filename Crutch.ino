#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <HardwareSerial.h>

/* Pins */
#define TRIG 27
#define ECHO 26
#define MOTOR 25

#define FSR 34
#define BUTTON 32

/* GSM */
HardwareSerial sim800(1);

/* ADXL345 */
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(123);

/* Variables */
float oldX=0, oldY=0, oldZ=0;
unsigned long fallStart=0;
bool fallDetected=false;

void setup()
{
Serial.begin(115200);

pinMode(TRIG,OUTPUT);
pinMode(ECHO,INPUT);
pinMode(MOTOR,OUTPUT);

pinMode(BUTTON,INPUT_PULLUP);

sim800.begin(9600, SERIAL_8N1, 16, 17);

Wire.begin();

if(!accel.begin())
{
Serial.println("ADXL345 not detected");
while(1);
}

Serial.println("System Ready");
delay(3000);
}

void loop()
{

/* ---------------- Ultrasonic ---------------- */

long duration;
float distance;

digitalWrite(TRIG,LOW);
delayMicroseconds(2);

digitalWrite(TRIG,HIGH);
delayMicroseconds(10);
digitalWrite(TRIG,LOW);

duration = pulseIn(ECHO,HIGH);

distance = duration * 0.034 / 2;

Serial.print("Distance: ");
Serial.print(distance);
Serial.println(" cm");

if(distance<=25 && distance>0)
{
Serial.println("Obstacle detected -> Motor ON");
digitalWrite(MOTOR,HIGH);
delay(3000);
digitalWrite(MOTOR,LOW);
Serial.println("Motor OFF");
}

/* ---------------- ADXL345 ---------------- */

sensors_event_t event;
accel.getEvent(&event);

float x=event.acceleration.x;
float y=event.acceleration.y;
float z=event.acceleration.z;

//float change = abs(x-oldX)+abs(y-oldY)+abs(z-oldZ);

Serial.print("X: ");
Serial.print(x);

Serial.print("  Y: ");
Serial.print(y);

Serial.print("  Z: ");
Serial.print(z);

//Serial.print("  Change: ");
//Serial.println(change);

/* Fall detection */

if(x<3 || y>-6.30 || z<5.45)
{
Serial.println("normal");


}
// falling right side
if(x>10.90 || y<-1.65 || z<-0.75)
{

Serial.println("\nright");

if(!fallDetected)
{
fallStart=millis();
fallDetected=true;
}
}
// falling left side
if(x>10.90 || y<-1.65 || z<-0.75)
{
Serial.println("\left");

if(!fallDetected)
{
fallStart=millis();
fallDetected=true;
}
}

if(fallDetected)
{
if(millis()-fallStart>3000)
{
digitalWrite(MOTOR,HIGH);
Serial.println("Fall confirmed -> Sending SMS");

sendSMS("Fall detected - need help");
digitalWrite(MOTOR,LOW);
fallDetected=false;
}
}

/*if(change<5)
{
fallDetected=false;
}

oldX=x;
oldY=y;
oldZ=z;*/

/* ---------------- FSR ---------------- */

int fsrValue = analogRead(FSR);

Serial.print("FSR Value: ");
Serial.println(fsrValue);

if(fsrValue>3500)   // adjust after testing
{
Serial.println("High pressure detected");

digitalWrite(MOTOR,HIGH);

sendSMS("High pressure detected on crutch");

delay(3000);

digitalWrite(MOTOR,LOW);
}

/* ---------------- Button ---------------- */

int buttonState = digitalRead(BUTTON);

Serial.print("Button: ");
Serial.println(buttonState);

if(buttonState==LOW)
{
Serial.println("Emergency button pressed");

sendSMS("Emergency Help Needed");

delay(5000);
}

Serial.println("------------------------");

delay(300);
}

/* ---------------- SMS Function ---------------- */

void sendSMS(String message)
{
Serial.println("Sending SMS...");

sim800.println("AT");
delay(1000);

sim800.println("AT+CMGF=1");
delay(1000);

sim800.println("AT+CMGS=\"+918072773399\"");
delay(1000);

sim800.print(message);

delay(500);

sim800.write(26);

delay(5000);

Serial.println("SMS Sent");
}