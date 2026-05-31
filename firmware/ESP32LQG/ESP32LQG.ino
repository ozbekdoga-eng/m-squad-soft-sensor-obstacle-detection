/*----------------------------------------------------------------------------"/
  
  MinIAQ GAIT SYNCHRONIZATION CONTROL ALGORITHM                 |
  |                                                                              |
  | This program controls the locomotion of an 'N' legged robot that is run with |
  | separate DC motors, whose positions are fedback using analog rotary position |
  | encoders such as Bourns 3382 position sensors. The algorithm generates a set |
  | of N ideal sawtooth reference signals, shifted by the gait phase offset, and |
  | controls the position of the motors accordingly.                             |
  |                                                                              |
  |                              Created Feb. 2019                               |
  |                                      by                                      |
  |                               Mohammad Askari                                |
  |                                Chulhyeong Lee                                |
  |                                 Alper Yeldan                                 |
  |                 Updated By Doga Ozbek for M-SQuad Development                |
  |                                                                              |
  |                        Bilkent Miniature Robotics Lab                        |
  |                       http://minirobots.bilkent.edu.tr                       |
  /"----------------------------------------------------------------------------*/

#include "BluetoothSerial.h"
BluetoothSerial SerialBT;


// ========================================================================== //
// =========================  VARIABLE DEFINITION  ========================== //
// ========================================================================== //

/* _________________________  MAIN FUNCTION FLAGS  __________________________ */
/* These flags are used to enable/disable certain functionalities of the code */

const bool debug   = false;    // enable/disable debugger   function
const bool filter  = false;   // enable/disable sensorFilt function
const bool control = true;    // enable/disable controller function

/* ____________________________  MAIN VARIABLES  ____________________________ */
/* These variables are robot dependent and set the initial or defult behavior */

const byte N = 4;       // total number of motors (legs) on the robot
const byte gait = 1;    // default type of gait: refer to setGait function

float freq[N] = { +0.3,  +0.3, +0.3 , +0.3 };    // default frequencies [Hz]
int   pwm [N] = {  60  ,   60  ,   60  ,  60   };    // initial motor pwm

/* NOTES:
  - Make sure to change the size of the arrays if you change 'N'.
  - The sign of frequency (+ or -) sets the rotation direction of a motor.
  - To stop the motors from turning, frequency must be set to zero, not pwm.
*/


/* ___________________________  BOARD VARIABLES  ____________________________ */
/* These variables are dependent on each microcontroller model and pcb design */

const byte Low_pin   [N] = { 17 , 19 , 18 , 2 };    // motors digital low  pins
const byte High_pin  [N] = { 21 , 16 , 4 , 5 };    // motors digital high pins
const byte enable_pin[N] = { 1 , 3 , 22 , 23 };    // motors digital pwm  pins

byte sensor_pin[N]       = { 27 , 14 , 12 , 13 };     // sensors analog read pins

const int  sensor_sgn[N] = { -1 , +1, +1 , -1   };     // +1 or -1: read the note


const int  adc_res = 4095;      // range of arduino's ADC (10-bit resolution)
const int  pwm_res = 255;       // range of arduino's PWM  (8-bit resolution)
const long baud_rate = 115200;

/* NOTES:
  - First adjust the low/high pins such that a positive frequency drives all the
   motors forward and a negative frequency drives them backward.
  - Then to determine the sensor signs (+1 or -1), use the debugger to print the
   sensor readings and check if each has a positive slope (+1) or negative (-1).
*/


/* __________________  SENSOR CHARACTERIZATION VARIABLES  ___________________ */
/* These variables are used for reading, filtering, and analyzing the signals */

const float filt_snap_multiplier = 0.01;    // filtering amount - must be [0,1]
const bool  filt_sleep_mode = true;         // enable/disable filter sleep mode
const bool  filt_edge_snap = true;          // enable/disable ADC edge snapping
const int   filt_threshold = 4;             // wake from sleep ADC threshold
const float dead_period_divisor = 12;       // dead 1/12 (30/360 deg per turn)
const int   dead_adc_hysteresis = 25;       // dead zone ADC hysteresis band

float filt_smooth[N], filt_error_ema[N];
int   raw_read[N], filt_read[N], last_read[N];
bool  filt_sleeping[N], dead_flag[N], dead_sensor[N];

/* NOTES:
  - Check sensorFilt function for detailed explanation of the variables.
  - To tune the filter, try to adjust the snap multiplier and sleep mode only.
*/


/* __________________________  CONTROL VARIABLES  ___________________________ */
/* These variables are used for creating the reference signal and controlling */

const float A[2][2] = {{0, 1} , {0, -9.5768}};
const float B[2] = {0 , 14.987};
//const float K[2] = {63.246 , 2.3356};
//const float L[2] = {100.04 , 4.7519};
const float K[2] = {70.711 , 0.7971};    // for 700:1 gear ratio motor
const float L[2] = {100.04 , 0.3487};    // for 700:1 gear ratio motor

const int control_rate = 2;    // rate of control loop execution [ms]
const int u_max = 5;

unsigned long last_time = micros();
unsigned long dt_control;
unsigned int  dt_loop;
bool  controllable;
float ref_pos[N];
float est_pos[N], est_vel[N];
// ========================================================================== //
// ============================  MAIN FUNCTIONS  ============================ //
// ========================================================================== //

unsigned long nowb;
unsigned long lastb;
unsigned long time_intervalb;
unsigned long dummy_vectorb;

void setup() {
  Serial.begin(baud_rate);
  SerialBT.begin("ESP32");
  pinMode(32,INPUT);
  pinMode(33,INPUT);
  pinMode(25,INPUT);
  pinMode(26,INPUT);
  for (byte j = 0 ; j < N ; j++) {
    SetPinModes(j);
    SetPWMSettings(j);
    SetMotorPWM(j);
    SetMotorDirection(j);
    SetGait(j);
    SensorRead(j);
    SensorFilt(j);
    SetInitialState(j);
  }
}


void loop() {

  nowb = micros();
  time_intervalb = nowb - lastb;
  dummy_vectorb += time_intervalb;


  if ((dummy_vectorb/1000)>=10)
  
  {
  SerialBT.print(analogRead(32));
  SerialBT.print("\t");
  SerialBT.print(analogRead(33));
  SerialBT.print("\t");
  SerialBT.print(analogRead(25));
  SerialBT.print("\t");
  SerialBT.print(analogRead(26));
  SerialBT.print("\t");
  SerialBT.print(6000);
  SerialBT.print("\t");
  SerialBT.print(0);
  SerialBT.print("\n");
  dummy_vectorb=0;  
  }
  
  GetTime();
  for (byte j = 0 ; j < N ; j++) {
    SensorRead(j);
  }
  for (byte j = 0 ; j < N ; j++) {
    SensorFilt(j);
    SensorDead(j);
    if (controllable) {
      ReferenceSignal(j);
      Controller(j);
      SetMotorPWM(j);
      if (j == N - 1) dt_control = 0;
    }
  }
  Debugger();

  lastb=nowb;
}


// ========================================================================== //
// ============================  SUB FUNCTIONS  ============================= //
// ========================================================================== //

inline void Controller(const byte j) {
  if (control) {
    controller(dt_control, ref_pos[j], freq[j], filt_read[j],
               adc_res, pwm_res, u_max, est_pos[j], est_vel[j],
               pwm[j]);
  }
}

inline void Debugger() {
  if (debug) {
    debugger(N, dt_loop, raw_read, filt_read, ref_pos, est_pos,
             est_vel, pwm, controllable);
  }
}

inline void GetTime() {
  unsigned long now = micros();
  dt_loop = now - last_time;
  dt_control += dt_loop;
  controllable = (control) && (dt_control / 1000 >= control_rate);
  last_time = now;
}

inline void ReferenceSignal(const byte j) {
  referenceSignal(freq[j], sensor_sgn[j], dt_control, ref_pos[j]);
}

inline void SensorDead(const byte j) {
  sensorDead(freq[j], sensor_sgn[j], filt_read[j], adc_res, dead_adc_hysteresis,
             dead_flag[j], dead_sensor[j]);
}

inline void SensorRead(const byte j) {
  raw_read[j] = analogRead(sensor_pin[j]);
}

inline void SensorFilt(const byte j) {
  last_read[j] = filt_read[j];
  if (!filter) {
    filt_read[j] = raw_read[j];
  }
  else {
    sensorFilt(raw_read[j], adc_res, filt_snap_multiplier, filt_sleep_mode,
               filt_edge_snap, filt_threshold, filt_smooth[j],
               filt_error_ema[j], filt_sleeping[j], filt_read[j]);
  }
}

inline void SetInitialState(const byte j) {
  est_pos[j] = filt_read[j];
}

inline void SetGait(const byte j) {
  setGait(N, gait, j, ref_pos[j]);
}

inline void SetMotorDirection(const byte j) {
  setMotorDirection(freq[j], Low_pin[j], High_pin[j]);
}

inline void SetMotorPWM(const byte j) {
  const int pwm_channel = j;
  ledcWrite(pwm_channel, pwm[j]);
}

inline void SetPinModes(const byte j) {
  pinMode(sensor_pin[j], INPUT);
  pinMode(enable_pin[j], OUTPUT);
  pinMode(Low_pin [j], OUTPUT);
  pinMode(High_pin [j], OUTPUT);
}

inline void SetPWMSettings(const byte j) {
  const int pwm_freq = 20000;
  const int pwm_resolution = 8;
  const int pwm_channel = j;
  ledcSetup(pwm_channel, pwm_freq, pwm_resolution);
  ledcAttachPin(enable_pin[j], pwm_channel);
}
