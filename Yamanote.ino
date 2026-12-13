#include "mp3tf16p.h"

#define PB 4
MP3Player mp3(10,11);
int vol = 25;
unsigned long prevTime = 0;
int lastPbState = 1;
int currentPbState;

typedef enum {ONE=1,TWO,THREE,FOUR} jingle;

jingle CURRENT_JINGLE = ONE;

void setup() {
  
  pinMode(PB, INPUT_PULLUP);
  Serial.begin(9600);
  mp3.initialize(); 
  Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currentTime = millis();
  currentPbState = digitalRead(PB);
  if(currentPbState == LOW && lastPbState == HIGH)
  {
    
    //if(currentTime - prevTime >= 30)
   // {
      prevTime = currentTime;
    
        switch(CURRENT_JINGLE){
        case ONE:
          mp3.playTrackNumber(1,vol);
          CURRENT_JINGLE = TWO;
          //play the first jingle
          //
          break;
        case TWO:
        mp3.playTrackNumber(2,vol);
          CURRENT_JINGLE = THREE;
          //play second jingle
          break;

        case THREE:
        mp3.playTrackNumber(3,vol);
          CURRENT_JINGLE = FOUR;
          //play third jingle
          break;

        case FOUR:
          mp3.playTrackNumber(4,vol);
          CURRENT_JINGLE = ONE;
          //play final jingle
          break;

        default:
          break;
        }
    
  //}
    
  }
 
  lastPbState = currentPbState;
  Serial.println(CURRENT_JINGLE);
  

}

