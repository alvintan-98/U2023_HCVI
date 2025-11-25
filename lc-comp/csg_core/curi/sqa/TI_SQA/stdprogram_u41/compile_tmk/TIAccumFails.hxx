/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIAccumFails.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 10/21/04 22:16:27
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIAccumFails.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
  
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIAccumFails.hxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/21/04    First release of TIAccumFails        ***/
/***  hho   1.2     10/21/04    Remove ^M characters                 ***/
/***********************************************************************/

//******************************************************************************
// * This program is developed by Siva Paramanandam, LTX software engineer
// *
// * This routine is supported by enVision R11.1.x OS and later
// *
// * Module : TIAccumFails.hxx
// * Purpose: Header file for TIAccumFails.
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 
// *
// * NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
// *      AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
// *   
// * Revision History:
// * HongHo     10/21/04       First release of TIAccumFails
//******************************************************************************


#if !defined(_TIACCUMFAILS_HXX_)
#define _TIACCUMFAILS_HXX_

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

class TIAccumFails : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIAccumFails( void );
      ~TIAccumFails( void );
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
}; // class TIAccumFails */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIAccumFails_ARGUMENT_ARRAYS \

#endif // _TIACCUMFAILS_HXX_
