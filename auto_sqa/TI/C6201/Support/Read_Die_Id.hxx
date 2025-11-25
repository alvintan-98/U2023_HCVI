//******************************************************************************
//
//  Module : Read_Die_Id.hxx
//  Purpose: Header file for Read_Die_Id
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_Read_Die_Id_HXX_)
#define _Read_Die_Id_HXX_
//#define VX250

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

class Read_Die_Id : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      Read_Die_Id( void );
      ~Read_Die_Id( void );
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
      ev_multi_int32                  Die_Id_resvcode;
      ev_multi_int32                  Die_Id_tstcode;
      ev_multi_int32                  Die_Id_rambit;
      ev_multi_boolean                Die_Id_chksum;
}; // class Read_Die_Id */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define Read_Die_Id_ARGUMENT_ARRAYS \

#endif // _Read_Die_Id_HXX_
