#ifndef GLBIF_COMMAND_HXX
#define GLBIF_COMMAND_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_glbif_command class is used to interface to the GLBIF command system.  The command system is the mechanism used for  //
//  commands or actions to be passed between the GLBIF and the TC.  The command system implements a two direction FIFO in      //
//  which commands are queued, then executed.  Examples of commands are: "Serial data from channel 3 is available" or         //
//  "Bin PHIF channel 0 to 6".  A reserved "escape" command is designated for future expansion.                               //
//                                                                                                                            //
//  A description is as follows:                                                                                              //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    command_from_glbif                   Gets a command from the GLBIF.  The function returns TRUE if a command is available, //
//                                        FALSE otherwise.  Reasons for FALSE returned are as follows: No pending command     //
//                                        or system has not been initialized.                                                 //
//                                                                                                                            //
//    command_to_glbif                     Sends (queues up) a command to the GLBIF.  The function returns TRUE if the command  //
//                                        was properly queued, FALSE otherwise.  Reasons for FALSE returned are as follows:   //
//                                        No room in the buffer or system has not been initialized.                           //
//                                                                                                                            //
//    flush_from_glbif                     Flushes the input (GLBIF to enVision) command buffer.  This may be done when         //
//                                        enVision first starts so that any previously queued command data is discarded.      //
//                                                                                                                            //
//    flush_to_glbif                       Flushes the output (enVision to GLBIF) command buffer.  This will keep any           //
//                                        unprocessed (buffered) command data from being processed.                           //
//                                                                                                                            //
//    initialize                          Initializes the GLBIF command system.  Should be called once for each process that   //
//                                        uses the GLBIF command system.                                                       //
//                                                                                                                            //
//    pending_from_glbif                   TRUE if there are any unread commands from the GLBIF, FALSE otherwise.               //
//                                                                                                                            //
//    pending_to_glbif                     TRUE if there are any unsent commands to the GLBIF, FALSE otherwise.                 //
//                                                                                                                            //
//    valid                               Returns TRUE if the GLBIF command system has been properly setup, FALSE otherwise.   //
//                                                                                                                            //
//                                                                                                                            //
//  Private data members                                                                                                      //
//                                                                                                                            //
//    glbif_command_initialized            TRUE if the GLBIF command system has been successfully initialized, FALSE otherwise. //
//                                                                                                                            //
//    command_data                        Pointer (virtual for this process) to the GLBIF command structure.                   //
//                                                                                                                            //
//                                                                                                                            //
//  Command descriptions:                                                                                                     //
//                                                                                                                            //
//    The commands passed between the GLBIF and the TC follow the following description:                                       //
//                                                                                                                            //
//    Commands are presently 1 byte in length.  There is a definition for each of the 8 bits so that a consistent command     //
//    format may be followed.  The escape command allows for free formatted commands to follow.                               //
//                                                                                                                            //
//                                  Number/Channel                                                                            //
//          Resource      I/O  <----------------------|      Unused bits will have a value of zero.                           //
//    +-----+-----+-----+-----+-----+-----+-----+-----+                                                                       //
//    |  7     6     5  |  4  |  3     2     1     0  |      The 4 LSBs contain the resource number or channel and/or         //
//    +-----+-----+-----+-----+-----+-----+-----+-----+      other resource specific data.  The resource number starts        //
//                            |---------------------->       in bit <0> and may grow to however many bits it needs.           //
//                                Resource Specific          The specific information starts at bit <3> and may grow          //
//                                                           to however many bits it needs.                                   //
//    The bit meanings are:                                                                                                   //
//                                                                                                                            //
//            Resource                        I/O bit                    PHIF specific codes (bits <3:1>)                     //
//    Value (binary) |  Meaning        Value |    Meaning                                                                     //
//    ---------------+-----------      ------+----------------           When I/O bit = 1                                     //
//      0     000    | Don't use          0  | Output to GLBIF              bit 3 = EOW (End Of Wafer) interrupt               //
//      1     001    | Serial             1  | Input from GLBIF             bit 2 = Restart interrupt                          //
//      2     010    | PHIF                                                bit 1 = Start interrupt                            //
//      3     011    | PHIF config                                       When I/O bit = 0                                     //
//     4-6           | Undefined                                           bits <3:1> = Bin value                             //
//      7     111    | Escape                                                                                                 //
//                                                                                                                            //
//    Examples:                                                                                                               //
//                                                                                                                            //
//             Value                             Meaning                                                                      //
//       (hex)   (binary)                                                                                                     //
//       0x26   001 0 0 110        "Send data to serial channel 6"                                                            //
//       0x33   001 1 0 011        "Serial data from channel 3 is available"                                                  //
//       0x4C   010 0 110 0        "Bin PHIF channel 0 to 6"                                                                  //
//       0x53   010 1 001 1        "Start of test from PHIF channel 1"                                                        //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

const int eV_glbif_cmd_from_glbif_buffer_size   = 128;         // Must be power of 2
const int eV_glbif_cmd_to_glbif_buffer_size     = 128;         // Must be power of 2
const int eV_glbif_cmd_from_glbif_mask          = eV_glbif_cmd_from_glbif_buffer_size - 1;
const int eV_glbif_cmd_to_glbif_mask            = eV_glbif_cmd_to_glbif_buffer_size   - 1;

#define GLBIF_SERIAL_BITS       0x20
#define GLBIF_PHIF_BITS         0x40
#define GLBIF_PHIF_CONFIG_BITS  0x60
#define GLBIF_ESC_BITS          0xE0
#define GLBIF_INPUT_BITS        0x10
#define GLBIF_OUTPUT_BITS       0x00
#define GLBIF_PHIF_START_BITS   0x02
#define GLBIF_PHIF_RESTART_BITS 0x04
#define GLBIF_PHIF_EOW_BITS     0x08

struct eVt_glbif_cmd_data_struct
  { // eVt_glbif_cmd_data
    unsigned16 from_glbif_in;
    unsigned16 from_glbif_out;
    unsigned16 to_glbif_in;
    unsigned16 to_glbif_out;
    unsigned8  from_glbif_buf[eV_glbif_cmd_from_glbif_buffer_size];
    unsigned8  to_glbif_buf  [eV_glbif_cmd_to_glbif_buffer_size];
};// eVt_glbif_cmd_data_struct

extern struct eVt_glbif_cmd_data_struct  eVt_glbif_cmd_data;

typedef eVt_glbif_cmd_data_struct* eVt_glbif_cmd_data_ptr;

class eV_glbif_command
  { // eV_glbif_command
    public:

   private:
      static boolean                      glbif_command_initialized;
      static eVt_glbif_cmd_data_ptr        command_data;
      eV_glbif_command                     (void);  // constructor
      ~eV_glbif_command                    (void);  // destructor
  };// eV_glbif_command

#endif

