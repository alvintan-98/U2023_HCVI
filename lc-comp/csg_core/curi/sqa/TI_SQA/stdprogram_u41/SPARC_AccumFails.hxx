/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : SPARC_AccumFails.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 11/30/07 17:56:08
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.SPARC_AccumFails.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
             
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  SPARC_AccumFails.hxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     11/30/07    First release of SPARC_AccumFails    ***/
/***********************************************************************/

#if !defined(_SPARC_ACCUMFAILS_HXX_)
#define _SPARC_ACCUMFAILS_HXX_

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

class SPARC_AccumFails : public evm_BaseMFMethod
{
   public: 
      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      SPARC_AccumFails( void );
      ~SPARC_AccumFails( void );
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
      BaseSymbol*                     SourceBitmap;
      BaseSymbol*                     TargetBitmap;
      boolean                         ClearTargetBitmap;
}; // class SPARC_AccumFails */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define SPARC_AccumFails_ARGUMENT_ARRAYS \

#endif // _SPARC_ACCUMFAILS_HXX_
