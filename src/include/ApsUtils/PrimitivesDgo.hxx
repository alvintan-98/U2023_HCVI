//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: PrimitivesDgo.hxx
// Created: Oct 03, 1995
// Description:
//
// History:
// 02/09/96  -jmd-  added TDataAddress::operator+( )
// 02/16/96  -jmd-  added TString::ExtractWordUntilDelimiter( )
// 02/23/96  -jmd-  made TDataAddress::operator+ and | const
// 04/22/96  -jmd-  added THardwareObjectBase to TRegisterDgo class, write all instances
// 05/09/96  -jmd-  Added TRegisterDgo::GetRegisterTextName( ), useRawData
// 09/05/96  -jmd-  Added TRegisterDgo::GetBitsToShift( )
// 09/18/96  -jmd-  Added TRegisterDgo::operator=( ) and CheckIfInstalled( )





#ifndef PRIMITIVESDGO_HXX
#define PRIMITIVESDGO_HXX


#include <./ApsUtils/ApsAssert.hxx>
#include <./ApsUtils/ApsBase.hxx>
#include <./ApsUtils/GlobalsDgo.hxx>



/////////////////////////////////////////////////////////////////////////
////////////////////////  Register Read/Write  //////////////////////////
/////////////////////////////////////////////////////////////////////////

class TRegisterDgo;    // dummy declaration, defined later in this file


boolean
dg_write_int( const reg_names,
              const int32,
              const int32,
              const int32 errorCode = NULL );

boolean
dg_write_int( const TRegisterDgo,
              const int32,
              const int32,
              const int32 errorCode = NULL );


boolean
dg_write_block_int( const reg_names,
                    const int32,
                    const int32,
                    const int32 errorCode = NULL );

boolean
dg_write_block_int( const TRegisterDgo,
                    const int32,
                    const int32,
                    const int32 errorCode = NULL );

void
dg_FlushBuffer( void );



int32
dg_read_int( const reg_names, const ev_tpa_num tpaNumber = TPA_0, const int32 instance = ~0 );

int32
dg_read_int( const TRegisterDgo, const ev_tpa_num tpaNumber = TPA_0, const int32 instance = ~0 );






/////////////////////////////////////////////////////////////////////////
///////////////////////////  Range Class  ///////////////////////////////
/////////////////////////////////////////////////////////////////////////

//class TRange {
//  private:
//  protected:
//  public:
//    virtual boolean IsInRange( const void ) = 0;
//};


//  ugggh!  no template classes available!!!!
class TRangeInt {
  private:
  protected:
    const int32  minimum;
    const int32  maximum;
  public:
    TRangeInt( const int32, const int32 );
    TRangeInt( const int32 );

    virtual boolean IsInRange( const int32 ) = 0;
};


class TRangeExclusiveInt: public TRangeInt {
  private:
  protected:
  public:
    TRangeExclusiveInt(const int32, const int32 );
    TRangeExclusiveInt(const int32 );

    boolean IsInRange( const int32 );
};

class TRangeInclusiveInt: public TRangeExclusiveInt {
  private:
  protected:
  public:
    TRangeInclusiveInt( const int32, const int32 );
    TRangeInclusiveInt( const int32 );

    boolean IsInRange( const int32 );
};


class TRangeFloat {
  private:
  protected:
    const float  minimum;
    const float  maximum;
  public:
    TRangeFloat( const float, const float );
    TRangeFloat( const float );

    virtual boolean IsInRange( const float ) = 0;
};


class TRangeExclusiveFloat: public TRangeFloat {
  private:
  protected:
  public:
    TRangeExclusiveFloat(const float, const float );
    TRangeExclusiveFloat(const float );

    boolean IsInRange( const float );
};

class TRangeInclusiveFloat: public TRangeExclusiveFloat {
  private:
  protected:
  public:
    TRangeInclusiveFloat( const float, const float );
    TRangeInclusiveFloat( const float );

    boolean IsInRange( const float );
};




class TRegisterDgo: public THardwareObjectBase {
  private:
    reg_names  registerName;
    int32      mask;
    int32      writeProtectBit;

    boolean  flushOnWrite;  // flushes write_block( ) after each Write_int( )
    boolean  useRawData;    // do not shift the write or read data

    int32    DetermineBitsToShift( const int32 ) const;
    int32    ShiftDataForWrite( const int32,  const int32 ) const;
    int32    ShiftDataFromRead( const int32,  const int32 ) const;

    void     EnableAllPinWrite( void ) const;
    void     DisableAllPinWrite( void ) const;
    
  protected:
  public:
    TRegisterDgo( const reg_names registerNameIn = FIRST_REG,
                  const int32    maskIn            = 0xFFFFFFFF,
                  const int32    writeProtectBitIn = 0 );

    TRegisterDgo( const TRegisterDgo& );

    boolean              operator==( const TRegisterDgo& );
    const TRegisterDgo&  operator=( const TRegisterDgo& );
    const char   *GetRegisterTextName( void ) const;
    int32        GetMask( )                   const { return mask; };
    int32        GetWriteProtectBit( )        const { return writeProtectBit; };
    const int32  GetBitsToShift( ) const;
    
    const boolean  EnableUseRawData( void );
    const boolean  DisableUseRawData( void );

    const boolean  CheckIfInstalled( void );

    boolean  Write_int( const int32,           // instance 
                        const int32 ) const;   // write data
    
    boolean  Write_int( const int32 ) const;   // write data, ( instance from base class )

    boolean  Write_int( const int32,           // instance 
                        const int32,           // write data
                        const int32 ) const;   // field of mask to write to
    
    //    boolean  Write_float( const int32,     // instance
    //                          const float );   // write data

    int32    Read_int( const ev_tpa_num,      
                       const int32 ) const;  // instance per tpa

    const int32    Read_int( void ) const;  // instance per tpa, ( instance, tpa from base class )

    //    float    Read_float( const ev_tpa_num,  // tpa number
    //                       const int32 );       // instance per tpa

    boolean  EnableFlushOnWrite( );
    boolean  DisableFlushOneWrite( );
};




// Local Variables:
// mode: c++
// End:
#endif
