/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
/*
 *  dp_image.h - function prototype for file ../ltx2/dp_image.cxx
 */
/*  Revision History: 
 *      03-16-95    Ken     Added flags for local image file & no label print
 *      93-29-94    alski   Added ALIGN_WORD to structs.
 *      10-15-93    Ken     Removed unnecessary prototypes
 *      04-07-93    Ken     Moved some constants and structs from dp_mseg.h, began 
 *                           documenting image structure, and removed the prototyping
 *                           of certain obsolete routines in dp_image.cxx
 *      02/28/91    EYM     - Created
 */
/*---------------------------------------------------------------------------------------

        Documentation of image file format....


        +-------------------------------------------------------+-------------------+
        |   Copy of PM_HEADER from pat_info for the pattern     | sizeof (PM_HEADER)|
    +---+-------------------------------------------------------+-------------------+
    |   |   PAT_BUFF::write_wcm_image() [dp_image.cxx]          |                   |
    |   |.......................................................|...................|
    |   |   data length in BYTES of 1 vector data               | sizeof (WORD)     |
    |   +-------------------------------------------------------+-------------------+
  WCM   |         A Side data                                   | #entries *        |
   DATA |   Number_wcm_entries  sets of WORD adr + #pins data   | WORD + data_length|
    |   +-------------------------------------------------------+-------------------+
    |   |         B Side data                                   | #entries *        |
    |   |   Number_wcm_entries  sets of WORD adr + #pins data   | WORD + data_length|
    |   +-------------------------------------------------------+-------------------+
    |   |                 Size = Total # wcm entries * ( sizeof(WORD +              |
    |   | A C M  Data                  # formatters * sizeof(WORD))                 |
    |---+-------------------------------------------------------+-------------------+
        |   IF MUXED IMAGE THEN AREA ABOVE LABELED WCM DATA     | <<<<<<<<<<<<<<<<< |
        |        IS REPEATED HERE FOR OTHER HEAD                | <<<<<<<<<<<<<<<<< |
        +-------------------------------------------------------+-------------------+
        |                 Size =  REC_HEADER + DATA_HEADER +                        |
        | C P M  Data A                    (num_vect * data_size * sizeof WORD)     |
        | PAT_BUFF::write_cpm_data()   [object_file.cxx]   Same method as pat_obj   |
        +-------------------------------------------------------+-------------------+
        |                 Size =  REC_HEADER + DATA_HEADER +                        |
        | C P M  Data B                    (num_vect * data_size * sizeof WORD)     |
        | PAT_BUFF::write_cpm_data()   [object_file.cxx]   Same Method as pat_obj   |
        +-------------------------------------------------------+-------------------+
        |                 Size =  REC_HEADER + DATA_HEADER +                        |
        | D P M  Data A                    (num_vect * data_size * sizeof WORD)     |
        | PAT_BUFF::write_dpm_data()   [object_file.cxx]   Same Method as pat_obj   |
        +-------------------------------------------------------+-------------------+
        |                 Size =  REC_HEADER + DATA_HEADER +                        |
        | D P M  Data B                    (num_vect * data_size * sizeof WORD)     |
        | PAT_BUFF::write_dpm_data()   [object_file.cxx]   Same Method as pat_obj   |
     +--+-------------------------------------------------------+-------------------+
     |  |                                                       |                   |
   CPM  | C P M   Microcode                                     |                   |
  UCODE | PAT_BUFF::write_cpm_mcode_image() [object_file.cxx]   |                   |
     +--+-------------------------------------------------------+-------------------+
        |   IF MUXED IMAGE THEN AREA ABOVE LABELED CPM UCODE    | <<<<<<<<<<<<<<<<< |
        |        IS REPEATED HERE FOR OTHER HEAD                | <<<<<<<<<<<<<<<<< |
     +--+-------------------------------------------------------+-------------------+
     |  |                                                       |                   |
   DPM  | D P M   Microcode                                     |                   |
  UCODE | PAT_BUFF::write_dpm_mcode_image() [object_file.cxx]   |                   |
     +--+-------------------------------------------------------+-------------------+
        |   IF MUXED IMAGE THEN AREA ABOVE LABELED DPM UCODE    | <<<<<<<<<<<<<<<<< |
        |        IS REPEATED HERE FOR OTHER HEAD                | <<<<<<<<<<<<<<<<< |
        +-------------------------------------------------------+-------------------+
        | S P G    S E N D   Microcode                          |                   |
        | PAT_BUFF::write_dsp_mcode()                           |                   |
        +-------------------------------------------------------+-------------------+
        | S P G    R E C V   Microcode                          |                   |
        | PAT_BUFF::write_dsp_mcode()                           |                   |
        +-------------------------------------------------------+-------------------+
        | VMS8 Input Blocks                                     |                   |
        | PAT_BUFF::write_vms_blk_image()                       |                   |
        +-------------------------------------------------------+-------------------+
        | VMS8 Measure Blocks                                   |                   |
        | PAT_BUFF::write_vms_mblk_image()                      |                   |
        +-------------------------------------------------------+-------------------+
        | VMS20 Input Blocks                                    |                   |
        | PAT_BUFF::write_vms_blk_image()                       |                   |
        +-------------------------------------------------------+-------------------+
        |                                                       |                   |
        |                                                       |                   |
        +-------------------------------------------------------+-------------------+
        |                                                       |
        +-------------------------------------------------------+
        |                                                       |
        +-------------------------------------------------------+
        |                                                       |







*/



#ifndef DP_IMAGE_H 
#define DP_IMAGE_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

/***************************************************************************************/
/*                    Typedef for argument passing struct in make image                */
/***************************************************************************************/


typedef struct
    {   
    TEXT    *pat_name ALIGN_WORD;                          /*Name of pattern                      */
    TEXT    *pat_arg_name ALIGN_WORD;                      /*Name of pattern used as modifier     */
    LWORD   cpm_load_adr ALIGN_WORD;                       /*Address of CPM data and code         */
    LWORD   dpm_load_adr ALIGN_WORD;                       /*Address of DPM data and code         */
    LWORD   wcm_load_adr ALIGN_WORD;                       /*Address of WCM data                  */
    LWORD   dsp_load_adr[NO_DSP_PINS] ALIGN_WORD;          /*Address of dsp code image            */
    WORD    vms8_in_adr[NO_DSP_PINS] ALIGN_WORD;           /*Address of VMS8 input blocks         */
    WORD    vms20_in_adr[NO_DSP_PINS] ALIGN_WORD;          /*Address of VMS20 input blocks        */
    WORD    vms8_out_adr[NO_DSP_PINS] ALIGN_WORD;          /*Address of VMS8 output blocks        */
    WORD    vms20_out_adr[NO_DSP_PINS] ALIGN_WORD;         /*Address of VMS20 output blocks       */
    WORD    vms8_meas_adr[NO_DSP_PINS] ALIGN_WORD;         /*Address of VMS8 measure code         */
    WORD    flags ALIGN_WORD;                              /*General Purpose Flag word            */
    WORD    lbl_flags ALIGN_WORD;                          /*Governs the image creation           */
    } PAT_IMAGE_ARGS;



/* Definition of bit fields used in 'flags' word  */

#define MK_IMAGE_AF   0x0001          /* Use pat_arg as -after image       */
#define MK_IMAGE_AT   0x0002          /* Use pat_arg as -at image          */
#define MK_IMAGE_FD   0x0004          /* Provide a full dump of adr's      */
#define MK_IMAGE_L    0x0008          /* Provide a list of exported labels */
#define MK_IMAGE_LA   0x0010          /* Provide a list of exported labels */
#define MK_IMAGE_LF   0x0020          /* Provide a file of exported labels */
#define MK_IMAGE_MUX  0x0040          /* Provide a muxed image             */
#define MK_IMAGE_NPR  0x0080          /* Don't print constant values       */
#define MK_IMAGE_LCL  0x0100          /* Create image file in local dir.   */

#define MK_IMAGE_MSK  0x01FC          /* Provide a file of exported labels */

/* Definition of Offsets for use in creating muxed images */

#define MKI_CPM_MUX_OFF 0x8000      /* Half of the CPM Memory            */
#define MKI_DPM_MUX_OFF 0x80000     /* Half of the DPM Memory            */
#define MKI_WCA_MUX_OFF 0x800       /* Half of the WCM Memory            */

#define START_VMS20_INPUT_BLOCKS    0x4000   /* Program memory           */
#define START_VMS20_OUTPUT_BLOCKS   0x2000   /* X memory ( Compare )     */
#define START_VMS8_INPUT_BLOCKS     0x4000
#define START_VMS8_OUTPUT_BLOCKS    0x2000

#define MAX_VMS20_INPUT_BLOCKS      0xFFFF   /* Program memory */
#define MAX_VMS20_OUTPUT_BLOCKS     0x3FFF   /* X memory ( Compare ) */
#define MAX_VMS8_INPUT_BLOCKS       0xFFFF
#define MAX_VMS8_OUTPUT_BLOCKS      0x3FFF

#define MKI_VMSI_MEM_SZ   0x10000    /* Size of the DSP input block Memory*/
#define MKI_VMS8I_MUX_OFF  0x6000    /* Half of the VMS8 Output Block     */
#define MKI_VMS8O_MUX_OFF  0x7000    /* Half of the VMS8 Output Block     */
#define MKI_VMS8M_MUX_OFF  0x4000    /* Half of the VMS8 Meas Block       */
#define MKI_VMS20I_MUX_OFF 0x6000    /* Half of the VMS20 Input Block     */
#define MKI_VMS20O_MUX_OFF 0x7000    /* Half of the VMS20 Output Block    */

    /* Flags also use pattern header flags listed below that are defined in dp_pattern.h 
     *
     *   #define PMGR_LOAD_DPM_A    BIT4       * Load Dpm data in Mem A    *
     *   #define PMGR_LOAD_DPM_B    BIT5       * Load Dpm data in Mem B    *
     *
     *   #define PMGR_TWO_BIT_DATA  BIT6       * If true pattern is in two bit mode *
     *                                                                                      
     *   #define PMGR_LOAD_CPM_A    BIT7       * Load Cpm data in Mem A    *          
     *   #define PMGR_LOAD_CPM_B    BIT8       * Load Cpm data in Mem B    *          
     *
     */

/*
 *  Flag definitions for dumping pattern images  
 */

#define DP_HDR      0x0001      /* The header onl          -h   */
#define DP_DATA_CD  0x0002      /* DPM Code                -dc  */
#define DP_DATA     0x0004      /* DPM DATA & Code         -d   */
#define DP_CTRL_CD  0x0008      /* CPM Code                -cc  */
#define DP_CTRL     0x0010      /* CPM DATA & Code         -c   */
#define DP_WCM      0x0020      /* WCM DATA & Code         -w   */
#define DP_WTL      0x0040      /* Wave Teach/Learn        -wt  */
#define DP_CPR      0x0080      /* CPM Relocation Data     -cpr */
#define DP_DSP_CD   0x0100      /* DSP Microcode           -dsp */
#define DP_EXT      0x0200      /* Import/Export           -ext */
#define DP_SPGS     0x0400      /* SPG Send                -spgs*/
#define DP_SPGR     0x0800      /* SPG Recv                -spgr*/
#define DP_V8       0x1000      /* VMS8                    -vms8*/
#define DP_V20      0x2000      /* VMS20                  -vms20*/
#define DP_ALL      0x3EFF      /* Everything    [Default]  -all*/
#define DP_MUX      0x4000      /* Dump a muxed image           */



/*
 *  prototype only in ANSI C and C++
 */                                 

#ifdef _LTX_PROTOTYPES

extern   VOID      create_image(PAT_IMAGE_ARGS  *args);
extern   VOID      dump_image (TEXT *fname, LWORD flag);

#else

extern   VOID      create_image();
extern   VOID      dump_image ();

#endif 

#ifdef  _LTX_CXX
    }
#endif


#endif /* DP_IMAGE_H  */
