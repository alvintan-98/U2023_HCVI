#ifndef MBUS_SERIAL_HXX
#define MBUS_SERIAL_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_mbus_serial class is used to interface to the Pascal computer's serial ports through the multibus.  A description  //
//  is as follows:                                                                                                            //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    char_from_pas                       Gets a character that was sent by the Pascal serial port for the specified test     //
//                                        head.  The function returns TRUE if a character was received, FALSE otherwise.      //
//                                        Reasons for FALSE returned are as follows: No pending character, invalid test head  //
//                                        specified, or system has not been initialized.                                      //
//                                                                                                                            //
//    flush_from_pas                      Flushes the serial buffer from the Pascal serial port for the specified test head.  //
//                                        This should be done when enVision first gets control of the tester so that any      //
//                                        operator panel buttons pressed before enVision gets control are discarded.          //
//                                                                                                                            //
//    initialize                          Initializes the multibus serial system.  Should be called once for each process     //
//                                        that uses the multibus serial system.                                               //
//                                                                                                                            //
//    msg_to_pas                          Sends a null terminated character string to the Pascal serial port for the          //
//                                        specified test head.  The function returns TRUE if the message was properly sent,   //
//                                        FALSE otherwise.  Reasons for FALSE returned are as follows: No room in the buffer, //
//                                        invalid test head specified, or system has not been initialized.                    //
//                                                                                                                            //
//    pending_from_pas                    TRUE if there are any unread characters from the multibus serial system for the     //
//                                        specified serial channel, FALSE otherwise.                                          //
//                                                                                                                            //
//    pending_from_pas                    TRUE if there are any unsent characters to the multibus serial system for the       //
//                                        specified serial channel, FALSE otherwise.                                          //
//                                                                                                                            //
//    valid                               Returns TRUE if the multibus serial system has been properly setup,                 //
//                                        FALSE otherwise.                                                                    //
//                                                                                                                            //
//                                                                                                                            //
//  Private data members                                                                                                      //
//                                                                                                                            //
//    mbus_serial_initialized             TRUE if the multibus serial system has been successfully initialized,               //
//                                        FALSE otherwise.                                                                    //
//                                                                                                                            //
//    serial_data                         Pointer (virtual for this process) to the multibus serial structure.                //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tr_typedefs.h>
#include <mbus_primitives.hxx>

// **** Note: The following values that affect eVt_mbus_ser_data MUST match the Pascal definitions in rtm/pascal_switch.ins.pas

const int eV_mbus_ser_key_buffer_size         = 128;          // Must be power of 2
const int eV_mbus_ser_msg_buffer_size         = 1024;         // Must be power of 2
const int eV_mbus_ser_number_of_channels      = 2;
const int eV_mbus_ser_key_mask                = eV_mbus_ser_key_buffer_size - 1;
const int eV_mbus_ser_msg_mask                = eV_mbus_ser_msg_buffer_size - 1;

struct eVt_mbus_ser_data
  { // eVt_mbus_ser_data
    unsigned16 pas_to_env_in [eV_mbus_ser_number_of_channels];
    unsigned16 pas_to_env_out[eV_mbus_ser_number_of_channels];
    unsigned16 env_to_pas_in [eV_mbus_ser_number_of_channels];
    unsigned16 env_to_pas_out[eV_mbus_ser_number_of_channels];
    char       pas_to_env_buf[eV_mbus_ser_number_of_channels][eV_mbus_ser_key_buffer_size];
    char       env_to_pas_buf[eV_mbus_ser_number_of_channels][eV_mbus_ser_msg_buffer_size];
  };// eVt_mbus_ser_data

typedef eVt_mbus_ser_data* eVt_mbus_ser_data_ptr;

class eV_mbus_serial
  { // eV_mbus_serial
    public:
      static boolean    char_from_pas    (int ser_channel, char& character);
      static void       flush_from_pas   (int ser_channel);
      static boolean    initialize       (void);
      static boolean    msg_to_pas       (int ser_channel, const char* message);
      static boolean    pending_from_pas (int ser_channel);
      static boolean    pending_to_pas   (int ser_channel);
      static boolean    valid            (void);

    private:
      static boolean                     mbus_serial_initialized;
      static eVt_mbus_ser_data_ptr       serial_data;
      eV_mbus_serial                     (void);  // constructor
      ~eV_mbus_serial                    (void);  // destructor
  };// eV_mbus_serial

#endif

