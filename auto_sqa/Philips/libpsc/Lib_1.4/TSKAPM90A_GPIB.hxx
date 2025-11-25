//******************************************************************************
//
//  Module : TSKAPM90A_GPIB.hxx
//  Purpose: Header file for TSKAPM90A_GPIB
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TSKAPM90A_GPIB_HXX_)
#define _TSKAPM90A_GPIB_HXX_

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

class TSKAPM90A_GPIB : public evm_BaseExtIntfMethod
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

      // The following functions are coded by the MethodTool in the mid file.
      TSKAPM90A_GPIB( void );
      ~TSKAPM90A_GPIB( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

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
      void            use_talk( char* message );
}; // class TSKAPM90A_GPIB */

#endif // _TSKAPM90A_GPIB_HXX_
