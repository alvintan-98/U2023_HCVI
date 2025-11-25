#ifndef MBUS_PRIMITIVES_HXX
#define MBUS_PRIMITIVES_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_mbus class is used to interface to the Pascal computer's multibus.  A description is as follows:                   //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    get_file_id                         Returns the file id of the multibus.                                                //
//                                                                                                                            //
//    get_ptr                             Returns a pointer to the multibus, offset by the value passed in (in bytes).        //
//                                                                                                                            //
//    initialize                          Initializes the multibus.  Should be called once for each process that uses the     //
//                                        multibus.  Returns TRUE if the initialization was successful, FALSE otherwise.      //
//                                                                                                                            //
//    interrupts_off                      Turns off interrupt handling for the MBIF.  The following happens when interrupts   //
//                                        are turned off:                                                                     //
//                                         * Multibus generated interrupts (such as GPIB) are not allowed to pass to the VME. //
//                                         * Pending select statements are not notified.  No signals are generated.           //
//                                                                                                                            //
//    interrupts_on                       Turns on interrupt handling for the MBIF.    The following happens when interrupts  //
//                                        are turned on:                                                                      //
//                                         * Multibus generated interrupts (such as GPIB) are passed to the VME.              //
//                                         * Pending select statements are notified.  Signals are generated if necessary.     //
//                                                                                                                            //
//    read8                               Reads and returns the byte from the multibus for the address passed in.             //
//                                        Note: The LSB of the address is inverted because of byte swapping.  This should be  //
//                                              used only for actual devices on the multibus (such as the GPIB controllers).  //
//                                              The dual-port memory does need this swap, thus will return the wrong byte of  //
//                                              the 16 bit word.  If read8 is to be used for the dual-port memory, the        //
//                                              calling program should invert the LSB before making the call.  A preferrable  //
//                                              way of accessing dual-port memory is through a pointer returned from get_ptr. //
//                                                                                                                            //
//    read16                              Reads and returns the 16 bit word from the multibus for the address passed in.      //
//                                                                                                                            //
//    read32                              Reads and returns the 32 bit word from the multibus for the address passed in.      //
//                                                                                                                            //
//    read_interrupts                     Reads and clears interrupt status and passes back pertinent information.  Returns   //
//                                        TRUE if there were any pending interrupts, FALSE otherwise.                         //
//                                                                                                                            //
//    valid                               Returns TRUE if the multibus has been properly setup, FALSE otherwise.              //
//                                                                                                                            //
//    write8                              Writes the passed in data byte to the passed in address.                            //
//                                        Note: The LSB of the address is inverted because of byte swapping.  This should be  //
//                                              used only for actual devices on the multibus (such as the GPIB controllers).  //
//                                              The dual-port memory does need this swap, thus will write the wrong byte of   //
//                                              the 16 bit word.  If write8 is to be used for the dual-port memory, the       //
//                                              calling program should invert the LSB before making the call.  A preferrable  //
//                                              way of accessing dual-port memory is through a pointer returned from get_ptr. //
//                                                                                                                            //
//    write16                             Writes the passed in 16 bit data word to the passed in address.                     //
//                                                                                                                            //
//    write32                             Writes the passed in 32 bit data word to the passed in address.                     //
//                                                                                                                            //
//                                                                                                                            //
//  Private data members                                                                                                      //
//                                                                                                                            //
//    mbus_initialized                    TRUE if the multibus has been successfully initialized, FALSE otherwise.            //
//                                                                                                                            //
//    mbus_ptr                            Pointer (virtual for this process) to the multibus.                                 //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tr_typedefs.h>

const int eV_mbus_number_of_GPIBs = 3;  // There are 3 GPIB controllers through the multibus

// The following are the address definitions of the Bit3 dual port memory
const unsigned32 mbus_high_res_timer_addr  = 0x00080000;
const unsigned32 mbus_sem_count_addr       = 0x00080010;
const unsigned32 mbus_sem_owner_addr       = 0x00080012;
const unsigned32 mbus_sem_last_owner_addr  = 0x00080014;
const unsigned32 mbus_serial_data_addr     = 0x00080100;
const unsigned32 mbus_tpa_interrupt_addr   = 0x00081000;
const unsigned32 mbus_gpib_sys_static_addr = 0x00082000;


struct eVt_mbus_interrupt_data
  { // eVt_mbus_interrupt_data
    boolean   mb_software;                         // TRUE for multibus software interrupts (usually HP/Apollo computer)
    boolean   vme_software;                        // TRUE for VME software interrupts (usually Force 88K board)
    boolean   gpib[eV_mbus_number_of_GPIBs];       // TRUE for GPIB controller interrupt (one for each controller)
    unsigned8 mb_status;                           // Full value of multibus status register
    unsigned8 vme_status;                          // Full value of VME status register
    unsigned8 gpib_isr2[eV_mbus_number_of_GPIBs];  // Full value of GPIB ISR2 register (one for each controller)
  };// eVt_mbus_interrupt_data

class eV_mbus
  { // eV_mbus
    public:
      static int        get_file_id         (void);
      static void*      get_ptr             (unsigned32 offset = 0);
      static void       interrupts_off      (void);
      static void       interrupts_on       (void);
      static boolean    initialize          (void);
      static unsigned8  read8               (unsigned32 address);
      static unsigned16 read16              (unsigned32 address);
      static unsigned32 read32              (unsigned32 address);
      static boolean    read_interrupts     (eVt_mbus_interrupt_data&);
      static boolean    valid               (void);
      static void       write8              (unsigned32 address, unsigned8  data);
      static void       write16             (unsigned32 address, unsigned16 data);
      static void       write32             (unsigned32 address, unsigned32 data);

    private:
      static boolean    mbus_initialized;   // TRUE when properly initialized
      static int        fdriver;            // file id to UNIX driver
      static unsigned8* mbus_ptr;           // pointer to  8 bit data on the multibus
      eV_mbus  (void);                      // constructor
      ~eV_mbus (void);                      // destructor
  };// eV_mbus

#endif

