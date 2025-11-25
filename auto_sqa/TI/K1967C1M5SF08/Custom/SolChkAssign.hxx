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
                    Speed_Data = 5,   
                    Program_Version = 6,   
                    D_Cache_C0 = 7,   
                    D_Cache_C1 = 23,   
                    I_Cache_C0 = 8,   
                    I_Cache_C1 = 24,   
                    T512_11 = 9,   
                    T512_12 = 10,   
                    T512_13 = 11,   
                    T512_21 = 25,   
                    T512_22 = 26,   
                    T512_23 = 27,   
                    L2_Tag = 12,   
                    L2_D_Cache_C0 = 13,   
                    L2_D_Cache_C1 = 14,   
                    L3_Tag = 15   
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
