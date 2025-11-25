//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: MemoryPrim.hxx
// Created: Feb 02, 1996
// Description:
//
//  04/24/96 -jmd-  Adding THardwareObjectBase to TShadowMemory
//  05/08/96  -jmd-  Added D50 compatibility.
//  05/10/96  -jmd-  Added TMemoryDgo::Clear( const TDataAddress& );
//  08/02/96  -jmd-  Adding a buffer to TMemoryDgo class
//  08/21/96  -jmd-  Added const to TMemoryDgo::Read( ) return value
//  09/20/96  -jmd-  Replaced ApsBase.hxx include file file to HardwareBase.hxx
//                   and DiagBase.hxx files





#ifndef MEMORYPRIM_HXX
#define MEMORYPRIM_HXX

#include <MemoryClass.hxx>

#include "DiagBase.hxx"
#include "HardwareBase.hxx"

#include <./ApsUtils/ApsAddress.hxx>




//////////////////////////////////////////////////////////////////
/////////////////////////  base classes  /////////////////////////
//////////////////////////////////////////////////////////////////


class TMemoryDgo: public MemoryClass {
  private:
    struct bufferStruct {
        TDataAddress  address;
        int32         data;
    };
    bufferStruct  *buffer;  // an array of bufferSize bufferStructs
    int32          bufferSize;
    boolean        bufferFull;
    boolean        flushBufferWhenFull;

    //  a read error can occur:
    //  1.  When reading from a non-existing buffer
    //  2.  When reading a empty buffer
    //  3.  When there is no matching address in the buffer
    boolean        readError;   
    
    int32          bufferCount;  // number of elements in the buffer
  protected:
  public:
    TMemoryDgo( const reg_names, const reg_names, const int32, const int32 );
    TMemoryDgo( const int32 memorySizeIn,
                const int32 maskIn = 0xFFFFFFFF );  // for pseudo memory objects

    virtual ~TMemoryDgo( );
    
    void  EnableExecuteBit( );
    void  DisableExecuteBit( );   
    
    //boolean  Write( const TDataAddress&, const int32 );
    boolean  Write( const TDataAddress&, TString& );

    //virtual int32  Clear( const TDataAddress& );  // writes a 0x0 to given address

    const int32  Read( const TDataAddress& );

    //  needs to be virtual for TDpmControlInsDataMem class
    virtual boolean  Write( const TDataAddress&, const int32 );

    //  WriteAll( ) is used by the derived classes that have protection on
    //  a field of bits that are covered by the MemoryClass write mask.
    //  In these classes the most-derived Write( ) member will not write to
    //  all of the bits described by MemoryClass::writeMask but only to
    //  those of the derivedClass::writeMask.  Write all will ignore the
    //  derivedClass::writeMask and respect the MemoryClass::writeMask.
    virtual boolean  WriteAll( const TDataAddress&, const int32  );


    //  
    virtual boolean  WriteBuffer( const TDataAddress&, const int32 );
    virtual int32    ReadBuffer( const TDataAddress& );

    const boolean  GetReadError( ) const;

    const boolean  IsBufferFull( ) const;
    const boolean  EnableBuffer( const int32  bufferSizeIn = 10 );
    void           DisableBuffer( );
    const boolean  IsBufferEnabled( ) const;
    
    const boolean  FlushBuffer( );
    void           EnableFlushBufferWhenFull( );
    void           DisableFlushBufferWhenFull( );

    const int32    GetBufferCount( ) const;
};


class TLogMemoryDgo: public TMemoryDgo {
  private:
  protected:
  public:
    TLogMemoryDgo( const reg_names, const reg_names, const int32, const int32 );
    TLogMemoryDgo( const int32, const int32 );  // for pseudo memory objects

    boolean  Test( TLogMemoryDgo&,   //  memory to test against
                   const int32,      //  starting address
                   const int32,      //  ending address
                   const char* dataLoggerTextIn = NULL
                   );
};

//
//  TProtectMemory
//
//  This class is used when you wish to protect the bits that you are
//  not actually writing to.  When writing to this TProtectMemory object
//  your write data will only affect the memory in the bits described by
//  the writeMask member, all remaining bits will be unaffected.
//
class TProtectMemory: public TMemoryDgo {
  private:
    const int32  writeMask;
    int32        currentData;
    void  ReadCurrentData( const int32 );
  protected:
  public:
    TProtectMemory( const reg_names  pointerRegIn, // pointer register
                    const reg_names  memRegIn,     // read/write register
                    const int32      writeMaskIn,  // write mask for interested field
                    const int32      memoryMaskIn, // write mask for all memory bits
                    const int32      memSizeIn     //  memory size
        );     //  memorysize

    virtual boolean  Write( const TDataAddress&, const int32 );

    //  WriteAll( ) will ignore the writeMask and will over-write all bits
    //virtual boolean  WriteAll( const TDataAddress&, const int32  );
};



//  This class is used for two logical memories that are located on
//  the same physical memory device.  This class is needed so that
//  writing to one logical memory does not affect the other logical
//  memory
class TSplitMemory: public TMemoryDgo {
  private:
    int32  writeData;

    int32  DetermineBitsToShift( int32 );  // given a mask calcuate the bits to shift
    void   ShiftData( int32 );             // given a write mask shift the inputted data
  protected:
  public:
    TSplitMemory( const reg_names,   // pointer reg
                  const reg_names,   // read/write reg
                  const int32,       // upper memory mask
                  const int32,       // lower memory mask
                  const int32 );     // memory size

    boolean WriteShiftedData( const TDataAddress&,   // address
                              const int32,           // data
                              int32                  // mask of field to write to
        );
    boolean WriteUnshiftedData( const TDataAddress&, // address
                                const int32,            // data
                                int32                // mask of field to write to
        );
};


//
//  TWriteProtectedMemory
//
//  Class for memory objects that have a write protect bit for writing to
//  the memory
//
/*
class TWriteProtectedMemory: public TMemoryDgo {
  private:
  protected:
  public:
    TWriteProtectedMemory( const reg_names,   // pointer reg
                           const reg_names,   // read/write reg
                           const int32,       // read mask
                           const int32,       // memory size
                           const int32 );     // write protect bit

    virtual  Write( const TDataAddress&, const int32 );
};
*/




// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
