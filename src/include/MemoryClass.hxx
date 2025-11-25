#ifndef MEMORYCLASS_HXX
#define MEMORYCLASS_HXX

/*****************************************************************************************

  MoDule : MemoryClass.hxx
  Purpose: include file for MemoryClass.cxx



  *****************************************************************************************/

//  05/13/96  -jmd-  Made MemoryClass a THardwareObjectBase derived class
//  05/24/96  -jmd-  Added GetMemorySize( void ), TestMask
//  09/23/96  -jmd-  Changed references to ApsUtils dir to DiagLib
//                   Made changes to SetInstance( ) and CheckIfInstalled( ) for base class
//  11/25/97  -jmd-  Updated Diag( )





//#ifndef RTLS_STUBS_H
//#include <rtls_stubs.h>
//#endif
#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#ifndef DIAGDATALOG_HXX
#include <DiagDatalog.hxx>
#endif

#include "DiagAssert.hxx"
#include "DiagBase.hxx"
#include "HardwareBase.hxx"



class MemoryClass: public THardwareObjectBase {
  private:
    reg_names      MemoryPtrReg;
    reg_names      ReadDataReg;
    reg_names      WriteDataReg;
    int32          MemorySize;
    int32          Format;
    int32          ReadMask;
    int32          WriteMask;  //  by default WriteMask = ReadMask
    
    boolean        Installed;
    boolean        ShiftWriteData;  // shift write data to fit WriteMask
    boolean        ShiftReadData;   // shift read data to fit ReadMask

    int32          *MemoryArray;           // for psuedo memory objects

    DiagDatalog   *Logger;
    boolean        UseDataLogger;
    int32          NumberOfFails;
    int32          TotalFails;
    int32          TestMask;     // mask bits of WriteMask that you do not want to test
  
    //To remove warning MemoryClass::operator== hides the function THardwareObjectBase::operator==(const dcv_TTestableUnit&) const.
    const boolean  operator==( const dcv_TTestableUnit& ) const 
    { EV_ASSERT0(FALSE,"Method not defined"); return FALSE; }
  //To remove Warning  MemoryClass::operator== hides the function THardwareObjectBase::operator==(const THardwareObjectBase&) const.
    const boolean  operator==( const THardwareObjectBase& ) const
    { EV_ASSERT0(FALSE,"Method not defined"); return FALSE; }

    

  protected:
    const int32  WrapAddress( const int32 ) const;
    //const boolean  EnableShiftWriteDataToFitWriteMask( void );
    //const boolean  DisableShiftWriteDataToFitWriteMask( void );
    

  public:
    MemoryClass( int32 MemSize, int32 RdMask = 0xFFFFFFFF );      // psuedo memory objects
    MemoryClass( reg_names PtrReg, reg_names ReadReg, int32 MemSize );
    MemoryClass( reg_names PtrReg, reg_names ReadReg, reg_names WriteReg, int32 MemSize );
    MemoryClass( reg_names PtrReg, reg_names ReadReg, int32 RdMask, int32 MemSize );
    MemoryClass( reg_names PtrReg, reg_names ReadReg, int32 RdMask, int32 MemSize, int32 Inst );
    ~MemoryClass( );
    
    const boolean  SetInstance( const int32 instanceIn );
    const boolean  CheckIfInstalled( );

/*********************************************************************************
  Routine: SetTpa( tr_tpa_number tpa ) 
  Purpose: Set the TPA number to use on all Read( ) member functions.
  Parameters
  system: 
  inputs: The TPA desired.
  outputs:
  notes: 
  
  *********************************************************************************/

    void SetTpa( tr_tpa_number tpa ); // kept for historic use

    tr_tpa_number GetTpa( void );     // kept for historic use


/*********************************************************************************
  Routine: GetPtrReg( ), GetReadReg( ) 
  Purpose: To return the current memory pointer and memory read registers
  Parameters
  system: 
  inputs:
  outputs:  current register in type reg_names
  notes: 
  
  *********************************************************************************/

    reg_names GetPtrReg( void );
    reg_names GetReadReg( void );
    

/*********************************************************************************
  Routine: Read( int32 Address ) 
  Purpose: Read the data in the  memory
  Parameters
  system: D50
  inputs: The address of the  memory location to read
  outputs: The current data in the  memory at the given address
  notes: No error checking for inputed address greater than  memory size
  
  *********************************************************************************/

    int32 Read( int32 Address );                                 



    
/*********************************************************************************
  Routine: Read( int32* DataBuffer, int32 StartAddress, int32 EndAddress ) 
  Purpose: Read the data in the  memory
  Parameters
  system: D50
  inputs: DataBuffer = Pointer to an array to store the data read
  StartAddress = The Starting address of the  memory to begin reading from
  EndAddress = The ending address to stop reading at
  outputs: ic TRUE
  notes: No error checking for EndAddress < StartAddress
  No error checking for inputed addresses larger than  memory size

  *********************************************************************************/

    int32 Read( int32* DataBuffer, int32 StartAddress, int32 EndAddress );    




/*********************************************************************************
  Routine: Write( int32 Address, int32 WriteData ) 
  Purpose: Write data into memory at a specific address
  Parameters
  system: D50
  inputs: The address of the memory location to read
  outputs: TRUE if successful
  notes: No error checking for inputed address greater than  memory size
  
  *********************************************************************************/

    int32 Write( int32 Address, int32 WriteData );


    

/*********************************************************************************
  Routine: Write( int32 StartingAddress, int32 WriteData, int32 NumberOfLocations ) 
  Purpose: Write data into memory a specific number of times starting at a
  specific address
  Parameters
  system: D50
  inputs: StaringAddress    = The beginning address of the memory to fill with WriteData
  WriteData         = The data to fill the memory with
  NumberOfLocations = The number of locations of memory to be filled with WriteData
  outputs: TRUE if successful
  notes: No error checking for inputed address greater than  memory size
  
  *********************************************************************************/

    int32 Write( int32 StartingAddress, int32 WriteData, int32 NumberOfLocations );                                 



    
/*********************************************************************************
  Routine: Write( int32* DataBuffer, int32 StartingAddress, int32 SizeOfDataBuffer ) 
  Purpose: Write the contents of a data array into the memory
  Parameters
  system: D50
  inputs: DataBuffer   = Pointer to an array to read the write data from
  StartAddress = The Starting address of the  memory to begin writing to
  SizeOfDataBuffer = The number of elements from DataBuffer to write

  outputs: TRUE if successful
  notes: No error checking for EndAddress < StartAddress
  No error checking for inputed addresses larger than  memory size

  *********************************************************************************/

    int32 Write( int32* DataBuffer, int32 StartAddress, int32 SizeOfDataBuffer );    




/*********************************************************************************
  Routine: Clear() 
  Purpose: Clears ( writes a 0x0 ) to all memory locations

  Parameters
  
   system: D100, D50
   inputs:
  outputs: TRUE
    notes: 
  
  *********************************************************************************/
    
    int32 Clear();

    

    
/*********************************************************************************
  Routine: Clear( int32 NumberOfLocations ) 
  Purpose: Clears the memory starting at location 0x0 for NumberOfLocations locations

  Parameters
   system: D100, D50
   inputs: 
           NumberOfLocations = The number of locations of memory to be filled with WriteData
  outputs: boolean, TRUE if NumberOfLocations < Memory Size
    notes: 
  
  *********************************************************************************/

    int32 Clear( int32 NumberOfLocations );


    


/*********************************************************************************
  Routine: Clear( int32 NumberOfLocations ) 
  Purpose: Clears the memory starting at location StartAddress until and including
           EndAddress.

  Parameters
   system: D100, D50
   inputs:
           StartAddress = The starting address of the memory block to clear.
	     EndAddress = The last location of memory to be cleared.

  outputs: boolean, TRUE if StartAddress and EndAddress are between zero and the Max memory Address
    notes: 
  
  *********************************************************************************/

    int32 Clear( int32 StartAddress, int32 EndAddress );


    

    /*********************************************************************************
  Routine: Reset( void ) 
  Purpose: Resets the memory address pointer register to zero.

  Parameters
   system: D100, D50
   inputs: 
          
  outputs: 
    notes: 
  
  *********************************************************************************/

    void Reset( void );



    /*********************************************************************************
  Routine: Diag( ) 
  Purpose: Does a simple test of all locations of the memory.  Writes then reads all zeros, all ones,
           alt zeros, and alt ones patterns.

  Parameters
   system: D100, D50
   inputs: None.
          
  outputs: TREU if diagnostic passes, FALSE if a failure occured
    notes: 
  
  *********************************************************************************/

    const boolean Diag( const dcv_TTestInfoBase* const testInfoIn = NULL );

    /*********************************************************************************
  Routine: WriteAllInstances 
  Purpose: When executing a Write member function instead of writeing to the memory
           instance specified by the member variable Instance all memory instances
	   are writen to.  This member function utilizes the BIALL register in the
	   buss interface board.
           

  Parameters
   system: D100, D50
   inputs: boolean input to enable/disable the write all function
          
  outputs: 
    notes: 
  
  *********************************************************************************/

    void WriteAllInstances( boolean );   //  kept for historic use

    boolean Test( int32 ExpData,  int32 StartAddr, int32 EndAddr, char *DlogText = NULL );
    boolean Test( int32 ExpData,  char *DlogText = NULL );
    boolean Test( int32 *ExpData, int32 StartAddr, int32 EndAddr, char *DlogText = NULL );
    boolean Test( int32 *ExpData, char *DlogText = NULL );
    
    boolean Test( int32 Head, int32 ExpData,  int32 StartAddr, int32 EndAddr, char *DlogText = NULL );
    boolean Test( int32 Head, int32 ExpData,  char *DlogText = NULL );
    boolean Test( int32 Head, int32 *ExpData, int32 StartAddr, int32 EndAddr, char *DlogText = NULL );
    boolean Test( int32 Head, int32 *ExpData, char *DlogText = NULL );

    //  this test is just like operator==( ) except it has the start/stop addresses
    boolean Test( MemoryClass&,
                  const int32 StartAddr,
                  const int32 EndAddr,
                  const char* DlogText = NULL );

    
    boolean operator==( MemoryClass& );
    void SetDataLogger( DiagDatalog* );
    void SetUseDataLogger( boolean );
    
    const boolean  GetUseDataLogger( ) const;
    const boolean  GetInstalled( ) const;
    const int32    GetFormat( ) const;
    const int32    GetNumberOfFails( ) const;

    const int32  GetReadMask( void )  const;
    const int32  GetWriteMask( void ) const;

    const int32  GetMemorySize( void ) const;

    const int32  GetTestMask( void ) const;
    void         SetTestMask( const int32 testMaskIn = 0xFFFFFFFF );
};

#endif



