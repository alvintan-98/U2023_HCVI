//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: PatternDgo.hxx
// Created: Oct 11, 1995
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/24/96  -jmd-  Added TWtmPattern and TEmmPattern classes
//  07/29/96  -jmd-  Adapted all classes for D50
//  08/02/96  -jmd-  Added WriteToBuffer( ), GetPinDataArray( )




#ifndef PATTERNDGO_HXX
#define PATTERNDGO_HXX

#include <./ApsUtils/CpmPatternData.hxx>
#include <./ApsUtils/DpmPatternData.hxx>
#include <./ApsUtils/WtmPatternData.hxx>
#include <./ApsUtils/EmmPatternData.hxx>




////////////////////////////////////////////////////////////////
////////////////  Pattern_dgo  Derivations  ////////////////////
////////////////////////////////////////////////////////////////

//
//  TPattern_dgo
//
//  When a derivative of TPattern_dgo is constructed the current
//  TFileData object will have the file positon just after the line
//  "Type = (TPatternType);"
//
//  At this point the TPattern_dgo object can go ahead and fill in
//  all of the members of the TPatternInfo object from the source
//  file
//
class TPattern_dgo: public TDiagObj {
  private:
  protected:
    TPatternType         patternType;
    TPatternData        *patternData;
    TPatternInfo        *patternInfo;
    TDiagObjAttr        *diagObjAttr;  // reference to TDiagObjSource's diagObjAttr

    //boolean  IntializePatternInfo( );
  public:
    TPattern_dgo( TFileData *,
                  TDiagObjType&,
                  TDiagObjName&,
                  TPatternType&,
                  TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TPattern_dgo( );
    boolean Write( );

    virtual const boolean  WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32    *GetPinDataArray( const int32 pinNumberIn = ~0 );  // pin in tilda format

    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distinct read buffer
    //  routines.
    virtual const int32  *GetPinEnableDataArray( const int32 pinNumberIn = ~0 );
    virtual const int32  *GetPinMaskDataArray( const int32 pinNumberIn = ~0 );
    
};


/////////////////////////////////////
////////  Vector Pattern ////////////
/////////////////////////////////////


class TVectorPattern: public TPattern_dgo {
  private:
  protected:
  public:
    TVectorPattern( TFileData *,
                    TDiagObjType&,
                    TDiagObjName&,
                    TPatternType&,
                    TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TVectorPattern( );
};


/////////////////////////////////////
///////////  Cpm Pattern ////////////
/////////////////////////////////////

class TCpmDiskVectorPattern: public TVectorPattern {
  private:
  protected:
  public:
    TCpmDiskVectorPattern( TFileData *,
                           TDiagObjType&,
                           TDiagObjName&,
                           TPatternType&,
                           TDiagObjAttr *diagObjAttrIn = NULL );
    ~TCpmDiskVectorPattern( );
};


class TCpmArrayVectorPattern: public TVectorPattern {
  private:
  protected:
  public:
    TCpmArrayVectorPattern( TFileData *,
                            TDiagObjType&,
                            TDiagObjName&,
                            TPatternType&,
                            TDiagObjAttr *diagObjAttrIn = NULL );
    ~TCpmArrayVectorPattern( );
};


/////////////////////////////////////
///////////  Dpm Pattern ////////////
/////////////////////////////////////

class TDpmDiskVectorPattern: public TVectorPattern {
  private:
  protected:
  public:
    TDpmDiskVectorPattern( TFileData *,
                           TDiagObjType&,
                           TDiagObjName&,
                           TPatternType&,
                           TDiagObjAttr *diagObjAttrIn = NULL );
    ~TDpmDiskVectorPattern( );
};

class TDpmArrayVectorPattern: public TVectorPattern {
  private:
  protected:
  public:
    TDpmArrayVectorPattern( TFileData *,
                            TDiagObjType&,
                            TDiagObjName&,
                            TPatternType&,
                            TDiagObjAttr *diagObjAttrIn = NULL );
    ~TDpmArrayVectorPattern( );
};

/////////////////////////////////////
///////////  Wtm Pattern ////////////
/////////////////////////////////////

class TWtmPattern: public TVectorPattern {
  private:
  protected:
  public:
    TWtmPattern(  TFileData *,
                  TDiagObjType&,
                  TDiagObjName&,
                  TPatternType&,
                  TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TWtmPattern( );
};

class TWtmDiskPattern: public TWtmPattern {
  private:
  protected:
  public:
    TWtmDiskPattern( TFileData *,
                     TDiagObjType&,
                     TDiagObjName&,
                     TPatternType&,
                     TDiagObjAttr *diagObjAttrIn = NULL );
    ~TWtmDiskPattern( );
};

class TWtmArrayPattern: public TWtmPattern {
  private:
  protected:
  public:
    TWtmArrayPattern( TFileData *,
                      TDiagObjType&,
                      TDiagObjName&,
                      TPatternType&,
                      TDiagObjAttr *diagObjAttrIn = NULL );
    ~TWtmArrayPattern( );
};



/////////////////////////////////////
///////////  Emm Pattern ////////////
/////////////////////////////////////

class TEmmPattern: public TVectorPattern {
  private:
  protected:
  public:
    TEmmPattern(  TFileData *,
                  TDiagObjType&,
                  TDiagObjName&,
                  TPatternType&,
                  TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TEmmPattern( );
};

class TEmmDiskPattern: public TEmmPattern {
  private:
  protected:
  public:
    TEmmDiskPattern( TFileData *,
                     TDiagObjType&,
                     TDiagObjName&,
                     TPatternType&,
                     TDiagObjAttr *diagObjAttrIn = NULL );
    ~TEmmDiskPattern( );

    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distinct read buffer
    //  routines.
    virtual const int32  *GetPinEnableDataArray( const int32 pinNumberIn = ~0 );
    virtual const int32  *GetPinMaskDataArray( const int32 pinNumberIn = ~0 );
    
};

class TEmmArrayPattern: public TEmmPattern {
  private:
  protected:
  public:
    TEmmArrayPattern( TFileData *,
                      TDiagObjType&,
                      TDiagObjName&,
                      TPatternType&,
                      TDiagObjAttr *diagObjAttrIn = NULL );
    ~TEmmArrayPattern( );
};



// Local Variables:
// mode: c++
// End:
#endif
