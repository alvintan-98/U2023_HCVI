//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: PatternDataLine.hxx
// Created: Nov 13, 1995
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/24/96  -jmd-  Added TWtmDataLine and TEmmDataLine
//  07/29/96  -jmd-  Adapted all classes for D50
//  08/02/96  -jmd-  Added WriteToBuffer( ), ReadFromBuffer( )
//  08/07/96  -jmd-  Added Dpm WriteToBuffer( ), ReadFromBuffer( ),
//                   completed Wtm and Emm data line classes, added TDiagObjAttr



#ifndef PATTERNDATALINE_HXX
#define PATTERNDATALINE_HXX

#include <./ApsUtils/VectorControl.hxx>



//////////////////////////////////////////////////////////////////////
///////////////////////  Data Line Classes  //////////////////////////
//////////////////////////////////////////////////////////////////////


class TDataLine: public TDiagBase {
  private:
  protected:
    TDataAddress        dataAddress;
    TString             dataLineString;
    const TDiagObjAttr  *diagObjAttr;  // reference to TDiagObjSource's diagObjAttr

  public:
    TDataLine( const TString&, const TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TDataLine( );

    virtual boolean Write( ) = 0;
    
    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );

    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distint read buffer
    //  routines.
    virtual const int32   ReadFromEnableBuffer( const int32 pinNumberIn = ~0 );
    virtual const int32   ReadFromMaskBuffer( const int32 pinNumberIn = ~0 );
};


//////////////////////////////////////////////////////////////////////
///////////////////////  Vector Data Line  ///////////////////////////
//////////////////////////////////////////////////////////////////////

//
//  TVectorDataLine
//
//  Accepts one of the two following string formats:
//
//  "<JMP 1234, DC1, SDP>"   ( APS vector )
//
//   or
//
//  "* HFFFFFFFF H00000000 ...* 1  2  <JMP 1234, DC1, SDP>"
//
class TVectorDataLine: virtual public TDataLine {
  private:
  protected:
    //  ExtractVectorControl( )
    //  removes " 1  2  <JMP 1234, DC1, SDP>"
    //  from "* HFFFFFFFF H00000000 ...* 1  2  <JMP 1234, DC1, SDP>"
    TString  *vectorControlString;  //  holds the extracted " 1  2  <JMP 1234, DC1, SDP>"
    boolean  ExtractVectorControl( );

  public:
    TVectorDataLine( const TString&, const TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TVectorDataLine( );

    virtual boolean Write( ) = 0;
};


//////////////////////////////////////////////////////////////////////
/////////////////////////  Pin Data Line  ////////////////////////////
//////////////////////////////////////////////////////////////////////


class TPinDataLine: virtual public TDataLine {
  private:
  protected:
    //  ExtractMemoryData( )
    //  removes " HFFFFFFFF H00000000 ..."
    //  from "* HFFFFFFFF H00000000 ...* 1  2  <JMP 1234, DC1, SDP>"
    TString  *memoryDataString;     //  will hold the " HFFFFFFFF H00000000 ... "
    boolean  ExtractMemoryData( );
  public:
    TPinDataLine( const TString&, const TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TPinDataLine( );
};


//////////////////////////////////////////////////////////////////////
/////////////////////  Pin Vector Data Line  /////////////////////////
//////////////////////////////////////////////////////////////////////

class TPinVectorDataLine: public TVectorDataLine, public TPinDataLine {
  private:
  protected:
  public:
    TPinVectorDataLine( const TString&, const TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
};


//////////////////////////////////////////////////////////////////////
/////////////////////  Cpm Vector Data Line  /////////////////////////
//////////////////////////////////////////////////////////////////////

class TCpmVectorDataLine: public TPinVectorDataLine {
  private:
    TCpmVectorControl  *cpmVectorControl;
    TCpmMemoryData     *cpmMemoryData;
  protected:
  public:
    TCpmVectorDataLine( const TString&, const TDataAddress& );
    ~TCpmVectorDataLine( );

    boolean  Write( );
    
    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
};


//////////////////////////////////////////////////////////////////////
/////////////////////  Dpm Vector Data Line  /////////////////////////
//////////////////////////////////////////////////////////////////////


class TDpmVectorDataLine: public TPinVectorDataLine {
  private:
    TDpmVectorControl  *dpmVectorControl;
    TDpmMemoryData     *dpmMemoryData;
  protected:
  public:
    TDpmVectorDataLine( const TString&, const TDataAddress& );
    ~TDpmVectorDataLine( );

    boolean  Write( );

    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
};

//////////////////////////////////////////////////////////////////////
///////////////////////  Wtm Pin  Data Line  /////////////////////////
//////////////////////////////////////////////////////////////////////

class TWtmDataLine: public TPinDataLine {
  private:
    TWtmMemoryData  *wtmMemoryData;
  protected:
  public:
    TWtmDataLine( const TString&, const TDataAddress& );
    ~TWtmDataLine( );

    boolean  Write( );

    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );
};

//////////////////////////////////////////////////////////////////////
////////////////////////  Emm Pin Data Line  /////////////////////////
//////////////////////////////////////////////////////////////////////

class TEmmDataLine: public TPinDataLine {
  private:
    TEmmMemoryData  *emmMemoryData;
  protected:
  public:
    TEmmDataLine( const TString&, const TDataAddress&, const TDiagObjAttr *diagObjAttrIn = NULL );
    ~TEmmDataLine( );

    boolean  Write( );

    virtual const boolean WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32   ReadFromBuffer( const int32 pinNumberIn = ~0 );

    virtual const int32   ReadFromEnableBuffer( const int32 pinNumberIn = ~0 );
    virtual const int32   ReadFromMaskBuffer( const int32 pinNumberIn = ~0 );
};



// Local Variables:
// mode: c++
// End:
#endif
