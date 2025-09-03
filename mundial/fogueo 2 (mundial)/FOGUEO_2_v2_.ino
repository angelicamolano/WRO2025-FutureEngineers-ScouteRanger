#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Servo.h>

int corto1 = 1000;
int largo1 = 2300;
int delayR = 750;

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
    Serial.println("No se encontró el MPU6050, revisa conexiones!");
    while (1) {
      delay(10);
    }
  }

  // Configuramos sensibilidad del giroscopio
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

void corto(){
  delay(corto1); 
}

void largo(){
  delay(largo1);
}

void mediavuelta(int delayL){
  turnL(delayL);
  turnL(delayL);
}

void led(){
  digitalWrite(10, HIGH);
}

void loop() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  // Velocidad angular eje Z
  float zaxis = gyro.gyro.z;
  Serial.print("Velocidad angular Z: ");
  Serial.print(zaxis);
  Serial.println(" °/s");

  digitalWrite(ENABLE, LOW);
  analogWrite(PHASE, 250);

  int angle = (4 * zaxis) + 98;
  if(zaxis > 0.01){
    servo.write(angle);
  }
  Serial.print(angle);

  delay(100);
}
