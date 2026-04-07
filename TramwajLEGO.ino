const int pwmPin = 5;
const int dirPin = 6;
const int stationButtonPin = 0;
const int endOfLineButtonPin = 1;
const int ledPin = 13;

const int delayTime = 20;
const double speedStep = 0.01;

int stationButtonState = 0;
int endOfLineButtonState = 0;

int directionFwd = true;
double currentSpeed = 0;


enum Mode {
  RUN = 0,
  STATION = 1,
  END_OF_LINE = 2,
  SKIP_NEXT_TRIGGER
};

enum Direction {
  FORWARD = true,
  BACKWARD = false
};

Mode mode = RUN;
Direction direction = FORWARD;

void blink() {
  digitalWrite(ledPin, LOW);
  delay(100);
  digitalWrite(ledPin, HIGH);
  delay(100);
};

/*
  Returns new speed
*/
double setSpeed(double v) {
  if (v < 0) {
    analogWrite(pwmPin, 0);
    return 0;
  }
  if (v >= 1) {
    analogWrite(pwmPin, 255);
    return 0.99;
  }
  analogWrite(pwmPin, v * 255);
  return v;
}

/*
  Increases speed by speedStep and updates currentSpeed value
*/
void increaseSpeed() {
  currentSpeed = setSpeed(currentSpeed + speedStep);
}

/*
  Decreases speed by speedStep and updates currentSpeed value
*/
void decreaseSpeed() {
  currentSpeed = setSpeed(currentSpeed - speedStep);
}

void adjustSpeed() {
  switch (mode) {
    case SKIP_NEXT_TRIGGER:
    case RUN:
      increaseSpeed();
      break;
    case END_OF_LINE:
    case STATION:
    default:
      decreaseSpeed();
      break;
  }
}

void start() {
  for (int i = 0; i < currentSpeed * 100; i++) {
    setSpeed(i * 0.01);
    delay(delayTime);
  }
}

void stop() {
  while (currentSpeed > 0) {
    setSpeed(currentSpeed - 0.01);
    delay(delayTime);
  }
  // for (int i = 100; i >= 0; i--) {
  //   setSpeed(i * 0.01);
  //   delay(delayTime);
  // }
}

void changeDirection() {
  stop();
  if (direction == FORWARD) {
    direction = BACKWARD;
    digitalWrite(dirPin, HIGH);
  } else {
    direction = FORWARD;
    digitalWrite(dirPin, LOW);
  }
}

void debounce() {
  delay(delayTime);
}

void handleStationTrigger() {
  blink();

  switch (mode) {
    case RUN:
      mode = STATION;
      break;
    case SKIP_NEXT_TRIGGER:
      mode = RUN;
      break;
    default:
      break;
  }

  // if (mode == STATION) {
  //   mode = RUN;
  // } else {
  //   mode = STATION;
  // }

  // start();
}

void handleEndOfLineTrigger() {
  blink();
  blink();

  switch (mode) {
    case RUN:
      mode = END_OF_LINE;
      break;
    case SKIP_NEXT_TRIGGER:
      mode = RUN;
      break;
    default:
      break;
  }

  // if (mode == END_OF_LINE) {
  //   mode = RUN;
  // } else {
  //   mode = END_OF_LINE;
  //   changeDirection();
  // }

  // stop();
}

void handleStop() {
  switch
    (mode) {
      case STATION:
        delay(500);
        mode = SKIP_NEXT_TRIGGER;
        break;
      case END_OF_LINE:
        delay(1000);
        changeDirection();
        mode = SKIP_NEXT_TRIGGER;
        break;
      default:
        break;
    }
}

void test() {
  digitalWrite(dirPin, LOW);
  start();
  delay(6000);
  stop();
  delay(3000);
  digitalWrite(dirPin, HIGH);
  start();
  delay(6000);
  stop();
  delay(3000);
}

void log() {
  Serial.print("mode: ");
  Serial.print(mode);
  Serial.print("; direction: ");
  Serial.print(direction);
  Serial.print("; currentSpeed: ");
  Serial.println(currentSpeed);
}

void setup() {
  pinMode(pwmPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  pinMode(stationButtonPin, INPUT);
  pinMode(endOfLineButtonPin, INPUT);
}

void loop() {
  // log();

  stationButtonState = digitalRead(stationButtonPin);
  endOfLineButtonState = digitalRead(endOfLineButtonPin);

  if (stationButtonState == HIGH) {
    handleEndOfLineTrigger();
  }

  if (endOfLineButtonState == HIGH) {
    handleStationTrigger();
  }

  adjustSpeed();

  if (currentSpeed <= 0) {
    handleStop();
  }

  debounce();
}
