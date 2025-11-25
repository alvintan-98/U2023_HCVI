////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  Module:  gpib_glbif.cxx                                                                                                         //
//                                                                                                                            //
//  Created: JMD 03/30/98
//                                                                                                                            //
//  Purpose:                                                                                                                  //
//                                                                                                                            //
//  History:    05/26/99 JCP Changed the driver to use 9914 mode of the GPIB Chip                                                                                                              //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#include <string.h>
#include <stdio.h>
#include <gpib.hxx>
#include <glbif_support.hxx>



   // The following are the register names specific to the GPIB device(s) on
   // the GLBIF.  The values assigned are the offsets of the GPIB port base
   // address.  The actual register address onto the GLBIF board is the GPIB
   // register address multiplied by two.

   // The registers are defined in include/glbif_support.hxx

  // 9914 mode registers
  /*
    //read registers
const int GP9914ISR0     = 0;
const int GP9914ISR1     = 1;
const int GP9914ADSR     = 2;
const int GP9914BSR      = 3;
const int GP9914ISR2     = 4;
const int GP9914SPMR     = 5;
const int GP9914CPTR     = 6;
const int GP9914DIR      = 7;
    //write registers
const int GP9914IMR0     = 0;
const int GP9914IMR1     = 1;
const int GP9914ACCR     = 2;
const int GP9914AUXCR    = 3;
const int GP9914ADR      = 4;
const int GP9914SPMR     = 5;
const int GP9914PPR      = 6;
const int GP9914CDOR     = 7;

//The following are the hidden registers
const unsigned8 ICR9914      = 0x20;
const unsigned8 ACCRA9914    = 0x80;
const unsigned8 ACCRB9914    = 0xA0;
const unsigned8 ACCRE9914    = 0xC0;
const unsigned8 ACCRF9914    = 0xD0;
const unsigned8 ACCRI9914    = 0xE0;
*/

   
struct eVt_glbif_sys_static     // GPIB global support object.  Must be static for all gpib objects.
   { // eVt_glbif_sys_static
         int          magic;
         int16	      semaphore[ GLBIF_NUMBER_OF_GPIBS ];
         unsigned8    isr2_reg[ GLBIF_NUMBER_OF_GPIBS ];
         unsigned8    isr1_reg[ GLBIF_NUMBER_OF_GPIBS ];
         boolean      analyzer_on[ GLBIF_NUMBER_OF_GPIBS ];
};// eVt_glbif_sys_static



eVt_glbif_sys_static* glbif_sys_static;                     // Pointer to global support
 
unsigned8 glbif_gpib_address = 0;  // glbif's gpib chip address.



//*** get_semaphore **********************************************************************************************************//

static boolean
get_semaphore (int& gpib_number,
               int& status,
               eVt_gpib_support* support,
               eVt_glbif_sys_static* sys_static )

{ // get_semaphore
  if (support->have_semaphore)
    return (TRUE);  // already have the semaphore

First_Check :
  if (sys_static->semaphore[gpib_number] > 0)
    { // the semaphore is immediately available
      sys_static->semaphore[gpib_number] -= 1;
    } // the semaphore is immediately available
  else
    { // not available; start timer and periodically check
      const eVt_time poll_time = 1.0; // wait this amount of time between checking for semaphore

      eVt_time quitting_time = eV_timer::now () + support->semaphore_time; // this will be quitting time
      do
        { // wait for semaphore to be available
          if (sys_static->semaphore[gpib_number] > 0)
            { // the semaphore is now available
              sys_static->semaphore[gpib_number] -= 1;
              break; // get out of the do loop
            } // the semaphore is now available
          else
            { // need to wait some more
              eV_timer::delay (poll_time);
              if (eV_timer::now () >= quitting_time)
                { // timeout occurred
                  status = gpib_sem_not_available_err;
                  return (FALSE);
                } // timeout occurred
            } // need to wait some more
        } // wait for semaphore to be available
      while (TRUE);
    } // not available; start timer and periodically check

  // Now check to make sure this was uninterrupted
  if (sys_static->semaphore[gpib_number] < 0)
    { // this was interrupted
      sys_static->semaphore[gpib_number] += 1; // undo the decrement done
      goto First_Check;                        // go back and wait again
    } // this was interrupted
  else
    { // all is fine
      support->have_semaphore = TRUE;
      return (TRUE);
    } // all is fine
} // get_semaphore


//*** release_semaphore ******************************************************************************************************//

static void
release_semaphore (int& gpib_number,
                   eVt_gpib_support* support,
                   eVt_glbif_sys_static* sys_static )

{ // release_semaphore
  if (support->have_semaphore)
    { // have it, give it up
      support->have_semaphore = FALSE;
      sys_static->semaphore[gpib_number] += 1;
    } // have it, give it up
} // release_semaphore






//****************************************************************************************************************************//
//*** Private Member Functions ***********************************************************************************************//
//****************************************************************************************************************************//


//*** eVt_gpib_glbif::interface_clear **********************************************************************************************//

   void
eVt_gpib_glbif::interface_clear (void)

{ // eVt_gpib_glbif::interface_clear
  const eVt_time interface_clear_time = 100.0E-6; // Time to make IFC active.  Needs to be at least 100uS (IEEE-488 spec)

  write_byte (GP9914AUXCR, gpib_number, 0x8F); // Assert interface clear

  eVt_time time_to_quit = eV_timer::now () + interface_clear_time;
  eVt_time present_time;
  do
    present_time = eV_timer::now ();
  while (present_time < time_to_quit);

  write_byte(GP9914AUXCR, gpib_number, 0x0F); // Remove interface clear

} // eVt_gpib_glbif::interface_clear



//*** eVt_gpib_glbif::invalid_address **********************************************************************************************//

int
eVt_gpib_glbif::invalid_address (int address)

{ // eVt_gpib_glbif::invalid_address
   boolean bad_address = (boolean) ( (address < 0) ||
                                     (address > eV_gpib_global::kGlbifGpibAddressMax));
  if (bad_address)
    status = gpib_address_out_of_range_err;
  return (bad_address);
} // eVt_gpib_glbif::invalid_address




//*** eVt_gpib_glbif::wait_for_gpib ************************************************************************************************//

int
eVt_gpib_glbif::wait_for_gpib (unsigned32 reg_name, unsigned8 bit_mask, unsigned8& reg_data)

{ // eVt_gpib_glbif::wait_for_gpib
  const int counts_before_timer_start = 20;
  const int timer_poll_period         = 100; // Check system clock to see if timeout has occured after this many polls

  reg_data = 0x00;
  
  for (int count = 0; count < counts_before_timer_start; count++)
    { // see if the proper bits have been set quickly
      reg_data |= read_byte (reg_name, gpib_number);
      if ((reg_data & bit_mask) == bit_mask) // got the bits we were looking for
        return (FALSE);
    } // see if the proper bits have been set quickly

  // Didn't get the desired bits yet, start the timer
  eVt_time time_to_timeout = eV_timer::now () + timeout_time; // This is what time it will be if we time-out
  eVt_time present_time;
  do
    { // keep checking until we time-out
      for (int cnt = 0; cnt < counts_before_timer_start; cnt++)
        { // see if the proper bits have been set yet
          reg_data |= read_byte (reg_name, gpib_number);
          if ((reg_data & bit_mask) == bit_mask) // got the bits we were looking for
            return (FALSE);
        } // see if the proper bits have been set yet

      present_time = eV_timer::now ();
    } // keep checking until we time-out
  while (present_time < time_to_timeout);

  // A timeout has occurred
  //fprintf(stdout, "wait_for_gpib timeout, reg_name=%d, gpib_number=%d, bit_mask=0x%x\n", 
   //       reg_name, gpib_number, bit_mask); 
  status = gpib_timeout_err;
  initialize(); // re-init the gpib port.
  remote_enable(); // set ren active after initialization.
  return (TRUE);
} // eVt_gpib_glbif::wait_for_gpib


void
eVt_gpib_glbif::write_byte (unsigned32 name, int instance, unsigned8 value)
{
   // since the GLBIF register addresses are base upon 16-bit boundries and
   // we are using 8-bit write operation we need to, along with the normal
   // board offsets, adjust the register address by one.
   unsigned32  regAddress = eV_gpib_global::kGlbifGpibAddressOffset +
      (instance * eV_gpib_global::kGlbifGpibAddressSpacing) + name;

   if( debug ) {
      fprintf( stdout, "   write8( ( 0x%8X ), ( 0x%8X ) )\n",
               regAddress,
               value );
   }
   eV_glbif::write8( regAddress, value );
} // eVt_gpib_glbif::write_byte


unsigned8
eVt_gpib_glbif::read_byte  (unsigned32 name, int instance)
{
   // since the GLBIF register addresses are base upon 16-bit boundries and
   // we are using 8-bit read operation we need to, along with the normal
   // board offsets, adjust the register address by one.
   unsigned32  regAddress = eV_gpib_global::kGlbifGpibAddressOffset +
      (instance * eV_gpib_global::kGlbifGpibAddressSpacing) + name;

   return(eV_glbif::read8( regAddress ) );
} // eVt_gpib_glbif::read_byte



int
eVt_gpib_glbif::create_global_support( void )
{
   // ************ Fix this when GLBIF memory works
   static eVt_glbif_sys_static temporary_static;
   glbif_sys_static = &temporary_static;
   
   if (glbif_sys_static->magic != eV_gpib_global::kGlbifSysStaticMagicNumber)
   { // the static area has not yet been setup, do it now
      for (int gpib_num = 0; gpib_num < eV_gpib_global::kGlbifNumberOfGpibs; gpib_num++)
      { // initialize each static element
         glbif_sys_static->semaphore  [gpib_num] = 1;     // semaphore is available
         glbif_sys_static->isr2_reg   [gpib_num] = 0x00;  // clear out the ISR2 images
         glbif_sys_static->analyzer_on[gpib_num] = FALSE; // analyzer is off
         glbif_sys_static->isr1_reg[gpib_num]    = 0x00;
      } // initialize each static element

      glbif_sys_static->magic = eV_gpib_global::kGlbifSysStaticMagicNumber; // let future processes/objects know that static initialization is done
   } // the static area has not yet been setup, do it now
   return ev_True;
}


//****************************************************************************************************************************//
//*** Public Member Functions ************************************************************************************************//
//****************************************************************************************************************************//




//*** eVt_gpib_glbif::eVt_gpib_glbif *****************************************************************************************************//

eVt_gpib_glbif::eVt_gpib_glbif ( int numberIn, int addressIn, int headIn, void *methodIn ):
   eVt_gpib_base( numberIn, addressIn, headIn, methodIn )
{
  //int base_hwid = 0; // Hwid base.
  int number    = numberIn;

  // Set the number to the proper special case values
  //base_hwid = EV_INTR_HW_TYPE_GLBIF | EV_INTR_DEV_TYPE_GPIB;
  switch (number)
    { // change for special cases
       case eV_gpib_sys_bus  : number = 0;     break;  // single system gpib port
       case eV_gpib_inst_bus : number = head;  break;  // one inst gpib port per head
       case eV_gpib_ph_bus   : number = -1;    break;  // no prober/handler ports
    } // change for special cases

  if ((number < 0) || (number >= eV_gpib_global::kGlbifNumberOfGpibs))
    { // invalid gpib number specified
      status = gpib_bad_number_err;
      return;
    } // invalid gpib number specified

  gpib_number = number; // set internal gpib number

  if (invalid_address ( addressIn ))
    return;
  default_address = addressIn;
  
#ifdef UNUSED_CADENCE
  if (!eV_glbif::valid ())
    return;

  create_global_support( );
  
//   gpib_support = (eVt_gpib_support*) new (eVt_gpib_support);  // Create this objects support data
//   SUPPORT->have_semaphore = FALSE;
//   SUPPORT->simulate_mode = (boolean)(tr_sp->execute_mode == EVx_USING_SIM );

//   SUPPORT->analyzer_file_id = 0;
//   SUPPORT->semaphore_time = 30.0; // Wait up to 30 seconds for the GPIB to become available

  end_of_string_char = '\n';  // **** this should be set to what the hardware actually has
  status = gpib_ok_err;
  timeout_time = 1.0;

//  if (methodIn != NULL) {    // The method pointer has been passed so register with the Interrupt Daemon.
//    if(foreman != NULL)
//       foreman->RegisterHWIntr (base_hwid | number, head, (evm_BaseExtIntfMethod *)methodIn);    // Register with I.D.
//  }

  eV_glbif_microp::reset_gpib( );
  
  object_ok = TRUE; // We made it, the object is ok now
#endif // UNUSED_CADENCE
} // eVt_gpib_glbif::eVt_gpib_glbif


//*** eVt_gpib_glbif::~eVt_gpib_glbif ****************************************************************************************************//

eVt_gpib_glbif::~eVt_gpib_glbif (void)

{ // eVt_gpib_glbif::~eVt_gpib_glbif
//   delete (SUPPORT);
} // eVt_gpib_glbif::~eVt_gpib_glbif




//*** eVt_gpib_glbif::command ******************************************************************************************************//

void
eVt_gpib_glbif::command (const char* data, int data_len)

{ // eVt_gpib_glbif::command
  if (!valid ())
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  unsigned8 reg_data;
  int ptr;

 write_byte (GP9914AUXCR, gpib_number, 0x0C); // Take control asynchronously
  if (wait_for_gpib (GP9914ISR2, 0x01, reg_data)) // wait for controller-in-charge
    goto giveup_semaphore;
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  //for each command do the following:
  //1. write the command to CDOR
  //2. wait for BO to set
  for (ptr = 0; (data_len == 0) ? (data[ptr] != '\0') : (ptr < data_len); ptr++)
    { // send out the command
      write_byte (GP9914CDOR, gpib_number, (unsigned8) data[ptr]);
      if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for B0 to set
	goto giveup_semaphore;
    } // send out the command

  giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::command




//*** eVt_gpib_glbif::configure_for_listen *****************************************************************************************//

void
eVt_gpib_glbif::configure_for_listen (int address)

{ // eVt_gpib_glbif::configure_for_listen
   if( debug ) fprintf( stdout, "-- configure_for_listen( %d )...\n", address );
  if (!valid ())
    return;

  if (invalid_address (address))
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  unsigned8 reg_data;

    write_byte (GP9914CDOR, gpib_number, ((unsigned8)glbif_gpib_address | 0x20)); // Configure me as listener
    if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
      goto giveup_semaphore;
    if (wait_for_gpib (GP9914ISR1, 0x04, reg_data)) // wait for MA to be set
      goto giveup_semaphore;
    if (wait_for_gpib (GP9914ADSR, 0x04, reg_data)) // wait for LA to be set
      goto giveup_semaphore;

    write_byte (GP9914CDOR, gpib_number, (address + 0x40)); // Configure the requested device as talker
    if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
      goto giveup_semaphore;

    read_byte (GP9914DIR, gpib_number); // make sure there is nothing in the data register
    write_byte (GP9914AUXCR, gpib_number, 0x0B); // Goto standby. (Data mode)


    giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
  
} // eVt_gpib_glbif::configure_for_listen




//*** eVt_gpib_glbif::configure_for_talk *******************************************************************************************//

void
eVt_gpib_glbif::configure_for_talk (int address)

{ // eVt_gpib_glbif::configure_for_talk
  if( debug )fprintf( stdout, "-- %s::%s( %d ).%d\n",
		      __FILE__,
		      "configure_for_talk",
		      address,
		      __LINE__ ); fflush( stdout );
            
  if (!valid ())
    return;

  if (invalid_address (address))
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  unsigned8 reg_data;


  write_byte (GP9914CDOR, gpib_number, ((unsigned8)glbif_gpib_address | 0x40)); // Configure me as talker
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;
  if (wait_for_gpib (GP9914ISR1, 0x04, reg_data)) // wait for MA to be set
    goto giveup_semaphore;
  if (wait_for_gpib (GP9914ADSR, 0x02, reg_data)) // wait for TA to be set
    goto giveup_semaphore;

  write_byte (GP9914CDOR, gpib_number, (address + 0x20)); // Configure the requested device as listener
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  write_byte (GP9914AUXCR, gpib_number, 0x0B); // Goto standby. (Data mode)

  giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );

} // eVt_gpib_glbif::configure_for_talk



//*** eVt_gpib_glbif::eos_character ************************************************************************************************//

void
eVt_gpib_glbif::eos_character (char eos_char)

{ // eVt_gpib_glbif::eos_character
  if (!valid ())
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  end_of_string_char = eos_char; // set the objects value

  write_byte(GP9914AUXCR, gpib_number, 0x9E);  // page in EOS register
  write_byte(GP9914ADSR, gpib_number, (unsigned8) eos_char); // set the hardware register
  write_byte(GP9914AUXCR, gpib_number, 0x9C);  // clear page-in register

  release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::eos_character




//*** eVt_gpib_glbif::get_data *****************************************************************************************************//

void
eVt_gpib_glbif::get_data (char* data, int& data_len, int max_data_len, int eoi_end)

{ // eVt_gpib_glbif::get_data
  if( debug ) fprintf( stdout, "-- %s::%s(, , %d ).%d\n",
		       __FILE__,
		       "get_data",
		       max_data_len,
		       __LINE__ ); fflush( stdout );
            
  if (!valid ())
    return;

  if (max_data_len < 0)
    { // bad data_len
      status = gpib_bad_data_length_err;
      return;
    } // bad data_len

  if (SUPPORT->simulate_mode)
    { // simulate mode
      strcpy (data, " "); // return a single space character
      data_len = 1;
      return;
    } // simulate mode

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static))
    return;

  unsigned8 reg_data;

  write_byte(GP9914AUXCR, gpib_number, 0x9F);  // page in accr reg
  if (eoi_end)
    write_byte (GP9914ACCR, gpib_number, (ACCRA9914 | 0x00)); // don't set end on eos match (clear aux register A)
  else
    write_byte (GP9914ACCR, gpib_number, (ACCRA9914 | 0x04)); // set end on eos match
 write_byte(GP9914AUXCR, gpib_number, 0x9C);  // clear page in

  data_len = 0;
  char in_char;

  do
    { // get all the data
      if (wait_for_gpib (GP9914ISR0, 0x20, reg_data)) // wait for BI to be set
	goto giveup_semaphore;

      reg_data |= read_byte (GP9914ISR0, gpib_number); // read ISR0 again in case "end" and "data in"
      // didn't occur at exactly the same time
      in_char = read_byte (GP9914DIR, gpib_number);
      if ((max_data_len == 0) ? TRUE : (data_len < max_data_len)) {
	if( debug )fprintf( stdout, "   in_char = ( 0x%2X ) '%c'\n", in_char, in_char );
	data[data_len++] = in_char;
      }
    } // get all the data
  while (((reg_data & 0x08) != 0x08) && ((max_data_len == 0) ? TRUE : (data_len < (max_data_len - 1))));

  data[data_len] = '\0'; // null terminate the data
  if ((in_char == end_of_string_char) && (!eoi_end))
    { // remove the terminating character from the data
      data_len -= 1;
      data[data_len] = '\0'; // replace the terminating character with null
    } // remove the terminating character from the data

  if ((reg_data & 0x08) != 0x08)
    status = gpib_listen_data_overrun_err;


  giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::get_data




//*** eVt_gpib_glbif::initialize ***************************************************************************************************//

int
eVt_gpib_glbif::initialize (int my_address, char eos_char, eVt_time time)

{ // eVt_gpib_glbif::initialize
  if( debug ) fprintf( stdout, "-- %s::%s( %d ).%d\n",
		       __FILE__,
		       "initialize",
		       my_address,
		       __LINE__ ); fflush( stdout );
            
  if (!valid ())
    return (FALSE);

  if (invalid_address (my_address))
    return (FALSE);

  timeout (time);

  if (SUPPORT->simulate_mode)
    return (TRUE);

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return (FALSE);


  write_byte(GP9914AUXCR, gpib_number, 0x80);           // sw reset.
  read_byte(GP9914CPTR, gpib_number);                   // clear register by reading it.
  read_byte(GP9914ISR0, gpib_number);                   // clear register by reading it.
  read_byte(GP9914ISR1, gpib_number);                   // clear register by reading it.
  read_byte(GP9914ISR2, gpib_number);                   // clear register by reading it.
  write_byte(GP9914IMR0, gpib_number, 0x00);            // disable all interrupts.
  write_byte(GP9914IMR1, gpib_number, 0x00);            // disable all interrupts.
  write_byte(GP9914AUXCR, gpib_number, 0x1E);           // page in IMR2
  write_byte(GP9914ADSR, gpib_number, 0x00);            // disable all interrupts
  write_byte(GP9914AUXCR, gpib_number, 0x9C);           // clear page-in..

  //Setup chip addressing
  write_byte(GP9914ADR, gpib_number, (unsigned8)my_address);  //Set primary address to user selected address
  glbif_gpib_address = my_address;
   
  //put the chip in 7210 mode and set MICR
  write_byte(GP9914AUXCR, gpib_number, 0x1C);           // chip reset
  write_byte(GP9914AUXCR, gpib_number, 0x99);           // enable 7210 mode
  //write_byte (GPAUXMR, gpib_number, 0x50);              // page in registers.
  write_byte (GP9914SPSR, gpib_number, 0x50);              // page in registers.
  //write_byte(GPSPMR, gpib_number, 0x81);                // set MICR bit. (ICR2 register is at SPMR offset).
  write_byte(GP9914AUXCR, gpib_number, 0x81);                // set MICR bit. (ICR2 register is at SPMR offset).
  //write_byte(GPAUXMR, gpib_number, 0x15);              // go back to 9914 mode.
  write_byte(GP9914SPSR, gpib_number, 0x15);              // go back to 9914 mode.

  // set eos character
  eos_character(eos_char);

  //Set ICR
  write_byte(GP9914AUXCR, gpib_number, 0x9F);           // page in acc register.
  write_byte(GP9914ACCR, gpib_number, (ICR9914 | 0x0A));    // write ICR for 20mhz
  write_byte(GP9914ACCR, gpib_number, (ACCRB9914 | 0x05));  // write ACCRB LWC and ATCT 
  write_byte(GP9914ACCR, gpib_number, (ACCRI9914 | 0x09));  // write ACCRI USTB and DMAE
  write_byte(GP9914AUXCR, gpib_number, 0x9C);           // clear page in register
  write_byte(GP9914AUXCR, gpib_number, 0x93);           // Set DAI
  write_byte(GP9914AUXCR, gpib_number, 0x97);           // Set VSTDL
  write_byte(GP9914AUXCR, gpib_number, 0x00);           // Clear Software Reset.

  interface_clear ();

  release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
  return (TRUE);

} // eVt_gpib_glbif::initialize


//*** eVt_gpib_glbif::listen *******************************************************************************************************//

void eVt_gpib_glbif::listen (int address,
                            char* data,
                            int& data_len,
                            int max_data_len,
                            int eoi_end)

{ // eVt_gpib_base::listen
  if( debug ) fprintf( stdout, "-- %s::%s( %d,,,%d ).%d\n",
		       __FILE__,
		       "listen",
		       address,
		       max_data_len,
		       __LINE__ ); fflush( stdout );
   
  if (!valid ())
    return;

  if (SUPPORT->simulate_mode)
    { // simulate mode
      strcpy (data, " "); // return a single space character
      data_len = 1;
      return;
    } // simulate mode

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  configure_for_listen (address);
  if (status != 0)
    goto giveup_semaphore;
  get_data (data, data_len, max_data_len, eoi_end);
  if (status != 0)
    goto giveup_semaphore;
  untalk_unlisten ();

  giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::listen




//*** eVt_gpib_glbif::remote_enable ************************************************************************************************//

void
eVt_gpib_glbif::remote_enable (int remote_enable_on)

{ // eVt_gpib_glbif::remote_enable
  if (!valid ())
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  if (remote_enable_on)
    write_byte (GP9914AUXCR, gpib_number, 0x90); // Set REN
  else
    write_byte (GP9914AUXCR, gpib_number, 0x10); // Clear REN


  release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::remote_enable



//*** eVt_gpib_glbif::send_data ****************************************************************************************************//

void
eVt_gpib_glbif::send_data (const char* data, int data_len, int eoi_end)

{ // eVt_gpib_glbif::send_data
  if( debug ) fprintf( stdout, "-- %s::%s(, %d ).%d\n",
		       __FILE__,
		       "send_data",
		       data_len,
		       __LINE__ );
  fflush( stdout );
            
  if (!valid ())
    return;

  if (data_len < 0)
    { // bad data_len
      status = gpib_bad_data_length_err;
      return;
    } // bad data_len

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  unsigned8 reg_data;
  int ptr;

  if (!((data_len == 0) && (data[0] == '\0'))) // This is not empty null terminated data
    for (ptr = 0; (data_len == 0) ? (data[ptr + 1] != '\0') : (ptr < (data_len - 1)); ptr++)
      { // send out the data (except last byte)
	write_byte (GP9914CDOR, gpib_number, (unsigned8) data[ptr]);
	if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
	  goto giveup_semaphore;
      } // send out the data (except last byte)
  else
    ptr = 0;

  if (eoi_end) {
    write_byte (GP9914AUXCR, gpib_number, 0x08); // Send EOI on next byte
  }

  write_byte (GP9914CDOR, gpib_number, (unsigned8) data[ptr]); // send
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;
    
  if(!eoi_end) { // send eos character
    write_byte (GP9914CDOR, gpib_number, (unsigned8) end_of_string_char); // send eos char
    if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
      goto giveup_semaphore;
  } // send eos character

  giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::send_data



//*** eVt_gpib_glbif::serial_poll **************************************************************************************************//

int
eVt_gpib_glbif::serial_poll (int address, char& sp_status)

{ // eVt_gpib_glbif::serial_poll
  sp_status = '\0'; // start out with null in case there is an early return

  if (!valid ())
    return (FALSE);

  if (invalid_address (address))
    return (FALSE);

  if (SUPPORT->simulate_mode)
    { // simulate mode
      sp_status = '\0';
      return (FALSE);
    } // simulate mode

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return (FALSE);

  unsigned8 reg_data;

  write_byte (GP9914CDOR, gpib_number, 0x18); // Serial poll enable
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  write_byte (GP9914CDOR, gpib_number, ((unsigned8)glbif_gpib_address | 0x20)); // Configure me as listener
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  write_byte (GP9914CDOR, gpib_number, (address + 0x40)); // Configure the requested device as talker
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  if (wait_for_gpib (GP9914ISR1, 0x04, reg_data)) // wait for MA to be set
    goto giveup_semaphore;
  if (wait_for_gpib (GP9914ADSR, 0x04, reg_data)) // wait for LA to be set
    goto giveup_semaphore;

  read_byte (GP9914DIR, gpib_number); // make sure there is nothing in the data register
  
  write_byte (GP9914AUXCR, gpib_number, 0x0B); // Goto standby. (Data mode)

  if (wait_for_gpib (GP9914ISR0, 0x20, reg_data)) // wait for BI to be set
    goto giveup_semaphore;

  write_byte (GP9914AUXCR, gpib_number, 0x0D); // Take control synchronously
  if (wait_for_gpib (GP9914ISR2, 0x08, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  sp_status = read_byte (GP9914DIR, gpib_number); // read the STB
  
  write_byte (GP9914CDOR, gpib_number, 0x5F); // Untalk the bus
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  write_byte (GP9914CDOR, gpib_number, 0x3F); // Unlisten the bus
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  write_byte (GP9914CDOR, gpib_number, 0x19); // Serial poll disable
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;



  giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );

  return ((int) ((sp_status & 0x40) == 0x40));
} // eVt_gpib_glbif::serial_poll


//*** eVt_gpib_glbif::single_serial_poll **************************************************************************************************//

int
eVt_gpib_glbif::single_serial_poll (int address, char& sp_status)

{ // eVt_gpib_glbif::single_serial_poll
  return (serial_poll (address, sp_status));
} // eVt_gpib_glbif::single_serial_poll


//*** eVt_gpib_glbif::srq_enable ***************************************************************************************************//

void
eVt_gpib_glbif::srq_enable (int srq_interrupts_on)

{ // eVt_gpib_glbif::srq_enable
  if (!valid ())
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  if (srq_interrupts_on)
    write_byte (GP9914IMR1, gpib_number, 0x20); // Enable SRQ interrupts
  else
    write_byte (GP9914IMR1, gpib_number, 0x00); // Disable SRQ interrupts

  release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::srq_enable


//*** eVt_gpib_glbif::srq_reinterrupt **********************************************************************************************//

void
eVt_gpib_glbif::srq_reinterrupt ()

{ // eVt_gpib_glbif::srq_reinterrupt

  //no interrupts from glbif gpib
  /********************
  if (!valid ())
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  
  const eVt_time srq_settle_delay = 15.0E-6; // Time for SRQ line pull-up resistor to pull up the line

  write_byte (GPADMR, gpib_number, 0x01); // Make SRQ an output for GPIB controller

  eVt_time time_to_quit = eV_timer::now () + srq_settle_delay;
  eVt_time present_time;
  do
    present_time = eV_timer::now ();
  while (present_time < time_to_quit);

  write_byte (GPADMR, gpib_number, 0x31); // Make SRQ an input again

  release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
  ********/
} // eVt_gpib_glbif::srq_reinterrupt


//*** eVt_gpib_glbif::talk *********************************************************************************************************//

void eVt_gpib_glbif::talk (int address,
                          const char* data,
                          int data_len,
                          int eoi_end)

{ // eVt_gpib_glbif::talk
  if( debug ) fprintf( stdout, "-- %s::%s( %d,, %d ).%d\n",
		       __FILE__,
		       "talk",
		       address,
		       data_len,
		       __LINE__ );
  fflush( stdout );

  if (!valid ())
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  configure_for_talk (address);
  if (status != 0)
    goto giveup_semaphore;
  send_data (data, data_len, eoi_end);
  if (status != 0)
    goto giveup_semaphore;
  untalk_unlisten ();

  giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::talk



//*** eVt_gpib_glbif::untalk_unlisten **********************************************************************************************//

void
eVt_gpib_glbif::untalk_unlisten (void)

{ // eVt_gpib_glbif::untalk_unlisten
  if( debug ) fprintf( stdout, "-- %s::%s( ).%d\n",
		       __FILE__,
		       "untalk_unlisten",
		       __LINE__ ); fflush( stdout );
  if (!valid ())
    return;

  if (SUPPORT->simulate_mode)
    return;

  if (!get_semaphore (gpib_number, status, SUPPORT, glbif_sys_static ))
    return;

  unsigned8 reg_data;

  write_byte (GP9914AUXCR, gpib_number, 0x0C); // Take control asynchronously
  if (wait_for_gpib (GP9914ISR2, 0x01, reg_data)) // wait for controller-in-charge
    goto giveup_semaphore;
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  write_byte (GP9914CDOR, gpib_number, 0x5F); // Untalk the bus
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  write_byte (GP9914CDOR, gpib_number, 0x3F); // Unlisten the bus
  if (wait_for_gpib (GP9914ISR0, 0x10, reg_data)) // wait for BO to be set
    goto giveup_semaphore;

  giveup_semaphore : release_semaphore (gpib_number, SUPPORT, glbif_sys_static );
} // eVt_gpib_glbif::untalk_unlisten




void
eVt_gpib_glbif::Display( void )
{
}



