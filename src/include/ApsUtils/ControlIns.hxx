//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: ControlIns.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.


#ifndef CONTROLINS_HXX
#define CONTROLINS_HXX

#include <./ApsUtils/InsPrim.hxx>



///////////////////////////////////////////////////////////////////////
//////////////////////  Control Instructions  /////////////////////////
///////////////////////////////////////////////////////////////////////


class TControlIns: public TDiagBase {
  protected:
    TMemoryDgo         *controlInsMemory;
    TString            insText;
    int32              insCode;
    TDataAddress       insAddress;
    boolean            instructionNotFound;

    virtual boolean  CreateControlInsMemory( ) =0;
    virtual boolean  FindAndSetCode( ) = 0;
  public:
    //    TControlIns( TString& );
    TControlIns( const TString&, const TDataAddress );
    //    ~TControlIns( );

    virtual boolean  ClearPrevious( );
    boolean          WasInstructionFound( );
    virtual boolean  Write( ) = 0;
};

class TCpmControlIns: public TControlIns {
  private:
    const reg_names  insPtrRegister; // = IGSTART;
    const reg_names  insRegister; //    = IGINS;

    boolean          CreateControlInsMemory( );
    boolean          FindAndSetCode( );
  public:
    TCpmControlIns( const TString&, const TDataAddress );

    boolean  ClearPrevious( );
    boolean  Write( );
};

class TDpmControlIns: public TControlIns {
  private:
    const reg_names  insPtrRegister; // = IGSTART ???
    const reg_names  insRegister;    // = DPACM
    const int32      mask;           // = 0x00FFFFFF
    boolean          CreateControlInsMemory( );
    boolean          FindAndSetCode( );
    
  public:
    TDpmControlIns( const TString&, const TDataAddress );

    //boolean  ClearPrevious( );
    boolean  Write( );
};

// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
