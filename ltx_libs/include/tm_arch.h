/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation, Westwood, MA.
 *
 *
 * tm_arch.h
 *
 *    This file contains top level TM architecture definitions which support the compilation
 *    and linking of various flavors of object code from the same source code. These flavors
 *    currently consist of the following:
 *
 *
 *                1) 68000           (no changes, this is the original TM architecture)
 *                2) 68030/68882     ( no changes here - PVI is the only 68030 based TM)
 *                3) PPC603EV        (Motorola PowerPC 603EV - main reason for this file's
 *                                       existence)
 *                4) PPC750          (New Motorola PPC replacing PPC603)
 *
 *    At this time (97/7/9), this file allows us to create PPC603 object code for linking with
 *        the VxWorks/VxSim runtime system. This file will take positive steps to ensure the
 *        proper compile time environment is set up if:
 *
 *                1) VXWORKS is defined (best done on the command line to the compiler
 *                2) if #1 above is true, then the definition of PPC (from vxWorks.h) drives the
 *                       compile environment; otherwise, if SIM is defined, we will create the
 *                       vxSim environment.
 *
 *    Revision History:
 *      01-02-09    pssm  SPR LTXun14139 - added support to PPMC750
 *      97-12-31    pk    add TM OS type definitions, TM processor type defininitions
 *      97-10-23    pk	  add CBUS_BASE
 *      97-07-09    pk    created to support compiling VxWorks versions of the PPC603 based
 *                        drivers
 */
#ifndef TM_ARCH_H

#define TM_ARCH_H

#define CBUS_BASE16    0x00000000
#define CBUS_BASE32    0x01000000
#define QBUS2CPU_START 0x00000000


#endif /* TM_ARCH_H */
