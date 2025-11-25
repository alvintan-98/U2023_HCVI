static char TITSK_hxx_Sccs_Id[80] = "@(#) TITSK.hxx 1.6 11/29/12 14:31:28   c TI";

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TITSK.hxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 09/04/08 11:25:30
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TITSK.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TITSK.hxx                        ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***        1.2     04/27/00    Make SCCS char unique                ***/
/***  sa    1.3     04/20/01    Added XlateRotationValue             ***/
/***  sa    1.4     04/20/01    Add rot_opvars                       ***/
/***  dvo   1.5     06/14/01    Add ExtIntfCommand functions         ***/
/***  dvo   1.14    09/04/08    Changes for R15.2.0 compatibility    ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TITSK.hxx
//  Purpose: Header file for TITSK
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TITSK_HXX_)
#define _TITSK_HXX_

// IMPORT LIBRARIES ************************************************************

#include <ExtIntfMid.hxx>
#include <evc_RunTime.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TITSK : public evm_BaseExtIntfMethod
{
   public: 

      // The following functions are to be coded by the ExternalInterface programmer.
      virtual void ExtIntfInit( ProgramControl *program, const int head );
      virtual void ExtIntfInput( ProgramControl *program, int head, int hwid, int event );
      virtual void ExtIntfExit( ProgramControl *program, boolean last );
      virtual void StartTest( ProgramControl *program, const char *text_msg );
      virtual void EndOfTest( ProgramControl *program,const int array_size,const int site[],const int serial[],const int hwbin[],const int swbin[],const int pass[]);
      virtual void Resetting( ProgramControl *program,const char *text_msg );
      virtual void EndOfReset( ProgramControl *program,const char *text_msg );
      virtual void LoadTestProg( ProgramControl *program, const char *text_msg );
      virtual void EndLoadTestProg( ProgramControl *program,const char *text_msg );
      virtual void TITSK::ExtIntfSendCommand(ProgramControl *program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid);
      virtual void TITSK::ExtIntfGetData(ProgramControl *program, const ExtIntfPort port_type, const int address, char *commandData, const int fid);

      // The following functions are coded by the MethodTool in the mid file.
      TITSK( void );
      ~TITSK( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

      // Added to support TI TestWare interface, quick and dirty
      void    TestWareWrite( const char *formatstr ... );
      boolean TestWareRead( void );
      virtual const char*  XlateRotationValue( ProgramControl *program ); 

   private: 
      // Here are the 'parameters' to the ExternalInterface.  The ExternalInterface
      // programmer should use these.
      const int                       wafer_name_len;
      const int                       lot_number_len;
      const int                       error_text_len;
      int                             Xflip;
      int                             Yflip;
      eVt_gpib *                      tsk_gpib;
      boolean                         user_reset;
      char *                          wafer_name;
      boolean                         initDone;
      boolean                         first_wafer;
      boolean                         first_die;
      boolean                         gpib_start;
      boolean                         InputCallingInit;
      int *                           OccupiedSites;
      int *                           selected_sites;
      int *                           loaded_sites;
      int *                           x_coords;
      int *                           y_coords;
      int                             num_loaded_sites;
      char *                          lot_number;
      char *                          wafer_ID;
      int                             Xcurrent;
      int                             Ycurrent;
      int                             on_wafer;
      int                             wafer_total;
      int                             multi_number;
      boolean                         tsk_debug_to_stderr;
      boolean                         tsk_debug_to_file;
      FILE*                           tsklogptr;
      boolean                         error_exists;
      int                             error_code;
      char*                           error_text;
      time_t                          tsklogtime;
      OpVarStruct*                    rot_opvars; 
      time_t*                         tsktimeptr;
      struct                          CoordinateOffset
      {
         int X;
         int Y;

         CoordinateOffset( void );
         ~CoordinateOffset( void );
         void DebugDump( FILE* the_file, int the_indent );
      }; // struct CoordinateOffset

      CoordinateOffset                Coordinate_offset[MAX_SITE_PLUSONE];

      // Here is the member function for initializing the local member data.
      void init_local_member_data( void );
      void free_local_member_data( void );

      // Here is the member function requested by the programmer.
      void            use_talk(const  char* message );
}; // class TITSK */

#endif // _TITSK_HXX_
