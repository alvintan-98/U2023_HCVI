 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetRedundancySolns.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 11/02/07 15:50:32
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetRedundancySolns.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetRedundancySolns.hxx         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho  1.1     11/02/07    First release of TIGetRedundancySolns ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIGetRedundancySolns.hxx
//  Purpose: Header file for TIGetRedundancySolns
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIGETREDUNDANCYSOLNS_HXX_)
#define _TIGETREDUNDANCYSOLNS_HXX_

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

class TIGetRedundancySolns : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIGetRedundancySolns( void );
      ~TIGetRedundancySolns( void );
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
      BaseSymbol*                         Memory_BitMap;
      evc_ArrayId                         RepairSolutions;
      evc_ArrayId                         SolutionType;
      int32				                  NumOfSolutions;
}; // class TIGetRedundancySolns */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIGetRedundancySolns_ARGUMENT_ARRAYS \

#endif // _TIGETREDUNDANCYSOLNS_HXX_
