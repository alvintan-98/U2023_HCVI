#ifndef TIMING_H
  #include <timing.h>
#endif

#include <iostream>
#include <iomanip>

using namespace std;



#ifdef USE_CLASSES

// QWHY is this needed? will not compile without
UTL_TIME    Timer::test_time;
BoolS       Timer::enable_timing;  // = false;
FloatS      Timer::last_tt;        // = 0;
FloatS      Timer::elapsed_time;   // = 0;
int         Timer::fw;

//////////////////////////////////////////////////////////
Timer::Timer(){
    enable_timing   = true;        //gets set from OpTool by Operator Variable "Enable_timing"
    last_tt         = 0;            //used to calc test time
    elapsed_time    = 0;            //used to calc test time
    fw              = 30;   
    cout.precision(3);   
    cout<<" never runs?"<<endl;  //QWHY
}
//////////////////////////////////////////////////////////
void    Timer::start_timer(BoolS test_time_enable){
//    enable_timing = test_time_enable ; 
    enable_timing   = true;        //gets set from OpTool by Operator Variable "Enable_timing"


    if (enable_timing)
    {
        last_tt      = 0;
        elapsed_time = 0;
        test_time.StartTimer(); 
        fw           = 30;   
    }       
}
//////////////////////////////////////////////////////////
void    Timer::snap_timer (StringS func_name)
{
    if (enable_timing){
        last_tt = elapsed_time;
        elapsed_time = test_time.GetTimer();
    //       IO.Print(IO.Stdout, " %30s  %10.3f[mS]\n", func_name, elapsed_time-last_tt);                

        cout.precision(3);
    //    cout<< left <<setw(30)<<func_name  ;
        cout<< left <<setw(fw)<<func_name  ;
        cout<< right<<setw(10)<<fixed << (elapsed_time-last_tt)*1000.   <<endl; 
    }
}



//////////////////////////////////////////////////////////
void    Timer::stop_timer (){

    if (enable_timing){
        elapsed_time = test_time.StopTimer();


//       IO.Print(IO.Stdout, " ______________________________ _____________\n");
            
//        StringS pStr ="Total Test Time";
//       IO.Print(IO.Stdout, " %30s  %10.3f[mS]\n", pStr, elapsed_time);

    cout<<"^---------^---------^---------^---------^---------\n" ;
//    cout.precision(3);
    cout<<left <<setw(30)<<"Total Test Time";  
    cout<<right<<setw(10)<<fixed << (elapsed_time)*1000.   <<endl;

    }
}   







void    Timer::Print()
{
    if (enable_timing)
    {
        IO.Print(IO.Stdout, " GetTimer()  : %5.3f[mS]\n", test_time.GetTimer());
    }
}       


#else //not USE_CLASSES



void    start_timer(BoolS test_time_enable)
{
    enable_timing = test_time_enable ; 
    if (enable_timing)
    {
        last_tt = 0;
        elapsed_time = 0;
        test_time.StartTimer(); 
    }       
}
void    snap_timer (StringS func_name)
{
    if (enable_timing)
    {
        last_tt = elapsed_time;
        elapsed_time = test_time.GetTimer();
        IO.Print(IO.Stdout, "\t %s  %5.3f[mS]\n", func_name, elapsed_time-last_tt);                
    }
}
void    stop_timer ()
{
    if (enable_timing)
    {
        elapsed_time = test_time.StopTimer();
        IO.Print(IO.Stdout, "\t ___________________________\n");
        IO.Print(IO.Stdout, "\t Total Test Time : %5.3f[mS]\n", elapsed_time);
    }
}
#endif



