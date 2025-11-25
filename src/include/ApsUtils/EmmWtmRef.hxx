//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: EmmWtmRef.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50


#ifndef EMMWTMREF_HXX
#define EMMWTMREF_HXX


#include <./ApsUtils/MemoryData.hxx>



////////////////////////////////////////////////////////////////////
///////////////////////////  Wtm Classes  //////////////////////////
////////////////////////////////////////////////////////////////////

class TWtmRefString: public TString {
  private:
  protected:
  public:
    TWtmRefString( const TString& );
};

class TWtmRefData: public TString, public TRangeInclusiveInt {
  private:
  protected:
  public:
    TWtmRefData( const TWtmRefString&, const int32 );
};

class TCpmWtmRefData: public TWtmRefData {
  private:
  protected:
  public:
    TCpmWtmRefData( const TWtmRefString& );
};

class TDpmWtmRefData: public TWtmRefData {
  private:
  protected:
  public:
    TDpmWtmRefData( const TWtmRefString& );
};



class TWtmRef: public TDiagBase {
  private:
  protected:
    TDataAddress  dataAddress;
  public:
    TWtmRef( const TDataAddress& );

    virtual boolean  Write( ) = 0;
};

class TCpmWtmRef: public TWtmRef {
  private:
    TCpmWtmaMemory  *cpmWtmaMemory;
    TCpmWtmRefData   wtmRefData;
  protected:
  public:
    TCpmWtmRef(  TCpmWtmaMemory*, const TWtmRefString&, const TDataAddress& );

    boolean  Write( );
};

class TDpmWtmRef: public TWtmRef {
  private:
     TDpmWtmaMemory  *dpmWtmaMemory;
    TDpmWtmRefData        wtmRefData;
  protected:
  public:
    TDpmWtmRef(  TDpmWtmaMemory*, const TWtmRefString&, const TDataAddress& );

    boolean  Write( );
};


////////////////////////////////////////////////////////////////////
///////////////////////////  Emm Classes  //////////////////////////
////////////////////////////////////////////////////////////////////

class TEmmRefString: public TString {
  private:
  protected:
  public:
    TEmmRefString( const TString& );
};

class TEmmRefData: public TString, public TRangeInclusiveInt {
  private:
  protected:
  public:
    TEmmRefData( const TEmmRefString&, const int32 );
};

class TCpmEmmRefData: public TEmmRefData {
  private:
  protected:
  public:
    TCpmEmmRefData( const TEmmRefString& );
};

class TDpmEmmRefData: public TEmmRefData {
  private:
  protected:
  public:
    TDpmEmmRefData( const TEmmRefString& );
};


class TEmmRef: public TDiagBase  {
  private:
  protected:
    TDataAddress  dataAddress;
  public:
    TEmmRef( const TDataAddress& );

    virtual boolean  Write( ) = 0;
};

class TCpmEmmRef: public TEmmRef {
  private:
     TCpmEmmaMemory  *cpmEmmaMemory;
    TCpmEmmRefData        emmRefData;
  protected:
  public:
    TCpmEmmRef(  TCpmEmmaMemory*, const TEmmRefString&, const TDataAddress& );

    boolean  Write( );
};

class TDpmEmmRef: public TEmmRef {
  private:
     TDpmEmmaMemory  *dpmEmmaMemory;
    TDpmEmmRefData    emmRefData;
  protected:
  public:
    TDpmEmmRef(  TDpmEmmaMemory*, const TEmmRefString&, const TDataAddress& );

    boolean  Write( );
};


// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
