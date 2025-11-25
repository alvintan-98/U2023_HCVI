////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  Module:  epif_primitives.cxx                                                                                              //
//                                                                                                                            //
//  Created: GJL  10/21/93                                                                                                    //
//                                                                                                                            //
//  Purpose: This module provides the interface to the EPIF on the delta series of testers.  The eV_epif class allows reads   //
//           and writes for various data sizes.                                                                               //
//                                                                                                                            //
//  History: GJL  04/18/93  Changed name of module from epif.cxx to epif_primitives.cxx                                       //
//                          Changed boolean values from TRUE/FALSE to ev_True/ev_False                                        //
//                          Added read_board_id                                                                               //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <epif_primitives.hxx>


#define EPIF_NAME "/dev/epif"
#define EPIF_SIZE 0x200000

// Static member initialization
boolean    eV_epif::epif_initialized = ev_False;
int        eV_epif::fdriver          = 0;
unsigned8* eV_epif::epif_ptr         = NULL;


//*** eV_epif::eV_epif *******************************************************************************************************//

eV_epif::eV_epif (void)

{ // eV_epif::eV_epif
} // eV_epif::eV_epif


//*** eV_epif::~eV_epif ******************************************************************************************************//

eV_epif::~eV_epif (void)

{ // eV_epif::~eV_epif
} // eV_epif::~eV_epif


//*** eV_epif::read16 ********************************************************************************************************//

unsigned16 eV_epif::read16 (unsigned32 address)

{ // eV_epif::read16
  return (*((unsigned16*) (epif_ptr + address)));
} // eV_epif::read16


//*** eV_epif::read32 ********************************************************************************************************//

unsigned32 eV_epif::read32 (unsigned32 address)

{ // eV_epif::read32
  unsigned16 high;
  unsigned16 low;

  high = *((unsigned16*) (epif_ptr + address));
  low  = *((unsigned16*) (epif_ptr + address + 2));
  return ((high << 16) | low);
} // eV_epif::read32

//*** eV_epif::valid *********************************************************************************************************//

boolean eV_epif::valid (void)

{ // eV_epif::valid
  return ((epif_initialized) ? ev_True : ev_False );
} // eV_epif::valid


//*** eV_epif::write16 *******************************************************************************************************//

void eV_epif::write16 (unsigned32 address, unsigned16 data)

{ // eV_epif::write16
  *((unsigned16*) (epif_ptr + address)) = data;
} // eV_epif::write16


//*** eV_epif::write32 *******************************************************************************************************//

void eV_epif::write32 (unsigned32 address, unsigned32 data)

{ // eV_epif::write32
  *((unsigned16*) (epif_ptr + address)) = (unsigned16) ((data >> 16) & 0x0000FFFF); // write the upper 16 bits
  *((unsigned16*) (epif_ptr + address + 2)) = (unsigned16) (data & 0x0000FFFF);     // write the lower 16 bits
} // eV_epif::write32


