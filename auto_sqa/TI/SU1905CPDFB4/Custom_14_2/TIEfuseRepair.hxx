//******************************************************************************
//
//  Module : TIEfuseRepair.hxx
//  Purpose: Header file for TIEfuseRepair
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIEFUSEREPAIR_HXX_)
#define _TIEFUSEREPAIR_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TIEfuseRepair : public evm_BaseMFMethod
{
   public: 
      enum eFuseTech { C035_1 = 0,
                       C035_1Notch = 1,
                       C035_A = 2
      }; // enum eFuseTech

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEfuseRepair( void );
      ~TIEfuseRepair( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      eFuseTech                           Technology;
      int                                 Chain;
      int                                 NumBitsInChain;
      EV_String                           ChainInfoFile;
      int                                 NReadThrd;
      int                                 NReadStCycle;
      int                                 MReadThrd;
      int                                 MReadStCycle;
      int                                 LoadThrd;
      int                                 LoadStVec;
      int                                 ProgThrd;
      evc_Pgid                            InPin;
      evc_Pgid                            OutPin;
      evc_Pgid                            VddPin;
      evc_Pgid                            VppPin;
      tr_float_t                          MReadV;
      tr_float_t                          NReadV;
      tr_float_t                          LoadVdd;
      tr_float_t                          LoadVpp;
      tr_float_t                          ProgVdd;
      tr_float_t                          ProgVpp;
      boolean                             ReadOnly;
      boolean                             Datalog;
      boolean                             TWDatalog;
}; // class TIEfuseRepair */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEfuseRepair_ARGUMENT_ARRAYS \

#endif // _TIEFUSEREPAIR_HXX_
