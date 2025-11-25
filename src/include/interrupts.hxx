#ifndef INTERRUPTS_HXX
#define INTERRUPTS_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eVt_interrupts class is used to interface interrupt generating hardware with the process handling the interrupts.     //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    eVt_interrupts                      Create an interrupts object.  There should only be one interrupts object per        //
//                                        TC (Tester Controller) since the generation of the object may do some hardware      //
//                                        initialization.                                                                     //
//                                                                                                                            //
//    hardware_file_id                    Returns the UNIX file id of the hardware that may generate interrupts.              //
//                                                                                                                            //
//    hardware_device_id                  Returns the unique identifier for the interrupting hardware device.                 //
//                                                                                                                            //
//    pending                             Returns TRUE if an interrupt is pending, FALSE otherwise.                           //
//                                                                                                                            //
//    valid                               Returns TRUE if this interrupt object is valid, FALSE otherwise.                    //
//                                                                                                                            //
//                                                                                                                            //
//  Hardware Device ID descriptions:                                                                                          //
//                                                                                                                            //
//    The hardware device IDs returned from the "hardware_device_id" function uniquely identify which device was generating   //
//    an interrupt.  The hardware device ID is an unsigned 32 bit integer with four 8 bit fields, indicating the device       //
//    qualities.  A value of zero indicates that either there was no hardware generating the interrupt or that the            //
//    interrupting device has been completely taken care of, therefore no further action is required.                         //
//                                                                                                                            //
//    The following are the bit fields:                                                                                       //
//                                                                                                                            //
//    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+                       //
//    |31                   24|23                   16|15                    8| 7                    0|                       //
//    |     Hardware Type     |      Device Type      |     Device Action     |     Device Number     |                       //
//    +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+                       //
//                                                                                                                            //
//    Hardware Type: This field describes the board type that is generating the interrupt.  Every circuit board that can      //
//                   generate an interrupt should have a unique hardware type.  If one circuit board can generate multiple    //
//                   interrupts so that different UNIX file ids are needed, then multiple hardware types should be used.      //
//                                                                                                                            //
//    Device Type:   This field indicates which of the different types of devices on the board is generating the interrupt.   //
//                                                                                                                            //
//    Device Action: This optional field may divide the different types of interrupts possible for a particular device        //
//                   into sub categories.                                                                                     //
//                                                                                                                            //
//    Device Number: This field indicates which of the devices (channel numbers) is interrupting.                             //
//                                                                                                                            //
//                                                                                                                            //
//    The defined "masks" below may be ORed together to generate the hardware device id values.                               //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tr_typedefs.h>

#define EV_INTR_HW_TYPE_MBUS     0x01000000
#define EV_INTR_HW_TYPE_EPIF     0x02000000
#define EV_INTR_HW_TYPE_SBUS_SERIAL  0x0400000  // Aurora Serial Board
#define EV_INTR_HW_TYPE_SBUS_GPIB    0x0800000  // National Instruments GPIB Board
#define EV_INTR_HW_TYPE_GLBIF    0x02000000
   
#define EV_INTR_DEV_TYPE_GPIB    0x00010000
#define EV_INTR_DEV_TYPE_SERIAL  0x00020000
#define EV_INTR_DEV_TYPE_PHIF    0x00030000

#define EV_INTR_DEV_PHIF_START   0x00000100
#define EV_INTR_DEV_PHIF_RESTART 0x00000200
#define EV_INTR_DEV_PHIF_EOW     0x00000300

class eVt_interrupts
  { // eVt_interrupts
    public:
                 eVt_interrupts     (void);  // constructor
                 eVt_interrupts     (int phif_port);  // constructor
                 ~eVt_interrupts    (void);  // destructor

    private:
                 eVt_interrupts     (eVt_interrupts&);  // Declared so the compiler won't generate a default instance
                 eVt_interrupts& operator =         (eVt_interrupts&);  // Declared so the compiler won't generate a default instance
      boolean    object_ok;
  };// eVt_interrupts

#endif

