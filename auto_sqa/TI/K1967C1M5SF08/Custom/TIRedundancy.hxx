/***********************************************************************   
                        SCCS    INFO                                    
    
        MODULE          : TIRedundancy.hxx                   
        VERSION NO.     : 1.2   
        FILE CREATED    : 06/10/04 15:47:42   
        PREVIOUS DELTA  : 06/10/04 15:47:42   
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRedundancy.hxx   
        copyright         Texas Instruments, Inc.   
    
 ***********************************************************************/   
   
   
/***********************************************************************/   
/***                    TI Standard Program Template                 ***/   
/***                                                                 ***/   
/***                    File Name:  TIRedundancy.hxx                 ***/   
/***                                                                 ***/   
/***                                                                 ***/   
/***      Revision History:                                          ***/   
/***  hho   1.1     04/09/03    First release of TIRedundancy to     ***/   
/***                            standard program.                    ***/   
/***  hho   1.2     06/10/04    Add Datalog variable                 ***/   
/***********************************************************************/   
   
//******************************************************************************   
//   
//  Module : TIRedundancy.hxx   
//  Purpose: Header file for TIRedundancy   
//   
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE   
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.   
//   
//******************************************************************************   
   
#if !defined(_TIREDUNDANCY_HXX_)   
#define _TIREDUNDANCY_HXX_   
   
// IMPORT LIBRARIES ************************************************************   
   
#include <tm_globals.h>   
#include <MFMid.hxx>   
#include <MemoryDescriptor.hxx>   
#include <MemoryBitMap.hxx>   
   
// CONSTANT DECLARATION ********************************************************   
   
#if !defined(__DATE__)   
#define __DATE__ "NoDate"   
#endif   
   
#if !defined(__TIME__)   
#define __TIME__ "NoTime"   
#endif   
   
// CLASS DECLARATION ***********************************************************   
   
class TIRedundancy : public evm_BaseMFMethod   
{   
   public:    
   
      // The following functions are to be coded by the MicroFlow programmer.   
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); }    
      ev_multi_int32          Execute( void );   
      virtual void            StartUp( void );   
      virtual boolean         ParamCheck( void );   
      virtual void            Reset( void );   
   
      // The following functions are coded by the MethodTool in the mid file.   
      TIRedundancy( void );   
      ~TIRedundancy( void );   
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
      BaseSymbol*                         Memory_Bitmap;   
      char*                               RedundancyFile;   
      boolean                             Datalog;   
}; // class TIRedundancy */   
   
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~   
   
#define TIRedundancy_ARGUMENT_ARRAYS \   
   
#endif // _TIREDUNDANCY_HXX_   
