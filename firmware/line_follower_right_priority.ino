/*
  Adaptive 5-Sensor PID Line Follower - RIGHT PRIORITY
  Arduino Uno + L298N
  S1 far left=A4, S2 left=A3, S3 centre=A2, S4 right=A1, S5 far right=A0.
  Black line on white background.

  IMPORTANT: This sketch uses analogRead() and analog thresholds.
  D0-only sensor modules require a digitalRead() implementation.
*/
const int ENA=5, IN1=7, IN2=8, ENB=6, IN3=9, IN4=10;
const int sensorPins[5]={A4,A3,A2,A1,A0};
const bool BLACK_IS_HIGH=true;
const int BLACK_THRESHOLD=570, WHITE_THRESHOLD=500;
const float SENSOR_SPACING_MM=12.0;
const float sensorPositions[5]={-24.0,-12.0,0.0,12.0,24.0};
const bool RIGHT_PRIORITY=true;
const bool LEFT_REVERSED=false, RIGHT_REVERSED=false;
const int BASE_SPEED=90, CURVE_SPEED=50, SHARP_SPEED=25, MAX_SPEED=150;
const float KP_STRAIGHT=4.5, KD_STRAIGHT=1.4;
const float KP_CURVE=8.0, KD_CURVE=1.8;
const float KP_SHARP=7.0, KD_SHARP=2.2;
const float KI=0.0, MAX_INTEGRAL=20.0, MAX_CORRECTION=95.0;
const float DERIVATIVE_FILTER=0.75, CORRECTION_SMOOTHING=0.30;

int sensorRaw[5];
bool sensorBlack[5]={false,false,false,false,false};
float linePosition=0.0, lastLinePosition=0.0;
float integral=0.0, previousError=0.0;
float filteredDerivative=0.0, currentCorrection=0.0;
unsigned long previousTime=0;
bool lineDetected=false;

void setMotor(int leftSpeed,int rightSpeed){
  leftSpeed=constrain(leftSpeed,-MAX_SPEED,MAX_SPEED);
  rightSpeed=constrain(rightSpeed,-MAX_SPEED,MAX_SPEED);
  if(LEFT_REVERSED) leftSpeed=-leftSpeed;
  if(RIGHT_REVERSED) rightSpeed=-rightSpeed;
  if(leftSpeed>=0){digitalWrite(IN1,HIGH);digitalWrite(IN2,LOW);}
  else{digitalWrite(IN1,LOW);digitalWrite(IN2,HIGH);}
  if(rightSpeed>=0){digitalWrite(IN3,HIGH);digitalWrite(IN4,LOW);}
  else{digitalWrite(IN3,LOW);digitalWrite(IN4,HIGH);}
  analogWrite(ENA,abs(leftSpeed)); analogWrite(ENB,abs(rightSpeed));
}

void readSensors(){
  for(int i=0;i<5;i++){
    sensorRaw[i]=analogRead(sensorPins[i]);
    if(BLACK_IS_HIGH){
      if(sensorRaw[i]>=BLACK_THRESHOLD) sensorBlack[i]=true;
      else if(sensorRaw[i]<=WHITE_THRESHOLD) sensorBlack[i]=false;
    }else{
      if(sensorRaw[i]<=WHITE_THRESHOLD) sensorBlack[i]=true;
      else if(sensorRaw[i]>=BLACK_THRESHOLD) sensorBlack[i]=false;
    }
  }
}

bool estimateLinePosition(){
  bool use[5]={true,true,true,true,true};
  if (RIGHT_PRIORITY) {
    int end=-1;
    for(int i=4;i>=0;i--) if(sensorBlack[i]){end=i;break;}
    if(end>=0){
      int start=end;
      while(start>0 && sensorBlack[start-1]) start--;
      bool otherGroup=false;
      for(int i=0;i<start-1;i++) if(sensorBlack[i]) otherGroup=true;
      if(otherGroup) for(int i=0;i<start;i++) use[i]=false;
    }
  }
  float weightedPosition=0.0,totalWeight=0.0;
  for(int i=0;i<5;i++){
    if(!use[i]) continue;
    float intensity;
    if(BLACK_IS_HIGH)
      intensity=(float)(sensorRaw[i]-WHITE_THRESHOLD)/(1023.0-WHITE_THRESHOLD);
    else
      intensity=(float)(WHITE_THRESHOLD-sensorRaw[i])/WHITE_THRESHOLD;
    intensity=constrain(intensity,0.0,1.0);
    if(intensity>0.12){
      weightedPosition+=intensity*sensorPositions[i];
      totalWeight+=intensity;
    }
  }
  if(totalWeight>0.25){
    linePosition=weightedPosition/totalWeight;
    linePosition=constrain(linePosition,-24.0,24.0);
    lastLinePosition=linePosition; lineDetected=true; return true;
  }
  lineDetected=false; return false;
}

void updatePID(){
  unsigned long now=micros();
  float dt=(now-previousTime)/1000000.0;
  if(dt<=0.0 || dt>0.1) dt=0.01;
  previousTime=now;
  float error;
  if(lineDetected) error=linePosition;
  else{error=lastLinePosition; integral=0.0;}
  float absError=abs(error),kp,kd;
  int targetSpeed;
  if(absError<SENSOR_SPACING_MM*0.35){
    kp=KP_STRAIGHT; kd=KD_STRAIGHT; targetSpeed=BASE_SPEED;
  }else if(absError<SENSOR_SPACING_MM*1.15){
    kp=KP_CURVE; kd=KD_CURVE; targetSpeed=CURVE_SPEED;
  }else{
    kp=KP_SHARP; kd=KD_SHARP; targetSpeed=SHARP_SPEED;
  }
  integral+=error*dt;
  integral=constrain(integral,-MAX_INTEGRAL,MAX_INTEGRAL);
  float derivative=(error-previousError)/dt;
  filteredDerivative=DERIVATIVE_FILTER*filteredDerivative+
                    (1.0-DERIVATIVE_FILTER)*derivative;
  float correction=kp*error+KI*integral+kd*filteredDerivative;
  correction=constrain(correction,-MAX_CORRECTION,MAX_CORRECTION);
  currentCorrection=CORRECTION_SMOOTHING*correction+
                    (1.0-CORRECTION_SMOOTHING)*currentCorrection;
  previousError=error;
  int leftSpeed=targetSpeed+(int)currentCorrection;
  int rightSpeed=targetSpeed-(int)currentCorrection;
  leftSpeed=constrain(leftSpeed,-MAX_SPEED,MAX_SPEED);
  rightSpeed=constrain(rightSpeed,-MAX_SPEED,MAX_SPEED);
  setMotor(leftSpeed,rightSpeed);
}

void setup(){
  pinMode(ENA,OUTPUT); pinMode(IN1,OUTPUT); pinMode(IN2,OUTPUT);
  pinMode(ENB,OUTPUT); pinMode(IN3,OUTPUT); pinMode(IN4,OUTPUT);
  for(int i=0;i<5;i++) pinMode(sensorPins[i],INPUT);
  Serial.begin(115200); setMotor(0,0); previousTime=micros(); delay(1000);
}
void loop(){readSensors(); estimateLinePosition(); updatePID(); delay(5);}
