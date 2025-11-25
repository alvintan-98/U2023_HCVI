/*******************************************************************************
 * Vector Processor Functions (VP)                                             *
 *                                                                             *
 * This source file is the property of LTX Corporation.                        *
 *        Copyright 1986 - 1997, LTX Corporation.                              *
 *                                                                             *
 * vp_hardware.h -                                                             *
 *                                                                             *
 * Revision History:                                                           *
 *                                                                             *
 * 10-23-2003   tyf   New, from 'vp_data.h', PMOS project.                     *
 *******************************************************************************
 */

#ifndef VP_HARDWARE_H
#define VP_HARDWARE_H


#define WAR_NOT_AVAIL   0xff        /* */
#define WARI_2K_SP      0x00        /* illegal */
#define WARI_8K_SP      0x00        /* illegal */
#define WARI_2K_SPDP    0x01        /* ucode using 2K I/O buffers */
#define WARI_8K_SPDP    0x02        /* ucode using 8K I/O buffers */
#define WARII_2K_SP     0x03        /* ucode using 2K I/O buffers */
#define WARII_8K_SP     0x04        /* ucode using 8K I/O buffers */
#define WARII_2K_SPDP   0x05        /* ucode using 2K I/O buffers */
#define WARII_8K_SPDP   0x06        /* ucode using 8K I/O buffers */
#define WAR3_8K_SPDP    0x07        /* warrior 3 */
#define WAR_SIMULATOR   0x08        /* warrior 1,2,3 simulator */
#define CSPI_8M         0x09        /* cspi sc3 vp w/8 megbytes memory */
#define CSPI_64M        0x0a        /* cspi sc3 vp w/64 megbytes memory */
#define SUNTC_SIMULATOR 0x0b        /* same as CSPI but without vp_acc */


#endif /* VP_HARDWARE_H */

