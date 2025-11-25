/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIDecodeDieID.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 05/07/08 17:09:57
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIDecodeDieID.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIDecodeDieID.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     05/07/08    First release of TIDecodeDieID       ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIDecodeDieID.hxx
//  Purpose: Header file for TIDecodeDieID
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIDECODEDIEID_HXX_)
#define _TIDECODEDIEID_HXX_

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

class TIDecodeDieID : public evm_BaseMFMethod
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
      enum BitOrder { LSB_XCoord = 0,
                      MSB_XCoord = 1
      }; // enum BitOrder

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIDecodeDieID( void );
      ~TIDecodeDieID( void );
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
      BitOrder                            FirstBitOrder;
      ev_multi_str                        DieIDStr;
      int                                 FabSite;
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
}; // class TIDecodeDieID */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIDecodeDieID_ARGUMENT_ARRAYS \

#endif // _TIDECODEDIEID_HXX_
