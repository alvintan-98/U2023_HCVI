//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: WtmPatternData.hxx
// Created: Jul 30, 1996
// Description:
//




#ifndef WTMPATTERNDATA_HXX
#define WTMPATTERNDATA_HXX

#include <./ApsUtils/PatternDataPrim.hxx>



///////////////////////////////////


class TWtmDVectorPatternData: public TDiskVectorPatternData {
  private:
    const int32  FindBitsToShift( const int32 pinNumberIn );
    const int32  FormatRawWtmData( const int32,     // pin number
                                   const int32 );   // raw data
  protected:
  public:
    TWtmDVectorPatternData( TFileData*,
                            TPatternInfo*,
                            TDiagObjAttr *diagObjAttrIn = NULL );
    ~TWtmDVectorPatternData( );

    boolean                LoadPatternToMemory( );
    virtual const boolean  LoadPatternToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32    *GetPinDataArray( const int32 pinNumberIn = ~0 ); 
};

class TWtmAVectorPatternData: public TArrayVectorPatternData {
  private:
  protected:
  public:
    TWtmAVectorPatternData( TFileData*,
                            TPatternInfo*,
                            TDiagObjAttr *diagObjAttrIn = NULL );
    ~TWtmAVectorPatternData( );

    boolean  LoadPatternToMemory( );
};



// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
