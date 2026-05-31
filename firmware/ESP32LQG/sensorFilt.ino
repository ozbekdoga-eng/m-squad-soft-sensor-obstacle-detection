void sensorFilt(int raw,const int adc,const float snap_multiplier,
const bool sleep_mode,const bool edge_snap,const int threshold,float &smooth,
float &error_ema,bool &sleeping,int &Filtered) {

/* ____________________________  MAIN FUNCTION  _____________________________ "/
 
 SetsorFilt is an advanced low pass filter, based on exponential moving average
 (EMA) technique, that eliminates the noise in sensors' analog readings without
 decreasing the signal responsiveness. The algorithm is a simplified version of
 ResponsiveAnalogRead library, developed by Damien Clarke, which can be reached
 at: https://github.com/dxinteractive/ResponsiveAnalogRead.
 
 INPUTS:
   - raw: non-filtered raw analong reading
   - adc: range of analog sensor readings determined by ADC resolution
   - snap_multiplier: filter coefficient (between 0 and 1), which if increased,
          it will lessen the easing amount and make the values more responsive,
          but at a cost of letting more noise seep through if sleep mode is not
          enabled.
   - sleep_mode: the sleep boolean, which if enabled, will cause values to take
          less time to stop changing and potentially stabilize in a faster way.
          Disabling though makes the filtered values to ease into their correct
          position more smoothly (slowly).
   - edge_snap: the edge snap boolean, which if enabled, is used to ensure that
          the values close to the ADC range boundaries are reachable in case of
          using the sleep mode.
   - threshold: the minimum amount of movement in the reading that must be seen
          to be considered as activity and allow moving the output value.
 
 OUTPUT:
   - Filtered: filtered sensor readings
*/
  
  // if sleep and edge snap are enabled and the new value is close to an edge,
  // drag it a little closer to the edges, which makes it easier to pull the
  // output values right to the extremes without sleeping and wake up easier.
  if (sleep_mode && edge_snap) {
    if (raw < threshold) {
      raw = (raw * 2) - threshold;
    }
    else if (raw > (adc + 1) - threshold) {
      raw = (raw * 2) - (adc + 1) + threshold;
    }
  }
  
  
  // measure the difference between the raw and previous filtered data and use
  // another EMA to work out what the current margin of error is.
  error_ema += ((raw - smooth) - error_ema) * 0.4;
  
  
  // if sleep mode is enabled, sleep when the error is below the threshold and
  // if we're sleeping, return without updating the existing filtered value.
  if (sleep_mode) {sleeping = abs(error_ema) < threshold;}
  if (sleep_mode && sleeping) {return;}
  
  
  // use a 'snap curve' function, which outputs a value between 0 to 1 based on
  // the raw and filtered readings difference multiplied by the snap multiplier
  // so that input values fit the snap curve better.
  unsigned int diff = abs(raw - smooth);
  float snap = snapCurve(diff * snap_multiplier);
  
  
  // if sleep mode is enabled, the emphasis is on stopping on a responsive value
  // quickly, and it's less about easing into position. By adding a small amount
  // to snap, it will snap into a more accurate position before sleeping starts.
  if (sleep_mode) {snap *= 0.5 + 0.5;}

  
  // calculate the EMA filtered reading based on the snap coefficient and ensure
  // that it is within the ADC bounds before assigning the filtered value.
  smooth += (raw - smooth) * snap;
  if (smooth < 0.0) {smooth = 0.0;}
  else if (smooth > adc) {smooth = adc;}
  
  Filtered = (int)smooth;
  
}


/* _____________________________  SUB FUNCTION  _____________________________ */

float snapCurve(float x) {
  // Small x translates into an output close to zero that will smooth out noise
  // aggressively by responding slowly to sudden changes. A slightly higher x
  // must result in a much higher output value, so medium and large differences
  // are snappy and responsive, and are also not made sluggish by unnecessarily
  // filtering out noise. A hyperbolic function of the form: y(x) = 1 - 1/(x+1)
  // is used so that x=0 gives y=0 and as x gets larger, y goes to one. Lastly,
  // the result is multiplied by 2 and capped at a maximum of one, which means
  // that at a certain point all larger movements are maximally snappy.
  
  float y = 1.0 / (x + 1.0);
  y = (1.0 - y) * 2.0;
  if (y > 1.0) {y = 1.0;}
  return y;
}
