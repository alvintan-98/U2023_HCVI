//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: InsPrim.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50


#ifndef INSPRIM_HXX
#define INSPRIM_HXX

#include <./ApsUtils/ApsAddress.hxx>
#include <./ApsUtils/InsInfo.h>
#include <./ApsUtils/GlobalsDgo.hxx>
#include <./ApsUtils/SystemMemory.hxx>





class TInsGroupString: public TString {
  private:
  protected:
  public:
    TInsGroupString( const TString& );
};

class TInstructionString: public TString {
  private:
  protected:
  public:
    TInstructionString( const TString& );
};

class TInstructionGroupList: public TWordList {
  private:
  protected:
  public:
    TInstructionGroupList( const TString&, const char delimiter = ',' );
};




/////////////////////////////////////////////////////////////////////////
/////////////////////   Branch Address  /////////////////////////////////
/////////////////////////////////////////////////////////////////////////


class TBranchAddress: public TAddress, public TDiagBase {
  protected:
    TDataAddress  dataAddress;     // the address of the pattern where the branch address is
  public:
    //    TBranchAddress( const TDataAddress );  // called for instructions with no branch address component
    TBranchAddress( const TString&, const TDataAddress );

    int32  GetBranchAddressValue( ); // Get the int32 representation of the branch address object
};


// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
