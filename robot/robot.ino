#include <Arduino.h>
#include <HardwareSerial.h>
#include <avr/interrupt.h>
#include <string.h>
extern HardwareSerial Serial;

#define CYCLE 5000       // Ciclo de 20ms
#define AV_FULL_IZD 450  // 1.8ms --> Adelante a full
#define AV_FULL_DER 450  // 1.8ms --> Adelante a full

#define Izq_UP 450
#define Der_UP 300

#define Izq_DOWN 300
#define Der_DOWN 450


#define Stop 0

void setup() {
  Serial.begin(9600);
  Serial3.begin(9600);
  delay(5000);
  Serial1.print("+++");  // ponemos XBee en modo comando
  delay(1600);

  Serial3.print("ATID0404,");
  Serial3.print("SH,");
  Serial3.print("SL,");
  Serial3.print("DH0013A200,");
  Serial3.print("DL408D408F,");
  Serial3.println("CN");  //Salimos del modo comando
  delay(2000);
  pinMode(16, OUTPUT);  //motor 1
  pinMode(7, OUTPUT);   //motor 1
  cli();                //Inab. Interr

  // Timer 3. Rueda IZDA

  TCCR3A = 0;  //Reset TCCR3A. WGM31=WGM30=0
  TCCR3B = 0;  //Reset TCCR3B. WGM32=0
  TCNT3 = 0;   //Timer/Counter Register

  OCR3A = AV_FULL_IZD;  //Output A Compare Register
  OCR3B = CYCLE;        //Output B Compare Register.

  // Clk/64 (Prescaling 3). CS31 = CS30 = 1
  TCCR3B |= (1 << CS31) | (1 << CS30);

  //Timer3 Interr. Mask Reg. Enable compare A&B
  //Match interrupt (OCR3A&OCR3B). OCIE3A=OCR3B=1
  TIMSK3 |= (1 << OCIE3A) | (1 << OCIE3B);


  // Timer 4. Rueda PP

  TCCR4A = 0;  //Reset TCCR3A. WGM31=WGM30=0
  TCCR4B = 0;  //Reset TCCR3B. WGM32=0
  TCNT4 = 0;   //Timer/Counter Register

  OCR4A = AV_FULL_DER;  //Output A Compare Register
  OCR4B = CYCLE;        //Output B Compare Register.

  // Clk/64 (Prescaling 3). CS31 = CS30 = 1
  TCCR4B |= (1 << CS41) | (1 << CS40);

  //Timer3 Interr. Mask Reg. Enable compare A&B
  //Match interrupt (OCR3A&OCR3B). OCIE3A=OCR3B=1
  TIMSK4 |= (1 << OCIE4A) | (1 << OCIE4B);

  sei();  //Hab interrupts.
}

ISR(TIMER3_COMPA_vect) {  //Rutina de atenciÃ³n a la
  digitalWrite(16, LOW);  //interrupciÃ³n. Timer3 A
}
ISR(TIMER3_COMPB_vect) {   //Rutina de atenciÃ³n a la
  digitalWrite(16, HIGH);  //interrupciÃ³n. Timer3 B
  TCNT3 = 0;
}
ISR(TIMER4_COMPA_vect) {  //Rutina de atenciÃ³n a la
  digitalWrite(7, LOW);   //interrupciÃ³n. Timer3 A
}
ISR(TIMER4_COMPB_vect) {  //Rutina de atenciÃ³n a la
  digitalWrite(7, HIGH);  //interrupciÃ³n. Timer3 B
  TCNT4 = 0;
}

void loop() {
  char c;
  while (Serial.available() > 0) {
    c = Serial.read();
    Serial3.print(c, 0);
  }
  while (Serial3.available() > 0) {
    c = Serial3.read();
    Serial.print(c, 0);
    if (c == 'x'){
      OCR4A = Der_DOWN; 
      OCR3A = Izq_DOWN;
    }
    if (c == 'w'){
      OCR4A = Der_UP; 
      OCR3A = Izq_UP;
    }
    if (c == 'a'){
      OCR4A = Der_UP; 
      OCR3A = Stop;
    }
    if (c == 's'){
      OCR4A = Stop; 
      OCR3A = Stop;
    }
    if (c == 'd'){
      OCR4A = Stop; 
      OCR3A = Izq_UP;
    }
    if (c == 'o'){
      OCR4A = Der_DOWN + 70; 
      OCR3A = Izq_DOWN + 70;
    }
    if (c == 'p'){
      OCR4A = Der_UP - 70; 
      OCR3A = Izq_UP - 70;
    }
  }


}