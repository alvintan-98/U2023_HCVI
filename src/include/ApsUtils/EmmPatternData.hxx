//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: EmmPatternData.hxx
// Created: Jul 30, 1996
// Description:
//
//  08/09/96  -jmd-  Added LoadPatternToBuffer( )




#ifndef EMMPATTERNDATA_HXX
#define EMMPATTERNDATA_HXX

#include <./ApsUtils/PatternDataPrim.hxx>


///////////////////////////////////


class TEmmDVectorPatternData: public TDiskVectorPatternData {
  private:
    int32           *pinMaskDataArray;   // used for Mask memory in TEmmPatternData class

    void         CreatePinMaskDataArray( );
    const int32  FindBitsToShiftToGetEnableData( const int32 );  // pin number
    const int32  FindBitsToShiftToGetMaskData( const int32 );    // pin number
    const int32  GetEnableDataFromEmmData( const int32,   // pin number
                                           const int32 ); // raw data
    const int32  GetMaskDataFromEmmData( const int32,     // pin number
                                         const int32 );   // raw data
  protected:
  public:
    TEmmDVectorPatternData( TFileData*, TPatternInfo*, TDiagObjAttr *diagObjAttrIn = NULL );
    ~TEmmDVectorPatternData( );

    boolean  LoadPatternToMemory( );

    virtual const boolean  LoadPatternToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );

    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distint read buffer
    //  routines.
    virtual const int32  *GetPinEnableDataArray( const int32 pinNumberIn = ~0 );
    virtual const int32  *GetPinMaskDataArray( const int32 pinNumberIn = ~0 );

    //  a call to this GetPinDataArray( ) flags an error
    virtual const int32  *GetPinDataArray( const int32 pinNumberIn = ~0 ); 
};

class TEmmAVectorPatternData: public TArrayVectorPatternData {
  private:
  protected:
  public:
    TEmmAVectorPatternData( TFileData*, TPatternInfo*, TDiagObjAttr *diagObjAttrIn = NULL );
    ~TEmmAVectorPatternData( );

    boolean  LoadPatternToMemory( );

};


// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
