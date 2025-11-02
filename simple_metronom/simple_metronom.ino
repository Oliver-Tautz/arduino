/*
  Blink

  Turns an LED on for one second, then off for one second, repeatedly.

  Most Arduinos have an on-board LED you can control. On the UNO, MEGA and ZERO
  it is attached to digital pin 13, on MKR1000 on pin 6. LED_BUILTIN is set to
  the correct LED pin independent of which board is used.
  If you want to know what pin the on-board LED is connected to on your Arduino
  model, check the Technical Specs of your board at:
  https://www.arduino.cc/en/Main/Products

  modified 8 May 2014
  by Scott Fitzgerald
  modified 2 Sep 2016
  by Arturo Guadalupi
  modified 8 Sep 2016
  by Colby Newman

  This example code is in the public domain.

  https://www.arduino.cc/en/Tutorial/BuiltInExamples/Blink
*/

#define VERBOSE 1
int led;
int speaker;
// the setup function runs once when you press reset or power the board

#define VERB_PRINT(x)  {\
        if (VERBOSE) {\
          Serial.print(x); \
        }\
}


void metronom(int bpm,int led,int speaker) {  

  double s = bpm/60.0;

    VERB_PRINT("BPM= ");    
    VERB_PRINT(bpm);
    VERB_PRINT("\n");  
    VERB_PRINT("s=");    
    VERB_PRINT(s);
    VERB_PRINT("\n"); 
  
  digitalWrite(led, HIGH);   // turn the LED on (HIGH is the voltage level)
  digitalWrite(speaker, HIGH);
  delay(1000/s);                       // wait for a second
  digitalWrite(led, LOW);    // turn the LED off by making the voltage LOW
  digitalWrite(speaker, LOW);
  delay(1000/s);                       // wait for a second
}

void setup() {
  Serial.begin(9600);
  
  // initialize digital pin LED_BUILTIN as an output.
  led = 7;
  speaker = 6;
  pinMode(led, OUTPUT);
  pinMode(speaker, OUTPUT);
}

// the loop function runs over and over again forever
void loop() {



  for (int i = 0 ; i< 8; i++){
  metronom(600,led,speaker);
  metronom(200,led,speaker);
  metronom(300,led,speaker);}

  for (int i = 0 ; i< 8; i++){
  metronom(400,led,speaker);
  metronom(300,led,speaker);
  metronom(400,led,speaker);}
  

}
