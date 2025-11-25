#ifndef GLBIF_PRIMITIVES_HXX
#define GLBIF_PRIMITIVES_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eV_glbif class is used to interface to the GLBIF board.  A description is as follows:                                   //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    get_file_id                         Returns the file id of the GLBIF.                                                    //
//                                                                                                                            //
//    get_ptr                             Returns a pointer to the GLBIF, offset by the value passed in (in bytes).            //
//                                                                                                                            //
//    initialize                          Initializes the GLBIF.  Should be called once for each process that uses the GLBIF.   //
//                                        Returns TRUE if the initialization was successful, FALSE otherwise.                 //
//                                                                                                                            //
//    interrupts_off                      Disables interrupts from the GLBIF board.                                            //
//                                                                                                                            //
//    interrupts_on                       Enables interrupts from the GLBIF board.                                             //
//                                                                                                                            //
//    read8                               Reads and returns the byte from the GLBIF for the address passed in.                 //
//                                                                                                                            //
//    read16                              Reads and returns the 16 bit word from the GLBIF for the address passed in.          //
//                                                                                                                            //
//    read32                              Reads and returns the 32 bit word from the GLBIF for the address passed in.          //
//                                                                                                                            //
//    read_board_id                       Reads and returns the 32 bit board id.                                              //
//                                                                                                                            //
//    valid                               Returns TRUE if the GLBIF has been properly setup, FALSE otherwise.                  //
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
//    glbif_initialized                    TRUE if the GLBIF has been successfully initialized, FALSE otherwise.                //
//                                                                                                                            //
//    glbif_ptr                            Pointer (virtual for this process) to the GLBIF.                                     //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

   
//#include <glbif_support.hxx>
   
const int eV_glbif_number_of_GPIBs = 3;  // There are 3 GPIB controllers on the GLBIF

// The following are the address definitions of the GLBIF memory
const unsigned32 eV_glbif_command_data_addr       = 0x00030000;
//const unsigned32 eV_glbif_serial_data_addr        = 0x00030400;
//const unsigned32 eV_glbif_hires_timer_adjust_addr = 0x0003FF00;

class eV_glbif
{ // eV_glbif
      
    public:
#ifdef UNUSED_CADENCE
      static boolean    initialize          (void);
      static void       interrupts_off      (void);
      static void       interrupts_on       (int phif_port = -1);
#endif // UNUSED_CADENCE
      static unsigned8  read8               (unsigned32 address);
      static unsigned16 read16              (unsigned32 address);
#ifdef UNUSED_CADENCE
      static boolean    valid               (void);
#endif // UNUSED_CADENCE
      static void       write8              (unsigned32 address, unsigned8  data);
      static void       write16             (unsigned32 address, unsigned16 data);

    private:
      static boolean    glbif_initialized;   // TRUE when properly initialized
      static int        fdriver;             // file id to UNIX driver
      static unsigned8* glbif_ptr;           // pointer to  8 bit data on the GLBIF

      eV_glbif  (void);                      // constructor
      ~eV_glbif (void);                      // destructor
  };// eV_glbif 

#endif

