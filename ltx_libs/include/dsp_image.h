/*
 *    DSP_IMAGE.H     - Contains the structure definitions for DSP56000 load file
 *                      format for communication with the driver
 *
 *
 *
 *
 *   Revision History:
 *       07/22/94    dano    Changed ALIGN_WORD to ALIGN_BYTE for 8-bit types.
 *       03/29/94    alski  Added ALIGN_WORD to structs.
 *       05/10/93    JEC    fixed definition of IMAGE_BLOCK_HEADER_SIZE 
 *       05/04/93    JEC    Added IMAGE_BLOCK_PARAM_SIZE 
 *       11/17/91   SKIP    ANSI TASK FORCE
 *       03/15/89    JTM     Created a file for defining DSP56000 load image structures
 *
 */
#ifndef DSP_IMAGE_H 
#define DSP_IMAGE_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#define DSP56000_X_SPACE    1
#define DSP56000_Y_SPACE    2
#define DSP56000_L_SPACE    3
#define DSP56000_P_SPACE    4
                                 
#define DSP56000_MAP_NONE       1
#define DSP56000_MAP_INTERNAL   2
#define DSP56000_MAP_EXTERNAL   3
#define DSP56000_MAP_BOOTSTRAP  4



typedef struct
    {
    WORD    memory_space ALIGN_WORD;   /* Memory Space of this record */
    WORD    mapping ALIGN_WORD;        /* DSP5600 mapping */
    WORD    address ALIGN_WORD;        /* Address in memory of this record */
    LWORD   length ALIGN_WORD;         /* Length in Bytes of this record */
    WORD    length_24 ALIGN_WORD;      /* In 24 Bit words */
    TEXT    data_block[2] ALIGN_BYTE;  /* data block */
    }  IMAGE_BLOCK_HEADER;



/* NOTE: length_24 element must remain immediately before data_block element 
         because of sequencer code dependancy.
*/

#define IMAGE_BLOCK_HEADER_SIZE (sizeof(IMAGE_BLOCK_HEADER)-2)                               
#define IMAGE_BLOCK_PARAM_SIZE (sizeof(IMAGE_BLOCK_HEADER) - (sizeof(TEXT)*2) -sizeof(WORD))

/* 
    Assume that the worst case completely fills all three memories:
        64 Kwords/memory space * 1024 words/Kword * 3 memory spaces * 3 bytes / word =
            589824 bytes
*/

#define MAX_IMAGE_SIZE (64*1024*3*3)

                                                             
#ifdef _LTX_CXX
    }
#endif

#endif /* DSP_IMAGE_H  */

