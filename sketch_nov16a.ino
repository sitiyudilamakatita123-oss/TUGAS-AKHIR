#include <AccelStepper.h>

// Pin stepper ULN2003
#define motorPin1 8
#define motorPin2 9
#define motorPin3 10
#define motorPin4 11
#define MotorInterfaceType 8

// Sensor
int data_air = A6;      // sensor hujan
int cahaya = A2;        // sensor LDR

AccelStepper stepper = AccelStepper(MotorInterfaceType, motorPin1, motorPin3, motorPin2, motorPin4);

// Threshold kalibrasi
const int ambangCahaya = 500; // makin kecil makin terang
const int ambangHujan  = 700; // makin kecil makin basah (atur sesuai hasil sensor)

void setup() {
  Serial.begin(9600);
  stepper.setMaxSpeed(600);
  stepper.setAcceleration(300);
}

void loop() {
  int dataLdr = analogRead(cahaya);
  int dataHujan = analogRead(data_air);

  Serial.print("Cahaya: ");
  Serial.print(dataLdr);
  Serial.print(" | Hujan: ");
  Serial.println(dataHujan);

  // Jika terang DAN tidak hujan -> buka jemuran
  if ((dataLdr < ambangCahaya) && (dataHujan > ambangHujan)) {
    Serial.println(">>> Jemuran terbuka");
    stepper.moveTo(1000);       // posisi terbuka
    stepper.runToPosition();
  } 
  // Jika gelap ATAU hujan -> tutup jemuran
  else if ((dataLdr >= ambangCahaya) || (dataHujan <= ambangHujan)) {
    Serial.println(">>> Jemuran tertutup");
    stepper.moveTo(0);          // posisi tertutup
    stepper.runToPosition();
  }

  delay(500); // jeda agar pembacaan sensor stabil
}