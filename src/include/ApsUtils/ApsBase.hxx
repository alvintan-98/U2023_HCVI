//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: ApsBase.hxx
// Created: Mar 21, 1996
// Description:
//
//  09/09/96  -jmd-  Added Tpa conversion functions to THardwareObjectBase class
//  09/18/96  -jmd-  Added THardwareObjectBase::operator==( ) and operator=( )
//  07/30/97 -jmd-  Replace rtls_stubs.h with tm_globals.hxx



#ifndef APSBASE_HXX
#define APSBASE_HXX

//#include <./ApsUtils/PrimitivesDgo.hxx>

#include <rtus_bit_codes.h>
#include <tm_globals.hxx>
#include <rtts_stubs.h>
#include <stdlib.h>

#include <./ApsUtils/GlobalsDgo.hxx>




class TDiagBase {
  private:

  protected:
    boolean  Debug;
    boolean  Statux;
    boolean  Trace;

    const void TracePos( char *memberName = NULL,
                         char *file = NULL,
                         int32 line = 0 ) const;

    virtual boolean Initialize( void );
    
  public:
    TDiagBase( );
    //virtual void    Display( void )    { };
};

class THardwareObjectBase {
  private:
  protected:
    ev_tpa_num  tpaNumber;
    int32       instance;
    boolean     writeAllInstances;

    const int32       ConvertTpaEnumToInteger( const ev_tpa_num tpaEnumIn ) const;
    const ev_tpa_num  ConvertTpaIntegerToEnum( const int32 tpaNumberIn ) const;
  public:
    THardwareObjectBase( const ev_tpa_num tpaNumberIn = TPA_0,
                         const int32 instanceIn = ~0 );
    THardwareObjectBase( const THardwareObjectBase& );
    
    //virtual ~THardwareObjectBase( ) = 0;

    boolean  SetTpaNumber( const ev_tpa_num );
    boolean  SetInstance( const int32 );

    //virtual boolean        SetTpaNumber( const ev_tpa_num );
    //virtual boolean        SetInstance( const int32 );
    //virtual const boolean  EnableWriteAllInstances( void );
    //virtual const boolean  DisableWriteAllInstances( void );

    const boolean  EnableWriteAllInstances( void );
    const boolean  DisableWriteAllInstances( void );
    const boolean  IsWriteAllInstancesEnabled( void );
    const boolean  GetWriteAllInstances( void );
    
    const ev_tpa_num  GetTpaNumber( ) const { return tpaNumber; };
    const int32       GetInstance( )  const { return instance; };

    const boolean               operator==( const THardwareObjectBase& ) const;
    const THardwareObjectBase&  operator=( const THardwareObjectBase& );
    
};



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

