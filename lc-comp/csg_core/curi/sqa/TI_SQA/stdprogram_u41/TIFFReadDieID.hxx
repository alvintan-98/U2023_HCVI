/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFReadDieID.hxx                
        VERSION NO.     : 1.14
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 04/29/10 19:08:24
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFReadDieID.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFReadDieID.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     03/10/04    First release of TIFFReadDieID       ***/
/***  hho   1.2     04/06/04    Add BitOrder argument                ***/
/***  hho   1.3     04/20/04    Add variables RESERVED3 & RESERVED4  ***/ 
/***  hho   1.4,5   09/07/04    Change DEVRESERVED1 to DEVRESERVED   ***/ 
/***  hho   1.6     09/30/04    Add the DieIDThrd argument           ***/ 
/***  hho   1.7     05/18/06    Add the VirginDie argument           ***/ 
/***  hho   1.8     09/19/06    Add C021 DieID Support               ***/ 
/***  hho   1.9     01/12/07    Add C021_LBEBITS & C021_MAKEBITS enums**/
/***  hho   1.10    01/19/07    Add C021_ALLBITS enum                ***/ 
/***  hho   1.11    09/06/07    Add C021_GS60 and C014 enums.        ***/
/***  hho   1.12    10/05/07    Add ChkSumInc argument.              ***/
/***  hho   1.13    02/10/10    Add C014_SR70 enum.                  ***/
/***  hho   1.14    04/29/10    Add PartialDieID argument.           ***/
/***********************************************************************/

//******************************************************************************
// * This routine is supported by enVision R11.1.x OS and later
// *
// * Module : TIFFReadDieID.hxx
// * Purpose: Header file for TIFFReadDieID
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *
// * Revision History:
// * HongHo     03/10/04       First release of TIFFReadDieID 
// * HongHo     04/06/04       Add BitOrder argument 
// * HongHo     04/20/04       Add variables RESERVED3 & RESERVED4 
// * HongHo     09/07/04       Change DEVRESERVED1 to DEVRESERVED 
// * HongHo     09/30/04       Added the DieIDThrd argument 
// * HongHo     05/18/06       Added the VirginDie argument 
// * HongHo     09/19/06       Added C021 DieID support 
// * HongHo     01/12/07       Add C021_LBEBITS & C021_MAKEBITS enums.
// *                           C021's cksum calculation is defaulted to exclude 
// *                           LBE or Make defined bits.
// *                           C021_LBEBITS's cksum calculation include LBE defined bits.
// *                           C021_MAKEBITS's cksum calculation include Make defined bits.
// * HongHo     01/19/07       Add C021_ALLBITS enum.
// * HongHo     09/06/07       Add C021_GS60 and C014 enums.
// * HongHo     10/05/07       Add ChkSumInc argument.
// * HongHo     02/10/10       Add C014_SR70 enum.
// * HongHo     04/29/10       Add PartialDieID argument.
// *   
// * NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
// *      AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
// *
//******************************************************************************

#if !defined(_TIFFREADDIEID_HXX_)
#define _TIFFREADDIEID_HXX_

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

class TIFFReadDieID : public evm_BaseMFMethod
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
      enum ChkSumBits { No_LBE_MAKE = 0,
                        LBEBITS = 1,
                        MAKEBITS = 2,
                        ALLBITS = 3
      }; // enum ChkSumBits

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIFFReadDieID( void );
      ~TIFFReadDieID( void );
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
      ChkSumBits                          ChkSumInc;
      boolean                             BitOrder;
      int                                 BlockNum;
      int                                 StartRowNum;
      int                                 DieIDThrd;
      int                                 Threads;
      evc_Pgid                            InPin;
      evc_Pgid                            OutPin;
      evc_Pgid                            VddPin;
      tr_float_t                          VddVoltages;
      boolean                             PartialDieID;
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
      int                                 ReturnStartRow;
      ev_multi_boolean                    VirginDie;
}; // class TIFFReadDieID */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIFFReadDieID_ARGUMENT_ARRAYS \

#endif // _TIFFREADDIEID_HXX_
