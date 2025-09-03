/// Motor LEGO NXT con Arduino + DRV8871
// Control básico de giro + lectura de encoder

#include <Servo.h>

int corto1 = 1000;
int largo1 = 2300;
int delayR = 750;

Servo servo;

int PHASE = 5;   // dirección
int ENABLE = 6;  // velocidad (PWM)

int ENC_A = 7;   // encoder canal A
int ENC_B = 8;   // encoder canal B

volatile long encoderCount = 0;
int cont = 0;

void encoderISR() {
  int A = digitalRead(ENC_A);
  int B = digitalRead(ENC_B);
  if (A == B) {
    encoderCount++;  // un sentido
  } else {
    encoderCount--;  // otro sentido
  }
}

int delayL = 700;

void setup() {

  Serial.begin(115200);

  pinMode(PHASE, OUTPUT);
  pinMode(ENABLE, OUTPUT);

  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENC_A), encoderISR, CHANGE);
 
  servo.attach(3);
  servo.write(98);  

  pinMode(10, OUTPUT);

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

  if(cont < 1){  
    // Girar motor adelante
    digitalWrite(ENABLE, LOW);
    analogWrite(PHASE, 250);
    //delay(2000);
    //digitalWrite(ENABLE, LOW);
    //analogWrite(PHASE, 250);
    //delay(2000);

    corto();
    for(int i = 0; i < 4; i++){
      turnR();
      largo();
      delayR += 2;
    }
    turnR();
    corto();
    corto();
    turnR();
    delay(800);
    analogWrite(ENABLE, 0);  
    analogWrite(PHASE, 0);
    delay(1500);
    digitalWrite(ENABLE, LOW);
    analogWrite(PHASE, 250);
    delay(200);
    mediavuelta(600);
    turnL(300);
    corto();
    turnL(500); 
    delay(2400);

    for(int i = 0; i < 4; i++){
      turnL(delayL);
      largo();

    }
    turnL(delayL);
    delay(300);
    led();


    // Parar
    //analogWrite(ENABLE, 0);
    //delay(1000);

    // Girar motor atrás
    //digitalWrite(PHASE, LOW);
    //analogWrite(ENABLE, 255);
    //delay(2000);


    // Parar
    analogWrite(ENABLE, 0);
    analogWrite(PHASE, 0);
    // Mostrar cuántos ticks leyó el encoder
    //Serial.print("Encoder count: ");
    //Serial.println(encoderCount);
    cont += 2;
  }    
}

