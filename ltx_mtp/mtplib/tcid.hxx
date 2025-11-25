//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Jonathan H. Jones
// tcid.hxx
//
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   00-02-29  jhj     LTXun07690: Created from Shmptr.hxx to contain
//                     only IPC key generation definitions.
//
//////////////////////////////////////////////////////////////////////
#ifndef TCID_HXX
#define TCID_HXX

/*
 * Each tester and test program environment is allocated a tcid, from which a
 * base key is generated.  The base key is a multiple of 0x100.  The offsets
 * listed below are added to this base key.  Each environment is allowed access
 * to all keys from its base key to base key + 0xFF.
 */
#define EVX_MAX_KEYS_PER_TCID 0x100
#define EVX_MAX_KEY_OFFSET (EVX_MAX_KEYS_PER_TCID - 1)

#define SHMEM_BASE(tcid) ((tcid) * EVX_MAX_KEYS_PER_TCID)
#define EVX_GET_BASE_KEY(tcid) SHMEM_BASE(tcid)
#define EVX_GET_LAST_KEY(tcid) (EVX_GET_BASE_KEY(tcid) + EVX_MAX_KEY_OFFSET)
#define EVX_GET_KEY(tcid, offset) (EVX_GET_BASE_KEY(tcid) + (offset))

/* primary shared memory segment (where shmem_struct is stored) */
#define BASE_KEY_OFFSET 0x00

/* tester structure shared memory segment */
#define CONFIG_KEY_OFFSET 0x01

/* statement ID shared memory segment */
#define STATEMENTID_KEY_OFFSET 0x02

/* TC/TPA shared memory segment */
#define TPA_TO_TC_KEY_OFFSET 0x03

/* TPA/TC driver shared memory segment */
#define TC_DRIVER_TO_TPA_KEY_OFFSET 0x05
#define TPA_TO_TC_DRIVER_KEY_OFFSET 0x06

// This semaphore is created and initialized at the time of getting tcid.  This
// is to prevent other processes to be able to see that this tcid is still
// available for grep.  Note: before, this tcid is viewed as qualified/available
// until shared memory segment or semaphore is allocated.
#define TCID_INIT_KEY_OFFSET 0x04

/* TPA shared memory segment */
#define HW_TPA_KEY_OFFSET 0x0B

/* TCIF access semaphore */
#define TCIF_SEM_KEY_OFFSET 0x0C

/* TPA access semaphore */
#define TPA_SEM_KEY_OFFSET 0x0D

/* simulated micro fifo between all TPAs */
#define TPA_MICRO_KEY_OFFSET 0x0E

/* simulated global Dual Port Ram for all TPAs */
#define TPA_GLOBAL_KEY_OFFSET 0x0F

/* simulated DualPort Ram of TPAs */
#define TPA0_KEY_OFFSET 0x10
#define TPA1_KEY_OFFSET 0x11
#define TPA2_KEY_OFFSET 0x12
#define TPA3_KEY_OFFSET 0x13
#define TPA4_KEY_OFFSET 0x14
#define TPA5_KEY_OFFSET 0x15
#define TPA6_KEY_OFFSET 0x16
/* Since multiple TPAs are not supported at this point, the key TPA7_KEY_OFFSET is used
   for alternate_global_tc_to_tpa_fifo */
#define TPA7_KEY_OFFSET 0x17   

/*EXTM status shared memory segment */
#define EXTM_STATUS_KEY_OFFSET 0x18
/*EXTM CX status shared memory segment */
#define EXTM_CX_STATUS_KEY_OFFSET 0x19

/* Memory for storing the status of the LTX debug information */
#define ENV_DEBUG_KEY_OFFSET 0x1A

/*
 * diana, 10/2004 - Shared memory for BaseSharedObjects and/or anything pointed to
 * with a shmptr, is managed by enVision's shared memory manager. The new version of
 * the shared memory segment manager now uses only the segment key
 *   SHMEM_BASE + SHMPTR_KEY_OFFSET.
 * It no longer allocates segments sequentially from there in the range
 *   SHMEM_BASE + SHMPTR_KEY_OFFSET + 1  to  SHMEM_BASE + EVX_MAX_KEY_OFFSET
 * This range is now available for any miscellaneous shared memory segments
 * needed elsewhere in enVision. 
 * The BaseSharedObject segments come from a totaly different range, which the shared
 * memory segment manager controls, and which is beyond
 *   (EVX_START_TCID + EVX_MAX_TCID_PER_SESSION + 1) * EVX_MAX_KEYS_PER_TCID
 * See the Shared Memory Redesign Proposal and final design documents dated 11/2004 for
 * more details. These are accessible from the SHMEM project page.
 */
#define SHMPTR_KEY_OFFSET 0x20 // change from 20 to make incompatible with older releases


/*
 * Hard coded tcids.  EVX_START_TCID is the first tcid used by the getTcid()
 * routine for dynamically allocating tcids.  Any hard coded tcids should be
 * at least 0 but less than EVX_START_TCID.
 */
#define EVX_START_TCID  30
#define EVX_TESTER_TCID 3

/*
 * diana, 10/2004
 * getTcid() makes sure that there are never more than EVX_MAX_TCID_PER_SESSION tcid's,
 * i.e. enVision sessions, running on a given workstation. Note that this is a crucial
 * detail in the implementation of the new shared memory manager referenced above.
 */
#define EVX_MAX_TCID_PER_SESSION 100


/*
 * function prototypes
 */

extern int getTcid (void);


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif
