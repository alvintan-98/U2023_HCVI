//******************************************************************************
//
//  Module : EG4080_OCR_GPIB.hxx
//  Purpose: Header file for EG4080_OCR_GPIB
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_EG4080_OCR_GPIB_HXX_)
#define _EG4080_OCR_GPIB_HXX_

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

class EG4080_OCR_GPIB : public evm_BaseExtIntfMethod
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
      EG4080_OCR_GPIB( void );
      ~EG4080_OCR_GPIB( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the ExternalInterface.  The ExternalInterface
      // programmer should use these.
      enum                            dummy_enum
      {
         MaxProbeSites=16,
         MaxProbeAddOne
      }; // enum dummy_enum

      eVt_gpib*                       gpib_port;
      boolean                         user_reset;
      int *                           OccupiedSites;
      int *                           selected_sites;
      int *                           loaded_sites;
      int *                           x_coords;
      int *                           y_coords;
      int                             num_loaded_sites;
      boolean                         PCOF_Flag;
      boolean                         clearSummary;
      int                             SiteCount;
      int                             OnWaferCode;
      struct                          prober_id_sw_rev
      {
         char model[6];
         char sw_rev_level[3];
         long sw_part_no;
         int  sw_ver_no;

         prober_id_sw_rev( void );
         ~prober_id_sw_rev( void );
         void DebugDump( FILE* the_file, int the_indent );
      }; // struct prober_id_sw_rev

      prober_id_sw_rev                ProbID;
      struct                          XY_coord_offsets
      {
         int Xcoord;
         int Ycoord;

         XY_coord_offsets( void );
         ~XY_coord_offsets( void );
         void DebugDump( FILE* the_file, int the_indent );
      }; // struct XY_coord_offsets

      XY_coord_offsets                die_coordinate_offsets[MaxProbeAddOne];
      XY_coord_offsets                ReferenceDie;

      // Here is the member function for initializing the local member data.
      void init_local_member_data( void );
      void free_local_member_data( void );

      // Here is the member function requested by the programmer.
      char *          get_string (char *message, int *mess_index);
      int             get_value (char *message, int *mess_index);
      void            parse_out_ID (char *message);
      void            parse_out_PCOF (char *message);
      void            parse_out_TS (char *message);
}; // class EG4080_OCR_GPIB */

#endif // _EG4080_OCR_GPIB_HXX_
