void referenceSignal(const float &f,const int sgn,const unsigned long &dt,
float &R) {

/* ____________________________  MAIN FUNCTION  _____________________________ "/
 
 ReferenceSignal generates a set of 'N' ideal sawtooth signals that are used to
 synchronize the motors. The frequency of the waveforms are equal to the target
 frequency of the motors, the range is bounded to be within [0,1] corresponding
 to the amount of rotation per revolution and the relative phase offset between
 the signals is kept constant and equal to that of the target gait.
 
 INPUTS:
   - f:   desired motor frequency
   - sgn: sign correction factor to match sensor readings slope
   - dt:  the control loop time difference
 
 OUTPUT:
   - R:   reference position on the sawtooth signal, converted to ADC
*/
  
  if (f == 0) {return;}
  else {
    float m = f/pow(10,6);    // slope of the reference signal line
    if (sgn == -1) {m = -m;}
    
    R += m*dt;                // linear line equation
    
    R = R - floor(R);         // wrapping to [0,1] range
  }
  
}
