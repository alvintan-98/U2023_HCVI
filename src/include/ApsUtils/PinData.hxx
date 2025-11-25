//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: PinData.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/24/96  -jmd-  Added TWtmPinData and TEmmPinData classes
//  07/29/96  -jmd-  Adapted all classes to D50
//  08/02/96  -jmd-  Added WriteToBuffer( )
//  08/07/96  -jmd-  Added Dpm WriteToBuffer( ), ReadFromBuffer( ), added TDiagObjAttr




#ifndef PINDATA_HXX
#define PINDATA_HXX


#include <./ApsUtils/ApsAddress.hxx>
#include <./ApsUtils/FileData.hxx>
#include <./ApsUtils/EnumsDgo.h>
#include <./ApsUtils/SystemMemory.hxx>
#include <./ApsUtils/InsDgo.hxx>
#include <./ApsUtils/DiagObject.hxx>

#include <./ApsUtils/PatternPrim.hxx>





////////////////////////////////////////////////////////////////////
////////////////////////  Pin Data Class  //////////////////////////
////////////////////////////////////////////////////////////////////

class TPinData: public TDiagBase {
  private:
    TWordList  *memoryBankWords;  // holds each of the 32-pin memory banks
    int32      numberOfBanks;
    int32      ReverseBankNumber( const int32 bankNumberIn );
  protected:
    TString&  GetBankWord( const int32 );
    const int32 GetBank( int32 );    // get a bank from the memoryBankWords list
    
    TDataAddress        dataAddress;
    const TDiagObjAttr  *diagObjAttr;  // reference to DiagObjSource's diagObjAttr

  public:
    TPinData( TString&, TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TPinData( );

    const   int32   GetNumberOfBanks( );
    virtual boolean Write( ) = 0;

    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
    
    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distint read buffer
    //  routines.
    virtual const int32   ReadFromEnableBuffer( const int32 pinNumberIn = ~0 );
    virtual const int32   ReadFromMaskBuffer( const int32 pinNumberIn = ~0 );
};


////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////  Cpm Pin Data  ///////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

class TCpmPinData: public TPinData {
  private:
    TCpmPatternMem  *cpmPatternMem;

    TCpmPatternMem  **cpmPatternMemArray;

    const boolean  CreatePatternMemArray( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    const boolean  CreatePatternMemory( );
  public:
    TCpmPinData( TString&, TDataAddress&  );
    ~TCpmPinData( );

    boolean Write( );

    const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
};


////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////  Dpm Pin Data  ///////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

class TDpmPinData: public TPinData {
  private:
    TDpmPatternMem  *dpmPatternMem;

    TDpmPatternMem  **dpmPatternMemArray;

    const boolean  CreatePatternMemArray( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    const boolean  CreatePatternMemory( );
  public:
    TDpmPinData( TString&, TDataAddress&  );
    ~TDpmPinData( );

    boolean Write( );

    const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
};

//      TWtmPinData class
//
//      Accepts a string object in the format like the following:
//
//     * W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111
//       W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111
//       W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111
//       W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111
//       W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111
//       W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111
//       W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111
//       W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 W11111111 *
//
//       Where each bank represents eight pins.  Each pin requires five bits, therefore
//       each char is in base 32 ( "1" = 1 thru "v" = 32 )


////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////  Wtm Pin Data  //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

class TWtmPinData: public TPinData {
  private:
    TWtmMemory  *wtmMemory;

    TWtmMemory  **wtmMemoryArray;

    int32       numberOfMemArrayElements;

    const int32    FindNumberOfMemArrayElements( );

    const boolean  CreateWtmMemArray( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    const boolean  CreateWtmMemory( );

    void CheckWtmBankFormat( const int32 bankNumberIn );
    void CheckWtmBankSize( const TString& bankIn );
    void ConvertBankToScalar( const int32 bankNumberIn,
                              int32  *lower32In,
                              int32  *upper32In );
    const int32 ConvertCharToInteger( const int32 bankNumberIn, const int32 pinCountIn );
    const int32 FormatPinWtmDataToMemoryData( const int32 *wtmDataIn );
    
    
  public:
    TWtmPinData( TString&, TDataAddress& );
    ~TWtmPinData( );

    boolean Write( );

    const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
};


////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////  Emm Pin Data  //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

//      TEmmPinData class
//
//      Accepts a string object in the format like the following:
//
//     * H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 H00000000
//       H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 H00000000
//       H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 H00000000
//       H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 H00000000 *
//
//       Where each bank represents 16 pins.  Each pin requires two bits.
//

class TEmmPinData: public TPinData {
  private:
    TCpmEmmMemory  *cpmEmmMemory;
    TDpmEmmMemory  *dpmEmmMemory;
    
    TCpmEmmMemory  **cpmEmmMemArray;
    TDpmEmmMemory  **dpmEmmMemArray;

    int32          numberOfCpmMemArrayElements;
    int32          numberOfDpmMemArrayElements;

    const int32    FindNumberOfMemArrayElements( );
    const boolean  CreateEmmMemArray( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    
    const int32  GetEnableData( const int32 );
    const int32  GetMaskData( const int32 );
    void         SetMemoryInstance( const int32 );
    void         WriteEmmMemory( const TDataAddress&,
                                 const int32,   // lower32
                                 const int32    // upper32
                                 );
    void         WriteEmmBufferMemory( const int32,   // bank number
                                 const TDataAddress&,
                                 const int32,   // lower32
                                 const int32    // upper32
                                 );

    void CreateEmmMemory( );

  public:
    TEmmPinData( TString&, TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TEmmPinData( );

    boolean        Write( );
    const boolean  WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );

    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distint read buffer
    //  routines.
    virtual const int32   ReadFromEnableBuffer( const int32 pinNumberIn = ~0 );
    virtual const int32   ReadFromMaskBuffer( const int32 pinNumberIn = ~0 );

};





// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
