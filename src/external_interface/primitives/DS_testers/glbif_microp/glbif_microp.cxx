////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  Module:  glbif_microp.cxx                                                                                                  //
//                                                                                                                            //
//  Created: JMD  06/05/98                                                                                                  //
//                                                                                                                            //
//  Purpose: This module provides the code that the GLBIF's microprocessor would normally perform.  This is intended to be     //
//           temporary until a microprocessor based GLBIF is available.                                                        //
//                                                                                                                            //
//  History:                                                                   //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <glbif_command.hxx>
#include <glbif_phif.hxx>
#include <glbif_support.hxx>
#include <primitives.h>

#define TIMER_RESOLUTION 8E-6

   enum phif_status {
      START     = 0x1000,
      RESTART   = 0x0800,
      EOW       = 0x0400,
      SEL_CAT   = 0x0200,
      SEL_INK   = 0x0100,
      SEL_START = 0x0080,
      SEL_EOS   = 0x0040,
      HOLD      = 0x0020,
      INK_AIN   = 0x0010,
      CAPSEL4   = 0x0008,
      CAPSEL3   = 0x0004,
      CAPSEL2   = 0x0002,
      CAPSEL1   = 0x0001,
      STATUS_MASK = START | RESTART | EOW | SEL_CAT |
      SEL_INK | SEL_START | SEL_EOS | HOLD | INK_AIN |
      CAPSEL4 | CAPSEL3 | CAPSEL2 | CAPSEL1
   };

enum phif_cap_control {
   CAP1 = 0x1,  // 1 = charge, 0 = discharge
   CAP2 = 0x2,
   CAP3 = 0x4,
   CAP4 = 0x8,
   CAP_MASK = CAP1 | CAP2 | CAP3 | CAP4
};


enum phif_mode {
      TIP       = 0x0010,
      HEOT      = 0x0008,
      HEOS      = 0x0004,
      INK_PRI   = 0x0002,
      INK_SEC   = 0x0001,
      MODE_MASK = TIP | HEOT | HEOS | INK_PRI | INK_SEC
   };


// === Timer event queue definitions ====================================================================================

// The 16 bit action field of the eVt_timer_event struct is used as defined below.
//
//    15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
//    [ Resource] [ Service ]  [  Data  ]  [ Channel]
//
// The "Resource" field identifies which type of hardware needs servicing.
// The "Service"  field identifies what is to be done.
// The "Data"     field identifies any data needed for the service.
// The "Channel"  field identifies which channel gets serviced.
//
// For BASIC_PHIF: The service field will contain values 0 through 3, corresponding to the T1 through T4 described
//                 for the PH811 Universal Prober/Handler Interface.
//
//                 The data field will contain the category (only needed for the end of the T1 event)
//
//                 The channel field will contain either 0 or 1, corresponding to phif channels 0 and 1.

#define TEQ_BASIC_PHIF   0x1000

const int timer_max_events  = 32; // must be a power of 2
const int timer_events_mask = timer_max_events - 1;

struct eVt_timer_event
{ // eVt_timer_event
  double  timer_tics;
  unsigned16  action;
};// eVt_timer_event

struct eVt_timer_event_queue
{ // eVt_timer_event_queue
  unsigned16      in;
  unsigned16      out;
  eVt_timer_event event[timer_max_events];
};// eVt_timer_event_queue

// ======================================================================================================================

static eVt_timer_event_queue timer_queue;

static eVt_glbif_cmd_data_ptr command_data = &eVt_glbif_cmd_data;
//static eVt_glbif_ser_data_ptr serial_data  = NULL;

static double phif_rel_eot_time[eV_glbif_phif_number_of_channels][4] = {{0}}; // Time for PHIF sequence relative to end-of-test
static double phif_actual_time [eV_glbif_phif_number_of_channels][4] = {{0}}; // Time for each PHIF event (actual T1 - T4 values)


/**************************************************************************************************************************
Function Declarations
***************************************************************************************************************************/
static void timer_interrupt ();


#ifdef UNUSED_CADENCE
//*** eV_glbif_microp::eV_glbif_microp *****************************************************************************************//

eV_glbif_microp::eV_glbif_microp (void)

{ // eV_glbif_microp::eV_glbif_microp
} // eV_glbif_microp::eV_glbif_microp


//*** eV_glbif_microp::~eV_glbif_microp ****************************************************************************************//


eV_glbif_microp::~eV_glbif_microp (void)

{ // eV_glbif_microp::~eV_glbif_microp
} // eV_glbif_microp::~eV_glbif_microp
#endif // UNUSED_CADENCE


//*** start_timer ************************************************************************************************************//
// This use to use the epif to start the onboard low res timer.  
//  Now this function now uses ev_GetTime() and waits the amount of time passed into it. jcp
//
//  start_timer( )
//
static void start_timer ( double time_value )

{ // start_timer

  double startTime = ev_GetTime();
  double endTime = startTime;
  
  while (endTime < startTime + (time_value * TIMER_RESOLUTION))
    endTime = ev_GetTime();

  timer_interrupt(); //call the interrupt function just as if hardware did it.
} // start_timer
//*** timer_interrupt ********************************************************************************************************//

static void timer_interrupt (void)

{ // timer_interrupt
  eV_glbif_support GLBIF;

  //eV_glbif_low_res_timer::stop( );     // Stop timer
  unsigned16 event_action = timer_queue.event[timer_queue.out].action; // Get the action for this event


  if ((event_action & 0xF000) == TEQ_BASIC_PHIF)
    { // Basic PHIF event
       int         phif_channel = (event_action & 0x000F);        // extract the phif channel
       unsigned32  statusReg;   // current status
       unsigned32  modReg;      // control
       unsigned32  binReg;      // binning
       unsigned32  catReg;      // category
       //unsigned32  capReg;      // timing capacitor control

       switch( phif_channel ) {
          case 0:
          statusReg = PH0STS;
          modReg    = PH0MOD;
          binReg    = PH0BIN;
          catReg    = PH0CAT;
          //capReg    = PH0CAP;
          break;

          case 1:
          statusReg = PH1STS;
          modReg    = PH1MOD;
          binReg    = PH1BIN;
          catReg    = PH1CAT;
          //capReg    = PH1CAP;
          break;
       }
         
      int T_event      = ((event_action >> 8) & 0x000F); // extract the T event

      unsigned16 phif_inputs  = GLBIF.read16( statusReg ) & STATUS_MASK;  // PHMIN
      unsigned16 misc_outputs = GLBIF.read16( modReg ) & MODE_MASK;  // PHMOUT

      switch (T_event)
        { // switch T_event
          case 0 :
            { // T1
              // === T1 Activates bin, category, and ink signals ===

              int        category = ((event_action >> 4) & 0x0007); // extract the category
              unsigned16 cat_bits;

              if (category == 0)
                 cat_bits = 0x0080;   // default to cat 8
              else
                cat_bits = 1 << (category - 1);

              GLBIF.write16 ( binReg, cat_bits );        // Send out the bin outputs (active low) PHBOUT
              if (!(phif_inputs & SEL_CAT))              // Select Cat* bit.  Inverted from EPIF  jcp 
                GLBIF.write16 ( catReg, cat_bits);            // Send out the category outputs (active low) PHCOUT
              else
                GLBIF.write16 ( catReg, (cat_bits ^ 0x00FF)); // Send out the category outputs (active high) PHCOUT

              unsigned16 ink_bits = 0;
              // Re-read inputs for Ink A In* (it may change after bin outputs are sent)
              phif_inputs  = GLBIF.read16 (statusReg ) & STATUS_MASK; 
              if (!(phif_inputs & INK_AIN ))         // Ink A In* bit.  Inverted from EPIF jcp
                ink_bits |= INK_PRI;                 // Add in Ink A ( primary ink )
              if (category == 0)                     // Reject category
                ink_bits |= INK_SEC;                 // Add in Ink R ( secondary ink )

              if (!(phif_inputs & SEL_INK))          // Select Ink* bit.  Inverted from EPIF jcp
                misc_outputs |= ink_bits;            // Ink active low.  Set bit to set low.  jcp
              else
                misc_outputs &= (ink_bits ^ MODE_MASK); // Ink active high.  clear bit to set high jcp
              GLBIF.write16 (modReg, misc_outputs);  // PHMOUT
              break;
            } // T1

          case 1 :
            { // T2
              // === T2 deactivates the ink signals ===

              if (!(phif_inputs & SEL_INK))  // Select Ink* bit.  Inverted from EPIF jcp  
                misc_outputs &= ( MODE_MASK ^ ( INK_PRI & INK_SEC ) );  // Ink active low.clear bit to set high. jcp
              else
                misc_outputs |= ( INK_PRI & INK_SEC );  // Ink active high.  set bit to set low jcp
              GLBIF.write16 (modReg, misc_outputs);  
              break;
            } // T2

          case 2 :
            { // T3
              // === T3 activates the HEOS signal ===

              if (!(phif_inputs & SEL_EOS))  // Select HEOS* bit.  Inverted from EPIF.  jcp  
                misc_outputs |= HEOS;  // HEOS active low.  set bit to set low jcp
              else
                misc_outputs &= ( MODE_MASK ^ HEOS );  // HEOS active high. clear bit to set high jcp
              GLBIF.write16 ( modReg,  misc_outputs);  // PHMOUT
              break;
            } // T3

          case 3 :
            { // T4
              // === T4 deactivates HEOT, bin, category, and HEOS if hold is not on ===

              if ((phif_inputs & HOLD)) // Hold* bit.  Inverted from EPIF
              { // hold is not on, reset outputs
                 
                  GLBIF.write16 ( binReg, 0x0000 );       // Turn off all bin outputs (active low)  PHBOUT

                  misc_outputs = TIP ^ MODE_MASK;                     // TIP* off. (active low) 
                  if (!(phif_inputs & SEL_EOS))                       // Select HEOS* bit.  Inverted from EPIF jcp 
                    misc_outputs &= ( (HEOT | HEOS) ^ MODE_MASK );             // HEOS active low. clear bit to set high jcp
                  else
                    misc_outputs |= (HEOS | HEOT);                             //HEOS activer high. set bit to set low jcp
                  if (!(phif_inputs & SEL_INK))                       // Select Ink* bit.  Inverted fro EPIF jcp  
                    misc_outputs &= ( ( INK_PRI | INK_SEC ) ^ MODE_MASK );  // Ink active low. clear bit to set high jcp
                  else
                    misc_outputs |= (INK_PRI | INK_SEC); //Ink active high. Set bit to set low.
                  GLBIF.write16 (modReg, misc_outputs); // Set all misc. outputs to idle state  PHMOUT


                  if (!(phif_inputs & SEL_CAT))          // Select Cat* bit.  Inverted from EPIF jcp  
                    GLBIF.write16( catReg, 0x0000 );     // Turn off all category outputs (active low)  PHCOUT
                  else
                    GLBIF.write16( catReg, 0x00FF );     // Turn off all category outputs (active high)  PHCOUT

                } // hold is not on, reset outputs

	      break;
            } // T4
        } // switch T_event
    } // Basic PHIF event

  timer_queue.out = (timer_queue.out + 1) & timer_events_mask;
  if (timer_queue.out != timer_queue.in)
    start_timer (timer_queue.event[timer_queue.out].timer_tics); // There is more in the queue, start the next one
} // timer_interrupt



#ifdef UNUSED_CADENCE
//*** eV_glbif_microp::reset **************************************************************************************************//

void eV_glbif_microp::reset (void)

{ // eV_glbif_microp::reset
  if (!eV_glbif::valid ())
    return;

  int             instance;

  reset_gpib( );


  // Initialize the Prober/Handler Interface (PHIF) circuits
  for (instance = 0; instance < eV_glbif_phif_number_of_channels; instance++)
    { // initialize each circuit
      reset_phif(instance);
    } // initialize each circuit

  // Clear out the timer event queue
  timer_queue.in  = 0;
  timer_queue.out = 0;

  // Set up the communications data structures
  // On the EPIF the memory pointed to by the command_data was physically on the
  // EPIF board itself.  Since the new GLBIF does not contain any RAM we must
  // utilize a chunk of TC memory.
  command_data = &eVt_glbif_cmd_data;

  // Clear out the command buffers
  command_data->from_glbif_in  = 0;
  command_data->from_glbif_out = 0;
  command_data->to_glbif_in    = 0;
  command_data->to_glbif_out   = 0;


} // eV_glbif_microp::reset


void
eV_glbif_microp::reset_gpib(void)
{ 
  if (!eV_glbif::valid ())
    return;

  eV_glbif_support GLBIF;
  int             instance;

  // Initialize the General Purpose Interface Bus (GPIB) chips
  for (instance = 0; instance < eV_glbif_number_of_GPIBs; instance++)
    { // initialize each chip

      //execute the same code that is in gpib_glbif::initialize

      int32  instOffset = instance * 0x2000;

      GLBIF.write8(GP9914AUXCR + instOffset, 0x80);           // sw reset.
      GLBIF.read8(GP9914CPTR + instOffset);                   // clear register by reading it.
      GLBIF.read8(GP9914ISR0 + instOffset);                   // clear register by reading it.
      GLBIF.read8(GP9914ISR1 + instOffset);                   // clear register by reading it.
      GLBIF.read8(GP9914ISR2 + instOffset);                   // clear register by reading it.
      GLBIF.write8(GP9914IMR0 + instOffset, 0x00);            // disable all interrupts.
      GLBIF.write8(GP9914IMR1 + instOffset, 0x00);            // disable all interrupts.
      GLBIF.write8(GP9914AUXCR + instOffset, 0x1E);           // page in IMR2
      GLBIF.write8(GP9914ADSR + instOffset, 0x00);            // disable all interrupts
      GLBIF.write8(GP9914AUXCR + instOffset, 0x9C);           // clear page-in..

      GLBIF.write8(GP9914AUXCR + instOffset, 0x1C);           // chip reset
      GLBIF.write8(GP9914AUXCR + instOffset, 0x99);           // enable 7210 mode
      GLBIF.write8(GP9914SPSR + instOffset, 0x50);              // page in registers.
      GLBIF.write8(GP9914AUXCR + instOffset, 0x81);                // set MICR bit. (ICR2 register is at SPMR offset).
      GLBIF.write8(GP9914SPSR + instOffset, 0x15);              // go back to 9914 mode.

      //Set ICR
      GLBIF.write8(GP9914AUXCR + instOffset, 0x9F);           // page in acc register.
      GLBIF.write8(GP9914ACCR + instOffset, (ICR9914 | 0x0A));    // write ICR for 20mhz
      GLBIF.write8(GP9914ACCR + instOffset, (ACCRB9914 | 0x05));  // write ACCRB LWC and ATCT 
      GLBIF.write8(GP9914ACCR + instOffset, (ACCRI9914 | 0x09));  // write ACCRI USTB and DMAE
      GLBIF.write8(GP9914AUXCR + instOffset, 0x9C);           // clear page in register
      GLBIF.write8(GP9914AUXCR + instOffset, 0x93);           // Set DAI
      GLBIF.write8(GP9914AUXCR + instOffset, 0x97);           // Set VSTDL

      GLBIF.write8(GP9914AUXCR + instOffset, 0x00);           // Clear Software Reset.

 
    } // initialize each chip

}


void 
eV_glbif_microp::reset_phif(int phif_port)
{
  if (!eV_glbif::valid ())
    return;

  phif_idle (phif_port);
  phif_read_capacitors (phif_port);
}
#endif // UNUSED_CADENCE
