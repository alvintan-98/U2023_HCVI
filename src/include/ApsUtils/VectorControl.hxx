//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: VectorControl.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50


#ifndef VECTORCONTROL_HXX
#define VECTORCONTROL_HXX


#include <./ApsUtils/EmmWtmRef.hxx>





//////////////////////////////////////////////////////////////
//////////////////// Vector Control //////////////////////////  
//////////////////////////////////////////////////////////////

class TVectorControl: public TDiagBase {
  private:
  protected:
    char                  insBuf[ 256 ];
    TString               vectorControlString;
    
    TDataAddress           dataAddress;

    boolean  ExtractInsGroup( );
    
  public:
    TVectorControl( TString&, TDataAddress& );
    virtual ~TVectorControl( );

    virtual boolean  Write( ) = 0;
};

class TPinVectorControl: public TVectorControl {
  private:
  protected:
    char     wtmRefBuf[ 80 ];
    char     emmRefBuf[ 80 ];
    
    boolean  ExtractEmmRef( );
    boolean  ExtractWtmRef( );
  public:
    TPinVectorControl( TString&, TDataAddress& );
};

class TCpmVectorControl: public TPinVectorControl {
  private:
    TCpmWtmaMemory    *cpmWtmaMemory;   //  local object
    TCpmEmmaMemory    *cpmEmmaMemory;   //  local object
    TCpmWtmRef        *wtmRef;          //  local object
    TCpmEmmRef        *emmRef;          //  local object
    TCpmInstructions  *instructions;    //  local object
  protected:
  public:
    TCpmVectorControl( TString&, TDataAddress& );
    ~TCpmVectorControl( );

    boolean  Write( );
};

class TDpmVectorControl: public TPinVectorControl {
  private:
    TDpmWtmaMemory    *dpmWtmaMemory;
    TDpmEmmaMemory    *dpmEmmaMemory;
    TDpmWtmRef        *wtmRef;
    TDpmEmmRef        *emmRef;
    TDpmInstructions  *instructions;
  protected:
  public:
    TDpmVectorControl( TString&, TDataAddress& );
    ~TDpmVectorControl( );

    boolean  Write( );
};

// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
