#ifndef EPIF_PRIMITIVES_HXX
#define EPIF_PRIMITIVES_HXX
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_epif class is used to interface to the EPIF board.  A description is as follows:                                   //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    get_file_id                         Returns the file id of the EPIF.                                                    //
//                                                                                                                            //
//    get_ptr                             Returns a pointer to the EPIF, offset by the value passed in (in bytes).            //
//                                                                                                                            //
//    initialize                          Initializes the EPIF.  Should be called once for each process that uses the EPIF.   //
//                                        Returns TRUE if the initialization was successful, FALSE otherwise.                 //
//                                                                                                                            //
//    interrupts_off                      Disables interrupts from the EPIF board.                                            //
//                                                                                                                            //
//    interrupts_on                       Enables interrupts from the EPIF board.                                             //
//                                                                                                                            //
//    read8                               Reads and returns the byte from the EPIF for the address passed in.                 //
//                                                                                                                            //
//    read16                              Reads and returns the 16 bit word from the EPIF for the address passed in.          //
//                                                                                                                            //
//    read32                              Reads and returns the 32 bit word from the EPIF for the address passed in.          //
//                                                                                                                            //
//    read_board_id                       Reads and returns the 32 bit board id.                                              //
//                                                                                                                            //
//    valid                               Returns TRUE if the EPIF has been properly setup, FALSE otherwise.                  //
//                                                                                                                            //
//    write8                              Writes the passed in data byte to the passed in address.                            //
//                                                                                                                            //
//    write16                             Writes the passed in 16 bit data word to the passed in address.                     //
//                                                                                                                            //
//    write32                             Writes the passed in 32 bit data word to the passed in address.                     //
//                                                                                                                            //
//                                                                                                                            //
//  Private data members                                                                                                      //
//                                                                                                                            //
//    epif_initialized                    TRUE if the EPIF has been successfully initialized, FALSE otherwise.                //
//                                                                                                                            //
//    epif_ptr                            Pointer (virtual for this process) to the EPIF.                                     //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

   
const int eV_epif_number_of_GPIBs = 5;  // There are 5 GPIB controllers on the EPIF

// The following are the address definitions of the EPIF memory
const unsigned32 eV_epif_command_data_addr       = 0x00030000;
const unsigned32 eV_epif_serial_data_addr        = 0x00030400;
const unsigned32 eV_epif_hires_timer_adjust_addr = 0x0003FF00;

class eV_epif
{ // eV_epif

    public:
      static unsigned16 read16              (unsigned32 address);
      static unsigned32 read32              (unsigned32 address);
      static boolean    valid               (void);
      static void       write16             (unsigned32 address, unsigned16 data);
      static void       write32             (unsigned32 address, unsigned32 data);

    private:
      static boolean    epif_initialized;   // TRUE when properly initialized
      static int        fdriver;            // file id to UNIX driver
        static unsigned8* epif_ptr;           // pointer to  8 bit data on the EPIF

      eV_epif  (void);                      // constructor
      ~eV_epif (void);                      // destructor
  };// eV_epif

#endif

