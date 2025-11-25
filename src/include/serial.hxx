#ifndef SERIAL_HXX
#define SERIAL_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eVt_serial class is used to communicate to the serial hardware controllers.  A description is as follows:             //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//    DebugDump                           Allow a dump of the debug information.                                              //
//                                                                                                                            //
//    error                               Returns TRUE if there has been an error on the serial line, FALSE if all is well.   //
//                                        This routine also passes back the status code and text representing the status.     //
//                                        If the "clear" parameter is TRUE, the status is cleared.                            //
//                                                                                                                            //
//    eVt_serial                          Create a serial object.  Opitionally specifies the test head number, the pointer    //
//                                        to the calling method and which serial controller port to attach to.                //
//                                                                                                                            //
//    initialize                          Initialize the Serial bus.                                                          //
//                                                                                                                            //
//    number                              Returns the number of the Serial controller that this object uses.                  //
//                                                                                                                            //
//    get_char                            Reads a single character from the serial port. Returns TRUE if the character was    //
//                                        correctly read, FALSE otherwise.                                                    //
//                                                                                                                            //
//    send_char                           Sends a single character to the serial port. Returns TRUE if the character was      //
//                                        correctly send, FALSE otherwise.                                                    //
//                                                                                                                            //
//    get_msg                             Reads a null terminated character string from the serial port. Returns TRUE if the  //
//                                        string was properly read, FALSE otherwise.                                          //
//                                                                                                                            //
//    send_msg                            Sends a null terminated character string to the serial port. Returns TRUE if the    //
//                                        string was properly send, FALSE otherwise.                                          //
//                                                                                                                            //
//    set_baud_rate                       Sets the serial port to the specified baud rate. Valid baud rates are 50, 75, 110,  //
//                                        134, 150, 300, 600, 1200, 2000, 2400, 3600, 4800, 9600, 19200. Returns TRUE if the  //
//                                        baud rate was properly set, FALSE otherwise.                                        //
//                                                                                                                            //
//    set_byte_width                      Sets the serial port to the specified byte width. Valid byte widths are 6, 7 or 8   //
//                                        bits. Returns TRUE if the byte width was properly set, FALSE otherwise.             //
//                                                                                                                            //
//    set_parity                          Sets the serial port to the specified parity. Valid parity choises are no parity    //
//                                        (eV_serial_no_parity), even parity(eV_serial_even_parity) or odd parity             //
//                                        (eV_serial_odd_parity). Returns TRUE if the parity was properly set, FALSE otherwise//
//                                                                                                                            //
//    valid                               Returns TRUE if this Serial object is valid (good), FALSE otherwise.                //
//    disable_inter_daemon & enable_inter_daemon are used
//                                        when Ev_exec (not Foreman) like to directly read the data from pannel.              //
//    get_fd                              Returns the port file descriptor so the EIM can delete it from                      //
//                                        EIM_Procs server loop.                                                              //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#ifdef LINUX
#include <termio.h>
#else
#include <sys/termio.h>
#endif
#include <tr_typedefs.h>
#ifndef EXTINTFMID_HXX
#include <ExtIntfMid.hxx>
#endif


  //setup enumerations for serial ports depending on tester type

  enum {
    eV_serial_op_bus      = -1,     // Operator panel line. There is one of these per test head.
    eV_serial_ph_bus      = -2,     // Prober/handler line. One per test head on EPIF boards(D50, D100 testers) only.
    eV_serial_user_bus    = -3,     // Auxillary line.      One per test head on EPIF boards(D50, D100 testers) only.
    eV_serial_tc_bus      = -4,     // System line.         One per system.
    eV_serial_tpa_bus     = -5,     // Consol line.         One per system on EPIF boards(D50, D100 testers) only.
    eV_serial_a_bus       = -6,     // Ultra port a.
    eV_serial_b_bus       = -7,     // Ultra port b.
    eV_serial_c_bus       = -8,     // Synchro port c.
    eV_serial_d_bus       = -9      // Synchro port d.
  };


const int eV_serial_no_parity   = 1;      // No parity is to be used.
const int eV_serial_even_parity = 2;      // Even parity is to be used.
const int eV_serial_odd_parity  = 3;      // Odd parity is to be used.

const int eV_serial_1_stop_bit  = 1;      // One stop bit is to be used.
const int eV_serial_15_stop_bit = 2;      // One and a half stop bits are to be used.
const int eV_serial_2_stop_bit  = 3;      // Two stop bits are to be used.

const int eV_sbus_ser_number_of_channels = 8; // The number of serial channels on the SBUS


class SOCK_IPC;

////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////

class eVt_serial_base
{
   public:
      eVt_serial_base( int port_number = eV_serial_op_bus,
                 int head = 1,
                 void *method = NULL );
      virtual ~eVt_serial_base() { };
        
      virtual void     DebugDump(FILE *fout = stderr, int indent = 0) = 0;
      virtual boolean  error(int& code, const char *&text, boolean clear = FALSE) = 0;
      virtual boolean  get_char(char& data) = 0;
      virtual boolean  get_msg(char* data, int max_data_len = 0) = 0;
      virtual boolean  initialize() = 0;
      virtual int      number() const = 0;
      virtual boolean  send_char(const char  data) = 0;
      virtual boolean  send_msg(const char* data) = 0;
      virtual boolean  set_baud_rate(const int baud_rate) = 0;
      virtual boolean  set_byte_width(const int byte_width = 8) = 0;
      virtual boolean  set_parity(const int parity = eV_serial_no_parity) = 0;
      virtual boolean  set_stop_bits(const int stop_bit = eV_serial_1_stop_bit) = 0;
      virtual boolean  valid() = 0;
      virtual boolean  flush_read_buffer() = 0;
      virtual boolean  flush_write_buffer() = 0;
      virtual int      get_fd() = 0;

      // The following methods are the way to talk
      // to interrupt daemon
      virtual void  enable_inter_daemon();
      virtual void  disable_inter_daemon();    
   protected:
      int  head_no;                      // used by interrupt daemon stuff
   private:
      eVt_serial_base(eVt_serial_base&);  // Declared so the compiler won't generate a default instance
      eVt_serial_base& operator =(eVt_serial_base&);        // Declared so the compiler won't generate a default instance
};// eVt_serial_base



////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////

//
//  eVt_serial
//
//  This is a wrapper around either the eVt_serial_epif or the eVt_serial_sbus
//
class eVt_serial: public eVt_serial_base
{
   public:
      eVt_serial(int port_number = eV_serial_op_bus,
                 int head = 1,
                 void *method = NULL);
      ~eVt_serial();
        
      void     DebugDump(FILE *fout = stderr, int indent = 0);
      boolean  error(int& code, const char *&text, boolean clear = FALSE);
      boolean  get_char(char& data);
      boolean  get_msg(char* data, int max_data_len = 0);
      boolean  initialize();
      int      number() const;
      boolean  send_char(const char  data);
      boolean  send_msg(const char* data);
      boolean  set_baud_rate(const int baud_rate);
      boolean  set_byte_width(const int byte_width = 8);
      boolean  set_parity(const int parity = eV_serial_no_parity);
      boolean  set_stop_bits(const int stop_bit = eV_serial_1_stop_bit);
      boolean  valid();
      boolean  flush_read_buffer();
      boolean  flush_write_buffer();
      int      get_fd();
    
   private:
      eVt_serial();            // Declared so the compiler won't generate a default instance
      eVt_serial(eVt_serial&); // Declared so the compiler won't generate a default instance
      eVt_serial& operator =(eVt_serial&); // Declared so the compiler won't generate a default instance

      // this points to the actual serial object
      eVt_serial_base  *serial;

};// eVt_serial


////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////


class eVt_serial_epif: public eVt_serial_base
{
   public:
      eVt_serial_epif(int port_number = eV_serial_op_bus, int head = 1, void *method = NULL);
      ~eVt_serial_epif();

      void     DebugDump(FILE *fout = stderr, int indent = 0);
      boolean  error(int& code, const char *&text, boolean clear = FALSE);
      boolean  get_char(char& data);
      boolean  get_msg(char* data, int max_data_len = 0);
      boolean  initialize();
      int      number() const;
      boolean  send_char(const char  data);
      boolean  send_msg(const char* data);
      boolean  set_baud_rate(const int baud_rate);
      boolean  set_byte_width(const int byte_width = 8);
      boolean  set_parity(const int parity = eV_serial_no_parity);
      boolean  set_stop_bits(const int stop_bit = eV_serial_1_stop_bit);
      boolean  valid();
      boolean  flush_read_buffer();
      boolean  flush_write_buffer();
      int      get_fd();

   private:
      eVt_serial_epif();                 // Declared so the compiler won't generate a default instance
      eVt_serial_epif(eVt_serial_epif&); // Declared so the compiler won't generate a default instance
      eVt_serial_epif& operator =(eVt_serial_epif&);      // Declared so the compiler won't generate a default instance

      void*    serial_support;   // Pointer to serial support object.
      int      serial_number;    // Serial controller number for this object.
      boolean  object_ok;        // Serial object is valid

};// eVt_serial_epif


////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////


class eVt_serial_sbus: public eVt_serial_base
{
   public:
      eVt_serial_sbus(int port_number = eV_serial_op_bus, int head = 1, void *method = NULL);
      ~eVt_serial_sbus();

      void     DebugDump(FILE *fout = stderr, int indent = 0);
      boolean  error(int& code, const char *&text, boolean clear = FALSE);
      boolean  get_char(char& data);
      boolean  get_msg(char* data, int max_data_len = 0);
      boolean  initialize();
      int      number() const;
      boolean  send_char(const char  data);
      boolean  send_msg(const char* data);
      boolean  set_baud_rate(const int baud_rate);
      boolean  set_byte_width(const int byte_width = 8);
      boolean  set_parity(const int parity = eV_serial_no_parity);
      boolean  set_stop_bits(const int stop_bit = eV_serial_1_stop_bit);
      boolean  valid();
      boolean  flush_read_buffer();
      boolean  flush_write_buffer();
      int      get_fd();


   private:
      eVt_serial_sbus();                 // Declared so the compiler won't generate a default instance
      eVt_serial_sbus(eVt_serial_epif&); // Declared so the compiler won't generate a default instance
      eVt_serial_sbus& operator =(eVt_serial_sbus&);      // Declared so the compiler won't generate a default instance
      boolean set_term_struct();         // Sets the termio struct and sends the ioctl command.

      void*    serial_support;   // Pointer to serial support object.
      int      serial_number;    // Serial controller number for this object.
      int      port_fd;          // file descriptor for the port for reading
      int      number_objects;   // number of objects using the same port
      boolean  object_ok;        // Serial object is valid
      unsigned cbaud;            // serial baud rate
      unsigned csize;            // serial character size
      unsigned cparity;          // serial parity
      unsigned cstop;            // serial stop bits
      int err_num;               // error code
      char err_msg[BUFSIZ];      // buffer to hold error msg.
      static const int MAX_LOOP_COUNT;
};// eVt_serial_sbus



#endif

