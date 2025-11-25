////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  Module:  epif_timer.cxx                                                                                                   //
//                                                                                                                            //
//  Created: GJL  06/24/94                                                                                                    //
//                                                                                                                            //
//  Purpose: This module provides a high resolution timer with code running on the EPIF.                                      //
//                                                                                                                            //
//  History:                                                                                                                  //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The EPIF High-resolution Timer is implemented in a 48 bit counter that incements every 1uS.  48 bits counting at this     //
//  rate would overflow after about 8.9 years.  The time values reported by the timer are the number of seconds that have     //
//  elapsed since January 1, 1970 at 0:00:00 UTC.  As can be seen, the 8.9 years has already elapsed several times since      //
//  1970.  To give the timer an additional range and to prevent an overflow from occuring during use, the following           //
//  mechanism is used:                                                                                                        //
//                                       +----------------------+----------------------+----------------------+               //
//                                       | Timer upper 16 bits  | Timer middle 16 bits | Timer lower 16 bits  |               //
//                                       +----------------------+----------------------+----------------------+               //
//                +----------------------+----------------------+                                                             //
//                | Adjust upper 16 bits | Adjust lower 16 bits |                                                             //
//                +----------------------+----------------------+                                                             //
//                                                                                                                            //
//  When the 48 bits from the timer are read, they are added to the 32 bit adjust value, with the timer's 16 upper bits       //
//  having the same bit weight as the adjust's 16 lower bits.  This effectively gives a timer of 64 bits, which will take     //
//  about 585,000 years to overflow.  The least significant bit of the adjust value is about 1.2 hours.  When the timer       //
//  is set, the 64 bit value is calculated.  The upper 32 bits go to the adjust location while the lower 32 bits go to        //
//  the timer's middle and lower bit registers.  The timer's upper bits are always set to zero.  Because of this method,      //
//  the timer can run for 8.9 years without overflow after it is set.  Since the timer is set whenever enVision starts,       //
//  the only problem that could occur with the timer is if enVision runs for almost 9 years continuously (not too likely).    //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#include <stdio.h>
#include <sys/time.h>

#include <epif_support.hxx>
#include <epif_timer.hxx>

const double epif_timer_tic = 1.0E-6;  // EPIF timer resolution is 1uS


//*** eV_epif_timer::eV_epif_timer *******************************************************************************************//

eV_epif_timer::eV_epif_timer (void)

{ // eV_epif_timer::eV_epif_timer
} // eV_epif_timer::eV_epif_timer


//*** eV_epif_timer::~eV_epif_timer ******************************************************************************************//

eV_epif_timer::~eV_epif_timer (void)

{ // eV_epif_timer::~eV_epif_timer
} // eV_epif_timer::~eV_epif_timer


//*** eV_epif_timer::initialize **********************************************************************************************//

boolean eV_epif_timer::initialize (void)

{ // eV_epif_timer::initialize
  if (!eV_epif::valid ())
    return (ev_False);

  if (running ())
    return (ev_True);

  set ();    // Set the timer to the present time
  start ();  // Start the timer
  return (ev_True);
} // eV_epif_timer::initialize


//*** eV_epif_timer::valid ***************************************************************************************************//

boolean eV_epif_timer::valid (void)

{ // eV_epif_timer::valid
  return (running () ? ev_True : initialize ());
} // eV_epif_timer::valid


//*** eV_epif_timer::running *************************************************************************************************//

boolean eV_epif_timer::running (void)

{ // eV_epif_timer::running
  if (!eV_epif::valid ())
    return (ev_False);

  return ((boolean) ((eV_epif::read16 (HTCON) & 0x0001) == 0x0001));
} // eV_epif_timer::running


//*** eV_epif_timer::start ***************************************************************************************************//

void eV_epif_timer::start (void)

{ // eV_epif_timer::start
  if (!eV_epif::valid ())
    return;

  eV_epif::write16 (HTCON, 0x0001); // Start the timer
} // eV_epif_timer::start


//*** eV_epif_timer::stop ****************************************************************************************************//

void eV_epif_timer::stop (void)

{ // eV_epif_timer::stop
  if (!eV_epif::valid ())
    return;

  eV_epif::write16 (HTCON, 0x0000); // Stop the timer
} // eV_epif_timer::stop


//*** eV_epif_timer::set *****************************************************************************************************//

void eV_epif_timer::set (void)

{ // eV_epif_timer::set (void)
  // Set the correct time by reading it from the UNIX OS
  struct timeval unix_time;
  gettimeofday (&unix_time, NULL);
  double present_time = (double) (unix_time.tv_sec) + (double) (unix_time.tv_usec * 1.0E-6); // Convert to seconds

  set (present_time);
} // eV_epif_timer::set (void)

//*** overload ***//

void eV_epif_timer::set (double set_time)

{ // eV_epif_timer::set (double)
  if (!eV_epif::valid ())
    return;

  boolean timer_running = running ();
  if (timer_running) // stop timer if it was running
    stop ();

  double epif_tics = set_time / epif_timer_tic;
  unsigned32 epif_timer_data_high = (unsigned32) (epif_tics / 4294967296.0);
  unsigned32 epif_timer_data_low  = (unsigned32) (epif_tics - (epif_timer_data_high * 4294967296.0));

  eV_epif::write32 (eV_epif_hires_timer_adjust_addr, epif_timer_data_high);          // set the adjust value
  eV_epif::write16 (HTPTU, 0);                                                       // upper bits get set to zero
  eV_epif::write16 (HTPTM, (unsigned16) ((epif_timer_data_low >> 16) & 0x0000FFFF)); // set the middle bits
  eV_epif::write16 (HTPTL, (unsigned16) ( epif_timer_data_low        & 0x0000FFFF)); // set the lower bits

  if (timer_running) // if timer was running, restart it
    start ();
} // eV_epif_timer::set (double)


//*** eV_epif_timer::read ****************************************************************************************************//

double eV_epif_timer::read (void)

{ // eV_epif_timer::read
  // **** Note: validity check is not done because this is time critical code **** //

  // Read the high value and adjust it (this latches the middle and low values)
  unsigned32 epif_timer_data_high = eV_epif::read32 (eV_epif_hires_timer_adjust_addr) + eV_epif::read16 (HTPTU);
  // Read the latched middle and lower timer bits
  unsigned32 epif_timer_data_low  = (eV_epif::read16 (HTLTM) << 16) + eV_epif::read16 (HTLTL);

  double epif_tics = (epif_timer_data_high * 4294967296.0) + epif_timer_data_low;
  return (epif_tics * epif_timer_tic);
} // eV_epif_timer::read


//*** eV_epif_timer::resolution **********************************************************************************************//

double eV_epif_timer::resolution (void)

{ // eV_epif_timer::resolution
  return (epif_timer_tic);
} // eV_epif_timer::resolution


