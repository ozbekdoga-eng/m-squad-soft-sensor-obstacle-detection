inline void setMotorDirection(const float f,const byte lp, const byte hp) {

/* ____________________________  MAIN FUNCTION  _____________________________ "/
 
 SetMotorDirection controls the direction of motors rotations based on the sign
 and value of the target frequency of each motor. A positive frequency is meant
 to turn the motor forward, whereas a negative frequency must turn it backwards
 if the motor pins are correctly set by the user. In addition, a zero frequency
 translates into an abrupt motor break by short circuiting the terminals.
 
 INPUTS:
   - f:  desired motor frequency
   - dp: pin number of the phase control
*/
  
  if (f >= 0) {
    digitalWrite(lp,LOW);
    digitalWrite(hp,HIGH);
  }
  else {
    digitalWrite(lp,HIGH);
    digitalWrite(hp,LOW);
  }
  
}
