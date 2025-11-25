//******************************************************************************
//
//  Module : TIPatSeqShmooMerge.hxx
//  Purpose: Header file for TIPatSeqShmooMerge
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIPATSEQSHMOOMERGE_HXX_)
#define _TIPATSEQSHMOOMERGE_HXX_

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

class TIPatSeqShmooMerge : public evm_BaseMFMethod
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
      TIPatSeqShmooMerge( void );
      ~TIPatSeqShmooMerge( void );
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
      EV_String                           PatSeqA_ShmooFile;
      EV_String                           PatSeqB_ShmooFile;
      EV_String                           Merged_ShmooFile;
      Merge_Mode                          MergeMode;
}; // class TIPatSeqShmooMerge */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIPatSeqShmooMerge_ARGUMENT_ARRAYS \

#endif // _TIPATSEQSHMOOMERGE_HXX_
