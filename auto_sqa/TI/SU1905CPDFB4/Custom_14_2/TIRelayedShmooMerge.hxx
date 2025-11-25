//******************************************************************************
//
//  Module : TIRelayedShmooMerge.hxx
//  Purpose: Header file for TIRelayedShmooMerge
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIRELAYEDSHMOOMERGE_HXX_)
#define _TIRELAYEDSHMOOMERGE_HXX_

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

class TIRelayedShmooMerge : public evm_BaseMFMethod
{
   public: 
      enum Merge_Mode { LastTestColumnShmoo = 0,
                        LastDeviceShmoo = 1,
                        AllFile = 2
      }; // enum Merge_Mode

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIRelayedShmooMerge( void );
      ~TIRelayedShmooMerge( void );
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
      EV_String                           RelayA_ShmooFile;
      EV_String                           RelayB_ShmooFile;
      EV_String                           Merged_ShmooFile;
      Merge_Mode                          MergeMode;
}; // class TIRelayedShmooMerge */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIRelayedShmooMerge_ARGUMENT_ARRAYS \

#endif // _TIRELAYEDSHMOOMERGE_HXX_
