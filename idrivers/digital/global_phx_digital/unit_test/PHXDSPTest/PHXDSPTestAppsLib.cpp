#include <Unison.h>
#include <stdio.h>

using namespace std;



TMResultM SendSetup () {
 TMResultM  result=TM_PASS;

 DIGITAL.ClearAllSends();
 
 UnsignedS MaxWords = 100;
 PinML par_send_pins ("P0011+P0012+P0013+P0014+P0015");
 DIGITAL.DefineParallelSend(par_send_pins, "par_send1", "par_send1_ref", MaxWords);
 
 UnsignedM1D data(128);
 for(int i = 0; i< 128; i++) data.SetValue(i,i);
 
 DIGITAL.LoadSend ("par_send1", data);
 DIGITAL.StartSend ("par_send1");

 return (result);
}

