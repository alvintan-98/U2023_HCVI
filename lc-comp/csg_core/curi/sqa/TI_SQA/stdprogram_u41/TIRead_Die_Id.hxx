/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIRead_Die_Id.hxx                
        VERSION NO.     : 1.10
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 10/11/07 18:00:53
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRead_Die_Id.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIRead_Die_Id.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     02/14/01    First release of ReadDieID           ***/
/***  hho   1.2     08/24/01    Added Bitorder field for DieID bit   ***/ 
/***                            order reversed feature per TDL spec  ***/
/***  hho   1.3     09/04/01    Added revision comments              ***/
/***  hho   1.4     08/28/02    Added the DieID_UserArray field      ***/
/***  hho   1.5     09/08/04    Add C027 enums to be consistent w/   ***/
/***                            dieid_tech enums on TIReadDieIDTW.   ***/
/***  hho   1.6     10/04/06    Add C021 enum to be consistent w/    ***/
/***                            dieid_tech enums on TIReadDieIDTW.   ***/
/***  hho   1.7     10/16/06    Add UPP enum to be consistent w/     ***/
/***                            dieid_tech enums on TIReadDieIDTW.   ***/
/***  hho   1.8     01/12/07    Add C021_LBEBITS & C021_MAKEBITS enums**/
/***                            to be consistent w/dieid_tech enums  ***/
/***                            on TIReadDieIDTW.                    ***/
/***  hho   1.9     01/16/07    Add C021_ALLBITS enum                ***/
/***                            to be consistent w/dieid_tech enums  ***/
/***                            on TIReadDieIDTW.                    ***/
/***  hho   1.10    10/11/07    Add C021_GS60 & C014 enums           ***/
/***                            to be consistent w/dieid_tech enums  ***/
/***                            on TIReadDieIDTW.                    ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIRead_Die_Id.hxx
//  Purpose: Header file for TIRead_Die_Id
//    8-24-2001  -HH-   Added Bitorder field for DieID bit order reversed feature 
//			            per TDL spec.
//    8-28-2002  -HH-   Added the DieID_UserArray field  
//    9-08-2004  -HH-   Add C027 enums to be consistent w/ dieid_tech enums on 
//                      TIReadDieIDTW.  
//                      This test method supports only C05 and C035 technologies. 
//   10-04-2006  -HH-   Add C021 enums to be consistent w/ dieid_tech enums on 
//                      TIReadDieIDTW.  
//                      This test method supports only C05 and C035 technologies. 
//   10-16-2006  -HH-   Add UPP enums to be consistent w/ dieid_tech enums on 
//                      TIReadDieIDTW.  
//   01-12-2007  -HH-   Add C021_LBEBITS & C021_MAKEBITS enums to be consistent 
//                      w/dieid_tech enums on TIReadDieIDTW.  
//   01-16-2007  -HH-   Add C021_ALLBITS enum to be consistent 
//                      w/dieid_tech enums on TIReadDieIDTW.  
//   10-11-2007  -HH-   Add C021_GS60 & C014 enums to be consistent 
//                      w/dieid_tech enums on TIReadDieIDTW.  
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIREAD_DIE_ID_HXX_)
#define _TIREAD_DIE_ID_HXX_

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

class TIRead_Die_Id : public evm_BaseMFMethod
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
      enum dieid_bitorder { LSB = 0,
                            MSB = 1
      }; // enum dieid_bitorder

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIRead_Die_Id( void );
      ~TIRead_Die_Id( void );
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
      evc_ArrayId                         DieID_UserArray;
      dieid_tech                          Technology;
      dieid_bitorder                      Bitorder;
      evc_Pgid                            Readback_pins;
      int                                 First_word_index;
      int                                 Second_word_index_or_count;
      int                                 Third_word_index;
      int                                 Fourth_word_index;
      ev_multi_evc_ArrayId                Die_Id_data;
      ev_multi_int32                      Die_Id_lot;
      ev_multi_int32                      Die_Id_wafer;
      ev_multi_int32                      Die_Id_fab;
      ev_multi_int32                      Die_Id_x;
      ev_multi_int32                      Die_Id_y;
      ev_multi_int32                      Die_Id_revcode;
      ev_multi_int32                      Die_Id_tstcode;
      ev_multi_int32                      Die_Id_rambit;
      ev_multi_int32                      Die_Id_resvcode;
      ev_multi_boolean                    Die_Id_chksum;
}; // class TIRead_Die_Id */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIRead_Die_Id_ARGUMENT_ARRAYS \

#endif // _TIREAD_DIE_ID_HXX_
