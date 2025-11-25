/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIEfuseDevID.hxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 06/30/06 15:55:20
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIEfuseDevID.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/*** File Name:  TIEfuseDevID.hxx                                    ***/
/*** Purpose: Header file for TIEfuseDevID                           ***/
/*** NOTE: DO NOT MODIFY THIS FILE.                                  ***/
/*** THIS FILE IS MACHINE GENERATED AND WILL BE AUTOMATICALLY        ***/      
/***      RECREATED. ANY CHANGES MADE WILL BE LOST.                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     02/07/03    First release of TIEfuseDevID to     ***/
/***                            standard program.                    ***/
/***  hho   1.2     02/10/03    Add TWDatalog variable               ***/
/***  hho   1.3     02/13/03    Delete STestArg & SoftTest arguments ***/
/***                            Change SoftBinNum to EFUSEID         ***/  
/***  hho   1.4     05/15/03    Change EFUSEID to EFUSE00.           ***/
/***  hho   1.5     06/30/06    Change WaferID and DesRev to type    ***/
/***                            EV_String.                           ***/
/***                            Change ProbeX, ProbeY, MemFailBit,   ***/
/***                            MemRepairBit & EFUSE00 to type       ***/
/***                            ev_multi_int32.                      ***/
/***                            Add Reserved argument                ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIEfuseDevID.hxx
//  Purpose: Header file for TIEfuseDevID
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIEFUSEDEVID_HXX_)
#define _TIEFUSEDEVID_HXX_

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

class TIEfuseDevID : public evm_BaseMFMethod
{
   public: 
      enum eFuseTech { C035_1 = 0,
                       C035_1Notch = 1,
                       C035_A = 2
      }; // enum eFuseTech

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEfuseDevID( void );
      ~TIEfuseDevID( void );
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
      eFuseTech                           Technology;
      EV_String                           WaferId;
      ev_multi_int32                      ProbeX;
      ev_multi_int32                      ProbeY;
      int                                 FabSite;
      EV_String                           DesRev;
      ev_multi_int32                      MemFailBit;
      ev_multi_int32                      MemRepairBit;
      ev_multi_int32                      Reserved;
      int                                 NReadThrd;
      int                                 LoadThrd;
      int                                 ProgThrd;
      int                                 MReadThrd;
      int                                 NormRd_St_Cycle;
      int                                 MargRd_St_Cycle;
      int                                 Load_St_Vec;
      evc_Pgid                            InPin;
      evc_Pgid                            OutPin;
      evc_Pgid                            VddPin;
      evc_Pgid                            VppPin;
      tr_float_t                          NReadV;
      tr_float_t                          MReadV;
      tr_float_t                          LoadVdd;
      tr_float_t                          LoadVpp;
      tr_float_t                          ProgVdd;
      evc_ArrayId                         ProgVpp;
      evc_ArrayId                         NumAttempt;
      tr_float_t                          PSDelay;
      boolean                             ReadOnly;
      boolean                             Datalog;
      boolean                             TWDatalog;
      boolean                             ReProbe;
      boolean                             ReProg;
      ev_multi_int32                      EFUSE00;
}; // class TIEfuseDevID */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEfuseDevID_ARGUMENT_ARRAYS \

#endif // _TIEFUSEDEVID_HXX_
