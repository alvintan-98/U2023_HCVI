//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: MemoryData.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/24/96  -jmd-  Added TWtmMemoryData and TEmmMemoryData classes
//  07/29/96  -jmd-  Adapted all classes for D50
//  08/02/96  -jmd-  Added WriteToBuffer( ), ReadFromBuffer( )
//  08/07/96  -jmd-  Added TDiagObjAttr




#ifndef MEMORYDATA_HXX
#define MEMORYDATA_HXX


#include <./ApsUtils/PinData.hxx>



////////////////////////////////////////////////////////////////////
////////////////////////  Memory Data Class  ///////////////////////
////////////////////////////////////////////////////////////////////

class TMemoryData: public TDiagBase {
  private:
  protected:
    //TLabel        *label;
    TString             *pinDataString;    // reference
    TDataAddress        dataAddress;
    const TDiagObjAttr  *diagObjAttr;  // reference to DiagObjSource's diagObjAttr
  public:
    //
    //  TMemoryData( )
    //
    //  Expects a string in a format "* HFFFFFFFF H00000000 ... *"
    //
    TMemoryData( TString*, TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TMemoryData( );

    virtual boolean Write( ) = 0;

    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );

    virtual const int32   ReadFromEnableBuffer( const int32 pinNumberIn = ~0 );
    virtual const int32   ReadFromMaskBuffer( const int32 pinNumberIn = ~0 );

};


////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////  Cpm Memory Data  //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

class TCpmMemoryData: public TMemoryData {
  private:
    TCpmPinData     *pinData;
  public:
    TCpmMemoryData( TString*, TDataAddress& );
    ~TCpmMemoryData( );

    boolean Write( );

    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
};


////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////  Dpm Memory Data  //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

class TDpmMemoryData: public TMemoryData {
  private:
    TDpmPinData     *pinData;
  public:
    TDpmMemoryData( TString*, TDataAddress& );
    ~TDpmMemoryData( );

    boolean Write( );

    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
};

////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////  Wtm Memory Data  //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

class TWtmMemoryData: public TMemoryData {
  private:
    TWtmPinData  *pinData;
  protected:
  public:
    TWtmMemoryData( TString*, TDataAddress& );
    ~TWtmMemoryData( );

    boolean  Write( );
    
    virtual const boolean  WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32    ReadFromBuffer( const int32 pinNumberIn = ~0 );

};


////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////  Emm Memory Data  //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

class TEmmMemoryData: public TMemoryData {
  private:
    TEmmPinData  *pinData;
  protected:
  public:
    TEmmMemoryData( TString*, TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TEmmMemoryData( );

    boolean  Write( );

    virtual const boolean  WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32    ReadFromBuffer( const int32 pinNumberIn = ~0 );

    virtual const int32   ReadFromEnableBuffer( const int32 pinNumberIn = ~0 );
    virtual const int32   ReadFromMaskBuffer( const int32 pinNumberIn = ~0 );
};



// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
