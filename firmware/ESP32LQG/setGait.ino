void setGait(const byte n,const byte i,const byte j,float &phi) {

/* ____________________________  MAIN FUNCTION  _____________________________ "/
 
 SetGait generates a pre-defined lookup table of an 'N' legged robot gaits that
 allows initializing the relative phase offset array based on the selected gait
 by the user. The values in the gaits tables correspond to the desired relative
 phase difference between the legs, defined as percentage of a walk cycle time.
 
 INPUTS:
   - n:   total number of the robot legs (motors)
   - i:   type of gait indicated as a number in the GAITS arrays (row number)
   - j:   the called leg number (column number)
 
 OUTPUT:
   - phi: the relative phase offset of a leg, expressed as a value in [0,1]
*/
  
  // QUADRUPED GAITS (ordered from slow to fast)
  if (n == 4) {
    static const byte GAITS[][4] PROGMEM =
    {
      { 0 , 50 , 75 , 25 } ,   // 0: walk (amble)
      { 50 , 50 , 0 ,  0 } ,   // 1: trot
      { 0 , 50 ,  0 , 50 } ,   // 2: pace (rack)
      { 0 , 80 , 80 , 50 } ,   // 3: canter
      { 0 , 10 , 50 , 60 } ,   // 4: transverse gallop
      { 0 , 10 , 60 , 50 } ,   // 5: rotary gallop
      { 0 ,  0 , 50 , 50 } ,   // 6: bound
      { 0 ,  0 ,  0 ,  0 } ,   // 7: pronk
    };
    phi = pgm_read_byte_near(&(GAITS[i][j]));
  }
  
  
  // HEXAPOD GAITS (ordered from slow to fast)
  else if (n == 6) {
    static const byte GAITS[][6] PROGMEM =
    {
      { 0 , 50 , 70 , 20 , 40 , 90 } ,   // 0: wave
      { 0 , 33 , 67 ,  0 , 33 , 67 } ,   // 1: tetrapod
      { 0 , 50 , 50 ,  0 ,  0 , 50 } ,   // 2: tripod
    };
    phi = pgm_read_byte_near(&(GAITS[i][j]));
  }
  
  
  // OCTOPOD GAITS (ordered from slow to fast)
  else if (n == 8) {
    static const byte GAITS[][8] PROGMEM =
    {
      { 0 , 50 , 80 , 30 , 60 , 10 , 40 , 90 } ,   // 0: wave
      { 0 , 50 , 50 ,  0 ,  0 , 50 , 50 ,  0 } ,   // 1: tripod
    };
    phi = pgm_read_byte_near(&(GAITS[i][j]));
  }
  
  
  else {
    while(true) {
      Serial.println(F("PLEASE UPDATE THE 'SETGAIT' FUNCTION BY "
                       "DEFINING YOUR 'N' LEGGED ROBOT GAITS."));
    }
  }
  
  phi = phi/100;
  
}
