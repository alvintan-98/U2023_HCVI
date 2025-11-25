////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  Module:  glbif_primitives.cxx                                                                                              //
//                                                                                                                            //
//  Created: GJL  10/21/93                                                                                                    //
//                                                                                                                            //
//  Purpose: This module provides the interface to the GLBIF on the delta series of testers.  The eV_glbif class allows reads   //
//           and writes for various data sizes.                                                                               //
//                                                                                                                            //
//  History: GJL  04/18/93  Changed name of module from glbif.cxx to glbif_primitives.cxx                                       //
//                          Changed boolean values from TRUE/FALSE to ev_True/ev_False                                        //
//                          Added read_board_id                                                                               //
//           jmd  08/10/98  Made valid only return the status.
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <glbif_primitives.hxx>

#ifdef UNUSED_CADENCE
#include <vme/VMEBridge.hxx>
#endif // UNUSED_CADENCE

#define GLBIF_NAME  "/dev/glbif"
#define GLBIF_SIZE  0x1FFFF   // GLBIF max - base address
   

// Static member initialization
boolean    eV_glbif::glbif_initialized = ev_False;
int        eV_glbif::fdriver           = 0;
unsigned8* eV_glbif::glbif_ptr         = NULL;


//*** eV_glbif::eV_glbif *******************************************************************************************************//

eV_glbif::eV_glbif (void)

{ // eV_glbif::eV_glbif
} // eV_glbif::eV_glbif


//*** eV_glbif::~eV_glbif ******************************************************************************************************//

eV_glbif::~eV_glbif (void)

{ // eV_glbif::~eV_glbif
} // eV_glbif::~eV_glbif

#ifdef UNUSED_CADENCE   // Always returns false
//*** eV_glbif::initialize ****************************************************************************************************//


boolean eV_glbif::initialize (void)

{ // eV_glbif::initialize

    // gpib not available in simulate mode
    // CX does not need glbif
   if( (boolean)(tr_sp->execute_mode == EVx_USING_SIM ) || tr_sp->cx_tester) return ev_False;
   
   if( glbif_initialized ) {
      TR_DEBUG0(HARDWARE_SUPPORT, BIT_0, FALSE, "   GLBIF driver already open!");
   }
   else {
      glbif_initialized = ev_False;

      VMEBridge vme;

      if( !vme.Probe( 0xC0DE0000 ) ) {
	  fprintf(stderr, "glbif intialize driver failed to open\n");
	  TR_DEBUG0(HARDWARE_SUPPORT, BIT_0, FALSE, "   GLBIF driver failed to open");
	  return (ev_False);
      }

      glbif_ptr = (unsigned8*) vme.MapWindow( 0xC0DE0000, GLBIF_SIZE );

      if( glbif_ptr == NULL ) {
	  fprintf( stderr, "   Unable to map GLBIF registers\n" );
	  fflush( stderr );
	  return (ev_False);
      }

      glbif_initialized = ev_True;
   }  // else
   
   return (glbif_initialized);
} // eV_glbif::initialize


//*** eV_glbif::interrupts_off ************************************************************************************************//

void eV_glbif::interrupts_off (void)

{ // eV_glbif::interrupts_off
  if (!valid ())
    return;

//  write16 (INVIE, 0); // Disable GLBIF interrupts
} // eV_glbif::interrupts_off


//*** eV_glbif::interrupts_on *************************************************************************************************//

void eV_glbif::interrupts_on (int phif_port)

{ // eV_glbif::interrupts_on
  if (!valid ())
    return;

  switch (phif_port) {
    
  case 0:  // head 1 phif port
    {

      //Enable the parallel port register for interrupts
      unsigned16 intRead = read16(PH0INT) & 0x0070;

      write16(PH0INT, 0x0); //clear interrupts before setting them
      write16(PH0INT, (intRead | 0x7));

      //Enable per head data port intr control reg
      intRead = read16(INTCL) & 0x0008; // check if head 2 interrupt is set
      write16 (INTCL, (intRead | 0x1));

      //Enable IRQ4
      write16 (IRQEN, 1);
    }
  break;

  case 1: // head 2 phif port
    {
      //Enable the parallel port register for interrupts
      unsigned16 intRead = read16(PH1INT) & 0x0070;

      write16(PH1INT, 0x0); //clear interrupts before setting them
      write16(PH1INT, (intRead | 0x7));

      //Enable per head data port intr control reg
      intRead = read16(INTCL) & 0x0001;  // check if head 1 interrupt is set
      write16 (INTCL, intRead | 0x8 );

      //Enable IRQ4
      write16 (IRQEN, 1);
    }
  break;

  default:
    break;
  }
 
} // eV_glbif::interrupts_on
#endif // UNUSED_CADENCE


//*** eV_glbif::read8 *********************************************************************************************************//

unsigned8 eV_glbif::read8 (unsigned32 address)

{ // eV_glbif::read8
  return (*(glbif_ptr + address));
} // eV_glbif::read8


//*** eV_glbif::read16 ********************************************************************************************************//

unsigned16 eV_glbif::read16 (unsigned32 address)

{ // eV_glbif::read16
  return (*((unsigned16*) (glbif_ptr + address)));
} // eV_glbif::read16

//*** eV_glbif::valid *********************************************************************************************************//

#ifdef UNUSED_CADENCE   // Will always return false
boolean eV_glbif::valid (void)

{ // eV_glbif::valid
  return ((glbif_initialized) ? ev_True : initialize() );
} // eV_glbif::valid
#endif // UNUSED_CADENCE


//*** eV_glbif::write8 ********************************************************************************************************//

void eV_glbif::write8 (unsigned32 address, unsigned8 data)

{ // eV_glbif::write8
  *(glbif_ptr + address) = data;
} // eV_glbif::write8


//*** eV_glbif::write16 *******************************************************************************************************//

void eV_glbif::write16 (unsigned32 address, unsigned16 data)

{ // eV_glbif::write16
  *((unsigned16*) (glbif_ptr + address)) = data;
} // eV_glbif::write16
