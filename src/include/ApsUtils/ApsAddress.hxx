//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: ApsAddress.hxx
// Created: Mar 21, 1996
// Description:
//
//  07/29/96  -jmd-  Adapted all classes to D50
//  08/05/96  -jmd-  Added TDataAddress::operator==( )
//  09/20/96  -jmd-  Mods to use DiagLib files





#ifndef APSADDRESS_HXX
#define APSADDRESS_HXX


#include "DiagString.hxx"
#include "PrimitivesDgo.hxx"
#include "DiagAddress.hxx"




class TLoadAddress: public TAddress {
  private:
  public:
    TLoadAddress( const int32 loadAddressIn = kLoadAddressDefault );
    TLoadAddress( const TLoadAddress& );
    TLoadAddress( const char * );

    //TLoadAddress& operator=( const TDataAddress& );
};




boolean
dg_write_int( const reg_names,
              const int32,
              const TDataAddress&,
              const int32 errorCode = NULL );

boolean
dg_write_int( const TRegisterDgo,
              const int32,
              const TDataAddress&,
              const int32 errorCode = NULL );




boolean
dg_write_block_int( const reg_names,
                    const int32,
                    const TDataAddress&,
                    const int32 errorCode = NULL );

boolean
dg_write_block_int( const TRegisterDgo,
                    const int32,
                    const TDataAddress&,
                    const int32 errorCode = NULL );




// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

