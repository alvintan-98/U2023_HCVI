//******************************************************************************
//
//  File : l3tag_scram_PN_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   10/19/03	HaiT	Created Original
//
//******************************************************************************



//Standard C library Includes
#include <stdio.h>
#include <strings.h>
#include <sys/time.h>
#include <stdlib.h>

//pre-processor directives
#define PASS 1
#define FAIL 0
#define DEBUG 0
#define BUFSIZE 256

enum boolean {
 FALSE = 0,
 TRUE = 1
};



/*  ***************************************************************************  */
/*  ******************** L3TAG             ************************************  */
/*  ***************************************************************************  */
/*

   CR Space                         C12  C11  C10  C9   C8   C7   C6  C5  C4  C3  C2  C1  C0
   XYD Space                        DA4  DA3  DA2  DA1  DA0  X15  X14 X13 X12 X11 Y2  Y1  Y0
		                                                                  A5  A4  A3  
	
   CR Space                                   R10  R9   R8   R7   R6  R5  R4  R3  R2  R1  R0
   XYD Space         X15  X14  X13  X12  X11  X10  X9   X8   X7   X6  X5  X4  X3  X2  X1  X0
 		     A18  A17  A0   A2   A1   A16  A14  A13  A15  A12 A11 A10 A9  A8  A7  A6    
*/
static boolean ti_l3tag_topo_scram (int xval, int yval, int dval, int &rval, int &cval)
{
    int bit15,bit14,bit13,bit12,bit11,bit10,bit9,bit8 ;
    int way,way_offset,bank ;
    int sub_array ;
    int lft_rght ;
    int temp_row ;

            
    /* for DEBUG */
    if (DEBUG) printf ("\nti_l3tag_topo_scram: x=%d, y=%d, d=%d ",xval,yval,dval);

    xval &= 0xFFFF;                                            /*  Clear all un-used bits for row     */
    yval &= 0x07;                                              /*  Clear all un-used bits for column  */
    dval &= 0x3F;                                              /*  Clear all un-used bits for data    */

    bit15 = ((xval & 0x8000)>>14) ;
    bit14 = ((xval & 0x4000)>>14) ;
    way = (bit15 | bit14) ;
    if (DEBUG) printf ("\nti_l3tag_topo_scram: way =%d ",way);

    bit13 = ((xval & 0x2000)>>11) ;
    bit12 = ((xval & 0x1000)>>11) ;
    bit11 = ((xval & 0x0800)>>11) ;
    bank = (bit13 | bit12 | bit11) ;
    if (DEBUG) printf ("\nti_l3tag_topo_scram: bank =%d ",bank);

    bit10 = ((xval & 0x0400)>>8) ;
    bit9  = ((xval & 0x0200)>>8) ;
    bit8  = ((xval & 0x0100)>>8) ;
    sub_array = (bit10 | bit9 | bit8) ;
    if (DEBUG) printf ("\nti_l3tag_topo_scram: sub_array =%d ",sub_array);

    lft_rght = ((xval & 0x0080)>>7) ;
    if (DEBUG) printf ("\nti_l3tag_topo_scram: left_Right =%d ",lft_rght);
 
    temp_row = (xval & 0x007F) ;    /* find which row (0-127) within subarray */
    if (DEBUG) printf ("\nti_l3tag_topo_scram: temp_row =%d ",temp_row);


    if (way == 0 || way == 2) {
         if (bank == 0 || bank == 2 || bank == 4 || bank == 6) {
               //
               //                                                                     +---- Invert 0-127 to 127-0
	       //                                                                     :
               //                                                                     :         +------ subarray offset 0-7
               //                                                                     :         :        
               //                                                                     :         :        +------- bank offset 0-7
               //                                                                     :         :        :
               //                                                                     :         :        :
               //                                                                     :         :        :         +----- way offset 0-3
               //                                                                     :         :        :         :
               //                                                                     v         v        v         v                        
               if (sub_array == 3 || sub_array == 7)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x000) + (0x000) + (0x000) ;                 /*  0      0     0  = 0    total offset  */
               if (sub_array == 2 || sub_array == 6)  rval = (((temp_row & 0x07F)        ) + 0x080) + (0x000) + (0x000) ;                 /*  128    0     0  = 128                */
               if (sub_array == 1 || sub_array == 5)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x100) + (0x000) + (0x000) ;                 /*  256    0     0  = 256                */
               if (sub_array == 0 || sub_array == 4)  rval = (((temp_row & 0x07F)        ) + 0x180) + (0x000) + (0x000) ;                 /*  384    0     0  = 384                */ 	 
         }
       
         if (bank == 1 || bank == 3 || bank == 5 || bank == 7) {
               //
               //                                                                     +---- Invert 0-127 to 127-0
	       //                                                                     :
               //                                                                     :         +------ subarray offset 0-7
               //                                                                     :         :        
               //                                                                     :         :        +------- bank offset 0-7
               //                                                                     :         :        :
               //                                                                     :         :        :
               //                                                                     :         :        :         +----- way offset 0-3
               //                                                                     :         :        :         :
               //                                                                     v         v        v         v                        
               if (sub_array == 0 || sub_array == 4)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x000) + (0x200) + (0x000) ;                 /*  0      512   0  = 512  total offset  */ 	 
               if (sub_array == 1 || sub_array == 5)  rval = (((temp_row & 0x07F)        ) + 0x080) + (0x200) + (0x000) ;                 /*  128    512   0  = 640                */
               if (sub_array == 2 || sub_array == 6)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x100) + (0x200) + (0x000) ;                 /*  256    512   0  = 768                */
               if (sub_array == 3 || sub_array == 7)  rval = (((temp_row & 0x07F)        ) + 0x180) + (0x200) + (0x000) ;                 /*  384    512   0  = 896                */
         }
    }
   
    if (way == 1 || way == 3) {
         if (bank == 1 || bank == 3 || bank == 5 || bank == 7) {
               //
               //                                                                     +---- Invert 0-127 to 127-0
	       //                                                                     :
               //                                                                     :         +------ subarray offset 0-7
               //                                                                     :         :        
               //                                                                     :         :        +------- bank offset 0-7
               //                                                                     :         :        :
               //                                                                     :         :        :
               //                                                                     :         :        :         +----- way offset 0-3
               //                                                                     :         :        :         :
               //                                                                     v         v        v         v                        
               if (sub_array == 3 || sub_array == 7)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x000) + (0x000) + (0x400) ;                 /*  0      0  1024  = 1024 total offset  */
               if (sub_array == 2 || sub_array == 6)  rval = (((temp_row & 0x07F)        ) + 0x080) + (0x000) + (0x400) ;                 /*  128    0  1024  = 1152               */
               if (sub_array == 1 || sub_array == 5)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x100) + (0x000) + (0x400) ;                 /*  256    0  1024  = 1280               */
               if (sub_array == 0 || sub_array == 4)  rval = (((temp_row & 0x07F)        ) + 0x180) + (0x000) + (0x400) ;                 /*  384    0  1024  = 1408               */ 	 
         }
       
         if (bank == 0 || bank == 2 || bank == 4 || bank == 6) {
               //
               //                                                                     +---- Invert 0-127 to 127-0
	       //                                                                     :
               //                                                                     :         +------ subarray offset 0-7
               //                                                                     :         :        
               //                                                                     :         :        +------- bank offset 0-7
               //                                                                     :         :        :
               //                                                                     :         :        :
               //                                                                     :         :        :         +----- way offset 0-3
               //                                                                     :         :        :         :
               //                                                                     v         v        v         v                        
               if (sub_array == 0 || sub_array == 4)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x000) + (0x200) + (0x400) ;                 /*  0      512 1024  = 1536 total offset  */ 	 
               if (sub_array == 1 || sub_array == 5)  rval = (((temp_row & 0x07F)        ) + 0x080) + (0x200) + (0x400) ;                 /*  128    512 1024  = 1664               */
               if (sub_array == 2 || sub_array == 6)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x100) + (0x200) + (0x400) ;                 /*  256    512 1024  = 1792               */
               if (sub_array == 3 || sub_array == 7)  rval = (((temp_row & 0x07F)        ) + 0x180) + (0x200) + (0x400) ;                 /*  384    512 1024  = 1920               */
         }
    }
    
    if (DEBUG) printf ("\nti_l3tag_topo_scram: rval=%d ",rval);


    if (way == 0 || way == 1)   way_offset = 0x000 ;
    if (way == 2 || way == 3)   way_offset = 0xD00 ;   /* #D00 = 3328 */

    if (DEBUG) printf ("\nti_l3tag_topo_scram: way_offset =%d ",way_offset);

    //$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
 
    if (way == 0 || way == 1) {
    
        if (bank == 0 || bank == 1) { 
	
            if (sub_array >= 0 && sub_array <= 3) { 
	
                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 8 way0 OR 11 way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 6 way0 OR 9  way1 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 2  */

                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 6 way0 OR 9  way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 8 way0 OR 11 way1 */
		}

            } /* SUB_ARRAY 0-3 */
 		
            if (sub_array >= 4 && sub_array <= 7) { 

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 8 way0 OR 11 way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 6 way0 OR 9  way1 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 2  */

                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 6 way0 OR 9  way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 8 way0 OR 11 way1 */
		}
 		
            } /* SUB_ARRAY 4-7 */
	    
	    
 	} /* BANK 0-1 */
       
        //*********************************************************************************************************************************************************

        if (bank == 2 || bank == 3) { 
	
            if (sub_array >= 0 && sub_array <= 3) { 
	
                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 8 way0 OR 11 way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 6 way0 OR 9  way1 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 2  */

                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 6 way0 OR 9  way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 8 way0 OR 11 way1 */
		}

            } /* SUB_ARRAY 0-3 */
 		
            if (sub_array >= 4 && sub_array <= 7) { 

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 8 way0 OR 11 way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 6 way0 OR 9  way1 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 2  */

                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 6 way0 OR 9  way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 8 way0 OR 11 way1 */
		}
 		
            } /* SUB_ARRAY 4-7 */
	    
	    
 	} /* BANK 2-3 */

        //*********************************************************************************************************************************************************

        if (bank == 4 || bank == 5) { 
	
            if (sub_array >= 0 && sub_array <= 3) { 
	
                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 8 way0 OR 11 way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 6 way0 OR 9  way1 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 2  */

                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 6 way0 OR 9  way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 8 way0 OR 11 way1 */
		}

            } /* SUB_ARRAY 0-3 */
 		
            if (sub_array >= 4 && sub_array <= 7) { 

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 8 way0 OR 11 way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 6 way0 OR 9  way1 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 2  */

                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 6 way0 OR 9  way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 8 way0 OR 11 way1 */
		}
 		
            } /* SUB_ARRAY 4-7 */
	    
	    
 	} /* BANK 4-5 */

        //*********************************************************************************************************************************************************

        if (bank == 6 || bank == 7) { 
	
            if (sub_array >= 0 && sub_array <= 3) { 
	
                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 8 way0 OR 11 way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 6 way0 OR 9  way1 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 2  */

                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 6 way0 OR 9  way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 8 way0 OR 11 way1 */
		}

            } /* SUB_ARRAY 0-3 */
 		
            if (sub_array >= 4 && sub_array <= 7) { 

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 8 way0 OR 11 way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 6 way0 OR 9  way1 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 2  */

                       if (dval == 6 || dval == 9 )   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 6 way0 OR 9  way1 */
                       if (dval == 7 || dval == 10)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 7 way0 OR 10 way1 */
                       if (dval == 8 || dval == 11)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 8 way0 OR 11 way1 */
		}
 		
            } /* SUB_ARRAY 4-7 */
	    
	    
 	} /* BANK 6-7 */

        //*********************************************************************************************************************************************************	

    }   /* WAY 0-1 */

    //$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

    if (way == 2 || way == 3) {
    
        if (bank == 6 || bank == 7) { 
	
            if (sub_array >= 4 && sub_array <= 7) { 
	
                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 14 way2 OR 5  way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 13 way2 OR 4  way3 */
                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 12 way2 OR 3  way3 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x9C0 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 2  */

                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 12 way2 OR 3 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x000 + 0x9C0 + way_offset)     ; /* 14 way2 OR 5 way3 */
		}

            } /* SUB_ARRAY 4-7 */
 		
            if (sub_array >= 0 && sub_array <= 3) { 

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 14 way2 OR 5 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 12 way2 OR 3 way3 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x9C0 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 2  */

                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 12 way2 OR 3 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x9C0 + way_offset)     ; /* 14 way2 OR 5 way3 */
		}
 		
            } /* SUB_ARRAY 0-3 */
	    
	    
 	} /* BANK 6-7 */
       
        //*********************************************************************************************************************************************************

        if (bank == 4 || bank == 5) { 
	
            if (sub_array >= 4 && sub_array <= 7) { 
	
                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x680 + way_offset)     ; /*14 way2 OR 5 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x680 + way_offset)     ; /*13 way2 OR 4 way3 */
                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x680 + way_offset)     ; /*12 way2 OR 3 way3 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x680 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 2  */

                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 12 way2 OR 3 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x000 + 0x680 + way_offset)     ; /* 14 way2 OR 5 way3 */
		}

            } /* SUB_ARRAY 4-7 */
 		
            if (sub_array >= 0 && sub_array <= 3) { 

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 14 way2 OR 5 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 12 way2 OR 3 way3 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x680 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 2  */

                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 12 way2 OR 3 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x680 + way_offset)     ; /* 14 way2 OR 5 way3 */
		}
 		
            } /* SUB_ARRAY 0-3 */
	    
	    
 	} /* BANK 4-5 */

        //*********************************************************************************************************************************************************

        if (bank == 2 || bank == 3) { 
	
            if (sub_array >= 4 && sub_array <= 7) { 
	
                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 14 way2 OR 5 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 12 way2 OR 3 way3 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x340 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 2  */

                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 12 way2 OR 3 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x000 + 0x340 + way_offset)     ; /* 14 way2 OR 5 way3 */
		}

            } /* SUB_ARRAY 4-7 */
 		
            if (sub_array >= 0 && sub_array <= 3) { 

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 14 way2 OR 5 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 12 way2 OR 3 way3 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x340 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 2  */

                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 12 way2 OR 3 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x340 + way_offset)     ; /* 14 way2 OR 5 way3 */
		}
 		
            } /* SUB_ARRAY 0-3 */
	    
	    
 	} /* BANK 2-3 */

        //*********************************************************************************************************************************************************

        if (bank == 0 || bank == 1) { 
	
            if (sub_array >= 4 && sub_array <= 7) { 
	
                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 14 way2 OR 5 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 12 way2 OR 3 way3 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x000 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 2  */

                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 12 way2 OR 3 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x000 + 0x000 + way_offset)     ; /* 14 way2 OR 5 way3 */
		}

            } /* SUB_ARRAY 4-7 */
 		
            if (sub_array >= 0 && sub_array <= 3) { 

                if (lft_rght == 1) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 14 way2 OR 5 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 13 way2 OR 4 way3 */
                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 12 way2 OR 3 way3 */

                       if (dval == 2 )                cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 2  */
                       if (dval == 1 )                cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 1  */
                       if (dval == 0 )                cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 0  */
		       
                       if (dval == 34)                cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 43 */
                       if (dval == 33)                cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 42 */
                       if (dval == 32)                cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 41 */
                       if (dval == 31)                cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 40 */
                       if (dval == 30)                cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 39 */
                       if (dval == 29)                cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 38 */
                       if (dval == 28)                cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 37 */
                       if (dval == 27)                cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 36 */
                       if (dval == 26)                cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 35 */
                       if (dval == 25)                cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 34 */
                       if (dval == 24)                cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 33 */
                       if (dval == 23)                cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 32 */
                       if (dval == 22)                cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 31 */
                       if (dval == 21)                cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 30 */
                       if (dval == 20)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 29 */
                       if (dval == 19)                cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 28 */
                       if (dval == 18)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 27 */
                       if (dval == 17)                cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 26 */
                       if (dval == 16)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 25 */
                       if (dval == 15)                cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x000 + way_offset)     ; /* 24 */
		}

                if (lft_rght == 0) { 
                       //                                                         +------- Invert
                       //                                                         :
                       //                                                         :       +------ IO offset within subarray
                       //                                                         :       :
                       //                                                         :       :       +----- Left or rigth offset
                       //           +--- Pattern IO                               :       :       :
		       //           :                                             :       :       :       +----- subarray (0-3) OR subarray (4-7) offset
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       : 
		       //           :                                             :       :       :       :       +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :
		       //           :                                             :       :       :       :       :      +--------- Way (0-1) OR Way (2-3) offset
		       //           :                                             :       :       :       :       :      : 
                       //           :                                             :       :       :       :       :      :             +---- RAM_DATA
		       //           :                                             :       :       :       :       :      :             :
                       //           v                                             v       v       v       v       v      v             v
                       if (dval == 15)                cval =  (((yval & 0x07)       ) + 0x000 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 15 */
                       if (dval == 16)                cval =  (((yval & 0x07)       ) + 0x008 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 16 */
                       if (dval == 17)                cval =  (((yval & 0x07)       ) + 0x010 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 17 */
                       if (dval == 18)                cval =  (((yval & 0x07)       ) + 0x018 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 18 */
                       if (dval == 19)                cval =  (((yval & 0x07)       ) + 0x020 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 19 */
                       if (dval == 20)                cval =  (((yval & 0x07)       ) + 0x028 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 20 */
                       if (dval == 21)                cval =  (((yval & 0x07)       ) + 0x030 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 21 */
                       if (dval == 22)                cval =  (((yval & 0x07)       ) + 0x038 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 22 */
                       if (dval == 23)                cval =  (((yval & 0x07)       ) + 0x040 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 23 */
                       if (dval == 24)                cval =  (((yval & 0x07)       ) + 0x048 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 24 */
                       if (dval == 25)                cval =  (((yval & 0x07)       ) + 0x050 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 25 */
                       if (dval == 26)                cval =  (((yval & 0x07)       ) + 0x058 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 26 */
                       if (dval == 27)                cval =  (((yval & 0x07)       ) + 0x060 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 27 */
                       if (dval == 28)                cval =  (((yval & 0x07)       ) + 0x068 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 28 */
                       if (dval == 29)                cval =  (((yval & 0x07)       ) + 0x070 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 29 */
                       if (dval == 30)                cval =  (((yval & 0x07)       ) + 0x078 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 30 */
                       if (dval == 31)                cval =  (((yval & 0x07)       ) + 0x080 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 31 */
                       if (dval == 32)                cval =  (((yval & 0x07)       ) + 0x088 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 32 */
                       if (dval == 33)                cval =  (((yval & 0x07)       ) + 0x090 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 33 */
                       if (dval == 34)                cval =  (((yval & 0x07)       ) + 0x098 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 34 */

                       if (dval == 0 )                cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 0  */
                       if (dval == 1 )                cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 1  */
                       if (dval == 2 )                cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /* 2  */

                       if (dval == 12 || dval == 3)   cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /*12 way2 OR 3 way3 */
                       if (dval == 13 || dval == 4)   cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /*13 way2 OR 4 way3 */
                       if (dval == 14 || dval == 5)   cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x000 + way_offset)     ; /*14 way2 OR 5 way3 */
		}
 		
            } /* SUB_ARRAY 0-3 */
	    
	    
 	} /* BANK 0-1 */

        //*********************************************************************************************************************************************************	

    }   /* WAY 2-3 */

    //$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      
    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);
   
    if (!(cval>=0 && cval<=6655 && rval>=0 && rval<=2047)) {
      	printf ("\nti_l3tag_topo_scram: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

 int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for L3TAG\n\n");

   FILE *ofp = fopen(fname,"w");

   fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
   //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",(0x01<<16),(0x01<<3),(35),(2048),(6656));
     
   for (int yy = 0; yy < 8; yy++)
     for (int dd = 0; dd < 35; dd++)
           for (int xx = 0; xx < (65536); xx++) {
                if (!ti_l3tag_topo_scram(xx,yy,dd,row,col)) {
		   result = FAIL;
		   fprintf(ofp,"ERROR");
		}

		if ((dd >= 6  && dd <= 8 )  && (xx >= 0     && xx <= 16383))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 0 */
		if ((dd >= 9  && dd <= 11)  && (xx >= 16384 && xx <= 32767))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 1 */
		if ((dd >= 12 && dd <= 14)  && (xx >= 32768 && xx <= 49151))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 2 */
		if ((dd >= 3  && dd <= 5 )  && (xx >= 49152 && xx <= 65535))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 3 */

		if ((dd >= 0 && dd <= 2) || (dd >= 15 && dd <= 34))           fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 0-3 */
            }
  fclose (ofp);
  return result;
}

int main(int argc, char *argv[])
{
  char filename[BUFSIZE];

  if (argc != 2) {
	printf ("L3TAG::ERROR - improper arguments passed\n");
	printf ("USAGE => \"L3TAG <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}
