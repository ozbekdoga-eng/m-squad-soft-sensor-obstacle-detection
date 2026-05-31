void debugger(const byte n,const unsigned int &T,const int *S,const int *F,
const float *R,const float *P,const float *V,const int *U,
const bool &print_if_controlled) {

/* ____________________________  MAIN FUNCTION  _____________________________ "/
 
 Debugger enables printing and debugging the code upon receiving user requests.
 To activate this function, the 'debug' boolean flag must be set to 'true'. The
 Debugger GUI code, developed in MATLAB, allows easier visual debugging of data
 but one can alternatively send the following inputs via the IDE serial monitor
 to initiate or change the data being printed.
 
 INPUTS:
   - T: print (T)ime of last loop cycle    - 1 column  - printed always
   - S: print (S)ensor raw readings array  - N columns - printed always
   - F: print (F)iltered sensor data array - N columns - printed always
   - R: print (R)eference signal array     - N columns - printed when updated
   - P: print (P)osition estimation array  - N columns - printed when updated
   - V: print (V)elocity estimation array  - N columns - printed when updated
   - U: print (U)pdated PWM array          - N columns - printed when updated
 
 USAGE EXAMPLE:
   Open the serial monitor, type TSF, and hit enter or press the send button to
   start printing Time on the first column, Sensor raw readings on the next 'N'
   columns, and the Filtered sensor data on the last 'N' columns. Note that the
   order of printing the results is solely based on the input list order above,
   i.e. sending TSF, STF, FTS, etc. are identical and will not change the order
   of the columns specified.
*/
  
  static bool is_any,is_ard,print_T,print_S,print_F,print_R,print_P,print_V,
              print_U;
  
  const byte str_max_length = 16;    // maximum length of user input string
  bool new_data = false;
  char str[str_max_length];
  byte str_endbyte;
  
  
  // if a new string is received, it is decoded to detect what must be printed
  checkSerialReceive(str_max_length, new_data, str_endbyte, str);
  if (new_data) {
    is_any = false;
    printable(str, str_endbyte, '?', is_any, is_ard);
    printable(str, str_endbyte, 'T', is_any, print_T);
    printable(str, str_endbyte, 'S', is_any, print_S);
    printable(str, str_endbyte, 'F', is_any, print_F);
    printable(str, str_endbyte, 'R', is_any, print_R);
    printable(str, str_endbyte, 'P', is_any, print_P);
    printable(str, str_endbyte, 'V', is_any, print_V);
    printable(str, str_endbyte, 'U', is_any, print_U);
  }
  
  
  // some of the variables should be printed in every loop cycle, whereas some
  // must be printed only if updated such as the control related data
  if (is_any) {
    if (is_ard) {Serial.println('Y');}
    else {
      bool print_always = print_T || print_S || print_F;
      
      if (print_T) {printVar(T);}
      if (print_S) {printArray(n, S, print_always);}
      if (print_F) {printArray(n, F, print_always);}
      
      if (print_always || print_if_controlled) {
        if (print_R) {printArray(n, R, print_if_controlled);}
        if (print_P) {printArray(n, P, print_if_controlled);}
        if (print_V) {printArray(n, V, print_if_controlled);}
        if (print_U) {printArray(n, U, print_if_controlled);}
        Serial.println();
      }
    }
  }
  
}


/* ____________________________  SUB FUNCTIONS  _____________________________ */

void checkSerialReceive(const byte mx,bool &new_data,byte &idx,char *str) {
  // if data is available in the buffer, read until it is empty (newline)
  idx = 0;
  while (Serial.available() > 0 && !new_data) {
    char c = Serial.read();
    if (c != '\n') {
      str[idx] = c;
      idx++;
      if (idx >= mx) {idx = mx - 1;}
    }
    else {
      str[idx] = '\0';
      new_data = true;
    }
  }
}

void printable(const char *str,const byte idx,const char c,bool &any,bool &tf) {
  // check if the string received contains any of the key printing characters
  for (byte i=0 ; i<idx ; i++) {
    if (str[i] == c) {any = true; tf = true; break;}
    else {tf = false;}
  }
}

template <class T> inline void printVar(T var) {
  // printing a tab delimited variable
  Serial.print(var); Serial.print('\t');
}

template <class T> inline void printArray(const byte n,T *arr,const bool tf) {
  // printing tab delimited array data or print blanks based on the input flag
  for (byte j=0 ; j<n ; j++) {
    if (tf) {Serial.print(arr[j]);} else {Serial.print(' ');}
    Serial.print('\t');
  }
}
