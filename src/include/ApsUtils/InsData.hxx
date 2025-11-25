//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: InsData.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50



#ifndef INSDATA_HXX
#define INSDATA_HXX

#include <./ApsUtils/InsPrim.hxx>


///////////////////////////////////////////////////////////////////////
///////////////////////  Instruction Data  ////////////////////////////
///////////////////////////////////////////////////////////////////////

class TInsData: public TDiagBase {
  protected:
    TString       insDataText;
    TDataAddress  insDataAddress;
    int32         insDataValue;
    TMemoryDgo    *insDataMemory;
  public:
    //    TInsData( const TDataAddress );  // called for instructions with no instruction data component
    TInsData( const TString&, const TDataAddress );
    TInsData( const int32, const TDataAddress );
    virtual ~TInsData( );

    virtual boolean  ClearPrevious( );
    virtual boolean  Write( );    // can be redefined, if needed, in it's derived classes
};

class TControlInsData: public TInsData {
  private:
  protected:
  public:
    TControlInsData( const TString&, const TDataAddress );
};


class TCpmControlInsData: public TControlInsData {
  private:
    boolean  FindAndSetCode( );      // in the case of MODE and FLAG instructions create the dataValue
  public:
    TCpmControlInsData( const TString&, const TDataAddress );
    ~TCpmControlInsData( );
    //boolean Write( );
};

class TDpmControlInsData: public TControlInsData {
  private:
  public:
    TDpmControlInsData( const TString&, const TDataAddress );
    ~TDpmControlInsData( );
    //boolean Write( );
};

////////////////////////////////////////////////////////////////////////////////
//////////////////////  Pattern Instruction Data  //////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class TPatternInsData: public TInsData {
  private:
  protected:
  public:
    TPatternInsData( const TString&, const TDataAddress );
};

class TDpmPatternInsData: public TPatternInsData {
  private:
  public:
    TDpmPatternInsData( const TString&, const TDataAddress );
    ~TDpmPatternInsData( );
    //boolean Write( );
};



// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
