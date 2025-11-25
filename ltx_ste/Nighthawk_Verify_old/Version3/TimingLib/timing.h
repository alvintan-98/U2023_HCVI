#ifndef TIMING_H
#define TIMING_H

//QWHY why not in .cpp?
#ifdef DIAG
 // #include <UnisonDiag.h>
    #include <Unison.h>
#else
    #include <Unison.h>
#endif //end if DIAG




#ifdef USE_CLASSES 
//my Timer  class definition
class Timer
{
  public:
    Timer(); //constructor

    static void    start_timer(BoolS test_time_enable); //on_init
    static void    snap_timer (StringS func_name);      //end of every function/test
    static void    stop_timer ();                       //on power_down

    static void    Print      ();  //anywhere you wish to check elapsed time using TIME.GetTimer()

  private:        
    static UTL_TIME test_time;      //used in timing routines

    static BoolS    enable_timing;  // = false; //gets set from OpTool by Operator Variable "Test_time"
    static FloatS   last_tt;        // = 0; //used to calc test time
    static FloatS   elapsed_time;   // = 0; //used to calc test time
    static int      fw;

}; //end class Timer 

#else  // not using classes
    static UTL_TIME test_time;              //used in timing routines
    static BoolS    enable_timing   = false; //gets set from OpTool by Operator Variable "Test_time"
    static FloatS   last_tt         = 0; //used to calc test time
    static FloatS   elapsed_time    = 0; //used to calc test time

    void    start_timer(BoolS test_time_enable); //on_init
    void    snap_timer (StringS func_name);      //end of every function/test
    void    stop_timer ();                       //on power_down
#endif //if USE_CLASSES

#endif //TIMING_H
