#ifndef EPIF_SERIAL_HXX
#define EPIF_SERIAL_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_epif_serial class is used to interface to the EPIF serial ports.  A description is as follows:                     //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    char_from_epif                      Gets a character that was received from the specified EPIF serial channel.  The     //
//                                        function returns TRUE if a character was received, FALSE otherwise.  Reasons for    //
//                                        FALSE returned are as follows: No pending character, invalid serial channel         //
//                                        specified, or system has not been initialized.                                      //
//                                                                                                                            //
//    char_to_epif                        Sends (queues up) a character to the specified EPIF serial channel.  The function   //
//                                        returns TRUE if the character was properly queued, FALSE otherwise.  Reasons for    //
//                                        FALSE returned are as follows: No room in the buffer, invalid serial channel        //
//                                        specified, or system has not been initialized.                                      //
//                                                                                                                            //
//    flush_from_epif                     Flushes the input (EPIF to enVision) serial buffer for the specified EPIF serial    //
//                                        channel.  This may be done when enVision first starts so that any previously        //
//                                        queued serial data is discarded.                                                    //
//                                                                                                                            //
//    flush_to_epif                       Flushes the output (enVision to EPIF) serial buffer for the specified EPIF serial   //
//                                        channel.  This will keep any unsent (buffered) serial data from being output to     //
//                                        the serial device hooked to the EPIF.                                               //
//                                                                                                                            //
//    initialize                          Initializes the EPIF serial system.  Should be called once for each process that    //
//                                        uses the EPIF serial system.                                                        //
//                                                                                                                            //
//    msg_from_epif                       Gets a null terminated character string that was received from the specified EPIF   //
//                                        serial channel.  The string will contain either the next data in the buffer (up     //
//                                        to a terminating character), all remaining data in the buffer, or all data that     //
//                                        fit in the users 'message' parameter.  The user may specify the message size by     //
//                                        passing a value to 'max_message_len'.  The default for 'max_message_len' is zero,   //
//                                        meaning unlimited.  The function returns TRUE if a message was received, FALSE      //
//                                        otherwise.  Reasons for FALSE returned are as follows: No pending character(s),     //
//                                        user's message space was overrun, invalid serial channel specified, or system has   //
//                                        not been initialized.                                                               //
//                                                                                                                            //
//    msg_to_epif                         Sends (queues up) a null terminated character string to the specified EPIF serial   //
//                                        channel (the null character is not sent).  The function returns TRUE if the message //
//                                        was properly queued, FALSE otherwise.  Reasons for FALSE returned are as follows:   //
//                                        No room in the buffer, invalid serial channel specified, or system has not been     //
//                                        initialized.                                                                        //
//                                                                                                                            //
//    pending_from_epif                   TRUE if there are any unread characters from the EPIF for the specified serial      //
//                                        channel, FALSE otherwise.                                                           //
//                                                                                                                            //
//    pending_to_epif                     TRUE if there are any unsent characters to the EPIF for the specified serial        //
//                                        channel, FALSE otherwise.                                                           //
//                                                                                                                            //
//    valid                               Returns TRUE if the EPIF serial system has been properly setup, FALSE otherwise.    //
//                                                                                                                            //
//                                                                                                                            //
//  Private data members                                                                                                      //
//                                                                                                                            //
//    epif_serial_initialized             TRUE if the EPIF serial system has been successfully initialized, FALSE otherwise.  //
//                                                                                                                            //
//    serial_data                         Pointer (virtual for this process) to the EPIF serial structure.                    //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

const int eV_epif_ser_number_of_channels      = 8;            // The number of serial channels on the EPIF
const int eV_epif_ser_from_epif_buffer_size   = 1024;         // Must be power of 2
const int eV_epif_ser_to_epif_buffer_size     = 1024;         // Must be power of 2
const int eV_epif_ser_from_epif_mask          = eV_epif_ser_from_epif_buffer_size - 1;
const int eV_epif_ser_to_epif_mask            = eV_epif_ser_to_epif_buffer_size   - 1;

struct eVt_epif_ser_data
  { // eVt_epif_ser_data
    unsigned16 from_epif_in [eV_epif_ser_number_of_channels];
    unsigned16 from_epif_out[eV_epif_ser_number_of_channels];
    unsigned16 to_epif_in   [eV_epif_ser_number_of_channels];
    unsigned16 to_epif_out  [eV_epif_ser_number_of_channels];
    char       from_epif_buf[eV_epif_ser_number_of_channels][eV_epif_ser_from_epif_buffer_size];
    char       to_epif_buf  [eV_epif_ser_number_of_channels][eV_epif_ser_to_epif_buffer_size];
  };// eVt_epif_ser_data

typedef eVt_epif_ser_data* eVt_epif_ser_data_ptr;

class eV_epif_serial
  { // eV_epif_serial
    public:

    private:
      static boolean                      epif_serial_initialized;
      static eVt_epif_ser_data_ptr        serial_data;
      eV_epif_serial                      (void);  // constructor
      ~eV_epif_serial                     (void);  // destructor
  };// eV_epif_serial

#endif

