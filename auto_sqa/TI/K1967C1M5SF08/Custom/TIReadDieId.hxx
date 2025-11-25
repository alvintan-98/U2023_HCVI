//******************************************************************************
//
//  Module : TIReadDieId.hxx
//  Purpose: Header file for TIReadDieId
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIREADDIEID_HXX_)
#define _TIREADDIEID_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <MFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TIReadDieId : public evm_BaseMFMethod
{
   public: 
      enum dieid_bitorder { LSB = 0,
                            MSB = 1
      }; // enum dieid_bitorder

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIReadDieId( void );
      ~TIReadDieId( void );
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
      evc_ArrayId                         DieIDUsrArray;
      dieid_bitorder                      BitOrder;
      evc_Pgid                            OutPin;
      int                                 FirstWordThrd;
      int                                 StartCyc_SecondWordThrd;
      boolean                             Datalog;
      boolean                             TWDatalog;
      ev_multi_str                        DEVREG;
      ev_multi_str                        DEVWAFID;
      ev_multi_str                        DEVLOT;
      ev_multi_int32                      DEVWAF;
      ev_multi_str                        DEVFAB;
      ev_multi_int32                      DEVX;
      ev_multi_int32                      DEVY;
      ev_multi_str                        DEVDESREV;
      ev_multi_str                        DEVTESTCODE;
      ev_multi_str                        DEVMEMREPAIR;
      ev_multi_str                        DEVRESERVED;
      ev_multi_str                        DEVCB;
      ev_multi_str                        DEVSUCCESS;
}; // class TIReadDieId */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIReadDieId_ARGUMENT_ARRAYS \

#endif // _TIREADDIEID_HXX_
