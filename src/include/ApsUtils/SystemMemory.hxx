//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: SystemMemory.hxx
// Created: Oct 13, 1995
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/25/96  -jmd-  Adding D50 classes
//  08/02/96  -jmd-  Adding TTesterMemory member functions




#ifndef SYSTEMMEMORY_HXX
#define SYSTEMMEMORY_HXX


#include <./ApsUtils/MemoryPrim.hxx>
#include <./ApsUtils/InstrMemory.hxx>



//////////////////////////////////////////////////////////////////
//////////////////////////  Sequence  ////////////////////////////
//////////////////////////////////////////////////////////////////


class TSequenceMemory {
  private:
    TInstructionMemory  *instructionMemory;
    TInsDataMemory      *insDataMemory;
  protected:
  public:
    TSequenceMemory( );
    ~TSequenceMemory( );

    const TInstructionMemory  *GetInstructionMemory( ) const;
    const TInsDataMemory      *GetInsDataMemory( ) const;
};




//////////////////////////////////////////////////////////////////
//////////////////////////  TimeSet  /////////////////////////////
//////////////////////////////////////////////////////////////////


class TPeriodTimeSetMem: public TMemoryDgo {
  private:
  protected:
  public:
    TPeriodTimeSetMem( );
};


class TLocalTimeSetMem: public TMemoryDgo {
  private:
  protected:
  public:
    TLocalTimeSetMem( );
};

class TTimeSetMemory {
  private:
    TPeriodTimeSetMem  *periodTimeSetMem;
    TLocalTimeSetMem   *localTimeSetMem;
  protected:
  public:
    TTimeSetMemory( );
    ~TTimeSetMemory( );

    const TPeriodTimeSetMem  *GetPeriodTimeSetMem( ) const;
    const TLocalTimeSetMem   *GetLocalTimeSetMem( ) const;
};



class TPeriodTimeSetRefMem: public TMemoryDgo {
  private:
  protected:
  public:
    TPeriodTimeSetRefMem( );
};
    

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  Cpm Wtma Memory  /////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

class TCpmWtmaMemory: public TMemoryDgo {
  private:
  protected:
  public:
    TCpmWtmaMemory( );
};

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  Dpm Wtma Memory  /////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////


class TDpmWtmaMemory: public TMemoryDgo {
  private:
  protected:
  public:
    TDpmWtmaMemory( );
};

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  Spg Wtma Memory  /////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////
////////////////////////////////  Wtm Memory  ////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

class TWtmMemory: public TMemoryDgo  {
  private:
  protected:
  public:
    TWtmMemory( );
};



//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  Cpm Emma Memory  /////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

class TCpmEmmaMemory: public TMemoryDgo  {
  private:
  protected:
  public:
    TCpmEmmaMemory( );
};

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  Dpm Emma Memory  /////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////


class TDpmEmmaMemory: public TMemoryDgo  {
  private:
  protected:
  public:
    TDpmEmmaMemory( );
};

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  Spg Emma Memory  /////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////


class TSpgEmmaMemory: public TMemoryDgo  {
  private:
  protected:
  public:
    TSpgEmmaMemory( );
};

//////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////  Emm Memory  ///////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////


class TEmmMemoryBase: public THardwareObjectBase {
  private:
  protected:
    TMemoryDgo  *maskMemory;
    TMemoryDgo  *enableMemory;

    virtual void  CreateMemories( ) = 0;
  public:
    TEmmMemoryBase( );
    virtual ~TEmmMemoryBase( ) { };

    virtual const boolean  WriteEnable( const TDataAddress&, const int32 );
    virtual const boolean  WriteMask( const TDataAddress&, const int32 );

    virtual const boolean  WriteTheEnableBuffer( const TDataAddress&, const int32 );
    virtual const boolean  WriteTheMaskBuffer( const TDataAddress&, const int32 );

    virtual const int32    ReadTheEnableBuffer( const TDataAddress& );
    virtual const int32    ReadTheMaskBuffer( const TDataAddress& );
    

    //////////////// Enable Memory /////////////////
    virtual const boolean  GetTheEnableReadError( ) const;

    virtual const boolean  IsTheEnableBufferFull( ) const;
    virtual const boolean  EnableTheEnableBuffer( const int32  bufferSizeIn = 10 );
    virtual void           DisableTheEnableBuffer( );
    virtual const boolean  IsTheEnableBufferEnabled( ) const;
    
    virtual const boolean  FlushTheEnableBuffer( );
    virtual void           EnableFlushTheEnableBufferWhenFull( );
    virtual void           DisableFlushTheEnableBufferWhenFull( );

    virtual const int32    GetTheEnableBufferCount( ) const;

    //////////////// Mask Memory //////////////////
    virtual const boolean  GetTheMaskReadError( ) const;
    virtual const boolean  IsTheMaskBufferFull( ) const;
    virtual const boolean  EnableTheMaskBuffer( const int32  bufferSizeIn = 10 );
    virtual void           DisableTheMaskBuffer( );
    virtual const boolean  IsTheMaskBufferEnabled( ) const;
    
    virtual const boolean  FlushTheMaskBuffer( );
    virtual void           EnableFlushTheMaskBufferWhenFull( );
    virtual void           DisableFlushTheMaskBufferWhenFull( );

    virtual const int32    GetTheMaskBufferCount( ) const;

    virtual const int32    GetFormat( ) const;     // enable and mask have same format

    
};

class TCpmEmmMemory: public TEmmMemoryBase  {
  private:
  protected:
    void  CreateMemories( );
  public:
    TCpmEmmMemory( );
    ~TCpmEmmMemory( );
    
};

class TDpmEmmMemory: public TEmmMemoryBase  {
  private:
  protected:
    void  CreateMemories( );
  public:
    TDpmEmmMemory( );
    ~TDpmEmmMemory( );
};



class TEmmMemory: public THardwareObjectBase  {
  private:
    TCpmEmmMemory  cpmEmmMemory;
    TDpmEmmMemory  dpmEmmMemory;
  protected:
  public:
    TEmmMemory( );

    const boolean Write( const TDataAddress&, const int32 );

    const TCpmEmmMemory  *GetCpmEmmMemory( ) const;
    const TDpmEmmMemory  *GetDpmEmmMemory( ) const;
};


//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  Wtm Ref Memory  //////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

class TWtmRefMemory {
  private:
    TWtmMemory      *wtmMemory;
    TCpmWtmaMemory  *cpmWtmaMemory;
    TDpmWtmaMemory  *dpmWtmaMemory;
  protected:
  public:
    TWtmRefMemory( );
    ~TWtmRefMemory( );

    const TCpmWtmaMemory  *GetCpmWtmaMemory( ) const;
    const TDpmWtmaMemory  *GetDpmWtmaMemory( ) const;
    const TWtmMemory      *GetWtmMemory( ) const;
};

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  Emm Ref Memory  //////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

class TEmmRefMemory {
  private:
    TCpmEmmaMemory  *cpmEmmaMemory;
    TDpmEmmaMemory  *dpmEmmaMemory;
    TEmmMemory      *emmMemory;
  protected:
  public:
    TEmmRefMemory( );
    ~TEmmRefMemory( );

    const TCpmEmmaMemory  *GetCpmEmmaMemory( ) const;
    const TDpmEmmaMemory  *GetDpmEmmaMemory( ) const;
    const TEmmMemory     *GetEmmMemory( ) const;
    const TCpmEmmMemory  *GetCpmEmmMemory( ) const;
    const TDpmEmmMemory  *GetDpmEmmMemory( ) const;
};


//////////////////////////////////////////////////////////////////////////////////
/////////////////////////////  Reference Memory  /////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

class TReferenceMemory {
  private:
    TWtmRefMemory  *wtmRefMemory;
    TEmmRefMemory  *emmRefMemory;
  protected:
  public:
    TReferenceMemory( );
    ~TReferenceMemory( );

    const TWtmRefMemory   *GetWtmRefMemory( ) const;
    const TEmmRefMemory   *GetEmmRefMemory( ) const;

    const TCpmWtmaMemory  *GetCpmWtmaMemory( ) const;
    const TDpmWtmaMemory  *GetDpmWtmaMemory( ) const;
    const TWtmMemory      *GetWtmMemory( ) const;

    const TCpmEmmaMemory  *GetCpmEmmaMemory( ) const;
    const TDpmEmmaMemory  *GetDpmEmmaMemory( ) const;
    const TEmmMemory      *GetEmmMemory( ) const;
};


//////////////////////////////////////////////////////////////////
////////////////////////////  Pattern  ///////////////////////////
//////////////////////////////////////////////////////////////////

class TCpmPatternMem: public TMemoryDgo {
  private:
  protected:
  public:
    TCpmPatternMem( );
};

class TDpmPatternMem: public TMemoryDgo {
  private:
  protected:
  public:
    TDpmPatternMem( );
};




class TPatternMemory {
  private:
    TCpmPatternMem  *cpmPatternMem;
    TDpmPatternMem  *dpmPatternMem;
  protected:
  public:
    TPatternMemory( );
    ~TPatternMemory( );

    const TCpmPatternMem   *GetCpmPatternMemory( ) const;
    const TDpmPatternMem   *GetDpmPatternMemory( ) const;
};

//////////////////////////////////////////////////////////////////
////////////////////  Pattern Source Select  /////////////////////
//////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////
//////////////////////////////  Logs  ////////////////////////////
//////////////////////////////////////////////////////////////////



//////////////////////////////////////////////////////////////////
////////////////////////////  Control  ///////////////////////////
//////////////////////////////////////////////////////////////////


class TControlMemory {
  private:
    TSequenceMemory   *sequenceMemory;
    TReferenceMemory  *referenceMemory;
  protected:
  public:
    TControlMemory( );
    ~TControlMemory( );

    const TSequenceMemory   *GetSequenceMemory( ) const;
    const TReferenceMemory  *GetReferenceMemory( ) const;

    const TWtmRefMemory   *GetWtmRefMemory( ) const;
    const TEmmRefMemory   *GetEmmRefMemory( ) const;
};


//////////////////////////////////////////////////////////////////
/////////////////////////  Tester Memory  ////////////////////////
//////////////////////////////////////////////////////////////////


class TTesterMemory {
  private:
    TControlMemory  *controlMemory;
    TPatternMemory  *patternMemory;
  protected:
  public:
    TTesterMemory( );
    ~TTesterMemory( );

    const TControlMemory  *GetControlMemory( ) const;
    const TPatternMemory  *GetPatternMemory( ) const;

    const TSequenceMemory   *GetSequenceMemory( ) const;
    const TReferenceMemory  *GetReferenceMemory( ) const;

    const TCpmPatternMem   *GetCpmPatternMemory( ) const;
    const TDpmPatternMem   *GetDpmPatternMemory( ) const;
};


//////////////////////////////////////////////////////////////////
/////////////////////////  System Memory  ////////////////////////
//////////////////////////////////////////////////////////////////

class TSystemMemory {
  private:
    TTesterMemory  *testerMemory;
  protected:
  public:
    TSystemMemory( );
    ~TSystemMemory( );

    const TTesterMemory  *GetTesterMemory( ) const;

    const TControlMemory  *GetControlMemory( ) const;
    const TPatternMemory  *GetPatternMemory( ) const;
};









// Local Variables:
// mode: c++
// End:
#endif
