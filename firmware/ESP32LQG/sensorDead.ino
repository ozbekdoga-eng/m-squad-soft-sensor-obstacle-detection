void sensorDead(const float &f,const int sgn,const int r,const int adc,
const int h,bool &Flag,bool &Dead) {

/* ____________________________  MAIN FUNCTION  _____________________________ "/
 
 SetsorDead is ...
 
 INPUTS:
   - f:    desired motor frequency
   - sgn:  sign correction factor to match sensor readings slope
 
 OUTPUT:
   - Dead: 
*/
  
  if (f == 0) {Dead = false; return;}
  
  // determine expected signal slope sign
  int slope = (f > 0) - (f < 0);
  slope = slope*sgn;

  // turn negative slope sensor data into a positive slope signal
  int x = r;
  if (slope < 0) {x = adc - r;}
  
  // define low and high ADC thresholds with hysteresis
  int a = h;
  int b = 2*h;
  int c = adc - b;
  int d = adc - a;
  
  // check sensor dead range threshold crossing conditions
  if (c<x  && x<d) {Flag = true;}
  if (Flag && x>d) {Dead = true;}
  if (!Flag && (a<x && x<b)) {Dead = false;}
  if (Dead  && x<a) {Flag = false;}
  if (!Dead && x<c) {Flag = false;}
  
}
