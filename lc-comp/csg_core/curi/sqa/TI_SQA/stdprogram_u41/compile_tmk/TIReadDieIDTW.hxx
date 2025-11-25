/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIReadDieIDTW.hxx                
        VERSION NO.     : 1.10
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 03/20/12 10:26:51
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIReadDieIDTW.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIReadDieIDTW.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/23/04    First release of TIReadDieIDTW       ***/
/***  hho   1.2     05/10/04    Add FabSite input argument.          ***/
/***  hho   1.3     09/06/04    Add C027 technology and variables.   ***/
/***  hho   1.4     10/03/06    Add C021 DieID enum.                 ***/ 
/***  hho   1.5     10/16/06    Add UPP enum to support all          ***/ 
/***                            technologies of UPP devices.         ***/ 
/***  hho   1.6     01/12/07    Add C021_LBEBITS & C021_MAKEBITS enums**/ 
/***  hho   1.7     01/19/07    Add C021_ALLBITS enum                ***/ 
/***  hho   1.8     10/12/07    Add ChkSumInc argument.              ***/ 
/***                            Add C021_GS60 & C014 enums.          ***/ 
/***  hho   1.9     09/08/08    Add CalcCheckSum output argument.    ***/ 
/***  rhq   1.10    03/13/12    Add StartCyc_Parallel                ***/ 
/***********************************************************************/

//******************************************************************************
//
//  Module : TIReadDieIDTW.hxx
//  Purpose: Header file for TIReadDieIDTW
//
//  History:
//    04-23-04   -HH-   First release of TIReadDieIDTW.
//    05-10-04   -HH-   Add FabSite input argument.
//    09-06-04   -HH-   Add C027 technology and variables.
//    10-03-06   -HH-   Add C021 DieID enum.
//    10-16-06   -HH-   Add UPP enum to support all technologies of UPP devices.
//    01-12-07   -HH-   Add C021_LBEBITS & C021_MAKEBITS enums.
//                      The C021 enum is the default enum.  This enum calculate 
//                      checksum without LBE_defined Bits and Make_defined bits.
//                      C021_LBEBITS enum has LBE_defined bits included in the
//                      the cksum calculation.
//                      C021_MAKEBITS enum has Make_defined bits included in the
//                      the cksum calculation.
//    01-19-07   -HH-   Add C021_ALLBITS enum.
//    10-12-07   -HH-   Add ChkSumInc argument.
//                      Add C021_GS60 & C014 enums.
//    09-08-08   -HH-   Add CalcCheckSum output argument.
//    02-13-12   -RQ-   Add StartCyc_Parallel            
//
//
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIREADDIEIDTW_HXX_)
#define _TIREADDIEIDTW_HXX_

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

class TIReadDieIDTW : public evm_BaseMFMethod
{
   public: 
      enum dieid_tech { C05 = 0,
                        C035 = 1,
                        C027_R1p21 = 2,
                        C027_R1p33 = 3,
                        C021 = 4,
                        C021_LBEBITS = 5,
                        C021_MAKEBITS = 6,
                        C021_ALLBITS = 7,
                        C021_GS60 = 8,
                        C014 = 9,
                        UPP = 10
      }; // enum dieid_tech
      enum ChkSumBits { No_LBE_MAKE = 0,
                        LBEBITS = 1,
                        MAKEBITS = 2,
                        ALLBITS = 3
      }; // enum ChkSumBits
      enum dieid_bitorder { LSB = 0,
                            MSB = 1
      }; // enum dieid_bitorder

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIReadDieIDTW( void );
      ~TIReadDieIDTW( void );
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
      evc_ArrayId                         UsrDieIDOrder;
      EV_String                           UsrFabCode;
      dieid_tech                          Technology;
      ChkSumBits                          ChkSumInc;
      dieid_bitorder                      BitOrder;
      int                                 StartRowNum;
      int                                 FabSite;
      evc_Pgid                            OutPin;
      int                                 FirstWordThrd;
      int                                 StartCyc_SecondWordThrd;
      int                                 ThirdWordThrd;
      int                                 FourthWordThrd;
      boolean                             Datalog;
      boolean                             TWDatalog;
      ev_multi_int32                      DEVX;
      ev_multi_int32                      DEVY;
      ev_multi_int32                      DEVWAF;
      ev_multi_str                        DEVLOT;
      ev_multi_str                        DEVFAB;
      ev_multi_str                        DEVFABBE;
      ev_multi_str                        DEVDESREV;
      ev_multi_str                        DEVWAFID;
      ev_multi_str                        DEVSUCCESS;
      ev_multi_str                        DEVTESTCODE;
      ev_multi_str                        DEVMEMREPAIR;
      ev_multi_str                        DEVRESERVED;
      ev_multi_str                        DEVRESERVED2;
      ev_multi_str                        DEVRESERVED3;
      ev_multi_str                        DEVRESERVED4;
      ev_multi_str                        DEVCB;
      ev_multi_str                        DEVMISC;
      ev_multi_str                        DEVREG;
      ev_multi_int32                      ReturnStartRow;
      ev_multi_str                        CalcCheckSum;
      int                                 StartCyc_Parallel;
}; // class TIReadDieIDTW */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIReadDieIDTW_ARGUMENT_ARRAYS \

#endif // _TIREADDIEIDTW_HXX_
