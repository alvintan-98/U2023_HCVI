#ifndef CLEAR_MEMORY_HXX
#define CLEAR_MEMORY_HXX
#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif


//  3/31      specify number of locations for ClearInstrMem()
//  4/1       Overloaded ClearInstrMem()

/******************************************************************************

     SourceFile Location: diags/diaglib/ControlUtils/ClearMemory.cxx

******************************************************************************/



/* *******************************************************************************
   Routine: ClearInstrMem() 
   Purpose: Clears the IGEN Instruction and Instruction Data Memories
   Parameters: Optional input of the number of locations that you want to clear
      

******************************************************************************* */

void ClearInstrMem( int32 NumberOfLocations );





/* *******************************************************************************
   Routine: ClearInstrMem() 
   Purpose: Clears the IGEN Instruction and Instruction Data Memories
   Parameters:
   Defaults:  NumberOfLocations = 16384 ( D50 and D100 )
      

******************************************************************************* */

void ClearInstrMem();




#endif


