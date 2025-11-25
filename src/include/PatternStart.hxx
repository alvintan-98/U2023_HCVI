//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: PatternStart.hxx
// Created: Feb 12, 1996
// Description:
//
// 09/10/97 -jmd- Adding TPatternStart destructor



#ifndef PATTERNSTART_HXX
#define PATTERNSTART_HXX

//#include <./ApsUtils/ApsAddress.hxx>


#ifndef CONFIG_HXX
#include <Config.hxx>
#endif
#ifndef USER_CONFIG_H
#include <user_config.h>
#endif
#ifndef RTUS_BIT_CODES_H
#include <rtus_bit_codes.h>
#endif

#ifndef TPA_H
#include <tpa.h>
#endif
#ifndef RTUS_STUBS_H
#include <rtus_stubs.h>
#endif

#ifndef TESTER_STRUCT_H
#include <tester_struct.h>
#endif

#include "Tester.hxx"

class TPatternStart {
   public:
      TPatternStart( );
      ~TPatternStart( );
      
//#if DNT
      TPatternStart( const TTester& );
//#endif  // DNT

      boolean  SetStartAddress( const int32 );
//      boolean  SetStartAddress( const TDataAddress& );
      
      int32    GetStartAddress( ) const;

      int32  GetTestCounterA( ) const;
      int32  GetTestCounterB( ) const;
      int    BusyPoll();

/* *******************************************************************************
   Routine: StartPattern( int32 TimeOutCount )
   Purpose: Executes a pattern.
   Parameters: TimeOutCount.  StartPattern( ) polls the TSSMODE register's BUSY bit
                              TimeOutCount-number of seconds before it assumes that the
                              patterns is locked up.
        

   ******************************************************************************* */

      boolean StartPattern( boolean RestartMode = FALSE, int32 TimeOutCount = 240 );
      void  EnableIgnoreFailOverride( );
      void  DisableIgnoreFailOverride( );

      void  EnableLogFailsOnlyMode( );
      void  DisableLogFailsOnlyMode( );

      void  ClearModeRegisters( );
   protected:
   private:
      const TRegisterDgo  startAddressReg;
      const TRegisterDgo  testCounterAReg;
      const TRegisterDgo  testCounterBReg;
      TRegisterDgo  *modeRegister0;
      TRegisterDgo  *modeRegister256;

      const boolean  CreateModeRegisters( const TTester&  testerIn );
      
      boolean  HardwareMode;

          
/* *******************************************************************************
   Routine: IsTesterBusy() 
   Purpose: Checks the BUSY bit and returns TRUE if set
   Parameters:
        

******************************************************************************* */

      boolean IsTesterBusy();

};



// Local Variables:
// mode: c++
// c-file-style: "Ellemtel"
// End:
#endif

