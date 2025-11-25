#ifndef LOG_MEMORY_HXX
#define LOG_MEMORY_HXX

/*****************************************************************************************

  MoDule : LogMemory.hxx
  Purpose: include file for LogMemory.cxx



 *****************************************************************************************/

//  3/3/94  Created.  JMD
//  3/14/94  Added ReadMask.  JMD.
// 07/29/97 -jmd- Removed rtls_stubs include file, added tm_globals.hxx


#ifndef TM_GLOBALS_HXX
#include <tm_globals.hxx>
#endif

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#ifndef MEMORYCLASS_HXX
#include <MemoryClass.hxx>
#endif


class LogMemory : public MemoryClass {

  public:
    LogMemory( reg_names PtrReg, reg_names ReadReg, int32 MemorySizeIn );
    LogMemory( reg_names PtrReg, reg_names ReadReg, reg_names WriteReg, int32 MemorySizeIn );
    LogMemory( reg_names PtrReg, reg_names ReadReg, int32 RdMask, int32 MemorySizeIn );



    /*
    void SetInstance( int32 Inst );

    int32 GetInstance();

    int32 Read( int32 Address );

    int32 Read( int32* DataBuffer, int32 StartAddress, int32 EndAddress );
  
    */

    

/*********************************************************************************
   Routine: Search( int32 Target ) 
   Purpose: Search for the first occurance of Target starting at log memory location zero
   Parameters
       system: D50
       inputs: Target = The log memory data to search for
      outputs: The location in the log memory where the first occurance of Target is found
        notes: No error checking for EndAddress < StartAddress
	       No error checking for inputed addresses larger than log memory size

*********************************************************************************/
    
    int32 Search( int32 Target );                                

    

/*********************************************************************************
   Routine: Search( int32 Target, int32 StartAddress )
   Purpose: Search for the first occurance of Target starting at log memory location StartAddress
   Parameters
       system: D50
       inputs: Target = The log memory data to search for
               StartAddress = Start the search beginning at this address until the end of the log memory
      outputs: The location in the log memory where the first occurance of Target is found
        notes: No error checking for EndAddress < StartAddress
	       No error checking for inputed addresses larger than log memory size

*********************************************************************************/

    int32 Search( int32 Target, int32 StartAddress );             

    

/*********************************************************************************
   Routine: Search( int32 Target, int32 StartAddress, int32 EndAddress )  
   Purpose: Search for first occcurance of Target given a range of log memory addresses
   Parameters
       system: D50
       inputs: Target = The log memory data to search for
               StartAddress = Start the search beginning at this address
	       EndAddress = End the search at this address
      outputs: The location in the log memory where the first occurance of Target is found
        notes: No error checking for EndAddress < StartAddress
	       No error checking for inputed addresses larger than log memory size
	       
*********************************************************************************/

    int32 Search( int32 Target, int32 StartAddress, int32 EndAddress );    

    
};

#endif


