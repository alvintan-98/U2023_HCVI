#ifndef GPIB_HXX
#define GPIB_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eVt_gpib class is used to communicate to the GPIB hardware controllers.  A description is as follows:                 //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//    DebugDump                           Outputs the contents of the timer object to the specified file                      //
//                                                                                                                            //
//    address                             Return the value of the default address.                                            //
//                                                                                                                            //
//    command                             Send a GPIB command (data with ATN asserted).                                       //
//                                                                                                                            //
//    configure_for_listen                Configure the tester as a listener and the device specified by the address as a     //
//                                        talker.  If no address is specified, the default address is used.                   //
//                                                                                                                            //
//    configure_for_talk                  Configure the tester as a talker and the device specified by the address as a       //
//                                        listener.  If no address is specified, the default address is used.                 //
//                                                                                                                            //
//    eos_character                       Set the end-of-string character.                                                    //
//                                                                                                                            //
//    error                               Returns TRUE if there has been an error on the GPIB, FALSE if all is well.          //
//                                        This routine also passes back the status code and text representing the status.     //
//                                        If the "clear" parameter is TRUE, the status is cleared.                            //
//                                                                                                                            //
//    eVt_gpib                            Create a GPIB object and registers with the Interrupt Daemont.  Optionally specify  //
//                                        which gpib controller to connect to, the default address, the head number and the   //
//                                        pointer to the calling method.                                                      //
//                                                                                                                            //
//    get_data                            Get data from the device configured for talking.  "configure_for_listen" must       //
//                                        have been done before the data can be transferred.  The number of characters        //
//                                        transferred is passed back.  If a maximum number of characters is specified         //
//                                        (non-zero max_len), no more than the specified number of characters will be         //
//                                        transferred and a data overrun error will result.  If "eoi_end" is TRUE, the        //
//                                        data transfer will terminate when the EOI line is asserted with the last byte,      //
//                                        otherwise, the tranfer will terminate with a match of the end-of-string character.  //
//                                        The data will return null terminated and the end-of-string character will be        //
//                                        removed.                                                                            //
//                                                                                                                            //
//    initialize                          Initialize the GPIB bus.  Optionally, the address of the tester, the end-of-string  //
//                                        character, and the timeout may be specified here.                                   //
//                                                                                                                            //
//    listen                              Listen to the device specified by the address.  If no address is specified, the     //
//                                        default address is used.  This routine actually calls "configure_for_listen",       //
//                                        "get_data", and "untalk_unlisten".  See the description of those routines for more  //
//                                        information.                                                                        //
//                                                                                                                            //
//    number                              Returns the number of the GPIB controller that this object uses.                    //
//                                                                                                                            //
//    remote_enable                       Asserts or de-asserts the REN line.                                                 //
//                                                                                                                            //
//    send_data                           Send data to the device(s) configured for listening.  "configure_for_talk" must     //
//                                        have been done before the data can be transferred.  If the data is null terminated  //
//                                        and the specified data_len is zero, the data up to the null termination will be     //
//                                        sent.  If the specified data_len is non-zero, then the specified number of bytes    //
//                                        (or characters) will be sent.  If "eoi_end" is TRUE, the EOI line will be asserted  //
//                                        during the last byte transfer.                                                      //
//                                                                                                                            //
//    serial_poll                         Serial poll the device specified by the address.  If no address is specified, the   //
//                                        default address is used.  The serial poll status byte is passed back in the         //
//                                        "sp_status" parameter.  TRUE is returned if bit <6> is set in sp_status             //
//                                        (indicating the polled device is requesting service), FALSE otherwise.              //
//                                        For the sbus object, serial_poll continues to query the device until the srq bit    //
//                                        (bit 6) is no longer asserted.  This can lead to multiple reads at once.            //
//                                                                                                                            //
//    single_serial_poll                  Serial poll the device specified by the address.  If no address is specified, the   //
//                                        default address is used.  The serial poll status byte is passed back in the         //
//                                        "sp_status" parameter.  TRUE is returned if bit <6> is set in sp_status             //
//                                        (indicating the polled device is requesting service), FALSE otherwise.              //
//                                        single_serial_poll is only used for EIMs. There is only one read of the srqbyte     //
//                                        with each call.                                                                     //
//                                                                                                                            //
//    set_address                         Set the default address.                                                            //
//                                                                                                                            //
//    srq_enable                          Enables or disables SRQ (Service ReQuest) interrupts (computer being interrupted    //
//                                        when SRQ goes active).                                                              //
//                                                                                                                            //
//    srq_reinterrupt                     Will cause another interrupt if the SRQ line is asserted.  The GPIB controller      //
//                                        chip generates interrupts on the un-asserted to asserted transition of the SRQ      //
//                                        line.  Once the SRQ is asserted, no more interrupts will be generated.  This        //
//                                        becomes a problem when more than one GPIB devices are on a single bus and they      //
//                                        can generate service requests.  For example: Two devices, one with address 1 and    //
//                                        the other with address 2 share the same GPIB bus.  Device 2 generates an SRQ        //
//                                        causing the software to wakeup and do a serial poll.  The software is aware that    //
//                                        there are two devices, so does two serial polls, in the order of address 1 then     //
//                                        address 2.  If after the first serial poll but before the second serial poll, the   //
//                                        device with address 1 generates SRQ, the problem occurs.  Device 2 during its       //
//                                        serial poll indicates that it needs service and removes its SRQ drive.  The SRQ     //
//                                        line is still asserted though, because device 1 is holding the open collector       //
//                                        (or drain) SRQ line active.  No further edge will occur, so all future service      //
//                                        requests will be ignored.  Calling this "srq_reinterrupt" function after doing      //
//                                        the service request's routine will prevent this problem from happening.             //
//                                                                                                                            //
//    talk                                Talk to the device specified by the address.  If no address is specified, the       //
//                                        default address is used.  This routine actually calls "configure_for_talk",         //
//                                        "send_data", and "untalk_unlisten".  See the descriptions of those routines for     //
//                                        more information.                                                                   //
//                                                                                                                            //
//    timeout                             Set the timeout time.  If no GPIB bus activity happens for the timeout interval,    //
//                                        an error will occur.                                                                //
//                                                                                                                            //
//    untalk_unlisten                     Sends the GPIB untalk and unlisten commands on the bus.  This is typically done     //
//                                        after data messages are transferred between talkers and listeners.                  //
//                                                                                                                            //
//    valid                               Returns TRUE if this GPIB object is valid (good), FALSE otherwise.                  //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tr_typedefs.h>
#include <ev_timer.hxx>
#include <signal.h> // sig_atomic_t

#ifndef EXTINTFMID_HXX
#include <ExtIntfMid.hxx>
#endif

   ////////////////////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////////////////////////////////////////////////////////
   ////////////////////////////////////////////////////////////////////////////////////////////////
   
   struct eV_gpib_global {

         // SBUS constants
#define EV_SBUS_GPIB_DEVICES     14 // max number of devices per gpib card
#define EV_SBUS_NUMBER_OF_GPIBS   2 // max number of sbus gpibs (gpib0 and gpib1)
#define EV_SBUS_GPIB_ADDRESS_MAX 31
//#define EV_SBUS_GPIB_ADDRESS_MAX  14 // max number of devices per gpib card 
//         static const char* kSbusGpibDrivers[ (EV_SBUS_NUMBER_OF_GPIBS * EV_SBUS_GPIB_DEVICES) + EV_SBUS_NUMBER_OF_GPIBS ];
//         static const int   kSbusGpibAddressMax;  // SBUS_GPIB_DRIVERS
//         static const int   kSbusNumberOfDevices;   // 14
         static const int   kSbusSysStaticMagicNumber;

         // GLBIF constants
#define GLBIF_NUMBER_OF_GPIBS   eV_glbif_number_of_GPIBs  // fill in when available
#define GLBIF_GPIB_ADDRESS_MAX  30                       // fill in when available
         static const int   kGlbifGpibAddressMax;     // fill in when available
         static const int   kGlbifNumberOfGpibs;      // fill in when available
         static const int   kGlbifGpibAddressOffset;  // fill in when available
         static const int   kGlbifGpibAddressSpacing; // fill in when available
         static const int   kGlbifSysStaticMagicNumber;
   };

const int eV_gpib_inst_bus  = -1;
const int eV_gpib_ph_bus    = -2;
const int eV_gpib_sys_bus   = -3;


// The following are the error codes
const int gpib_ok_err                    = 0;
const int gpib_bad_number_err            = 1;
const int gpib_address_out_of_range_err  = 2;
const int gpib_timeout_err               = 3;
const int gpib_bad_data_length_err       = 4;
const int gpib_listen_data_overrun_err   = 5;
const int gpib_device_not_connected_err  = 6;
const int gpib_sem_not_available_err     = 7;
const int gpib_object_not_valid          = 8;

// the following are SBUS GPIB specific error codes
const int gpib_UNIX_err                             = 9;
const int gpib_GPIB_not_CIC_err                     = 10;
const int gpib_write_handshake_err                  = 11;
const int gpib_invalid_arguement_err                = 13;
const int gpib_GPIB_board_not_system_controller_err = 14;
const int gpib_invalid_GPIB_board_err               = 15;
const int gpib_DMA_hardware_err                     = 16;
const int gpib_DMA_timeout_err                      = 17;
const int gpib_invalid_operation_err                = 18;
const int gpib_filesystem_err                       = 19;
const int gpib_GPIB_bus_err                         = 20;
const int gpib_serial_poll_overflow_err             = 21;
const int gpib_SRQ_stuck_on__err                    = 22;
const int gpib_table_problem_err                    = 23;
const int gpib_unknown_err                          = 24;

const int gpib_no_driver                            = 25;
const int gpib_driver_open_failed                   = 26;
const int gpib_driver_initialization_failed         = 27;
const int gpib_object_constructor_failed            = 28;


////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////

// identifies the board that contains the GPIB ports
typedef enum {
   eV_SBUS,
   eV_GLBIF
} ev_GPIB_board;


struct eVt_sys_static     // GPIB global support object.  Must be static for all gpib objects.
{ // eVt_sys_static
      int          magic;
      unsigned16   *semaphore;
      unsigned8    *isr2_reg;
      unsigned8    *isr1_reg;
      boolean      *analyzer_on;
};// eVt_sys_static

struct eVt_gpib_support   // GPIB private support object.  Local to this object.
{ // eVt_gpib_support
      boolean      have_semaphore;
      boolean      simulate_mode;
      int          analyzer_file_id;
      eVt_time     semaphore_time;  // time to wait for semaphore
};// eVt_gpib_support

#define SUPPORT ((eVt_gpib_support*) gpib_support)
////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////

class eVt_gpib_base;  // forward declaration for eVt_gpib

//
//  eVt_gpib
//
//  Class used to create gpib objects.
//  This is basically a wrapper around a eVt_gpib_int, eVt_gpib_glibf
//  object.
//
class eVt_gpib
{ // eVt_gpib
   public:
      eVt_gpib        (int number = eV_gpib_ph_bus, int address = 1, int head = 1, void *method = NULL);
      ~eVt_gpib       (void);       // destructor
      void             DebugDump            (FILE *fout = stderr, int indent = 0);
      void             listen               (int address,
                                             char* data,
                                             int& data_len,
                                             int max_data_len = 0,
                                             int eoi_end = FALSE);

      int              number               (void) const;
      
      void             talk                 (int address,
                                              const char* data,
                                              int data_len,
                                              int eoi_end = ev_False );

      void  EnableDebug( void );

   private:

      eVt_gpib        (void);       // Declared so the compiler won't generate a default instance
      eVt_gpib        (eVt_gpib&);  // Declared so the compiler won't generate a default instance
      eVt_gpib& operator =      (eVt_gpib&);  // Declared so the compiler won't generate a default instance

      eVt_gpib_base  *gpib;   // pointer to the locally constructed gpib object;

      int status;
};



class eVt_gpib_base
{ // eVt_gpib_base
   public:
      eVt_gpib_base        (int numberIn = eV_gpib_ph_bus,
                            int addressIn = 1,
                            int headIn = 1,
                            void *methodIn = NULL);
      virtual ~eVt_gpib_base       (void);       // destructor
        
      void             DebugDump            (FILE *fout = stderr, int indent = 0);
      virtual void     command              (const char* data, int data_len = 0) = 0;
      virtual void     configure_for_listen (int address) = 0;
      virtual void     configure_for_talk   (int address) = 0;
      virtual void     eos_character        (char eos_char = '\n') = 0;
      virtual int      error                (int& code, char* text, int clear = FALSE);
      virtual void     get_data             (char* data,
                                             int& data_len,
                                             int max_data_len = 0,
                                             int eoi_end  = FALSE) = 0;
      virtual int  initialize           (int my_address = 0,
                                             char eos_char = '\n',
                                             eVt_time time = 1.0) = 0;
      virtual void     listen               (int address,
                                             char* data,
                                             int& data_len,
                                             int max_data_len = 0,
                                             int eoi_end  = FALSE) = 0;
      virtual void     remote_enable        (int remote_enable_on = TRUE) = 0;
      virtual void     send_data            (const char* data,
                                             int data_len    = 0,
                                             int eoi_end = FALSE) = 0;
      virtual int  serial_poll              (int address, char& sp_status) = 0;
      int          serial_poll              (char& sp_status);
      virtual int  single_serial_poll       (int address, char& sp_status) = 0;
      void             set_address          (int address = 1);
      virtual void     srq_enable           (int srq_interrupts_on = TRUE) = 0;
      virtual void     srq_reinterrupt      () = 0;
      virtual void     talk                 (int address,
                                             const char* data,
                                             int data_len    = 0,
                                             int eoi_end = FALSE) = 0;
      virtual void     timeout              (eVt_time time = 1.0);
      virtual void     untalk_unlisten      (void) = 0;
      int          valid                (void);

      virtual void  EnableDebug( void );
      virtual void  Display( void ) = 0;
      virtual int   GetConfig( int address, int option );

   protected:
      eVt_gpib_support*            gpib_support;                        // Pointer to GPIB support object.
      int              default_address;                     // Default address of GPIB resource.
      int              head;
      char             end_of_string_char;                  // Line delimiter.
      int              gpib_number;                         // GPIB controller number for this object.
      int          object_ok;                           // GPIB object is valid.
      int              status;                              // Status of GPIB port.
      eVt_time         timeout_time;                        // GPIB time out value.
      int          debug;
      
      virtual void     interface_clear      (void) = 0;         // Assert IFC line for at least 100uS.
      virtual int  invalid_address      (int address) = 0;  // Check for invalid GPIB address.
      virtual int  wait_for_gpib        (unsigned32 reg_name,
                                             unsigned8 bit_mask,
                                             unsigned8& reg_data) = 0;

      virtual void       write_byte (unsigned32 name,
                                     int instance,
                                     unsigned8 value) = 0;
      virtual unsigned8  read_byte  (unsigned32 name, int instance) = 0;

      // create the global static support array
      virtual int  create_global_support( void ) = 0;

   private:
      eVt_gpib_base        (void);         // Declared so the compiler won't generate a default instance
      eVt_gpib_base        (eVt_gpib_base&);    // Declared so the compiler won't generate a default instance
      eVt_gpib_base& operator =           (eVt_gpib_base&);    // Declared so the compiler won't generate a default instance

};// eVt_gpib_base


extern eVt_gpib *PTSGpib;	// Global pointer so that we only intantiate it once.  There 
				// is a problem of reset the PTS upon intantiating GPIB object.

extern eVt_gpib *PTSGpib_2;	// Global pointer, for channel 2 of PTS, so that we only intantiate it once. 


//////////////////////////////////////////////////////////////////////////////////////////////



// callback function for gpib event notification (via ibnotify)
int gpib_callback(int ud, int sta, int err, signed int cntl, void* data);

// callback data
struct gpib_callback_data_t
{
	int  flag; // incremented by callback
	int  mask; // GPIB event mask for notifications (0 diables notification)
	int  sta;  // GPIB status
	int  err;  // GPIB error error code
	signed int cnt;  // count value or errno if EDVR
	int* fd;   // pipe file descriptor pair
	int  callback_errno;  // callback internal error code
};



// gpib ports connected directly to the SPARC S-bus or the M-bus ( MM ) port(s)
class eVt_gpib_sbus: public eVt_gpib_base {
   public:

      eVt_gpib_sbus        ( int address = 1,
                             int head = 1,
                             void *method = NULL);
      ~eVt_gpib_sbus       (void);       // destructor

      virtual void     command              (const char* data,
                                             int data_len = 0);
      virtual void     configure_for_listen (int address);
      virtual void     configure_for_talk   (int address);
      virtual void     eos_character        (char eos_char = '\n');
      virtual int      error                (int& code, char* text, int clear = FALSE);
      virtual void     get_data             (char* data,
                                             int& data_len,
                                             int max_data_len = 0,
                                             int eoi_end  = FALSE);

      // initialize a specific gpib device
      virtual int  initialize           (int my_address = 0,
                                             char eos_char = '\n',
                                             eVt_time time = 1.0 );
      virtual void     listen               (int address,
                                             char* data,
                                             int& data_len,
                                             int max_data_len = 0,
                                             int eoi_end  = FALSE);
      virtual void     remote_enable        (int remote_enable_on = TRUE);
      virtual void     send_data            (const char* data,
                                             int data_len    = 0,
                                             int eoi_end = FALSE);
      virtual int  serial_poll              (int address, char& sp_status);
      virtual int  single_serial_poll       (int address, char& sp_status);
      virtual void     srq_enable           (int srq_interrupts_on = TRUE);
      virtual void     srq_reinterrupt      ();
      virtual void     talk                 (int address,
                                             const char* data,
                                             int data_len    = 0,
                                             int eoi_end = FALSE);
      virtual void     untalk_unlisten      (void);
      virtual void     timeout              (eVt_time time = 1.0);

      virtual void  Display( void );
      virtual int   GetConfig( int address, int option );

   protected:
   private:

      static int gpibBoard[EV_SBUS_NUMBER_OF_GPIBS];  // unit descriptor of the gpib controller board
      static int numGpib[EV_SBUS_NUMBER_OF_GPIBS];    // number of gpib objects per head
      static sig_atomic_t srq_pending[EV_SBUS_NUMBER_OF_GPIBS]; // flag for srq_reinterrupt
      int sbusDeviceNumber;     // The device number according to the sbus driver
      int sbusDeviceDescriptor; // unit descriptor for this gpib device
      char gpibName[12];        // string containing the gpib board being used.
      char devName[12];         // string containing the device being used.
      gpib_callback_data_t callback_data; // gpib notification callback data
      int notify_pipe_fd[2];              // notification socketpair file descriptors (MAGIC!! 2 for rd/wr)
      int eoi_enable;           // EOI flag for sends (was function-static)

      virtual void       interface_clear(void);
      virtual int    invalid_address(int address);
      virtual int    wait_for_gpib(unsigned32 reg_name,
                                       unsigned8 bit_mask,
                                       unsigned8& reg_data);
      virtual void       write_byte(unsigned32 name, int instance, unsigned8 value);
      virtual unsigned8  read_byte(unsigned32 name, int instance);

      int  init_device();
      int init_controller();
      void clearInternalInstruments( void );
      
      // create the global static support array
      virtual int  create_global_support( void );

      const int is_there_an_error( void );

      //To remove warning eVt_gpib_sbus::configure_for_listen hides the function eVt_gpib_base::configure_for_listen().
      void             configure_for_listen (void) 
      { EV_ASSERT0( FALSE, "Method not defined"); }
      //To remove warning eVt_gpib_sbus::configure_for_talk hides the function eVt_gpib_base::configure_for_talk().
      void             configure_for_talk   (void)
      { EV_ASSERT0( FALSE, "Method not defined"); }
      //To remove warning eVt_gpib_sbus::listen hides the function eVt_gpib_base::listen(char*, int&, int, int).
      void listen (char*, int&, int = 0, int = FALSE)
      { EV_ASSERT0( FALSE, "Method not defined"); }
      //To remove warning eVt_gpib_sbus::serial_poll hides the function eVt_gpib_base::serial_poll(char&).
      int serial_poll (char&)
      { EV_ASSERT0( FALSE, "Method not defined"); return 0;}
      //To remove warning eVt_gpib_sbus::serial_poll hides the function eVt_gpib_base::serial_poll(char&).
      int single_serial_poll (char&)
      { EV_ASSERT0( FALSE, "Method not defined"); return 0;}	
      //To remove warning eVt_gpib_sbus::talk hides the function eVt_gpib_base::talk(const char*, int, int).
      void talk (const char*, int = 0, int = FALSE)
      { EV_ASSERT0( FALSE, "Method not defined"); }  
};


//////////////////////////////////////////////////////////////////////////////////////////////


// gpib ports located on the GLBIF board
class eVt_gpib_glbif: public eVt_gpib_base {
   public:
      eVt_gpib_glbif        ( int number,
                             int address = 1,
                             int head = 1,
                             void *method = NULL);
      ~eVt_gpib_glbif       (void);       // destructor

      virtual void     command              (const char* data,
                                             int data_len = 0);
      virtual void     configure_for_listen (int address);
      virtual void     configure_for_talk   (int address);
      virtual void     eos_character        (char eos_char = '\n');
      virtual void     get_data             (char* data,
                                             int& data_len,
                                             int max_data_len = 0,
                                             int eoi_end  = FALSE);

      // initialize a specific gpib device
      virtual int  initialize           (int my_address = 0,
                                             char eos_char = '\n',
                                             eVt_time time = 1.0 );
      virtual void     listen               (int address,
                                             char* data,
                                             int& data_len,
                                             int max_data_len = 0,
                                             int eoi_end  = FALSE);
      virtual void     remote_enable        (int remote_enable_on = TRUE);
      virtual void     send_data            (const char* data,
                                             int data_len    = 0,
                                             int eoi_end = FALSE);
      virtual int  serial_poll              (int address, char& sp_status);
      virtual int  single_serial_poll       (int address, char& sp_status);
      virtual void     srq_enable           (int srq_interrupts_on = TRUE);
      virtual void     srq_reinterrupt      ();
      virtual void     talk                 (int address,
                                             const char* data,
                                             int data_len    = 0,
                                             int eoi_end = FALSE);
      virtual void     untalk_unlisten      (void);

      virtual void  Display( void );
      
   protected:
   private:

      virtual void   interface_clear(void);
      virtual int    invalid_address(int address);
      virtual int    wait_for_gpib(unsigned32 reg_name,
                                     unsigned8 bit_mask,
                                     unsigned8& reg_data);
      virtual void       write_byte (unsigned32 name, int instance, unsigned8 value);
      virtual unsigned8  read_byte  (unsigned32 name, int instance);

      // create the global static support array
      virtual int  create_global_support( void );

      //To remove warning eVt_gpib_glbif::configure_for_listen hides the function eVt_gpib_base::configure_for_listen().
      void             configure_for_listen (void) 
      { EV_ASSERT0( FALSE, "Method not defined"); }
      //To remove warning eVt_gpib_glbif::configure_for_talk hides the function eVt_gpib_base::configure_for_talk().
      void             configure_for_talk   (void)
      { EV_ASSERT0( FALSE, "Method not defined"); }
      //To remove warning eVt_gpib_glbif::listen hides the function eVt_gpib_base::listen(char*, int&, int, int).
      void listen (char*, int&, int = 0, int = FALSE)
      { EV_ASSERT0( FALSE, "Method not defined"); }
      //To remove warning eVt_gpib_glbif::serial_poll hides the function eVt_gpib_base::serial_poll(char&).
      int serial_poll (char&)
      { EV_ASSERT0( FALSE, "Method not defined"); return 0;}
      //To remove warning eVt_gpib_glbif::serial_poll hides the function eVt_gpib_base::serial_poll(char&).
      int single_serial_poll (char&)
      { EV_ASSERT0( FALSE, "Method not defined"); return 0;}
      //To remove warning eVt_gpib_glbif::talk hides the function eVt_gpib_base::talk(const char*, int, int).
      void talk (const char*, int = 0, int = FALSE)
      { EV_ASSERT0( FALSE, "Method not defined"); }  
};


#endif

