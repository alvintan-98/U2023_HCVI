 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIRead_Die_Id_ni.hxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 09/08/04 15:12:03
        PREVIOUS DELTA  : 08/28/02 18:48:13
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRead_Die_Id_ni.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIRead_Die_Id_ni.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     02/14/01    First release of ReadDieID           ***/
/***  hho   1.2     08/24/01    Added Bitorder field for DieID bit   ***/ 
/***                            order reversed feature per TDL spec  ***/
/***  hho   1.3     09/04/01    Added revision comments              ***/
/***  hho   1.4     08/28/02    Added the DieID_UserArray field      ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIRead_Die_Id_ni.hxx
//  Purpose: Header file for TIRead_Die_Id_ni
//    8-24-2001  -HH-   Added Bitorder field for DieID bit order reversed feature 
//			            per TDL spec.
//    8-28-2002  -HH-   Added the DieID_UserArray field  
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

class TIRead_Die_Id_ni : public evm_BaseMFMethod
{
   public: 
      enum dieid_tech { C05 = 0,
                        C035 = 1
      }; // enum dieid_tech
      enum dieid_bitorder { LSB = 0,
                            MSB = 1
      }; // enum dieid_bitorder

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIRead_Die_Id_ni( void );
      ~TIRead_Die_Id_ni( void );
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
      evc_ArrayId                     DieID_UserArray;
      dieid_tech                      Technology;
      dieid_bitorder                  Bitorder;
      evc_Pgid                        Readback_pins;
      int                             First_word_index;
      int                             Second_word_index_or_count;
      int                             Third_word_index;
      int                             Fourth_word_index;
      ev_multi_evc_ArrayId            Die_Id_data;
      ev_multi_int32                  Die_Id_lot;
      ev_multi_int32                  Die_Id_wafer;
      ev_multi_int32                  Die_Id_fab;
      ev_multi_int32                  Die_Id_x;
      ev_multi_int32                  Die_Id_y;
      ev_multi_int32                  Die_Id_revcode;
      ev_multi_int32                  Die_Id_tstcode;
      ev_multi_int32                  Die_Id_rambit;
      ev_multi_int32                  Die_Id_resvcode;
      ev_multi_boolean                Die_Id_chksum;
}; // class TIRead_Die_Id_ni */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIRead_Die_Id_ni_ARGUMENT_ARRAYS \

#endif // _TIREAD_DIE_ID_HXX_
