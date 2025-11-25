
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2013 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////


#include "check/Mainstreet_Checker.h"


// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is 
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
     taskFactory.Register<Mainstreet_Power_Chk>        ("Mainstreet_Power_Chk");
     taskFactory.Register<Power_Cycle_Chk>             ("Power_Cycle_Chk");	
     taskFactory.Register<Dac_Level_Chk>               ("Dac_Level_Chk");
     taskFactory.Register<Finger_Board_Chk>            ("Finger_Board_Chk");

     return true;
}

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
    return true;
}
