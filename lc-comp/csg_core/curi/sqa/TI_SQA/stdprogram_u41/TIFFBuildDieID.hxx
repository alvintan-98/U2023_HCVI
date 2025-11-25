/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFBuildDieID.hxx                
        VERSION NO.     : 1.12
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 04/29/10 19:11:45
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFBuildDieID.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
  
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFFBuildDieID.hxx               ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/21/05    First release of TIFFBuildDieID      ***/
/***  hho   1.2,3   11/21/05    Update to support multi-sites        ***/
/***  hho   1.4     09/19/06    Add C021 DieID support               ***/
/***  hho   1.5,6   01/12/07    Add C021_LBEBITS & C021_MAKEBITS enums**/
/***  hho   1.7     01/19/07    Add C021_ALLBITS enum                ***/ 
/***  hho   1.8     09/06/07    Add C021_GS60 and C014 enums.        ***/
/***  hho   1.9     10/05/07    Add ChkSumInc argument.              ***/
/***  hho   1.10    09/04/09    Add FabSite input argument.          ***/
/***  hho   1.11    02/09/10    Add C014_SR70 enum.                  ***/
/***  hho   1.12    04/29/10    Add PartialDieID argument.           ***/
/***********************************************************************/

//******************************************************************************
//  This routine is supported by enVision R12.1.x OS and later
//
//  Module : TIFFBuildDieID.hxx
//  Purpose: Header file for TIFFBuildDieID
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     04/21/05       First release of TIFFBuildDieID
// * HongHo     11/21/05       Update to support multi-sites
// * HongHo     09/19/06       Add C021 DieID support
// * HongHo     01/12/07       Add C021_LBEBITS & C021_MAKEBITS enums.
// *                           C021's cksum calculation is defaulted to exclude 
// *                           LBE or Make defined bits.
// *                           C021_LBEBITS's cksum calculation include LBE defined bits.
// *                           C021_MAKEBITS's cksum calculation include Make defined bits.
// * HongHo     01/19/07       Add C021_ALLBITS enum.
// * HongHo     09/06/07       Add C021_GS60 and C014 enums.
// * HongHo     10/05/07       Add ChkSumInc argument.
// * HongHo     09/04/09       Add FabSite input argument.
// * HongHo     02/09/10       Add C014_SR70 enum.
// * HongHo     04/29/10       Add PartialDieID argument.
//******************************************************************************

#if !defined(_TIFFBUILDDIEID_HXX_)
#define _TIFFBUILDDIEID_HXX_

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

class TIFFBuildDieID : public evm_BaseMFMethod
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
      TIFFBuildDieID( void );
      ~TIFFBuildDieID( void );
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
      boolean                             PartialDieID;
      FFTech                              Technology;
      ChkSumBits                          ChkSumInc;
      int                                 FabSite;
      ev_multi_str                        WaferId;
      ev_multi_int32                      ProbeX;
      ev_multi_int32                      ProbeY;
      ev_multi_str                        DesRev;
      ev_multi_int32                      MemRepaired;
      ev_multi_int32                      TestCode;
      ev_multi_str                        BEFabCode;
      ev_multi_str                        Reserved;
      ev_multi_str                        Reserved2;
      ev_multi_str                        Reserved3;
      ev_multi_str                        Reserved4;
      ev_multi_int32                      DieIDStartRow;
      ev_multi_str                        ReturnString;
      ev_multi_int32                      ReturnStartRow;
}; // class TIFFBuildDieID */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIFFBuildDieID_ARGUMENT_ARRAYS \

#endif // _TIFFBUILDDIEID_HXX_
