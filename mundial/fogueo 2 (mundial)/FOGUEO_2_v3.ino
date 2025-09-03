#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Servo.h>

int short1 = 1000;
int long1 = 2300;
int delayR = 700;
int delayL = 700;

Adafruit_MPU6050 mpu;
Servo servo;

int PHASE = 5;   // dirección
int ENABLE = 6;  // velocidad (PWM)

int ENC_A = 7;   // encoder canal A
int ENC_B = 8;



void setup(void) {
  Serial.begin(115200);
  while (!Serial)
    delay(10);

  if (!mpu.begin()) {
    Serial.println("Didnt found the sensor!");
    while (1) {
      delay(10);
    }
  }

  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
 
  servo.attach(3);
  servo.write(98);  

  pinMode(10, OUTPUT);

  delay(100);
}

void turnR(){

  servo.write(138);
  delay(delayR);
  servo.write(98);

}

void turnL(int delayL){

  servo.write(58);
  delay(delayL);
  servo.write(98);

}

void short2(){
  delay(short1); 
}

void long2(){
  delay(long1);
}

void turn_around(int delayL){
  turnL(delayL);
  turnL(delayL);
}

void led(){
  digitalWrite(10, HIGH);
}

int cont = 0;

void loop() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  // Velocidad angular eje Z
  float zaxis = gyro.gyro.z;
  Serial.print("Velocidad angular Z: ");
  Serial.print(zaxis);
  Serial.println(" °/s");

  int angle = (4 * zaxis) + 98;
  if(zaxis > 0.01){
    servo.write(angle);
  }
  Serial.print(angle);

   if(cont < 1){  
    // Turn on motor forward
    digitalWrite(ENABLE, LOW);
    analogWrite(PHASE, 250);
    //delay(2000);
    //digitalWrite(ENABLE, LOW);
    //analogWrite(PHASE, 250);
    //delay(2000);

    short2();
    //1 + 1/2 laps clockwise
    for(int i = 0; i < 5; i++){
      turnR();
      largo();
      delayR += 5;
    }
    turnR();
    delay(1600);
    analogWrite(ENABLE, 0);  
    analogWrite(PHASE, 0);
    delay(1500);
    digitalWrite(ENABLE, LOW);
    analogWrite(PHASE, 250);
    delay(100);
    turn_around(600);
    turnL(300);
    short2();
    turnL(500); 
    delay(2400);

    //1 + 1/2 laps counter clockwise

    for(int i = 0; i < 4; i++){
      turnL(delayL);
      long2();

    }
    led();

    // Stop motor
    analogWrite(ENABLE, 0);
    analogWrite(PHASE, 0);
    //Finish the test
    cont += 2;
  }

  delay(10);
}