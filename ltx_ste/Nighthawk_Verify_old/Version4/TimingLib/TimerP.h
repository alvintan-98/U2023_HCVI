#ifndef TIMER_H_DEF
#define TIMER_H_DEF


#ifdef DIAG
    #include <UnisonDiag.h>
#else
    #include <Unison.h>
#endif //end if DIAG



class Timer
{
  public:
    Timer();                                    // default constructor
    ~Timer();                                   // default destructor


    void 	printExecTime (); 					// prints execution time since last printExecTime or printlnExecTime
    void 	printlnExecTime (); 				// prints execution time since last printExecTime or printlnExecTime

  private:
    static UTL_TIME test_time;      //used in timing routines
    static FloatS   execTimeLast; 

};

#endif // TIMER_H_DEF
