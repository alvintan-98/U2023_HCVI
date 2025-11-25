#ifndef SBUS_SERIAL_HXX
#define SBUS_SERIAL_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_sbus_serial class is used to interface to the SBUS serial ports.  A description is as follows:                     //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    char_from_sbus                      Gets a character that was received from the specified SBUS serial channel.  The     //
//                                        function returns TRUE if a character was received, FALSE otherwise.  Reasons for    //
//                                        FALSE returned are as follows: No pending character, invalid serial channel         //
//                                        specified, or system has not been initialized.                                      //
//                                                                                                                            //
//    char_to_sbus                        Sends (queues up) a character to the specified SBUS serial channel.  The function   //
//                                        returns TRUE if the character was properly queued, FALSE otherwise.  Reasons for    //
//                                        FALSE returned are as follows: No room in the buffer, invalid serial channel        //
//                                        specified, or system has not been initialized.                                      //
//                                                                                                                            //
//    flush_from_sbus                     Flushes the input (SBUS to enVision) serial buffer for the specified SBUS serial    //
//                                        channel.  This may be done when enVision first starts so that any previously        //
//                                        queued serial data is discarded.                                                    //
//                                                                                                                            //
//    flush_to_sbus                       Flushes the output (enVision to SBUS) serial buffer for the specified SBUS serial   //
//                                        channel.  This will keep any unsent (buffered) serial data from being output to     //
//                                        the serial device hooked to the SBUS.                                               //
//                                                                                                                            //
//    initialize                          Initializes the SBUS serial system.  Should be called once for each process that    //
//                                        uses the SBUS serial system.                                                        //
//                                                                                                                            //
//    msg_from_sbus                       Gets a null terminated character string that was received from the specified SBUS   //
//                                        serial channel.  The string will contain either the next data in the buffer (up     //
//                                        to a terminating character), all remaining data in the buffer, or all data that     //
//                                        fit in the users 'message' parameter.  The user may specify the message size by     //
//                                        passing a value to 'max_message_len'.  The default for 'max_message_len' is zero,   //
//                                        meaning unlimited.  The function returns TRUE if a message was received, FALSE      //
//                                        otherwise.  Reasons for FALSE returned are as follows: No pending character(s),     //
//                                        user's message space was overrun, invalid serial channel specified, or system has   //
//                                        not been initialized.                                                               //
//                                                                                                                            //
//    msg_to_sbus                         Sends (queues up) a null terminated character string to the specified SBUS serial   //
//                                        channel (the null character is not sent).  The function returns TRUE if the message //
//                                        was properly queued, FALSE otherwise.  Reasons for FALSE returned are as follows:   //
//                                        No room in the buffer, invalid serial channel specified, or system has not been     //
//                                        initialized.                                                                        //
//                                                                                                                            //
//    pending_from_sbus                   TRUE if there are any unread characters from the SBUS for the specified serial      //
//                                        channel, FALSE otherwise.                                                           //
//                                                                                                                            //
//    pending_to_sbus                     TRUE if there are any unsent characters to the SBUS for the specified serial        //
//                                        channel, FALSE otherwise.                                                           //
//                                                                                                                            //
//    valid                               Returns TRUE if the SBUS serial system has been properly setup, FALSE otherwise.    //
//                                                                                                                            //
//                                                                                                                            //
//  Private data members                                                                                                      //
//                                                                                                                            //
//    sbus_serial_initialized             TRUE if the SBUS serial system has been successfully initialized, FALSE otherwise.  //
//                                                                                                                            //
//    serial_data                         Pointer (virtual for this process) to the SBUS serial structure.                    //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

const int eV_sbus_ser_number_of_channels      = 8;            // The number of serial channels on the SBUS
const int eV_sbus_ser_from_sbus_buffer_size   = 1024;         // Must be power of 2
const int eV_sbus_ser_to_sbus_buffer_size     = 1024;         // Must be power of 2
const int eV_sbus_ser_from_sbus_mask          = eV_sbus_ser_from_sbus_buffer_size - 1;
const int eV_sbus_ser_to_sbus_mask            = eV_sbus_ser_to_sbus_buffer_size   - 1;

struct eVt_sbus_ser_data
  { // eVt_sbus_ser_data
    unsigned16 from_sbus_in [eV_sbus_ser_number_of_channels];
    unsigned16 from_sbus_out[eV_sbus_ser_number_of_channels];
    unsigned16 to_sbus_in   [eV_sbus_ser_number_of_channels];
    unsigned16 to_sbus_out  [eV_sbus_ser_number_of_channels];
    char       from_sbus_buf[eV_sbus_ser_number_of_channels][eV_sbus_ser_from_sbus_buffer_size];
    char       to_sbus_buf  [eV_sbus_ser_number_of_channels][eV_sbus_ser_to_sbus_buffer_size];
  };// eVt_sbus_ser_data

typedef eVt_sbus_ser_data* eVt_sbus_ser_data_ptr;

class eV_sbus_serial
  { // eV_sbus_serial
    public:
      static boolean    char_from_sbus    (int ser_channel, char& character);
      static boolean    char_to_sbus      (int ser_channel, char character);
      static void       flush_from_sbus   (int ser_channel);
      static void       flush_to_sbus     (int ser_channel);
      static boolean    initialize        (void);
      static boolean    msg_from_sbus     (int ser_channel, char* message, int max_message_len = 0);
      static boolean    msg_to_sbus2       (int ser_channel, const char* message);
      static boolean    msg_to_sbus       (int ser_channel, const char* message);
      static boolean    pending_from_sbus (int ser_channel);
      static boolean    pending_to_sbus   (int ser_channel);
      static boolean    valid             (void);

    private:
      static boolean                      sbus_serial_initialized;
      static eVt_sbus_ser_data_ptr        serial_data;
      eV_sbus_serial                      (void);  // constructor
      ~eV_sbus_serial                     (void);  // destructor
  };// eV_sbus_serial

#endif

