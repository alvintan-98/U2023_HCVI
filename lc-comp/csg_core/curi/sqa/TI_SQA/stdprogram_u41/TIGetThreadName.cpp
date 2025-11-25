/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIGetThreadName.cpp               ***/
/***                    Description: TIGetThreadName source file     ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>

StringS TIGetThreadName(IntS thread_index)
{
    PatternSetup setup = RunTime.GetActivePatternSetup();
    if(setup.Valid()){
      PatternBurst burst = setup.GetPatternBurst(thread_index >= 0 ? (int)thread_index : setup.GetActivePatternBurstIndex());
      if(burst.Valid())
        return(burst.GetName());
    }
    return("");
}


