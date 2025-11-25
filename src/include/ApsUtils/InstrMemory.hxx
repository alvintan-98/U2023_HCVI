//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: InstrMemory.hxx
// Created: Feb 02, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50
//  08/21/96  -jmd-  Added THardwareObjectBase to TApsPatternInsMemory class
//  09/23/96  -jmd-  Mods to utilize DiagLib/HarwareBase.hxx file
//  12/03/96  -jmd-  Port to NT
//  01/06/96  -jmd-  mods for DNT TDpmControlInsMemory





#ifndef INSTRMEMORY_HXX
#define INSTRMEMORY_HXX



#include <./ApsUtils/MemoryPrim.hxx>


//#define DG_MAX_WTM_SIZE      EV_MAX_WTM_SIZE + 32
#define EV_MAX_SPM_SIZE       EV_MAX_DPM_SIZE
#define EV_MAX_APM_SIZE            256

//////////////////////////////////////////////////////////////////



class TCpmControlInsMemory: public TMemoryDgo {
  private:
  protected:
  public:
    TCpmControlInsMemory( );
};



class TDpmControlInsMemory:  public TProtectMemory {
  private:
    TProtectMemory  BCycleMemory;
  protected:
  public:
    TDpmControlInsMemory( );

    boolean  Write( const TDataAddress&, const int32 );
    boolean  WriteACycle( const TDataAddress&, const int32 );
    boolean  WriteBCycle( const TDataAddress&, const int32 );
};



class TDpmPatternInsMemory:  public TProtectMemory {
  private:
    TProtectMemory  BCycleMemory;
  protected:
  public:
    TDpmPatternInsMemory( );

    boolean  Write( const TDataAddress&, const int32 );
    boolean  WriteACycle( const TDataAddress&, const int32 );
    boolean  WriteBCycle( const TDataAddress&, const int32 );
};



class TInstructionMemory {
  private:
    TCpmControlInsMemory  *cpmInsMemory;
    TDpmControlInsMemory  *dpmInsMemory;
  protected:
  public:
    TInstructionMemory( );
    ~TInstructionMemory( );
};




//////////////////////////////////////////////////////////////////
/////////////////////  Instruction Data  /////////////////////////
//////////////////////////////////////////////////////////////////

class TCpmControlInsDataMem: public TMemoryDgo {
  private:
  protected:
  public:
    TCpmControlInsDataMem( );
};

typedef TCpmControlInsDataMem TCpmPatternInsDataMem;

/////////////////////////////////////////////////////////////////////

class TDpmControlInsDataMem:  public TProtectMemory {
  private:
    TProtectMemory  BCycleMemory;
  protected:
  public:
    TDpmControlInsDataMem( );

    boolean  Write( const TDataAddress&, const int32 );
    boolean  WriteACycle( const TDataAddress&, const int32 );
    boolean  WriteBCycle( const TDataAddress&, const int32 );
};


/////////////////////////////////////////////////////////////////////


class TDpmPatternInsDataMem:  public TProtectMemory {
  private:
    TProtectMemory  BCycleMemory;
  protected:
  public:
    TDpmPatternInsDataMem( );

    boolean  Write( const TDataAddress&, const int32 );
    boolean  WriteACycle( const TDataAddress&, const int32 );
    boolean  WriteBCycle( const TDataAddress&, const int32 );
};



class TControlInsDataMemory {
  private:
    TCpmControlInsDataMem  *cpmControlInsDataMem;
    TDpmControlInsDataMem  *dpmControlInsDataMem;
  protected:
  public:
    TControlInsDataMemory( );
    ~TControlInsDataMemory( );
};
class TPatternInsDataMemory {
  private:
    TCpmPatternInsDataMem  *cpmPatternInsDataMem;
    TDpmPatternInsDataMem  *dpmPatternInsDataMem;
  protected:
  public:
    TPatternInsDataMemory( );
    ~TPatternInsDataMemory( );
};
class TInsDataMemory {
  private:
    TControlInsDataMemory  *controlInsDataMem;
    TPatternInsDataMemory  *patternInsDataMem;
  protected:
  public:
    TInsDataMemory( );
    ~TInsDataMemory( );
};



// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
