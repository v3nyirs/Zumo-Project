/*
    ------ TO DO -------

    1. Differ between right and left spirals so it isnt repetitive      ===== Lowk Done
    2. Add Acelometer for seeing if not in Stalemate
    3, ReCalibrate everything 
    4. idfk i guess make it better
    5. make it wiggle so not in straight line                           ===== in working (calibration)
    6. Maybe more infrared range so not 0 - 6 but 0 - 10?               ===== I think done??
    7. Make it circle around opp instead of its own orbit
    8. idfk for now
    9. LineSensors??? idk i didnt ask about them


    ----- CURRENT PROBLEM -----
    gdy robot jest blisko srodka spirali, jego srodkowy slizg jest ogromny i obraca go prawie o 180 stopni gdzie
    jego odsrodkowy slizg jest slaby

    ----- SOLUTION -----
    trzeba zrobic algorytm ktory skraca wiggleVal przy wysokim turnOffset i zwieksza negatywne wiggleVal przy wysokim turnOffset
    w teorii to powinno zadzialac, wiec wczesniejsza hipoteza ze to sama wina kalibracji jest obalona
*/


#include <Wire.h>
#include <Zumo32U4.h>

Zumo32U4ButtonA buttonA;
Zumo32U4Motors motors;
Zumo32U4ProximitySensors proxSensors;

const int16_t maxSpeed = 400;
const int16_t cruiseSpeed = 230;
const int16_t slowSpeed = 140;

int8_t state = 0;

int8_t frontLeft = 0;
int8_t frontRight = 0;
int8_t sideLeft = 0;
int8_t sideRight = 0;
int8_t baseFL = 0;  // Martwa Strefa bo mi w pokoju nie dziala
int8_t baseFR = 0;  // Martwa Strefa bo mi w pokoju nie dziala

bool leftOrRight = 0;  // 0 = prawo | 1 = lewo

const int8_t movDeg[32] = {         // kroki do slizgu   ---- czym wieksze liczby tym wieksze kroki, jak wiecej liczb to plynniej
    0, 2, 4, 6, 8, 10, 12, 14,
    16, 14, 12, 10, 8, 6, 4, 2,
    0, -4, -8, -12, -16, -20, -24, -28,
    -32, -28, -24, -20, -16, -12, -8, -4
};
int8_t stepID = 0;

void setup() {

  proxSensors.initThreeSensors();

  int16_t levels[10] = { 4, 10, 20, 35, 50, 70, 90, 105, 115, 125 };
  proxSensors.setBrightnessLevels(levels, 10);

  buttonA.waitForButton();

  proxSensors.read();
  baseFL = proxSensors.countsFrontWithLeftLeds();
  baseFR = proxSensors.countsFrontWithRightLeds();
}

void loop() {

  proxSensors.read();

  frontLeft = proxSensors.countsFrontWithLeftLeds();
  frontRight = proxSensors.countsFrontWithRightLeds();
  sideLeft = proxSensors.countsLeftWithLeftLeds();
  sideRight = proxSensors.countsRightWithRightLeds();

  switch (state) {
    case 0:
      {
        lookFor();
      }
      break;
    case 1:
      {
        slither();
      }
      break;
    case 2:
      {
        bite();
      }
      break;
    case 3:
      {
      }
      break;
  }
}

// -- skonczone  (chyba)
void lookFor() {

  unsigned long currentTime = millis();
  int16_t val = max(frontLeft - baseFL, frontRight - baseFR);
  static unsigned long timer = 0;
  const unsigned long interval = 2000;
  const unsigned long bored = 5000;
  const unsigned long moveTime[3] = { 600, 1000, 1400 };
  static int8_t moveId = 0;
  static int8_t direction = 1;
  static bool scanActive = false;
  static bool movingForward = false;
  static unsigned long moveTimer = 0;
  static unsigned long scanStart = 0;

  if (val >= 4) {
    scanActive = false;
    if (sideLeft > sideRight && sideRight == 0) {
      leftOrRight = 1;
    } else if (sideRight > sideLeft && sideLeft == 0) {
      leftOrRight = 0;
    }
    state = 1;
    return;
  }

  if (movingForward) {
    motors.setSpeeds(cruiseSpeed, cruiseSpeed);
    if (currentTime - moveTimer >= moveTime[moveId]) {
      movingForward = false;
      timer = currentTime;
      scanStart = currentTime;
      moveId++;
      if (moveId >= 3) moveId = 0;
    }
    return;
  }

  if (!scanActive) {
    timer = currentTime;
    scanStart = currentTime;
    scanActive = true;
  }

  unsigned long turnAround = currentTime - timer;
  unsigned long idfkWhatToCallIT = currentTime - scanStart;

  if (idfkWhatToCallIT >= bored) {
    movingForward = true;
    moveTimer = currentTime;
    return;
  } else if (turnAround >= interval) {
    timer = currentTime;
    direction = -direction;
  }

  if (direction == 1) {
    motors.setSpeeds(-slowSpeed, slowSpeed);
  } else {
    motors.setSpeeds(slowSpeed, -slowSpeed);
  }
}

// -- Robienie Tego (Nie mam pojecia co robie ale chyba jako tako dziala)
void slither() {
  unsigned long currentTime = millis();
  static unsigned long timer = 0;
  static int16_t turnOffset = 40;       // <---- TO JEST DO KALIBRACJI ( wiecej = mniejsze kolo / mniejszy = wieksze kolo)
  const unsigned long interval = 3500;  // <---- TO TEZ DO KALIBRACJI  ( czym wieksze tym dluzszej do srodka)
  const int8_t howFar = 5 ;             // <----  DO KALIBRACJI        ( czym wieksze tym wiekszy skret do srodka)
  const int16_t maxOffset = 110;        // <---- Maksymalny obwod      ( czym wieksze tym coraz mniejszy)
  const unsigned long wiggle = 25;      // <---- co ile jest slizg (czym wieksze tym dluzsze kroki )
  static unsigned long wiggleTimer = 0;
  static bool active = false;
  static unsigned long lostTimer = 0;
  const unsigned long bored = 6000;
<<<<<<< HEAD
  const int8_t wigglePerc = 20;         // <---- TO JEST DO KALIBRACJI ( dzielnik (czym mniejsze tym bardziej agresywny slither))
=======
  const int8_t wigglePerc = 24;         // <---- TO JEST DO KALIBRACJI ( dzielnik (czym mniejsze tym bardziej agresywny slither))
>>>>>>> 54c44a1 (Algorithm Redesign and Func seperation)

  int8_t mySide = leftOrRight ? sideRight : sideLeft;
  int8_t opSide = leftOrRight ? sideLeft : sideRight;

  if (mySide >= 9) {
    active = false;
    state = 2;
    return;
  }
/*
  if (opSide >= 7) {
    leftOrRight = !leftOrRight;
    active = false;
    turnOffset = 60;
    timer = currentTime;
    return;
  }
*/

  // boredAlgorithm(mySide , lostTimer, currentTime, active, state, bored);

  if (!active) {
    timer = currentTime;
    turnOffset = 60;
    active = true;
  }

  if(currentTime - wiggleTimer >= wiggle){
    wiggleTimer = currentTime;
    stepID++;
    if(stepID >= 32) stepID = 0;
  }

  unsigned long closingTime = currentTime - timer;

  closing(closingTime , turnOffset , maxOffset , howFar, interval, timer, currentTime);

  int16_t wiggleVal = wiggleAlgorithm(wigglePerc , turnOffset, maxOffset);

  int16_t totalOffset = turnOffset + wiggleVal;

  int16_t leftM, rightM;

  if (leftOrRight) {
    leftM = cruiseSpeed + totalOffset;
    rightM = cruiseSpeed - totalOffset;
  } else {
    leftM = cruiseSpeed - totalOffset;
    rightM = cruiseSpeed + totalOffset;
  }

  motors.setSpeeds(leftM, rightM);
}

<<<<<<< HEAD
=======
void boredAlgorithm(int8_t mySide , unsigned long lostTimer, unsigned long currentTime, bool active, int8_t state, unsigned long bored){
  if (mySide == 0) {
    if (lostTimer == 0) lostTimer = currentTime;
    if (currentTime - lostTimer >= bored) {
      active = false;
      lostTimer = 0;
      state = 0;
      return;
    }
  } else {
    lostTimer = 0;
  }
}

>>>>>>> 54c44a1 (Algorithm Redesign and Func seperation)
void closing(unsigned long closingTime, int16_t &turnOffset, int16_t maxOffset, int8_t howFar, unsigned long interval, unsigned long &timer, unsigned long currentTime) {  
 
  if (closingTime >= interval) {
    if (turnOffset < maxOffset) {
      turnOffset += howFar;
      if (turnOffset > maxOffset) turnOffset = maxOffset;
    }
    if (turnOffset > maxSpeed) {
      turnOffset = maxSpeed;
    }
    timer = currentTime;
  }
}

<<<<<<< HEAD
void wiggleAlgorithm(int16_t wigglePerc , int16_t turnOffset , int16_t maxOffset){

  int16_t wiggleVal = (movDeg[stepID] * turnOffset) / wigglePerc;
  
  if(wiggleVal > 0){
    wiggleVal = ((movDeg[stepID] - 6 ) * turnOffset) / wigglePerc;
    if(turnOffset > maxOffset - 50){ 
      wiggleVal = ((movDeg[stepID] - 12 ) * turnOffset) / wigglePerc + 15;
      ledGreen(true);
    }
    else if(turnOffset > maxOffset - 20){
      wiggleVal = ((movDeg[stepID] - 14 ) * turnOffset) / wigglePerc + 20;
      ledRed(true);
    }
    else if(turnOffset == maxOffset - 10) {
      wiggleVal = 5;
      ledYellow(true);
    }8
    else {
      wiggleVal = 0;
    }
  }else{
    wiggleVal = ((movDeg[stepID] - 6 ) * turnOffset) / wigglePerc;
    if(turnOffset == maxOffset - 10) wiggleVal = -10;
    ledGreen(false);
    ledRed(false);
    ledYellow(false);
  }
=======
int16_t wiggleAlgorithm(int16_t wigglePerc , int16_t &turnOffset , int16_t maxOffset){

  int16_t amplitude = maxOffset - turnOffset;
  if(amplitude < 20) amplitude = 20;

  int16_t wiggleVal = (movDeg[stepID] * amplitude) / wigglePerc;
  return wiggleVal;
>>>>>>> 54c44a1 (Algorithm Redesign and Func seperation)
}

void bite() {
  unsigned long currentTime = millis();
  static unsigned long timer = 0;
  static int8_t phase = 0;
  const unsigned long aimTime = 240;   // <---- Czas do wycelowania   ---- DO KALIBRACJI
  const unsigned long biteTime = 600;  // <---- Czas do Uderzenia     ---- DO KALIBRACJI
  const unsigned long backTime = 750;  // <---- Czas do wycofania sie ---- DO KALIBRACJI
  const int16_t difference = 50;

  if (timer == 0) timer = currentTime;

  unsigned long tsIDFKtimer = currentTime - timer;

  if (leftOrRight) {
    if (phase == 0) {
      motors.setSpeeds(cruiseSpeed, -cruiseSpeed);
      if (tsIDFKtimer >= aimTime) {
        phase = 1;
        timer = currentTime;
      }
    } else if (phase == 1) {
      motors.setSpeeds(maxSpeed, cruiseSpeed + difference);
      if (tsIDFKtimer >= biteTime) {
        phase = 2;
        timer = currentTime;
      }
    } else if (phase == 2) {
      motors.setSpeeds(-cruiseSpeed - difference, -cruiseSpeed + difference);
      if (tsIDFKtimer >= backTime) {
        phase = 0;
        timer = 0;
        state = 1;
      }
    }
  } else {  // to samo ale zamiast w zegar to odwrotnie
    if (phase == 0) {
      motors.setSpeeds(-cruiseSpeed, cruiseSpeed);
      if (tsIDFKtimer >= aimTime) {
        phase = 1;
        timer = currentTime;
      }
    } else if (phase == 1) {
      motors.setSpeeds(cruiseSpeed + difference, maxSpeed);
      if (tsIDFKtimer >= biteTime) {
        phase = 2;
        timer = currentTime;
      }
    } else if (phase == 2) {
      motors.setSpeeds(-cruiseSpeed + difference, -cruiseSpeed - difference);
      if (tsIDFKtimer >= backTime) {
        phase = 0;
        timer = 0;
        state = 1;
      }
    }
  }
}
