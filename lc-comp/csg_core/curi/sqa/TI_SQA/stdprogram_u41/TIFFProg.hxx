/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFProg.hxx                
        VERSION NO.     : 1.9
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 02/16/11 13:44:56
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFProg.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFProg.hxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/21/05    First release of TIFFProg            ***/
/***  hho   1.2     11/21/05    Change StartRowNum, StrToProg,       ***/
/***                            FFRedRowUsed & ReturnString to       ***/
/***                            multi-site variables.                ***/
/***  hho   1.3     09/19/06    Add C021 support                     ***/
/***  hho   1.4     01/12/07    Add C021_LBEBITS & C021_MAKEBITS enums**/
/***  hho   1.5     01/19/07    Add C021_ALLBITS enum.               ***/
/***  hho   1.6     09/06/07    Add C021_GS60 and C014 enums.        ***/
/***  hho   1.7     03/04/09    Add input argument ReProg1to0.       ***/
/***  hho   1.8     02/11/10    Add C014_SR70 enum.                  ***/
/***  law   1.9     02/15/11    Add ASIC_Alert820                    ***/
/***********************************************************************/

//***************************************************************************
// * This program is developed by Siva Paramanandam, LTX software engineer
// *
// * This routine is supported by enVision R12.1.x OS and later
// *
// Module : TIFFProg.hxx
// Purpose: Header file for TIFFProg
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     04/21/05       First release of TIFFProg.
// * HongHo     11/21/05       Change StartRowNum, StrToProg, FFRedRowUsed & 
// *                           ReturnString to multi-site variables.
// * HongHo     09/19/06       Add C021 support 
// * HongHo     01/12/07       Add C021_LBEBITS & C021_MAKEBITS enums.
// *                           C021's cksum calculation is defaulted to exclude 
// *                           LBE or Make defined bits.
// *                           C021_LBEBITS's cksum calculation include LBE defined bits.
// *                           C021_MAKEBITS's cksum calculation include Make defined bits.
// * HongHo     01/19/07       Add C021_ALLBITS enum.
// * HongHo     09/06/07       Add C021_GS60 and C014 enums.
// * HongHo     03/04/09       Add input argument ReProg1to0.
// * HongHo     02/11/10       Add C014_SR70 enum.
// * LanceW     02/15/11       Add ASIC_Alert820
//******************************************************************************

#if !defined(_TIFFPROG_HXX_)
#define _TIFFPROG_HXX_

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

class TIFFProg : public evm_BaseMFMethod
{
   public: 
      enum FFTech { C027_R1p21 = 0,
                    C027_R1p33 = 1,
                    C021 = 2,
                    C021_LBEBITS = 3,
                    C021_MAKEBITS = 4,
                    C021_ALLBITS = 5,
                    C021_GS60 = 6,
                    C014 = 7,
                    C014_SR70 = 8
      }; // enum FFTech
      enum TWPDLData { FFDevID = 0,
                       FFImage = 1
      }; // enum TWPDLData

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIFFProg( void );
      ~TIFFProg( void );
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
      FFTech                              Technology;
      int                                 CtlrNum;
      int                                 BlkNum;
      evc_ArrayId                         ProgParityBits;
      boolean                             EnableFFRedun;
      int                                 NumRepairRows;
      ev_multi_int32                      StartRowNum;
      ev_multi_str                        StrToProg;
      evc_ArrayId                         Threads;
      evc_Pgid                            InPin;
      evc_Pgid                            OutPin;
      evc_Pgid                            VddPin;
      evc_Pgid                            VppPin;
      evc_ArrayId                         VddVoltages;
      evc_ArrayId                         VppVoltages;
      boolean                             ReadOnly;
      boolean                             Datalog;
      TWPDLData                           TWDatalog;
      boolean                             ReProbe;
      boolean                             ReProg;
      boolean                             ReProg1to0;
      ev_multi_int32                      FFRedRowUsed;
      ev_multi_str                        ReturnString;
      boolean                             ASIC_Alert820;
}; // class TIFFProg */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIFFProg_ARGUMENT_ARRAYS \

#endif // _TIFFPROG_HXX_
