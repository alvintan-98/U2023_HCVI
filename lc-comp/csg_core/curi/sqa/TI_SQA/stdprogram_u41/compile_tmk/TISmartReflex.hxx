/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TISmartReflex.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 05/24/07 13:34:27
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TISmartReflex.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
             
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TISmartReflex.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/19/06    First release of TISmartReflex       ***/
/***  hho   1.2     05/24/07    Added input arg. SRNum, NANum & NONum***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TISmartReflex.hxx
//  Purpose: Header file for TISmartReflex
//           
//  History:
//    10/19/06   -HH-   First release of TISmartReflex.
//    05/24/07   -HH-   Added input arg. SRNum, NANum & NONum.
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TISMARTREFLEX_HXX_)
#define _TISMARTREFLEX_HXX_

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

class TISmartReflex : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TISmartReflex( void );
      ~TISmartReflex( void );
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
      int                                 SRNum;
      int                                 NANum;
      int                                 NONum;
      int                                 PatternThrd;
      evc_Pgid                            OutPin;
      evc_Pgid                            VddPin;
      tr_float_t                          SRVddVolt;
      boolean                             VoltageSweep;
      tr_float_t                          StopV;
      tr_float_t                          StepV;
      boolean                             Datalog;
      boolean                             TWDatalog;
}; // class TISmartReflex */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TISmartReflex_ARGUMENT_ARRAYS \

#endif // _TISMARTREFLEX_HXX_
