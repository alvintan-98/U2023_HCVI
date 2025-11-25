/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIClearRestartFlow.cpp            ***/
/***                    Description: TIClearRestartFlow source file  ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>

BoolS TIClearRestartFlow()
{
   Flow flow = TestProg.GetActiveFlow();
   if (flow.Valid()) {
       flow.SetSubFlow(FLOW_ON_RESTART,NULL); 
   }
   return true;
} 
