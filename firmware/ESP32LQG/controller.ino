void controller(const unsigned long &dt,const float &Rpos,const float &f,
const int &pos,const int adc,const int pwm_res,const int u_max,float &Xpos,
float &Xvel,int &pwm) {

/* ____________________________  MAIN FUNCTION  _____________________________ "/
 
 Controller blah blah blah ...
 
 INPUTS:
   - f:   desired motor frequency
 
 OUTPUT:
   - X:   ...
   - E:   ...
   - U:   ...
*/
  
  const float delta_t = dt / 1000000.0;

  float Y = float(pos)/adc;
  Y = Y*11.0/dead_period_divisor;
  
  float R[2] = {Rpos , f};
  if (R[0] >= 1) {R[0] -= 1;}
  
  float X[2] = {Xpos , Xvel};
  float E[2] = {R[0]-Y , R[1]-X[1]};
  if      ( E[0] > +0.5) E[0] -= 1;
  else if ( E[0] < -0.5) E[0] += 1;
  
  float U = K[0] * E[0] + K[1] * E[1];
  if      (U > +u_max) U = +u_max;
  else if (U < 0) U = 0;

  pwm = U*pwm_res/u_max;
  
  Xpos = X[0] + delta_t * (A[0][1]*X[1] + B[0]*U + L[0]*(Y-X[0]));
  Xvel = X[1] + delta_t * (A[1][1]*X[1] + B[1]*U + L[1]*(Y-X[0]));
  if (Xpos >= +1) {Xpos -= 1;}
  
}
