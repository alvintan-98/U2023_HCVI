// Timer for a function



#ifndef timer_hxx
#define timer_hxx


#include "ev_GetTime.hxx"


class WallClockTimer {

double t0;                                      // Wall Clock Time at beginning of function
double t1;
double base;                                    // Time to perform a null function

public:

  WallClockTimer() {base = 0; t1 = 0;}
 ~WallClockTimer() {}

  void start()                          {t0 = ev_GetTime(); t1 = 0;}
  
  double end      (double noIterations) 
                                {t1 = ev_GetTime(); return (t1 - t0) / noIterations - base;}
  double endNoBase(double noIterations) 
                                {t1 = ev_GetTime(); return (t1 - t0) / noIterations;}
  
  void setBase(double v) {base = v;}

  int noTicks() {if (!t1) t1 = ev_GetTime(); return (t1 - t0) / 1.0e-6;}
  };


void determineWCBase(WallClockTimer& wct);


#endif

