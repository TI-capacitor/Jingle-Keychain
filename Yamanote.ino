
#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

#define PB 4

SoftwareSerial mySoftwareSerial(10,11);
DFRobotDFPlayerMini player;

int vol = 25;

unsigned long prevTime = 0;
int lastPbState = 1;
int currentPbState;

typedef enum {ONE=1,TWO,THREE,FOUR,FIVE,SIX, SEVEN} jingle;

jingle CURRENT_JINGLE = ONE;

void setup() {
  // put your setup code here, to run once:
  pinMode(PB, INPUT_PULLUP);

  Serial.begin(9600);
  mySoftwareSerial.begin(9600);

  Serial.println("Initializing DFPlayer...");

  if (!player.begin(mySoftwareSerial)) {
    Serial.println("Unable to begin DFPlayer!");
    while(true);
  }

  player.volume(vol);

  Serial.println("DFPlayer online.");
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned long currentTime = millis();
  currentPbState = digitalRead(PB);

  if(currentPbState == LOW && lastPbState == HIGH)
  {

    if(currentTime - prevTime >= 30)
    {
      prevTime = currentTime;

      switch(CURRENT_JINGLE){
      case ONE:
        player.play(1);
        CURRENT_JINGLE = TWO;
        //play the first jingle
        //
        break;

      case TWO:
        player.play(2);
        CURRENT_JINGLE = THREE;
        //play second jingle
        break;

      case THREE:
        player.play(3);
        CURRENT_JINGLE = FOUR;
        //play third jingle
        break;

      case FOUR:
        player.play(4);
        CURRENT_JINGLE = FIVE;
        //play final jingle
        break;

      case FIVE:
        player.play(5);
        CURRENT_JINGLE = SIX;
        //play final jingle
        break;
      case SIX:
        player.play(6);
        CURRENT_JINGLE = SEVEN;
        //play final jingle
        break;

      case SEVEN:
        player.play(7);
        CURRENT_JINGLE = ONE;
        //play final jingle
        break;

      default:
        break;
      }

    }

  }

  lastPbState = currentPbState;

  Serial.println(CURRENT_JINGLE);
}
