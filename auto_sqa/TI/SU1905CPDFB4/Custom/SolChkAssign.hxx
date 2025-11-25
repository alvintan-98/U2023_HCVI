//******************************************************************************
//
//  Module : SolChkAssign.hxx
//  Purpose: Header file for SolChkAssign
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_SOLCHKASSIGN_HXX_)
#define _SOLCHKASSIGN_HXX_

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

class SolChkAssign : public evm_BaseMFMethod
{
   public: 
      enum Caches { Serial_ID_A = 2,
                    Serial_ID_B = 3,
                    Serial_ID_C = 4,
                    D_Cache_C0 = 5,
                    D_Cache_C1 = 6,
                    D_Cache_C2 = 7,
                    D_Cache_C3 = 8,
                    D_Cache_C4 = 9,
                    D_Cache_C5 = 10,
                    D_Cache_C6 = 11,
                    D_Cache_C7 = 12,
                    I_Cache_C0 = 13,
                    I_Cache_C1 = 14,
                    I_Cache_C2 = 15,
                    I_Cache_C3 = 16,
                    I_Cache_C4 = 17,
                    I_Cache_C5 = 18,
                    I_Cache_C6 = 19,
                    I_Cache_C7 = 20,
                    L2_Tag_0 = 21,
                    L2_Tag_1 = 22,
                    L2_Tag_2 = 23,
                    L2_Tag_3 = 24,
                    L2_D_Cache_0 = 25,
                    L2_D_Cache_1 = 26,
                    L2_D_Cache_2 = 27,
                    L2_D_Cache_3 = 28
      }; // enum Caches

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      SolChkAssign( void );
      ~SolChkAssign( void );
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
      Caches                          Caches_Blockid;
      BaseSymbol*                     Target_BitmapName;
}; // class SolChkAssign */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define SolChkAssign_ARGUMENT_ARRAYS \

#endif // _SOLCHKASSIGN_HXX_
