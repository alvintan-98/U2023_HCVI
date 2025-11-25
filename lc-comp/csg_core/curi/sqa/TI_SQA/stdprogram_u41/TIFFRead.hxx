/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFRead.hxx                
        VERSION NO.     : 1.8
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 02/10/10 15:06:21
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFRead.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
  
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFRead.hxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     12/03/04    First release of TIFFRead.           ***/
/***  hho   1.2     04/26/06    Add NumRepairRows argument.          ***/
/***  hho   1.3     09/19/06    Add C021 Support.                    ***/
/***  hho   1.4     01/12/07    Add C021_LBEBITS & C021_MAKEBITS enums**/
/***  hho   1.5     01/19/07    Add C021_ALLBITS enum.               ***/
/***  hho   1.6     01/19/07    Correct typo error.                  ***/
/***  hho   1.7     09/06/07    Add C021_GS60 and C014 enums.        ***/
/***  hho   1.8     02/10/10    Add C014_SR70 enum.                  ***/
/***********************************************************************/

// ****************************************************************************
// * This routine is supported by enVision R11.1.x OS and later
// *
// * Module : TIFFRead.hxx
// * Purpose: Header file for TIFFRead
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     12/03/04       First release of TIFFRead 
// * HongHo     04/26/06       Add NumRepairRows argument. 
// * HongHo     09/19/06       Add C021 Support. 
// * HongHo     01/12/07       Add C021_LBEBITS & C021_MAKEBITS enums.
// *                           C021's cksum calculation is defaulted to exclude 
// *                           LBE or Make defined bits.
// *                           C021_LBEBITS's cksum calculation include LBE defined bits.
// *                           C021_MAKEBITS's cksum calculation include Make defined bits.
// * HongHo     01/19/07       Add C021_ALLBITS enum.
// * HongHo     09/06/07       Add C021_GS60 and C014 enums.
// * HongHo     02/10/10       Add C014_SR70 enum.
// *
// * NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
// *       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
// *
//******************************************************************************

#if !defined(_TIFFREAD_HXX_)
#define _TIFFREAD_HXX_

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

class TIFFRead : public evm_BaseMFMethod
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

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIFFRead( void );
      ~TIFFRead( void );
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
      int                                 RowStart;
      int                                 RowStop;
      int                                 NumRepairRows;
      int                                 HardcodedThrd;
      int                                 UpdateableThrd;
      ev_multi_str                        ExpectedStr;
      evc_Pgid                            InPin;
      evc_Pgid                            OutPin;
      evc_Pgid                            VddPin;
      tr_float_t                          VddVolt;
      boolean                             Datalog;
      ev_multi_str                        FROMData;
      ev_multi_str                        ReturnStr;
      ev_multi_int32                      ErrorCode;
}; // class TIFFRead */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIFFRead_ARGUMENT_ARRAYS \

#endif // _TIFFREAD_HXX_
