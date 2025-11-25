//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: CpmPatternData.hxx
// Created: Feb 03, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50
//  08/02/96  -jmd-  Added TCpmDVectorPatternData::LoadPatternToBuffer( )
//  08/07/96  -jmd-  Moved GetPinDataArray( ) to base class




#ifndef CPMPATTERNDATA_HXX
#define CPMPATTERNDATA_HXX

#include <./ApsUtils/PatternDataPrim.hxx>


///////////////////////////////////


class TCpmDVectorPatternData: public TDiskVectorPatternData {
  private:
  protected:
  public:
    TCpmDVectorPatternData( TFileData*,
                            TPatternInfo*,
                            const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TCpmDVectorPatternData( );

    boolean  LoadPatternToMemory( );
    
    virtual const boolean  LoadPatternToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );

};

class TCpmAVectorPatternData: public TArrayVectorPatternData {
  private:
  protected:
  public:
    TCpmAVectorPatternData( TFileData*,
                            TPatternInfo*,
                            const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TCpmAVectorPatternData( );

    boolean  LoadPatternToMemory( );
};


// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
