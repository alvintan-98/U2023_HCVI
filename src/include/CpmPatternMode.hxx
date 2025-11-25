//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: CpmPatternMode.hxx
// Created: Feb 12, 1996
// Description:
//
//  05/07/96  -jmd-  Added stop on address and ignore fail by address capabilities,
//                   Made THardwareObjectBase as a base class
//  09/20/96  -jmd-  Removed "const" from TRegisterDgo objects
//  09/23/96  -jmd-  Changed include file to point to DiagLib dir
//  12/03/96  -jmd-  Added NT DPS trigger mode, const'ed Get..( ) return values
//  12/17/96  -jmd-  Added TCI Mask
//  01/21/97  -jmd-  Added LoopOn and TriggerOn modes
//  02/11/97  -jmd-  Added ClearAllPatternModes( )






#ifndef CPMPATTERNMODE_HXX
#define CPMPATTERNMODE_HXX

#include "PrimitivesDgo.hxx"

class TCpmPatternMode: public THardwareObjectBase {
   private:
      
      //  StopOn
      TRegisterDgo  stopOnModeReg;
      TRegisterDgo  stopCountReg;
      TRegisterDgo  stopAddressReg;
      TRegisterDgo  stopOnTCIMaskReg;

      
      //  IgnoreFail
      TRegisterDgo  ignoreFailModeReg;
      TRegisterDgo  ignoreFailCountReg;
      TRegisterDgo  ignoreFailAddressReg;
      TRegisterDgo  ignoreFailTCIMaskReg;


      //  DPSTrigger
      TRegisterDgo  dpsTriggerOnModeReg;
      TRegisterDgo  dpsTriggerCountReg;
      TRegisterDgo  dpsTriggerAddressReg;
      TRegisterDgo  dpsTriggerTCIMaskReg;

      TRegisterDgo  globalTCIMaskReg;

      //  LoopOn
      TRegisterDgo  loopOnModeReg;
      TRegisterDgo  loopOnCountReg;
      TRegisterDgo  loopOnAddressReg;
      TRegisterDgo  loopStartAddressReg;
      TRegisterDgo  loopOnTCIMaskReg;
      

      //  TriggerOn
      TRegisterDgo  triggerOnModeReg;
      TRegisterDgo  triggerOnCountReg;
      TRegisterDgo  triggerOnAddressReg;
      TRegisterDgo  triggerOnTCIMaskReg;

      
   protected:
   public:
      TCpmPatternMode( );
      ~TCpmPatternMode( );

      const boolean  EnableWriteAllInstances( void );
      const boolean  DisableWriteAllInstances( void );

      void  ClearAllPatternModes( );
      
      void  ClearStopOnModes( );
      void  ClearIgnoreFailModes( );
      void  ClearLoopOnModes( );
      void  ClearTriggerOnModes( );
      void  ClearDpsTriggerOnModes( );

      //  StopOn
      void  EnableStopOnCount( );
      void  EnableStopOnAddress( );
      void  EnableStopOnCountPlusAddress( );
      void  EnableStopOnAddressPlusCount( );  // same as above function
      void  EnableStopOnTCIMask( );
      void  DisableStopOnTCIMask( );

      //  IgnoreFail

      void  EnableIgnoreFailsByCount( );
      void  EnableIgnoreFailsByAddress( );
      void  EnableIgnoreFailsByCountAndAddress( );
      void  EnableIgnoreFailsByAddressPlusCount( );  // same as above function
      void  EnableIgnoreFailTCIMask( );
      void  DisableIgnoreFailTCIMask( );


      //  DPSTrigger
      void  EnableDpsTriggerOnCount( );
      void  EnableDpsTriggerOnAddress( );
      void  EnableDpsTriggerOnAddressPlusCount( );
      void  EnableDpsTriggerOnTCIMask( );
      void  DisableDpsTriggerOnTCIMask( );

      //  LoopOn
      void  EnableLoopOnCount( );
      void  EnableLoopOnAddress( );
      void  EnableLoopOnAddressPlusCount( );
      void  EnableLoopOnTCIMask( );
      void  DisableLoopOnTCIMask( );


      //  TriggerOn
      void  EnableTriggerOnCount( );
      void  EnableTriggerOnAddress( );
      void  EnableTriggerOnAddressPlusCount( );
      void  EnableTriggerOnTCIMask( );
      void  DisableTriggerOnTCIMask( );
      

      ///////////////////////////////////////
      ///////////////  Set  /////////////////
      ///////////////////////////////////////
      
      //  StopOn Set( )
      void  SetStopCount( const int32 );
      void  SetStopAddress( const int32 );

      //  IgnoreFails Set( )
      void  SetIgnoreFailsCount( const int32 );
      void  SetIgnoreFailsAddress( const int32 );

      //  DPSTrigger Set( )
      void  SetDpsTriggerCount( const int32 );
      void  SetDpsTriggerAddress( const int32 );

      //  Trigger Set( )
      void  SetTriggerCount( const int32 );
      void  SetTriggerAddress( const int32 );

      //  LoopOn Set( )
      void  SetLoopOnCount( const int32 );
      void  SetLoopOnAddress( const int32 );
      void  SetLoopStartAddress( const int32 );

      
      void EnableGlobalTCIMask( );
      void DisableGlobalTCIMask( );

      
      ///////////////////////////////////////
      ///////////////  Get  /////////////////
      ///////////////////////////////////////
      
      const int32  GetModeRegister( ) const;

      //  StopOn
      const int32  GetStopCount( ) const;
      const int32  GetStopAddress( ) const;

      //  IgnoreFails
      const int32  GetIgnoreFailsCount( ) const;
      const int32  GetIgnoreFailsAddress( ) const;

      //  DPSTrigger
      const int32 GetDpsTriggerCount( ) const;
      const int32 GetDpsTriggerAddress( ) const;

      //  Trigger
      const int32  GetTriggerCount( ) const;
      const int32  GetTriggerAddress( ) const;

      //  LoopOn
      const int32  GetLoopOnCount( ) const;
      const int32  GetLoopOnAddress( ) const;
      const int32  GetLoopStartAddress( ) const;
      
};


// Local Variables:
// mode: c++
// c-file-style: "Ellemtel"
// End:
#endif

