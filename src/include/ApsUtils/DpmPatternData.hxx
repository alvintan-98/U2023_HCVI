//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: DpmPatternData.hxx
// Created: Feb 03, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50
//  08/02/96  -jmd-  Added TDpmDVectorPatternData::LoadPatternToBuffer( )



#ifndef DPMPATTERNDATA_HXX
#define DPMPATTERNDATA_HXX

#include <./ApsUtils/PatternDataPrim.hxx>


///////////////////////////////////


class TDpmDVectorPatternData: public TDiskVectorPatternData {
  private:
  protected:
  public:
    TDpmDVectorPatternData( TFileData *,
                            TPatternInfo*,
                            const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TDpmDVectorPatternData( );

    boolean  LoadPatternToMemory( );
    
    virtual const boolean  LoadPatternToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );

    //  updates the pinDataArray with one pins' pin hi/low data.
    //const int32  *GetPinDataArray( const int32 pinNumberIn = ~0 );  // pin in tilda format

};

class TDpmAVectorPatternData: public TArrayVectorPatternData {
  private:
  protected:
  public:
    TDpmAVectorPatternData( TFileData *,
                            TPatternInfo*,
                            const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TDpmAVectorPatternData( );

    boolean  LoadPatternToMemory( );
};


// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
