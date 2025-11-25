/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFBuildRepair.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 07/12/06 14:11:29
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFBuildRepair.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
  
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFBuildRepair.hxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/21/05    First release of TIFFBuildRepair     ***/
/***  hho   1.2     11/21/05    Update to support multi-sites        ***/
/***  hho   1.3     07/12/06    Add RepStartCol argument             ***/
/***********************************************************************/

//******************************************************************************
// * This file is developed by Siva Paramanandam, LTX software engineer
// *
// * This routine is supported by enVision R12.1.x OS and later
// *
// Module : TIFFBuildRepair.hxx
// Purpose: Header file for TIFFBuildRepair
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     04/21/05       First release of TIFFBuildRepair
// * HongHo     11/21/05       Update to support multi-sites
// * HongHo     07/12/06       Add RepStartCol argument
//******************************************************************************

#if !defined(_TIFFBUILDREPAIR_HXX_)
#define _TIFFBUILDREPAIR_HXX_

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

class TIFFBuildRepair : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIFFBuildRepair( void );
      ~TIFFBuildRepair( void );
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
      ev_multi_int32                      NumBitsInChain;
      EV_String                           FuseChainConfigFile;
      ev_multi_int32                      RepairChainStartRow;
      ev_multi_int32                      RepStartCol;
      boolean                             Datalog;
      ev_multi_str                        ReturnString;
      ev_multi_int32                      ReturnStartRow;
}; // class TIFFBuildRepair */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIFFBuildRepair_ARGUMENT_ARRAYS \

#endif // _TIFFBUILDREPAIR_HXX_
