/*
 *  DP_PATTERN.H            
 *
 *  This file contains generic definitions for the information contained in a pattern
 *  that must be shared between the driver and the pattern manager
 *
 * Revision History:           
 *
 *  94-Nov-08   JEC     5.0 Port, Added additional ALIGN_WORD and ALIGN_BYTE to enable
 *                          correct struct alignment on Sun's.
 *  09-02-94    Ken     Fixed Sun Alignment problems
 *  94-Jul-20   RTP     SPR 5741 Added v8_t0_rate and v8_t0_filter
 *  03/11/94    pk      set NO_DIG_PINS back to 144 - changing it will force a recompile
 *                          of any test program with patterns
 *  02/22/94    pk      increase NO_DIG_PINS from 144 -> 160
 *  11-22-93    JEC     Added fields for ssdp record to dp_pat_header.
 *  06-27-93    JHP     Removed pattern_id from WCM_MM_MSG it is included
 *                      in DP_PAT_LOAD_MSG
 *  06-25-93    Dan     Added SSD entries to structure dp_pat_header.
 *  04-21-93    JEC     Added DPM_SEQ_DATA.
 *  04-21-93    JEC     Changed organization of DP_PAT_LOAD_MSG, added comment
 *                      explaining why.
 *  04-16-93    JEC     Added DP_INCR_PAT_DATA.
 *  04-13-93    JEC     Added DPM_SETUP_INFO.
 *  04-09-93    JHP     Added LOAD_END and DP_PAT_LOAD_MSG_WORD_SIZE.  Added 
 *                      igen to DP_PAT_LOAD_MSG
 *  04-01-93    JHP     Added the pattern number to WCM_MM_MSG
 *  03-31-93    Ken     Added some ssdp storage to pm_header
 *                      Deleted the entries ifdef'd out by X_EDITOR
 *  03-19-93    JHP     Added DP_PAT_LOAD_MSG_HDR_SIZE and WCM_MM_MSG
 *  04-03-92    SKIP    Added new sturcture DP_PAT_LOAD_MSG to define the prefix
 *                      for all pattern related data sent to the DPC.
 *  03-02-92    Ken     Added 'number_vms8_meas_blocks' entry
 *  01-24-92    Ken     Added support for "define spgr/s block" statements
 *  11-15-91    SKIP    Moved definition of PATTERN_LOAD DESCRIPTOR here from tp.h
 *                  since TMs should not include tp.h, and it should be with the
 *                  other dp pattern structures anyway. (ANSI TASK FORCE)
 *  10-03-91    Ken     Added Muxed image support
 *  09-29-91    SKIP    Added DP_PAT_HEADER *prev to DP_PAT_HEADER structure
 *                      definition.
 *  09-27-91    SKIP    Forward declared DP_PAT_HEADER, and added 
 *                      DP_PAT_HEADER *next pointer to DP_PAT_HEADER structure.  This
 *                      allows the patttern header lists to be managed with a linked
 *                      list.
 *  09-22-91    EYM     Added some members into PM_HEADER structure
 *  09-13-91    Ken     Removed code via ifdefs
 *  09-11-91    Ken     Removed hdr_list & code sizes from PM_HEADER
 *  09-05-91    Ken     Removed non-essential elements from PM_HEADER structz
 *  11-10-90    EYM     Converted into C++
 *  09-18-90    Ken     Changed # of digital pins to 144
 *  08-09-90    Ken     Added definition of vms8 code image size
 *  06-28-90    Ken     Changed # of digital pins to 255
 *  06-19-90    ejg     (DP_PAT_HDR) Added "dpm_fmtld_adr[]" for dpm loading      
 *  06-06-90    Ken     Added A/B memory bits to header flags [Reorganized structure]
 *  04-06-90    Ken     replaced SPG changes
 *  03-20-90    JFS     removed vvvvvvvvvvvvvvvv temporarily
 *  03-19-90    Ken             Comment out the spg stuff so a recompile isn't required.
 *  03-07-90    Ken     Modified header definition to include SPG stuff
 *  02-15-90    Ken     Added conditional definition of NO_DIG_PINS
 *  12-11-89    JFS     Added conditional definition of BITn for those
 *                      subsystems which do not know which header file to
 *                      import to get them!!!!
 *  12/07/89    Ken     Added load addresses for WCM, VMS8 and VMS20 patterns to header
 *  12/07/89    DST     Changed PAIRED_RESPONSE to SHARED_RESPONSE
 *  05/09/89    JTM     Added macros for size of the normal and paired wcm responses
 *  05/01/89    JTM     Included more information in the PM_HEADER for use by
 *                      driver and pattern manager
 *  04/28/89    JTM     Removed some of the digital defines from ltx2.h
 *  04/17/89    JTM     created a file containing definitions for the pattern header
 *
 */                       
#ifndef DP_PATTERN_H                                                              
#define DP_PATTERN_H                                                              

#include "ltx_std.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif
/****************************************************************************************
 *                                                                                      *
 *   Macros for accessing the SSDP pin list                                             *
 *                                                                                      *
 ****************************************************************************************/
#define NO_DIG_PINS        144

#define DP_512K         524288

#ifdef MAX_TC_NAME_LEN
#undef MAX_TC_NAME_LEN
#endif
#define MAX_TC_NAME_LEN     32
#define NO_DSP_PINS         16
#define NO_SPG_PINS         4
#define MAX_IGENS           2                                                       
#define NO_SEND_PINS        4
#define NO_RECV_PINS        4

#define COMPILER_OBJECT_VERSION 101

/* 
 *  Definition of bits in the pattern header flags word
 */

#define PMGR_OVERLAY           BIT0       /* Overlay other patterns */
#define PMGR_LOAD_AT_CPM       BIT1       /* Load at CPM address given */
#define PMGR_LOAD_AT_DPM       BIT2       /* Load at DPM address given */
#define PMGR_LOAD_DPM_CROSS    BIT3       /* Allows Dpm across A & B boundary */

#define PMGR_LOAD_DPM_A        BIT4       /* Load Dpm data in Mem A    */
#define PMGR_LOAD_DPM_B        BIT5       /* Load Dpm data in Mem B    */
#define PMGR_TWO_BIT_DATA      BIT6       /* If true pattern is in two bit mode */

#define PMGR_LOAD_CPM_A        BIT7       /* Load Cpm data in Mem A    */
#define PMGR_LOAD_CPM_B        BIT8       /* Load Cpm data in Mem B    */

#define PMGR_MUXED_IMAGE       BIT9       /* Image has been muxed... This flag has
                                             been placed here so that processes that 
                                             read image files [tcif & dp_debug] can
                                             tell if the image is muxed regardless
                                             of its name               */
#define PMGR_AUTO_LOAD         BIT10      /* This is an autoload from the editor
                                             If this bit is set then
                                                 the driver may change the pattern_cal_factors
                                                 to be what they were during the pattern's loading
                                                 from cadence
                                             else
                                                 the driver will associate the current settings
                                                 for the pattern_cal_factors with this pattern */

#define CONTROL_IMAGE_SIZE (5*sizeof(WORD))
#define DSP_IMAGE_SIZE (sizeof(LWORD))
#define DATA_IMAGE_SIZE (sizeof(LWORD))
#define VMS8_IMAGE_SIZE (6*sizeof(WORD))
#define SPGS_IMAGE_SIZE (sizeof(WORD))
#define SPGR_IMAGE_SIZE (sizeof(WORD))

/* Flags for use in the DP_PAT_LOAD_MSG structure */
#define INCR_LOAD   0x01        /* Set in header message to indicate incr load      */
#define NEW_RECS    0x02        /* Set in wcm message to indicate new addresses     *
                                 *  are required.  If this bit is set, it will be   *
                                 *  followed by a read of the addresses.            */
#define LOAD_END    0x04        /*  flag used when calling pmgr/init_load_msg()     * 
                                 *  to set the end flag.  Not used in flags to the  * 
                                 *  dp                                              */

/*
 *  Structure which defines the prefix for all pattern data sent to the DPC.
 *  When changing the structure, make sure to update the DP_PAT_LOAD_MSG_HDR_SIZE
 *  macro (if necessary).  This macro should be the size of the header
 *  information alone (without the data)
 * 
 *  The DP_PAT_LOAD_MSG_SIZE gives the complete size of a message given that blk_size 
 *  has been correctly filled in.  When using this macro it is often necessary to add 
 *  one byte so that word transfers of odd lengths work correctly.
 * 
 *  The DP_PAT_LOAD_MSG_WORD_SIZE returns the complete size of a message in 
 *  words.  Odd byte-sized messages are rounded up to the next whole word.
 */


typedef struct dp_pat_load_msg
    {            
    WORD            pattern_no ALIGN_WORD; /* the pattern number the data is associated with */
    WORD            flags ALIGN_WORD;      /* General purpose flag word used during pattern loading. */
    WORD            igen ALIGN_WORD;       /* igen number (1 or 2) */
    WORD            blk_size ALIGN_WORD;   /* size of data area in bytes */ 
    OLD_BOOL            end ALIGN_WORD;        /* true if this is the last block */
    WORD            data[1] ALIGN_WORD;    /* The data */
    }DP_PAT_LOAD_MSG;                      /* See IMPORTANT note below!! */


/* IMPORTANT                                    
   The last 3 members of DP_PAT_LOAD_MSG (that is, blk_size, end, and data) must not
   change in order or data type (size) without a corresponding change in smart sequence
   DPG_24BIT_MODE in file dp/s_seq.dir/dpg_write.asm.
*/

#define DP_PAT_LOAD_MSG_HDR_SIZE    (sizeof (DP_PAT_LOAD_MSG) - sizeof (WORD))
#define DP_PAT_LOAD_MSG_SIZE(data)  (DP_PAT_LOAD_MSG_HDR_SIZE + (data)->blk_size) 
#define DP_PAT_LOAD_MSG_WORD_SIZE(data)  ((DP_PAT_LOAD_MSG_HDR_SIZE + (data)->blk_size + 1) / sizeof (WORD))


typedef struct 
    {            
    WORD            blk_size ALIGN_WORD;   /* size of data area in bytes */ 
    OLD_BOOL            dummy ALIGN_WORD;      /* not used, spacer for sequencer */
    WORD            data[2] ALIGN_WORD;    /* The data */
    }DPM_SEQ_DATA;          



typedef struct
    {
    WORD        igen ALIGN_WORD;
    WORD        pattern_number ALIGN_WORD;
    WORD        flags ALIGN_WORD;
    LWORD       cpm_address ALIGN_WORD;
    LWORD       dpm_address ALIGN_WORD;
    } PATTERN_LOAD_DESCRIPTOR;


typedef struct hdr_list HDR_LIST;


typedef struct
    {
    HDR_LIST    *copy;                         /* List of ptrs to pins to copy format info   */
    BYTE        cols ALIGN_BYTE;               /* The number of data bits expected           */
    BYTE        pin_no ALIGN_BYTE;             /* The physical tester pin number             */
    BYTE        pin_track ALIGN_BYTE;          /* If a tracking pin, the pin # to track      */
    BYTE        const_fmt ALIGN_BYTE;          /* If a constant format, the index into format*/
    WORD        trk_fmt ALIGN_WORD;            /* Format of tracked pin (could be 2 chars)   */
    BYTE        trk_data ALIGN_BYTE;           /* Data from tracked pin (could be 2 bits)    */
    TEXT        pin_name[16] ALIGN_BYTE;
    } HDR;



struct hdr_list
    {
    HDR *pin ALIGN_WORD;
    HDR_LIST *next ALIGN_WORD;  
    };




 typedef struct pm_header
    {                                                                                 
    LWORD   header_size ALIGN_WORD;                     /* Header size including DSP56000 input 
                                                           and output block sizes per pin       */
/* Pattern Manager information ( Pattern Manager )                                              */

    WORD    igen ALIGN_WORD;                            /* Igen to load the pattern on          */
    WORD    flags ALIGN_WORD;                           /* Flag bits about overlay and specified
                                                               addresses at run-time            */
    LWORD   num_dual ALIGN_WORD;                        /* Number of dual data pins             */

/* General Pattern information (compiler )                                                      */
    LWORD   compiler_version ALIGN_WORD;                /* Version of compiler used             */
    WORD    size_pattern_name ALIGN_WORD;               /*.Number of characters in filename     */
    TEXT    pattern_name[MAX_TC_NAME_LEN+1] ALIGN_BYTE;    /* Name of the dp_pattern               */
    LWORD   pattern_number ALIGN_WORD;                  /* The pattern number of this pattern   */
    LWORD   num_pat_stmt ALIGN_WORD;                    /* number of stmt in pattern            */
    LWORD   num_pat_stmt_errs ALIGN_WORD;               /* number of pattern stmts in error     */

/* Pattern requirements (compiler):                                                             */

    LWORD   number_cpm_labels ALIGN_WORD;               /* Number of CPM labels                 */
    LWORD   number_dpm_labels ALIGN_WORD;               /* Number of DPM labels                 */
    LWORD   number_expression_terms ALIGN_WORD;         /* Number of expression terms           */

    LWORD   vms8_input_size[NO_DSP_PINS] ALIGN_WORD;    /*.LWORD length in bytes                */
    LWORD   vms8_output_size[NO_DSP_PINS] ALIGN_WORD;   /*.LWORD length in bytes                */
    LWORD   spgs_output_size[NO_SPG_PINS] ALIGN_WORD;   /*.LWORD length in bytes                */
    LWORD   spgr_output_size[NO_SPG_PINS] ALIGN_WORD;   /*.LWORD length in bytes                */

    LWORD   number_vms8_input_blocks[NO_DSP_PINS] ALIGN_WORD;  /* Number of VMS8 DSP56000 input blocks/pin  */
    LWORD   number_vms8_output_blocks[NO_DSP_PINS] ALIGN_WORD; /* Number of VMS8 DSP56000 output blocks     */
    LWORD   number_vms8_meas_blocks[NO_DSP_PINS] ALIGN_WORD;   /* Number of VMS8 DSP56000 measure blocks    */

    LWORD   vms20_input_size[NO_DSP_PINS] ALIGN_WORD;   /*.LWORD length in bytes                */
    LWORD   vms20_output_size[NO_DSP_PINS] ALIGN_WORD;  /*.LWORD length in bytes                */
    LWORD   number_vms20_input_blocks[NO_DSP_PINS] ALIGN_WORD;    /* Number of VMS20 DSP56000 input blocks/pin  */
    LWORD   number_vms20_output_blocks[NO_DSP_PINS] ALIGN_WORD;   /* Number of VMS20 DSP56000 output blocks
                                                                   VMS20 pins are first, followed by VMS20 pins */
    LWORD   size_of_dsp_image_file ALIGN_WORD;          /* Size of the DSP56000 image file      */

    LWORD   number_spgs_output_blocks[NO_SPG_PINS] ALIGN_WORD; /* Number of SPGS output blocks         */
    LWORD   number_spgr_output_blocks[NO_SPG_PINS] ALIGN_WORD; /* Number of SPGR output blocks         */

    LWORD   cpm_required ALIGN_WORD;                        /* Number of CPM addresses required        */
    LWORD   dpm_required ALIGN_WORD;                        /* Number of DPM addresses required        */
    LWORD   vms8_measure_required[NO_DSP_PINS] ALIGN_WORD;  /* Number of VMS8 measure addresses req    */
    LWORD   number_wcm_entries ALIGN_WORD;                  /* Number of normal WCM addresses required */
    LWORD   number_shd_wcm ALIGN_WORD;                      /* Number of paired WCM addresses required */

    WORD    data_pins[NO_DIG_PINS + 1] ALIGN_WORD;     /* List of data pins                    */
    WORD    wcm_pins[NO_DIG_PINS + 1] ALIGN_WORD;      /* List of wcm pins                     */
    WORD    vms8_pins[NO_DSP_PINS + 1] ALIGN_WORD;     /* List of vms8 pins                    */
    WORD    vms20_pins[NO_DSP_PINS + 1] ALIGN_WORD;    /* List of vms20 pins                   */
    WORD    number_ssd_drv ALIGN_WORD;                 /* Number of SSDP send pins             */
    WORD    number_ssd_cmp ALIGN_WORD;                 /* Number of SSDP recv pins             */
    WORD    number_ssd_rec ALIGN_WORD;                 /* Number of SSDP learn pins            */
    WORD    number_ssd_mstr ALIGN_WORD;                /* Number of SSDP master pins           */
    WORD    ssd_pins[NO_DIG_PINS + 3] ALIGN_WORD;      /* List of ssd pins  organized as       */
                                                       /* [DRV] [CMP] [MSTR]                   */
    WORD    spgr_pins[NO_SPG_PINS + 1] ALIGN_WORD;     /* List of spg recv pins                */
    WORD    spgs_pins[NO_SPG_PINS + 1] ALIGN_WORD;     /* List of spg send pins                */

    WORD    formatter_boards[NO_DIG_PINS/4 +2] ALIGN_WORD; /* List of formatter boards 4 pins on 
                                                          each one (first formatter is #0      */

/* Pattern Load addresses (Filled in by driver & by Pattern manager after recieving)*/
/* Information from the driver                                                      */

    LWORD   cpm_load_adr ALIGN_WORD;                   /* Address of CPM data and code         */
    LWORD   dpm_load_adr ALIGN_WORD;                   /* Address of DPM data and code         */
    LWORD   wcm_load_adr ALIGN_WORD;                   /* Address of WCM data                  */
    LWORD   dsp_load_adr[NO_DSP_PINS] ALIGN_WORD;      /* Address of dsp code image            */
    WORD    vms8_in_adr[NO_DSP_PINS] ALIGN_WORD;       /* Address of VMS8 input blocks         */
    WORD    vms20_in_adr[NO_DSP_PINS] ALIGN_WORD;      /* Address of VMS20 input blocks        */
    WORD    vms8_out_adr[NO_DSP_PINS] ALIGN_WORD;      /* Address of VMS8 output blocks        */
    WORD    vms20_out_adr[NO_DSP_PINS] ALIGN_WORD;     /* Address of VMS20 output blocks       */
    WORD    vms8_meas_adr[NO_DSP_PINS] ALIGN_WORD;     /* Address of VMS8 measure code         */
    WORD    spgs_out_adr[NO_SPG_PINS] ALIGN_WORD;      /* Address of VMS20 output blocks       */
    WORD    spgr_out_adr[NO_SPG_PINS] ALIGN_WORD;      /* Address of VMS20 output blocks       */

/* Pins specific information                                                                   */

    LWORD   static_state_size ALIGN_WORD;              /*.LWORD length in words                */
    WORD    static_a[NO_DIG_PINS] ALIGN_WORD;          /* Static A side pin set up             */
    WORD    static_b[NO_DIG_PINS] ALIGN_WORD;          /* Static B side pin set up             */

    WORD    ssd_rate ALIGN_WORD;                       /* Rate multiplier for ssdp             */
    WORD    number_ssd_record_blks ALIGN_WORD;         /* Name says it all.... total           */
    WORD    size_ssd_record_blks ALIGN_WORD;           /* Size in # cpm vectors [inc +2 offset]*/

    } PM_HEADER;               


/*  Immediately following the PM_HEADER are arrays of block sizes as follows:
 *
 *  VMS8 DSP56000 input block sizes
 *      Sizes for first pin in header
 *      Sizes for second pin in header
 *          ...
 *      Sizes for the last pin in header
 *  VMS20 DSP56000 input block sizes
 *      Sizes for the first pin in header
 *      Sizes for the second pin in header
 *          ...
 *      Sizes for the last pin in header
 *  VMS8 DSP56000 output block sizes
 *      Sizes for the first pin in header
 *      Sizes for the second pin in header
 *          ...
 *      Sizes for the last pin in header
 *  VMS20 DSP56000 output block sizes
 *      Sizes for the first pin in header
 *      Sizes for the second pin in header
 *          ...
 *      Sizes for the last pin in header
 *
 *  This extra information is counted in the header_size field.
 *  When the driver responds, the information should come back in this order. 
 *  following the NORMAL WCM, the PAIRED WCM and the VMS8 measure responses/ pin
 */    
                                                             
/* After the driver has accepted this header information, it enters a load pattern 
   state where it waits for certain cookies from the pattern manager.  The response
   to each of the cookies is structured below:
*/

/* This structure is sent as a response to the load pattern action packet */


typedef struct
    {                                   
    LWORD   response_size ALIGN_WORD;              /* Includes number of loaded patterns below */
    LWORD   status ALIGN_WORD;                     /* Were all of the required resources available? */

    WORD    cpm_load_adr ALIGN_WORD;           
    LWORD   dpm_load_adr ALIGN_WORD;

    WORD    number_of_patterns_unloaded ALIGN_WORD;
    LWORD   pattern_igen_number[1] ALIGN_WORD;         /* High order word is IGEN #, low
                                                           order word is pattern # */
    } PATTERN_HEADER_RESPONSE;       

                                
#define PATTERN_HEADER_RESPONSE_SIZE(n) (sizeof(PATTERN_HEADER_RESPONSE) + (n-1) * sizeof(LWORD))

/* This structure is sent in response to a cookie requesting the NORMAL WCM */


typedef struct normal_wcm_response
    {
    LWORD   response_size ALIGN_WORD;
    LWORD   status ALIGN_WORD;                 
    WORD    normal_wcm[1] ALIGN_WORD;      /* This is a list and the 0th element is the size of the list */
    } NORMAL_WCM_RESPONSE;


#define NORMAL_WCM_RESPONSE_SIZE(n) (sizeof(NORMAL_WCM_RESPONSE) + (n) * sizeof(WORD))
                                                                              
/* This structure is sent in response to a cookie requesting the SHARED WCM */


typedef struct shared_wcm_response
    {
    LWORD   response_size ALIGN_WORD;
    LWORD   status ALIGN_WORD;
    WORD    shared_wcm[1] ALIGN_WORD;      /* This is a list of WCM (0th element is the size ) */
    } SHARED_WCM_RESPONSE;


#define SHARED_WCM_RESPONSE_SIZE(n) (sizeof(SHARED_WCM_RESPONSE) + (n) * sizeof(WORD))

/*
 *  this structure is sent to allocate and free wca and shd wca addresses.
 *  When addresses are freed they follow this message in a word array of
 *  size 'num_entries'
 */


typedef struct
    {
    LCOUNT  num_entries ALIGN_WORD;    /* number of entries requested */
    OLD_BOOL    shd ALIGN_WORD;            /* YES if requesting shd, NO otherwise */
    } WCM_MM_MSG;


/*
 *  This structure is sent to free a block.  The cookie controls the type of block
 *  (input, output or measure) being freed
 */


typedef struct
    {
    WORD    size ALIGN_WORD;       /* size of block to free (bytes). For input blocks, this
                           is the size of the block itself only, not any
                           associated header information */
    INT     pin ALIGN_WORD;        /* vms pin number */
    WORD    addr ALIGN_WORD;       /* address of block to free */
    } FREE_BLK_MSG;


/*
 *  This structure is sent to allocate a block.  The cookie controls the type of
 *  block (input, output, or measure) to allocate.  The response is returned
 *  in ALLOC_BLK_RESP
 */


typedef struct
    {
    WORD    size ALIGN_WORD;       /* size of block to allocate (bytes). For input blocks, this
                                       is the size of the block itself only, not any
                                       associated header information */
    INT     pin ALIGN_WORD;        /* vms pin number */
    } ALLOC_BLK_MSG;



typedef struct
    {
    LWORD   status ALIGN_WORD;     /* returned status */
    WORD    addr ALIGN_WORD;       /* address of allocated block */
    } ALLOC_BLK_RESP;



/* This structure is sent in response to a cookie requesting the VMS8 measure locations */

/* This structure is in response to an action packet containing the amount of VMS8
measure memory used on this pin.  Will be send 1/VMs8 pin.
*/


typedef struct
    {
    LWORD   response_size ALIGN_WORD;
    LWORD   status ALIGN_WORD;
    WORD    measure_addresses[1] ALIGN_WORD;   /* This is a list of MEASURE (0th element is the size) */
    }   VMS8_MEASURE_RESPONSE;

                

#define VMS8_MEASURE_RESPONSE_SIZE(n) (sizeof(VMS8_MEASURE_RESPONSE) + (n) * sizeof(WORD))

/* This structure is sent in response to an action packet containing the pin type, pin number and
   a list of sizes for input blocks and is per pin.
*/                                                        


typedef struct
    {
    LWORD   response_size ALIGN_WORD;
    LWORD   status ALIGN_WORD;
    WORD    dsp56000_input_list[1] ALIGN_WORD; /* This is a list of DSP56000 input (0th element is the size) */
    }   DSP56000_INPUT_RESPONSE;


#define DSP56000_INPUT_RESPONSE_SIZE(n) (sizeof(DSP56000_INPUT_RESPONSE) + (n) * sizeof(WORD))

/*
    This structure is sent in response to an action packet containing the pin type, pin number and
    a list of sizes for the output blocks and is per pin.
*/


typedef struct
    {
    LWORD   response_size ALIGN_WORD;
    LWORD   status ALIGN_WORD;
    WORD    dsp56000_output_list[1] ALIGN_WORD;    /* this is a list of DSP56000 output (0th element is the size) */
    } DSP56000_OUTPUT_RESPONSE;


#define DSP56000_OUTPUT_RESPONSE_SIZE(n) (sizeof(DSP56000_OUTPUT_RESPONSE) + (n) * sizeof(WORD))
   

typedef struct
    {           
    WORD    address ALIGN_WORD;
    WORD    value ALIGN_WORD;
    } CPM_PATCH;   



typedef struct
    {
    WORD    ap_size ALIGN_WORD;
    WORD    fop ALIGN_WORD;              
    WORD    igen ALIGN_WORD;
    WORD    number_of_patches ALIGN_WORD;
    CPM_PATCH   patches[1] ALIGN_WORD;
    } CPM_PATCH_REQUEST;


#define SIZEOF_CPM_PATCH_REQUEST(n) (sizeof(CPM_PATCH_REQUEST) + (n-1) * sizeof(CPM_PATCH))

/* SPR 11155 - CPM_PATCH_MAX used to be 512, but that overran the space that
   the dp had allocated for action packets (1k).  200 updates should fit nicely
   within 1024 bytes. */
#define CPM_PATCH_MAX   200


typedef struct
    {           
    WORD    state ALIGN_WORD;                   /* dummy for now */
    } DP_PAT_DEF_STATE;


typedef struct dp_pat_header DP_PAT_HEADER;


struct dp_pat_header
    {                                                                                 
    /* General Pattern information (compiler )                                      */
    LWORD   compiler_version ALIGN_WORD;                   /* Version of compiler used         */
    LWORD   pattern_number ALIGN_WORD;                     /* The pattern id number            */
    TEXT    pattern_name[MAX_TC_NAME_LEN+1] ALIGN_BYTE;       /* Name of the dp_pattern           */
    WORD    flags ALIGN_WORD;                              /* Flags for overlay and specified  */
                                                /* addresses at run-time            */
    LWORD   num_dual ALIGN_WORD;                           /* Number of dual data pins         */

    /* Formatter Pattern Default setups                                             */
    DP_PAT_DEF_STATE    static_a[NO_DIG_PINS] ALIGN_WORD;  /* Static A side pin set up         */
    DP_PAT_DEF_STATE    static_b[NO_DIG_PINS] ALIGN_WORD;  /* Static B side pin set up         */

    /* Data size information                                                        */
    WORD    cpm_required ALIGN_WORD;                       /* No of CPM addresses required     */
    LWORD   dpm_required ALIGN_WORD;                       /* No of DPM addresses required     */
    WORD    norm_wcm_required ALIGN_WORD;                  /* No of normal WCM addr required   */
    WORD    shrd_wcm_required ALIGN_WORD;                  /* No of shared WCM addr required   */
    WORD    vms8_measure_required[NO_DSP_PINS] ALIGN_WORD; /* No of VMS8 measure addresses req */
    LWORD   size_of_dsp_image_file ALIGN_WORD;             /* Size of the DSP56000 image file  */
    WORD    number_ssd_drv ALIGN_WORD;                     /* Number of SSDP send pins         */
    WORD    number_ssd_cmp ALIGN_WORD;                     /* Number of SSDP recv pins         */
    WORD    number_ssd_rec ALIGN_WORD;                     /* Number of SSDP learn pins        */
    WORD    number_ssd_mstr ALIGN_WORD;                    /* Number of SSDP master pins       */
    WORD    ssd_rate ALIGN_WORD;                           /* Rate multiplier for ssdp         */
    WORD    number_ssd_record_blks ALIGN_WORD;             /* Name says it all.... total           */
    WORD    size_ssd_record_blks ALIGN_WORD;               /* Size in # cpm vectors [inc +2 offset]*/

    /* Pattern pin list/sets:                                                       */
    WORD    data_pins[NO_DIG_PINS + 1] ALIGN_WORD;         /* List of data pins                */
    WORD    wcm_pins[NO_DIG_PINS + 1] ALIGN_WORD;          /* List of wcm pins                 */
    WORD    vms8_pins[NO_DSP_PINS + 1] ALIGN_WORD;         /* List of vms8 pins                */
    WORD    vms20_pins[NO_DSP_PINS + 1] ALIGN_WORD;        /* List of vms20 pins               */
    WORD    formatter_boards[NO_DIG_PINS/4 +2] ALIGN_WORD; /* List of 1st chan on fmt board(ACM)*/
    WORD    send_pins[NO_SEND_PINS + 1] ALIGN_WORD;        /* List of send pins                */ 
    WORD    recv_pins[NO_RECV_PINS + 1] ALIGN_WORD;        /* List of recv pins                */ 
    WORD    ssd_pins[NO_DIG_PINS + 3] ALIGN_WORD;          /* List of ssd pins  organized as   */
                                                /* [DRV] [CMP] [MSTR]               */

    /* Number of vms blocks to be allocated (likely to change)                      */
    WORD    number_vms8_input_blocks[NO_DSP_PINS] ALIGN_WORD; 
    WORD    number_vms8_output_blocks[NO_DSP_PINS] ALIGN_WORD;       
    WORD    number_vms20_input_blocks[NO_DSP_PINS] ALIGN_WORD; 
    WORD    number_vms20_output_blocks[NO_DSP_PINS] ALIGN_WORD;       

    /* Filled in by driver                                                          */
    WORD    loaded_on_ipg ALIGN_WORD;                       /* Tracks which ipgs pattern is... */
                                                            /* ...loaded on.                   */
    WORD    loading_on_ipg ALIGN_WORD;
    LWORD   dpm_fmtdt_reqd ALIGN_WORD;                      /* Count of formatter dpm data...  */
                                                            /* ...required.                    */
    WORD    cpm_ld_adr[MAX_IGENS + 1] ALIGN_WORD;
    LWORD   dpm_ld_adr[MAX_IGENS + 1] ALIGN_WORD;           /* Address of dpag ucode           */
    LWORD   dpm_fmtld_adr[MAX_IGENS + 1] ALIGN_WORD;        /* Address of formatter dpm data   */
    WORD    wcm_norm_ld_adr[MAX_IGENS + 1] ALIGN_WORD;
    WORD    wcm_shrd_ld_adr[MAX_IGENS + 1] ALIGN_WORD;
    FLOAT   v8_t0_rate[NO_DSP_PINS] ALIGN_WORD;             /* t0_rates for this pattern's pattern cal factors */
    WORD    v8_t0_filter[NO_DSP_PINS] ALIGN_WORD;           /* t0_filters for this pattern's pattern cal factors */
    DP_PAT_HEADER   *prev ALIGN_WORD;                       /* preveious header in list*/
    DP_PAT_HEADER   *next ALIGN_WORD;                       /* pointer to next header in the linked*/
                                                            /* list*/
    };               



typedef struct
    {           
    WORD    data_address ALIGN_WORD;
    WORD    bit_position ALIGN_WORD;
    WORD    data_minus_1 ALIGN_WORD;
    } DPM_SETUP_INFO;   



typedef struct
    {           
    LWORD    address ALIGN_WORD;
    WORD     data[1] ALIGN_WORD;
    } DP_INCR_PAT_DATA;


#ifdef _LTX_CXX
    }
#endif

#endif /* DP_PATTERN_H  */

