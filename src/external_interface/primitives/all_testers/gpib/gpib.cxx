
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  the modeRegister will be used to interface with the reset and diag mode bits                                              //
//  Module:  gpib.cxx                                                                                                         //
//                                                                                                                            //
//  Created: GJL  08/17/93                                                                                                    //
//                                                                                                                            //
//  Purpose:                                                                                                                  //
//                                                                                                                            //
//  History:                                                                                                                  //
//           KSF  04/17/94  Modified to work with the Tester Independent Production software. All semaphore info has been     //
//                            moved to a separate object. Get and Release semaphore functions are local. This is temporary    //
//                            until we develop a more universal semaphore object that suports all communication objects.      //
//           KSF  05/11/94  Added optional head and method pointer to constructor for automatic registration with the         //
//                            Interrupt Daemon.                                                                               //
//                                                                                                                            //
//           GJL  05/13/94  Wait for CO bit as well as CIC bit after taking control asynchonously.                            //
//                                                                                                                            //
//           GJL  06/20/94  Have DS testers set eV_gpib_sys_bus to controller 0 (removed temporary code setting it to 1).     //
//                                                                                                                            //
//           KSF  07/11/94  Typecast constructor method to external interface type.                                           //
//                                                                                                                            //
//           GJL  01/10/95  Wait for CO bit as well as CIC bit after taking control synchonously (done for serial poll).      //
//                                                                                                                            //
//           vas  01/10/97  Updated compile directives for Delta NT (SPR LTXtr08407).                                         //
//                                                                                                                            //
//         -mpb-   5/08/98  Removed olde MM code.                                                                             //
//         -jmd-  07/29/98  Added test for simulate mode
//           msh  2008-03-04 Removed code in eVt_gpib_base::error that allocated and destroyed a local buffer and returned
//                           a pointer to it (what were they thinking) if text == NULL. Now asserts.
//                           Made Is_GPIB_Board_Available work in simulation.
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include <stdio.h>

#if !defined(GPIB_HXX)
#include <gpib.hxx>
#endif

#if !defined(PRIMITIVES_H)
#endif

#if !defined(INTERRUPTS_HXX)
#endif


#include <glbif_primitives.hxx>

#include <assert.h>


   ////////////////////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////////////////////////////////////////////////////////


//const int  eV_gpib_global::kSbusGpibAddressMax = 14;
//const int  eV_gpib_global::kSbusNumberOfDevices  = 14;
const int  eV_gpib_global::kSbusSysStaticMagicNumber = 2041983;  // fill in when available

// GLBIF constants
const int  eV_gpib_global::kGlbifGpibAddressMax       = 30;  // fill in when available
const int  eV_gpib_global::kGlbifNumberOfGpibs        = eV_glbif_number_of_GPIBs;
const int  eV_gpib_global::kGlbifGpibAddressOffset    = 0x0006000; // GPIB 0 base address
const int  eV_gpib_global::kGlbifGpibAddressSpacing   = 0x0002000; // Ports are separated by this amount
const int  eV_gpib_global::kGlbifSysStaticMagicNumber = 2041985; //  ??


const int sys_static_magic_number        = 2041983;


// ======================= Note: The following support routines may be moved to some other module. ========================== //

////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////    eVt_gpib    ///////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////


//****************************************************************************************************************************//
//*** Public Member Functions ************************************************************************************************//
//****************************************************************************************************************************//


//*** eVt_gpib::DebugDump ****************************************************************************************************//

void eVt_gpib::DebugDump (FILE *fout, int indent)

{ // eVt_gpib::DebugDump
   if( gpib )gpib->DebugDump( fout, indent );
} // eVt_gpib::DebugDump


//*** eVt_gpib::eVt_gpib *****************************************************************************************************//

eVt_gpib::eVt_gpib (int number, int address, int head, void *method):
   gpib( NULL ),
   status( gpib_ok_err )
{ // eVt_gpib::eVt_gpib

  // gpib not available in simulate mode
  if( (boolean)(tr_sp->execute_mode == EVx_USING_SIM ) ) return;
      
  // There must be a glbif and an sbus gpib board
  // must be a gpib port on the sbus or the glbif
  if( gpib == NULL ) {
    switch( number ) {

      // all instrumentation and system
      // ports are on the glbif gpib board
    case eV_gpib_inst_bus:
    case eV_gpib_sys_bus:
      gpib = new eVt_gpib_glbif( number, address, head, method );
      break;

      // all prober/handler ports are on the sbus gpib board
    case eV_gpib_ph_bus:
      gpib = new eVt_gpib_sbus( address, head, method );
      break;
         
    default:
      status = gpib_no_driver;
      return;
    };
  }

  if( gpib ) status = gpib_ok_err;
  else status = gpib_driver_open_failed;
      
} // eVt_gpib::eVt_gpib


//*** eVt_gpib::~eVt_gpib ****************************************************************************************************//

eVt_gpib::~eVt_gpib (void)

{ // eVt_gpib::~eVt_gpib
   if( gpib ) {
     delete gpib;
     gpib = NULL;
   }
} // eVt_gpib::~eVt_gpib



//*** eVt_gpib::listen *******************************************************************************************************//

void eVt_gpib::listen (int address, char* data, int& data_len, int max_data_len, int eoi_end)

{ // eVt_gpib::listen
   if( gpib ) gpib->listen( address, data, data_len, max_data_len, eoi_end );
} // eVt_gpib::listen



//*** eVt_gpib::talk *********************************************************************************************************//

void eVt_gpib::talk (int         address,
                     const char* data,
                     int         data_len,
                     int  eoi_end )

{ 
   if( gpib ) gpib->talk( address, data, data_len, eoi_end);
} 



void
eVt_gpib::EnableDebug( void )
{
   if( gpib ) gpib->EnableDebug( );
}


////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////    eVt_gpib_base    ////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////




//****************************************************************************************************************************//
//*** Private Member Functions ***********************************************************************************************//
//****************************************************************************************************************************//




//****************************************************************************************************************************//
//*** Public Member Functions ************************************************************************************************//
//****************************************************************************************************************************//


//*** eVt_gpib_base::DebugDump ****************************************************************************************************//

void eVt_gpib_base::DebugDump (FILE *fout, int indent)

{ // eVt_gpib_base::DebugDump
   fprintf (fout, "%s eVt_gpib_base::DebugDump:\n", EV_NS(ev_Indent (indent)));
   int  error_code;
   char error_text[80];
   int  bad_status = error (error_code, error_text, FALSE);
   fprintf (fout, "   %s this: %p\n",          EV_NS(ev_Indent (indent + 1)), this );
   fprintf (fout, "   object_ok: %5s\n",         EV_NS(BooleanName ((ev_boolean)object_ok)) );
   fprintf (fout, "   status: %s\n",             EV_NS(error_text));
   fprintf (fout, "   %s gpib_number: %1d\n",    EV_NS(ev_Indent (indent + 1)), gpib_number );
   fprintf (fout, "   default_address: %2d\n",   default_address );
   fprintf (fout, "   have_semaphore: %5s\n",    EV_NS(BooleanName (SUPPORT->have_semaphore)));
   fprintf (fout, "   %s timeout_time: %6.3f\n", EV_NS(ev_Indent (indent + 1)), timeout_time );
   fprintf (fout, "   semaphore_time: %6.3f\n",  SUPPORT->semaphore_time );
   fprintf (fout, "   end_of_string_char: %02X (hex)\n", (int) end_of_string_char);
} // eVt_gpib_base::DebugDump


//*** eVt_gpib_base::eVt_gpib_base *****************************************************************************************************//

eVt_gpib_base::eVt_gpib_base (int, int addressIn, int headIn, void * ):
   gpib_support( NULL ),
   default_address( addressIn ),
   head( headIn ),
   end_of_string_char( '\n' ),
   gpib_number( 0 ),
   object_ok( FALSE ),
   status( gpib_bad_number_err ),
   timeout_time( 1.0 ),
   debug( FALSE )
{
   //Moved this code up here so gpib_support will always get initialized.  The problem was that this
   //constructor would bail before it got to the 'new' statement and initializing code if an EPIF board
   //wasn't found or if one of the input parameters was bogus.  The destuctor then tries to clear and free
   //the memory that hasn't been allocated or initialized.  Moving these statements forward should have no
   //effect on the operation of this class.  -mpb- 5/08/98
   gpib_support = (eVt_gpib_support*) new (eVt_gpib_support);  // Create this objects support data
   SUPPORT->have_semaphore = FALSE;
   SUPPORT->simulate_mode = (boolean)(tr_sp->execute_mode  == EVx_USING_SIM );
   SUPPORT->analyzer_file_id = 0;
   SUPPORT->semaphore_time = 30.0; // Wait up to 30 seconds for the GPIB to become available
   //End of moved code
} // eVt_gpib_base::eVt_gpib_base


//*** eVt_gpib_base::~eVt_gpib_base ****************************************************************************************************//

eVt_gpib_base::~eVt_gpib_base (void)

{ // eVt_gpib_base::~eVt_gpib_base
//  delete (SUPPORT);
   if( gpib_support ) delete gpib_support;
   gpib_support = NULL;
} // eVt_gpib_base::~eVt_gpib_base



//*** eVt_gpib_base::error ********************************************************************************************************//

int eVt_gpib_base::error (int& code, char* text, int clear)

{ // eVt_gpib_base::error
  boolean bad_status = (boolean) (status != gpib_ok_err);
  code = status;
  
  boolean  localText = FALSE;

  assert(text != NULL);

  switch (status)
    { // get the text for the status
      case gpib_ok_err                   : strcpy (text, "GPIB OK"); break;
      case gpib_bad_number_err           : strcpy (text, "Invalid GPIB number specified"); break;
      case gpib_address_out_of_range_err : strcpy (text, "GPIB address out of range"); break;
      case gpib_timeout_err              : strcpy (text, "GPIB timeout"); break;
      case gpib_bad_data_length_err      : strcpy (text, "Invalid GPIB data length specified"); break;
      case gpib_listen_data_overrun_err  : strcpy (text, "GPIB listen data overrun"); break;
      case gpib_device_not_connected_err : strcpy (text, "GPIB device not connected"); break;
      case gpib_sem_not_available_err    : strcpy (text, "GPIB semaphore not available"); break;
      case gpib_object_not_valid         : strcpy (text, "GPIB object not valid"); break;

      // The following are SBUS GPIB specific errors
      case gpib_UNIX_err                              : strcpy (text, "GPIB UNIX Error"); break;
      case gpib_GPIB_not_CIC_err                      : strcpy (text, "GPIB Not CIC"); break;
      case gpib_write_handshake_err                   : strcpy (text, "Write Handshake Error"); break;
      case gpib_invalid_arguement_err                 : strcpy (text, "Invalid Argument"); break;
      case gpib_GPIB_board_not_system_controller_err  : strcpy (text, "GPIB Board Not System Controller"); break;
      case gpib_invalid_GPIB_board_err                : strcpy (text, "Invalid GPIB Board"); break;
      case gpib_DMA_hardware_err                      : strcpy (text, "DMA Hardware Error"); break;
      case gpib_DMA_timeout_err                       : strcpy (text, "DMA Timeout"); break;
      case gpib_invalid_operation_err                 : strcpy (text, "Invalid Operation"); break;
      case gpib_filesystem_err                        : strcpy (text, "Filesystem Error"); break;
      case gpib_GPIB_bus_err                          : strcpy (text, "GPIB Bus Error"); break;
      case gpib_serial_poll_overflow_err              : strcpy (text, "Serial Poll Overflow"); break;
      case gpib_SRQ_stuck_on__err                     : strcpy (text, "SRQ Stuck On"); break;
      case gpib_table_problem_err                     : strcpy (text, "Table Problem"); break;

      default : strcpy (text, "Unknown GPIB error");
    } // get the text for the status

  if (clear)
     status = gpib_ok_err;

  if( debug ) {
     fprintf( stdout, "   status = %s\n\n", text );
     fflush( stdout );
  }

  return (bad_status);
} // eVt_gpib_base::error







int eVt_gpib_base::serial_poll (char& sp_status)

{ // eVt_gpib_base::serial_poll
  return (serial_poll (default_address, sp_status));
} // eVt_gpib_base::serial_poll


//*** eVt_gpib_base::set_address **************************************************************************************************//

void eVt_gpib_base::set_address (int address)

{ // eVt_gpib_base::set_address
  if (invalid_address (address))
    return;

  default_address = address;
} // eVt_gpib_base::set_address





//*** eVt_gpib_base::timeout ******************************************************************************************************//

void eVt_gpib_base::timeout (eVt_time time)

{ // eVt_gpib_base::timeout
  if (!valid ())
    return;

  timeout_time = time;
} // eVt_gpib_base::timeout


//*** eVt_gpib_base::valid ********************************************************************************************************//

int eVt_gpib_base::valid (void)

{ // eVt_gpib_base::valid
  if (!object_ok)
    status = gpib_object_not_valid;

  return (object_ok);
} // eVt_gpib_base::valid


void
eVt_gpib_base::EnableDebug( void )
{
   debug = FALSE;
}

//void
//eVt_gpib_base::Display( void )
//{
//   fprintf( stdout, "%s:%d\n", __FILE__, __LINE__ );fflush( stdout );
//}

int
eVt_gpib_base::GetConfig( int, int )
{
   return 0;
}





