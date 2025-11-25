/*******************************************************************************
 *             Copyright 2002, LTX Corporation, Westwood, MA
 *
 * extm_resource_tbl.h -- Header file containing extm resource table
 *
 *  (LTXun23719 - this file was created separately for LED to include the table)
 * 
 *******************************************************************************/

#include "../include/tm_types.h"

/* EXTM resource table - stub in new extm resource types here! */

/* NOTE The position in this array matches the number in the file
   /vobs/ltx_libs/include/tm_types.h i.e. starting with TM_EXTM_01 for OVI,
   TM_EXTM_11 for VXGTO, etc.*/

unsigned short extm_resource_tbl[NUM_EXTM_DRIVERS] = {
        evOVI,        0,        0,        0,        0,  /* TM_EXTM_01 -> TM_EXTM_05 */
            0,        0,        0,        0,        0,  /* TM_EXTM_06 -> TM_EXTM_10 */
      evVXGTO,   evDCTM,        0,  evDIGHR,  evAWGHR,  /* TM_EXTM_11 -> TM_EXTM_15 */
            0, evEXTMOP,   evDPRO,        0,    evSIA,  /* TM_EXTM_16 -> TM_EXTM_20 */
       evQTMU,        0,        0,   evGTOM,  evHCOVI,  /* TM_EXTM_21 -> TM_EXTM_25 */
     evDIGHSB, evAWGHSB,        0,        0,        0,  /* TM_EXTM_26 -> TM_EXTM_30 */
       evQFVI,        0,   evHSIO,        0,        0,  /* TM_EXTM_31 -> TM_EXTM_35 */
            0,        0,        0,        0,        0,  /* TM_EXTM_36 -> TM_EXTM_40 */
            0,        0,        0,        0,        0,  /* TM_EXTM_41 -> TM_EXTM_45 */
            0,        0,        0,        0,        0,  /* TM_EXTM_46 -> TM_EXTM_50 */
            0,        0,        0,        0,        0,  /* TM_EXTM_51 -> TM_EXTM_55 */
            0,        0,        0,        0,        0,  /* TM_EXTM_56 -> TM_EXTM_60 */
            0,        0,        0,        0};           /* TM_EXTM_61 -> TM_EXTM_64 */
