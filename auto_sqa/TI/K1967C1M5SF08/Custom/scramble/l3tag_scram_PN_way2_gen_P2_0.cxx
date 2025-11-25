//******************************************************************************
//
//  File : l3tag_scram_PN_way2_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   11/22/03	HaiT	Created Original
//   12/06/04	HaiT	Updated for P2.0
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
/*  ******************** L3Tag_way2             ************************************  */
/*  ***************************************************************************  */
/*

   CR Space                         C12  C11  C10  C9   C8   C7   C6  C5  C4  C3  C2  C1  C0
   XYD Space                        DA4  DA3  DA2  DA1  DA0  X15  X14 X13 X12 X11 Y2  Y1  Y0
		                                                                  A5  A4  A3  
	
   CR Space                                   R10  R9   R8   R7   R6  R5  R4  R3  R2  R1  R0
   XYD Space                   X13  X12  X11  X10  X9   X8   X7   X6  X5  X4  X3  X2  X1  X0
 		               A0   A2   A1   A16  A14  A13  A15  A12 A11 A10 A9  A8  A7  A6    
*/
static boolean ti_L3Tag_way2_topo_scram (int xval, int yval, int dval, int &rval, int &cval)
{
    int bit13,bit12,bit11,bit10,bit9,bit8 ;
    int sub_array, bank ;
    int lft_rght ;
    int temp_row ;

            
    /* for DEBUG */
    if (DEBUG) printf ("\nti_L3Tag_way2_topo_scram: x=%d, y=%d, d=%d ",xval,yval,dval);

    xval &= 0x3FFF;                                            /*  Clear all un-used bits for row     */
    yval &= 0x07;                                              /*  Clear all un-used bits for column  */
    dval &= 0x3F;                                              /*  Clear all un-used bits for data    */

    bit13 = ((xval & 0x2000)>>13) ;
    bit12 = ((xval & 0x1000)>>10) ;
    bit11 = ((xval & 0x0800)>>10) ;
//    bank = (bit13 | bit12 | bit11) ;
    bank = (bit12 | bit11 | bit13) ;   // fixed 07 feb 04
    if (DEBUG) printf ("\nti_L3Tag_way2_topo_scram: bank =%d ",bank);

    bit10 = ((xval & 0x0400)>>8) ;
    bit9  = ((xval & 0x0200)>>8) ;
    bit8  = ((xval & 0x0100)>>8) ;
    sub_array = (bit10 | bit9 | bit8) ;
    if (DEBUG) printf ("\nti_L3Tag_way2_topo_scram: sub_array =%d ",sub_array);

    lft_rght = ((xval & 0x0080)>>7) ;
    if (DEBUG) printf ("\nti_L3Tag_way2_topo_scram: left_Right =%d ",lft_rght);
 
    temp_row = (xval & 0x007F) ;    /* find which row (0-127) within subarray */
    if (DEBUG) printf ("\nti_L3Tag_way2_topo_scram: temp_row =%d ",temp_row);

    if (bank == 1 || bank == 3 || bank == 5 || bank == 7) {
         //
         //                                                                     +---- Invert 0-127 to 127-0
         //                                                                     :
         //                                                                     :         +------ subarray offset 0-7
         //                                                                     :         :        
         //                                                                     :         :        +------- bank offset 0-7
         //                                                                     :         :        :
         //                                                                     :         :        :
         //                                                                     :         :        :
         //                                                                     :         :        :
         //                                                                     v         v        v                   
         if (sub_array == 3 || sub_array == 7)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x000) + (0x000) ;  /*  0      0   = 0    total offset  */
         if (sub_array == 2 || sub_array == 6)  rval = (((temp_row & 0x07F)        ) + 0x080) + (0x000) ;  /*  128    0   = 128                */
         if (sub_array == 1 || sub_array == 5)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x100) + (0x000) ;  /*  256    0   = 256                */
         if (sub_array == 0 || sub_array == 4)  rval = (((temp_row & 0x07F)        ) + 0x180) + (0x000) ;  /*  384    0   = 384                */ 	 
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
         //                                                                     :         :        :
         //                                                                     :         :        :
         //                                                                     v         v        v                
         if (sub_array == 0 || sub_array == 4)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x000) + (0x200) ;  /*  0      512 = 512  total offset  */ 	 
         if (sub_array == 1 || sub_array == 5)  rval = (((temp_row & 0x07F)        ) + 0x080) + (0x200) ;  /*  128    512 = 640                */
         if (sub_array == 2 || sub_array == 6)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x100) + (0x200) ;  /*  256    512 = 768                */
         if (sub_array == 3 || sub_array == 7)  rval = (((temp_row & 0x07F)        ) + 0x180) + (0x200) ;  /*  384    512 = 896                */
    }
       
    if (DEBUG) printf ("\nti_L3Tag_way2_topo_scram: rval=%d ",rval);

    //*********************************************************************************************************************************************************
 
    if (bank == 3 || bank == 2) {

	if (sub_array >= 0 && sub_array <= 3) {

	    if (lft_rght == 0) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	   +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	   :
		   //		v				 v	 v	 v	 v	 v	   v
		   if (dval == 5 )   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x9C0) ; /* 14 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x9C0) ; /* 13 way2  */
		   if (dval == 3 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x9C0) ; /* 12 way2  */

		   if (dval == 2 )   cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x9C0) ; /* 2  */
		   if (dval == 1 )   cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x9C0) ; /* 1  */
		   if (dval == 0 )   cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x9C0) ; /* 0  */

		   if (dval == 25)   cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x9C0) ; /* 43 */
		   if (dval == 24)   cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x9C0) ; /* 42 */
		   if (dval == 23)   cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x9C0) ; /* 41 */
		   if (dval == 22)   cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x9C0) ; /* 40 */
		   if (dval == 21)   cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x9C0) ; /* 39 */
		   if (dval == 20)   cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x9C0) ; /* 38 */
		   if (dval == 19)   cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x9C0) ; /* 37 */
		   if (dval == 18)   cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x9C0) ; /* 36 */
		   if (dval == 17)   cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x9C0) ; /* 35 */
		   if (dval == 16)   cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x9C0) ; /* 34 */
		   if (dval == 15)   cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x9C0) ; /* 33 */
		   if (dval == 14)   cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x9C0) ; /* 32 */
		   if (dval == 13)   cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x9C0) ; /* 31 */
		   if (dval == 12)   cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x9C0) ; /* 30 */
		   if (dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x9C0) ; /* 29 */
		   if (dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x9C0) ; /* 28 */
		   if (dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x9C0) ; /* 27 */
		   if (dval == 8 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x9C0) ; /* 26 */
		   if (dval == 7 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x9C0) ; /* 25 */
		   if (dval == 6 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x9C0) ; /* 24 */
	    }

	    if (lft_rght == 1) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 6 )   cval =  (((yval & 0x07)	   ) + 0x000 + 0x0D0 + 0x000 + 0x9C0)  ; /* 24 */
		   if (dval == 7 )   cval =  (((yval & 0x07)	   ) + 0x008 + 0x0D0 + 0x000 + 0x9C0)  ; /* 25 */
		   if (dval == 8 )   cval =  (((yval & 0x07)	   ) + 0x010 + 0x0D0 + 0x000 + 0x9C0)  ; /* 26 */
		   if (dval == 9 )   cval =  (((yval & 0x07)	   ) + 0x018 + 0x0D0 + 0x000 + 0x9C0)  ; /* 27 */
		   if (dval == 10)   cval =  (((yval & 0x07)	   ) + 0x020 + 0x0D0 + 0x000 + 0x9C0)  ; /* 28 */
		   if (dval == 11)   cval =  (((yval & 0x07)	   ) + 0x028 + 0x0D0 + 0x000 + 0x9C0)  ; /* 29 */
		   if (dval == 12)   cval =  (((yval & 0x07)	   ) + 0x030 + 0x0D0 + 0x000 + 0x9C0)  ; /* 30 */
		   if (dval == 13)   cval =  (((yval & 0x07)	   ) + 0x038 + 0x0D0 + 0x000 + 0x9C0)  ; /* 31 */
		   if (dval == 14)   cval =  (((yval & 0x07)	   ) + 0x040 + 0x0D0 + 0x000 + 0x9C0)  ; /* 32 */
		   if (dval == 15)   cval =  (((yval & 0x07)	   ) + 0x048 + 0x0D0 + 0x000 + 0x9C0)  ; /* 33 */
		   if (dval == 16)   cval =  (((yval & 0x07)	   ) + 0x050 + 0x0D0 + 0x000 + 0x9C0)  ; /* 34 */
		   if (dval == 17)   cval =  (((yval & 0x07)	   ) + 0x058 + 0x0D0 + 0x000 + 0x9C0)  ; /* 35 */
		   if (dval == 18)   cval =  (((yval & 0x07)	   ) + 0x060 + 0x0D0 + 0x000 + 0x9C0)  ; /* 36 */
		   if (dval == 19)   cval =  (((yval & 0x07)	   ) + 0x068 + 0x0D0 + 0x000 + 0x9C0)  ; /* 37 */
		   if (dval == 20)   cval =  (((yval & 0x07)	   ) + 0x070 + 0x0D0 + 0x000 + 0x9C0)  ; /* 38 */
		   if (dval == 21)   cval =  (((yval & 0x07)	   ) + 0x078 + 0x0D0 + 0x000 + 0x9C0)  ; /* 39 */
		   if (dval == 22)   cval =  (((yval & 0x07)	   ) + 0x080 + 0x0D0 + 0x000 + 0x9C0)  ; /* 40 */
		   if (dval == 23)   cval =  (((yval & 0x07)	   ) + 0x088 + 0x0D0 + 0x000 + 0x9C0)  ; /* 41 */
		   if (dval == 24)   cval =  (((yval & 0x07)	   ) + 0x090 + 0x0D0 + 0x000 + 0x9C0)  ; /* 42 */
		   if (dval == 25)   cval =  (((yval & 0x07)	   ) + 0x098 + 0x0D0 + 0x000 + 0x9C0)  ; /* 43 */

		   if (dval == 0 )   cval =  (((yval & 0x07)	   ) + 0x0A0 + 0x0D0 + 0x000 + 0x9C0)  ; /* 0  */
		   if (dval == 1 )   cval =  (((yval & 0x07)	   ) + 0x0A8 + 0x0D0 + 0x000 + 0x9C0)  ; /* 1  */
		   if (dval == 2 )   cval =  (((yval & 0x07)	   ) + 0x0B0 + 0x0D0 + 0x000 + 0x9C0)  ; /* 2  */

		   if (dval == 3 )   cval =  (((yval & 0x07)	   ) + 0x0B8 + 0x0D0 + 0x000 + 0x9C0)  ; /* 12 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07)	   ) + 0x0C0 + 0x0D0 + 0x000 + 0x9C0)  ; /* 13 way2  */
		   if (dval == 5 )   cval =  (((yval & 0x07)	   ) + 0x0C8 + 0x0D0 + 0x000 + 0x9C0)  ; /* 14 way2  */
	    }

	} /* SUB_ARRAY 0-3 */

	if (sub_array >= 4 && sub_array <= 7) {

	    if (lft_rght == 0) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 5 )   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x9C0)  ; /* 14 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x9C0)  ; /* 13 way2  */
		   if (dval == 3 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x9C0)  ; /* 12 way2  */

		   if (dval == 2 )   cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x9C0)  ; /* 2  */
		   if (dval == 1 )   cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x9C0)  ; /* 1  */
		   if (dval == 0 )   cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x9C0)  ; /* 0  */

		   if (dval == 25)   cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x9C0)  ; /* 43 */
		   if (dval == 24)   cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x9C0)  ; /* 42 */
		   if (dval == 23)   cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x9C0)  ; /* 41 */
		   if (dval == 22)   cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x9C0)  ; /* 40 */
		   if (dval == 21)   cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x9C0)  ; /* 39 */
		   if (dval == 20)   cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x9C0)  ; /* 38 */
		   if (dval == 19)   cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x9C0)  ; /* 37 */
		   if (dval == 18)   cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x9C0)  ; /* 36 */
		   if (dval == 17)   cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x9C0)  ; /* 35 */
		   if (dval == 16)   cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x9C0)  ; /* 34 */
		   if (dval == 15)   cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x9C0)  ; /* 33 */
		   if (dval == 14)   cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x9C0)  ; /* 32 */
		   if (dval == 13)   cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x9C0)  ; /* 31 */
		   if (dval == 12)   cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x9C0)  ; /* 30 */
		   if (dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x9C0)  ; /* 29 */
		   if (dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x9C0)  ; /* 28 */
		   if (dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x9C0)  ; /* 27 */
		   if (dval == 8 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x9C0)  ; /* 26 */
		   if (dval == 7 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x9C0)  ; /* 25 */
		   if (dval == 6 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x9C0)  ; /* 24 */
	    }

	    if (lft_rght == 1) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 6 )   cval =  (((yval & 0x07)	   ) + 0x000 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 24 */
		   if (dval == 7 )   cval =  (((yval & 0x07)	   ) + 0x008 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 25 */
		   if (dval == 8 )   cval =  (((yval & 0x07)	   ) + 0x010 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 26 */
		   if (dval == 9 )   cval =  (((yval & 0x07)	   ) + 0x018 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 27 */
		   if (dval == 10)   cval =  (((yval & 0x07)	   ) + 0x020 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 28 */
		   if (dval == 11)   cval =  (((yval & 0x07)	   ) + 0x028 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 29 */
		   if (dval == 12)   cval =  (((yval & 0x07)	   ) + 0x030 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 30 */
		   if (dval == 13)   cval =  (((yval & 0x07)	   ) + 0x038 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 31 */
		   if (dval == 14)   cval =  (((yval & 0x07)	   ) + 0x040 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 32 */
		   if (dval == 15)   cval =  (((yval & 0x07)	   ) + 0x048 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 33 */
		   if (dval == 16)   cval =  (((yval & 0x07)	   ) + 0x050 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 34 */
		   if (dval == 17)   cval =  (((yval & 0x07)	   ) + 0x058 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 35 */
		   if (dval == 18)   cval =  (((yval & 0x07)	   ) + 0x060 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 36 */
		   if (dval == 19)   cval =  (((yval & 0x07)	   ) + 0x068 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 37 */
		   if (dval == 20)   cval =  (((yval & 0x07)	   ) + 0x070 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 38 */
		   if (dval == 21)   cval =  (((yval & 0x07)	   ) + 0x078 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 39 */
		   if (dval == 22)   cval =  (((yval & 0x07)	   ) + 0x080 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 40 */
		   if (dval == 23)   cval =  (((yval & 0x07)	   ) + 0x088 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 41 */
		   if (dval == 24)   cval =  (((yval & 0x07)	   ) + 0x090 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 42 */
		   if (dval == 25)   cval =  (((yval & 0x07)	   ) + 0x098 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 43 */

		   if (dval == 0 )   cval =  (((yval & 0x07)	   ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 0  */
		   if (dval == 1 )   cval =  (((yval & 0x07)	   ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 1  */
		   if (dval == 2 )   cval =  (((yval & 0x07)	   ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 2  */

		   if (dval == 3 )   cval =  (((yval & 0x07)	   ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 12 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07)	   ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 13 way2  */
		   if (dval == 5 )   cval =  (((yval & 0x07)	   ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x9C0)  ; /* 14 way2  */
	    }

	} /* SUB_ARRAY 4-7 */


    } /* BANK 3-2 */

    //*********************************************************************************************************************************************************

    if (bank == 1 || bank == 0) {

	if (sub_array >= 0 && sub_array <= 3) {

	    if (lft_rght == 0) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	   +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	   :
		   //		v				 v	 v	 v	 v	 v	   v
		   if (dval == 5 )   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x680)  ; /*14 way2 */
		   if (dval == 4 )   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x680)  ; /*13 way2 */
		   if (dval == 3 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x680)  ; /*12 way2 */

		   if (dval == 2 )   cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x680)  ; /* 2  */
		   if (dval == 1 )   cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x680)  ; /* 1  */
		   if (dval == 0 )   cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x680)  ; /* 0  */

		   if (dval == 25)   cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x680)  ; /* 43 */
		   if (dval == 24)   cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x680)  ; /* 42 */
		   if (dval == 23)   cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x680)  ; /* 41 */
		   if (dval == 22)   cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x680)  ; /* 40 */
		   if (dval == 21)   cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x680)  ; /* 39 */
		   if (dval == 20)   cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x680)  ; /* 38 */
		   if (dval == 19)   cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x680)  ; /* 37 */
		   if (dval == 18)   cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x680)  ; /* 36 */
		   if (dval == 17)   cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x680)  ; /* 35 */
		   if (dval == 16)   cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x680)  ; /* 34 */
		   if (dval == 15)   cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x680)  ; /* 33 */
		   if (dval == 14)   cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x680)  ; /* 32 */
		   if (dval == 13)   cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x680)  ; /* 31 */
		   if (dval == 12)   cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x680)  ; /* 30 */
		   if (dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x680)  ; /* 29 */
		   if (dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x680)  ; /* 28 */
		   if (dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x680)  ; /* 27 */
		   if (dval == 8 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x680)  ; /* 26 */
		   if (dval == 7 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x680)  ; /* 25 */
		   if (dval == 6 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x680)  ; /* 24 */
	    }

	    if (lft_rght == 1) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 6 )   cval =  (((yval & 0x07)	   ) + 0x000 + 0x0D0 + 0x000 + 0x680)  ; /* 24 */
		   if (dval == 7 )   cval =  (((yval & 0x07)	   ) + 0x008 + 0x0D0 + 0x000 + 0x680)  ; /* 25 */
		   if (dval == 8 )   cval =  (((yval & 0x07)	   ) + 0x010 + 0x0D0 + 0x000 + 0x680)  ; /* 26 */
		   if (dval == 9 )   cval =  (((yval & 0x07)	   ) + 0x018 + 0x0D0 + 0x000 + 0x680)  ; /* 27 */
		   if (dval == 10)   cval =  (((yval & 0x07)	   ) + 0x020 + 0x0D0 + 0x000 + 0x680)  ; /* 28 */
		   if (dval == 11)   cval =  (((yval & 0x07)	   ) + 0x028 + 0x0D0 + 0x000 + 0x680)  ; /* 29 */
		   if (dval == 12)   cval =  (((yval & 0x07)	   ) + 0x030 + 0x0D0 + 0x000 + 0x680)  ; /* 30 */
		   if (dval == 13)   cval =  (((yval & 0x07)	   ) + 0x038 + 0x0D0 + 0x000 + 0x680)  ; /* 31 */
		   if (dval == 14)   cval =  (((yval & 0x07)	   ) + 0x040 + 0x0D0 + 0x000 + 0x680)  ; /* 32 */
		   if (dval == 15)   cval =  (((yval & 0x07)	   ) + 0x048 + 0x0D0 + 0x000 + 0x680)  ; /* 33 */
		   if (dval == 16)   cval =  (((yval & 0x07)	   ) + 0x050 + 0x0D0 + 0x000 + 0x680)  ; /* 34 */
		   if (dval == 17)   cval =  (((yval & 0x07)	   ) + 0x058 + 0x0D0 + 0x000 + 0x680)  ; /* 35 */
		   if (dval == 18)   cval =  (((yval & 0x07)	   ) + 0x060 + 0x0D0 + 0x000 + 0x680)  ; /* 36 */
		   if (dval == 19)   cval =  (((yval & 0x07)	   ) + 0x068 + 0x0D0 + 0x000 + 0x680)  ; /* 37 */
		   if (dval == 20)   cval =  (((yval & 0x07)	   ) + 0x070 + 0x0D0 + 0x000 + 0x680)  ; /* 38 */
		   if (dval == 21)   cval =  (((yval & 0x07)	   ) + 0x078 + 0x0D0 + 0x000 + 0x680)  ; /* 39 */
		   if (dval == 22)   cval =  (((yval & 0x07)	   ) + 0x080 + 0x0D0 + 0x000 + 0x680)  ; /* 40 */
		   if (dval == 23)   cval =  (((yval & 0x07)	   ) + 0x088 + 0x0D0 + 0x000 + 0x680)  ; /* 41 */
		   if (dval == 24)   cval =  (((yval & 0x07)	   ) + 0x090 + 0x0D0 + 0x000 + 0x680)  ; /* 42 */
		   if (dval == 25)   cval =  (((yval & 0x07)	   ) + 0x098 + 0x0D0 + 0x000 + 0x680)  ; /* 43 */

		   if (dval == 0 )   cval =  (((yval & 0x07)	   ) + 0x0A0 + 0x0D0 + 0x000 + 0x680)  ; /* 0  */
		   if (dval == 1 )   cval =  (((yval & 0x07)	   ) + 0x0A8 + 0x0D0 + 0x000 + 0x680)  ; /* 1  */
		   if (dval == 2 )   cval =  (((yval & 0x07)	   ) + 0x0B0 + 0x0D0 + 0x000 + 0x680)  ; /* 2  */

		   if (dval == 3 )   cval =  (((yval & 0x07)	   ) + 0x0B8 + 0x0D0 + 0x000 + 0x680)  ; /* 12 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07)	   ) + 0x0C0 + 0x0D0 + 0x000 + 0x680)  ; /* 13 way2  */
		   if (dval == 5 )   cval =  (((yval & 0x07)	   ) + 0x0C8 + 0x0D0 + 0x000 + 0x680)  ; /* 14 way2  */
	    }

	} /* SUB_ARRAY 0-3 */

	if (sub_array >= 4 && sub_array <= 7) {

	    if (lft_rght == 0) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 5 )   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x680)  ; /* 14 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x680)  ; /* 13 way2  */
		   if (dval == 3 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x680)  ; /* 12 way2  */

		   if (dval == 2 )   cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x680)  ; /* 2  */
		   if (dval == 1 )   cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x680)  ; /* 1  */
		   if (dval == 0 )   cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x680)  ; /* 0  */

		   if (dval == 25)   cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x680)  ; /* 43 */
		   if (dval == 24)   cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x680)  ; /* 42 */
		   if (dval == 23)   cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x680)  ; /* 41 */
		   if (dval == 22)   cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x680)  ; /* 40 */
		   if (dval == 21)   cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x680)  ; /* 39 */
		   if (dval == 20)   cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x680)  ; /* 38 */
		   if (dval == 19)   cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x680)  ; /* 37 */
		   if (dval == 18)   cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x680)  ; /* 36 */
		   if (dval == 17)   cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x680)  ; /* 35 */
		   if (dval == 16)   cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x680)  ; /* 34 */
		   if (dval == 15)   cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x680)  ; /* 33 */
		   if (dval == 14)   cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x680)  ; /* 32 */
		   if (dval == 13)   cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x680)  ; /* 31 */
		   if (dval == 12)   cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x680)  ; /* 30 */
		   if (dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x680)  ; /* 29 */
		   if (dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x680)  ; /* 28 */
		   if (dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x680)  ; /* 27 */
		   if (dval == 8 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x680)  ; /* 26 */
		   if (dval == 7 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x680)  ; /* 25 */
		   if (dval == 6 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x680)  ; /* 24 */
	    }

	    if (lft_rght == 1) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 6 )   cval =  (((yval & 0x07)	   ) + 0x000 + 0x0D0 + 0x1A0 + 0x680)  ; /* 24 */
		   if (dval == 7 )   cval =  (((yval & 0x07)	   ) + 0x008 + 0x0D0 + 0x1A0 + 0x680)  ; /* 25 */
		   if (dval == 8 )   cval =  (((yval & 0x07)	   ) + 0x010 + 0x0D0 + 0x1A0 + 0x680)  ; /* 26 */
		   if (dval == 9 )   cval =  (((yval & 0x07)	   ) + 0x018 + 0x0D0 + 0x1A0 + 0x680)  ; /* 27 */
		   if (dval == 10)   cval =  (((yval & 0x07)	   ) + 0x020 + 0x0D0 + 0x1A0 + 0x680)  ; /* 28 */
		   if (dval == 11)   cval =  (((yval & 0x07)	   ) + 0x028 + 0x0D0 + 0x1A0 + 0x680)  ; /* 29 */
		   if (dval == 12)   cval =  (((yval & 0x07)	   ) + 0x030 + 0x0D0 + 0x1A0 + 0x680)  ; /* 30 */
		   if (dval == 13)   cval =  (((yval & 0x07)	   ) + 0x038 + 0x0D0 + 0x1A0 + 0x680)  ; /* 31 */
		   if (dval == 14)   cval =  (((yval & 0x07)	   ) + 0x040 + 0x0D0 + 0x1A0 + 0x680)  ; /* 32 */
		   if (dval == 15)   cval =  (((yval & 0x07)	   ) + 0x048 + 0x0D0 + 0x1A0 + 0x680)  ; /* 33 */
		   if (dval == 16)   cval =  (((yval & 0x07)	   ) + 0x050 + 0x0D0 + 0x1A0 + 0x680)  ; /* 34 */
		   if (dval == 17)   cval =  (((yval & 0x07)	   ) + 0x058 + 0x0D0 + 0x1A0 + 0x680)  ; /* 35 */
		   if (dval == 18)   cval =  (((yval & 0x07)	   ) + 0x060 + 0x0D0 + 0x1A0 + 0x680)  ; /* 36 */
		   if (dval == 19)   cval =  (((yval & 0x07)	   ) + 0x068 + 0x0D0 + 0x1A0 + 0x680)  ; /* 37 */
		   if (dval == 20)   cval =  (((yval & 0x07)	   ) + 0x070 + 0x0D0 + 0x1A0 + 0x680)  ; /* 38 */
		   if (dval == 21)   cval =  (((yval & 0x07)	   ) + 0x078 + 0x0D0 + 0x1A0 + 0x680)  ; /* 39 */
		   if (dval == 22)   cval =  (((yval & 0x07)	   ) + 0x080 + 0x0D0 + 0x1A0 + 0x680)  ; /* 40 */
		   if (dval == 23)   cval =  (((yval & 0x07)	   ) + 0x088 + 0x0D0 + 0x1A0 + 0x680)  ; /* 41 */
		   if (dval == 24)   cval =  (((yval & 0x07)	   ) + 0x090 + 0x0D0 + 0x1A0 + 0x680)  ; /* 42 */
		   if (dval == 25)   cval =  (((yval & 0x07)	   ) + 0x098 + 0x0D0 + 0x1A0 + 0x680)  ; /* 43 */

		   if (dval == 0 )   cval =  (((yval & 0x07)	   ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x680)  ; /* 0  */
		   if (dval == 1 )   cval =  (((yval & 0x07)	   ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x680)  ; /* 1  */
		   if (dval == 2 )   cval =  (((yval & 0x07)	   ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x680)  ; /* 2  */

		   if (dval == 3 )   cval =  (((yval & 0x07)	   ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x680)  ; /* 12 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07)	   ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x680)  ; /* 13 way2  */
		   if (dval == 5 )   cval =  (((yval & 0x07)	   ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x680)  ; /* 14 way2  */
	    }

	} /* SUB_ARRAY 4-7 */


    } /* BANK 1-0 */

    //*********************************************************************************************************************************************************

    if (bank == 7 || bank == 6) {

	if (sub_array >= 0 && sub_array <= 3) {

	    if (lft_rght == 0) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 5 )   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x340)  ; /* 14 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x340)  ; /* 13 way2  */
		   if (dval == 3 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x340)  ; /* 12 way2  */

		   if (dval == 2 )   cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x340)  ; /* 2  */
		   if (dval == 1 )   cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x340)  ; /* 1  */
		   if (dval == 0 )   cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x340)  ; /* 0  */

		   if (dval == 25)   cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x340)  ; /* 43 */
		   if (dval == 24)   cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x340)  ; /* 42 */
		   if (dval == 23)   cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x340)  ; /* 41 */
		   if (dval == 22)   cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x340)  ; /* 40 */
		   if (dval == 21)   cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x340)  ; /* 39 */
		   if (dval == 20)   cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x340)  ; /* 38 */
		   if (dval == 19)   cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x340)  ; /* 37 */
		   if (dval == 18)   cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x340)  ; /* 36 */
		   if (dval == 17)   cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x340)  ; /* 35 */
		   if (dval == 16)   cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x340)  ; /* 34 */
		   if (dval == 15)   cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x340)  ; /* 33 */
		   if (dval == 14)   cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x340)  ; /* 32 */
		   if (dval == 13)   cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x340)  ; /* 31 */
		   if (dval == 12)   cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x340)  ; /* 30 */
		   if (dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x340)  ; /* 29 */
		   if (dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x340)  ; /* 28 */
		   if (dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x340)  ; /* 27 */
		   if (dval == 8 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x340)  ; /* 26 */
		   if (dval == 7 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x340)  ; /* 25 */
		   if (dval == 6 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x340)  ; /* 24 */
	    }

	    if (lft_rght == 1) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 6 )   cval =  (((yval & 0x07)	   ) + 0x000 + 0x0D0 + 0x000 + 0x340)  ; /* 24 */
		   if (dval == 7 )   cval =  (((yval & 0x07)	   ) + 0x008 + 0x0D0 + 0x000 + 0x340)  ; /* 25 */
		   if (dval == 8 )   cval =  (((yval & 0x07)	   ) + 0x010 + 0x0D0 + 0x000 + 0x340)  ; /* 26 */
		   if (dval == 9 )   cval =  (((yval & 0x07)	   ) + 0x018 + 0x0D0 + 0x000 + 0x340)  ; /* 27 */
		   if (dval == 10)   cval =  (((yval & 0x07)	   ) + 0x020 + 0x0D0 + 0x000 + 0x340)  ; /* 28 */
		   if (dval == 11)   cval =  (((yval & 0x07)	   ) + 0x028 + 0x0D0 + 0x000 + 0x340)  ; /* 29 */
		   if (dval == 12)   cval =  (((yval & 0x07)	   ) + 0x030 + 0x0D0 + 0x000 + 0x340)  ; /* 30 */
		   if (dval == 13)   cval =  (((yval & 0x07)	   ) + 0x038 + 0x0D0 + 0x000 + 0x340)  ; /* 31 */
		   if (dval == 14)   cval =  (((yval & 0x07)	   ) + 0x040 + 0x0D0 + 0x000 + 0x340)  ; /* 32 */
		   if (dval == 15)   cval =  (((yval & 0x07)	   ) + 0x048 + 0x0D0 + 0x000 + 0x340)  ; /* 33 */
		   if (dval == 16)   cval =  (((yval & 0x07)	   ) + 0x050 + 0x0D0 + 0x000 + 0x340)  ; /* 34 */
		   if (dval == 17)   cval =  (((yval & 0x07)	   ) + 0x058 + 0x0D0 + 0x000 + 0x340)  ; /* 35 */
		   if (dval == 18)   cval =  (((yval & 0x07)	   ) + 0x060 + 0x0D0 + 0x000 + 0x340)  ; /* 36 */
		   if (dval == 19)   cval =  (((yval & 0x07)	   ) + 0x068 + 0x0D0 + 0x000 + 0x340)  ; /* 37 */
		   if (dval == 20)   cval =  (((yval & 0x07)	   ) + 0x070 + 0x0D0 + 0x000 + 0x340)  ; /* 38 */
		   if (dval == 21)   cval =  (((yval & 0x07)	   ) + 0x078 + 0x0D0 + 0x000 + 0x340)  ; /* 39 */
		   if (dval == 22)   cval =  (((yval & 0x07)	   ) + 0x080 + 0x0D0 + 0x000 + 0x340)  ; /* 40 */
		   if (dval == 23)   cval =  (((yval & 0x07)	   ) + 0x088 + 0x0D0 + 0x000 + 0x340)  ; /* 41 */
		   if (dval == 24)   cval =  (((yval & 0x07)	   ) + 0x090 + 0x0D0 + 0x000 + 0x340)  ; /* 42 */
		   if (dval == 25)   cval =  (((yval & 0x07)	   ) + 0x098 + 0x0D0 + 0x000 + 0x340)  ; /* 43 */

		   if (dval == 0 )   cval =  (((yval & 0x07)	   ) + 0x0A0 + 0x0D0 + 0x000 + 0x340)  ; /* 0  */
		   if (dval == 1 )   cval =  (((yval & 0x07)	   ) + 0x0A8 + 0x0D0 + 0x000 + 0x340)  ; /* 1  */
		   if (dval == 2 )   cval =  (((yval & 0x07)	   ) + 0x0B0 + 0x0D0 + 0x000 + 0x340)  ; /* 2  */

		   if (dval == 3 )   cval =  (((yval & 0x07)	   ) + 0x0B8 + 0x0D0 + 0x000 + 0x340)  ; /* 12 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07)	   ) + 0x0C0 + 0x0D0 + 0x000 + 0x340)  ; /* 13 way2  */
		   if (dval == 5 )   cval =  (((yval & 0x07)	   ) + 0x0C8 + 0x0D0 + 0x000 + 0x340)  ; /* 14 way2  */
	    }

	} /* SUB_ARRAY 0-3 */

	if (sub_array >= 4 && sub_array <= 7) {

	    if (lft_rght == 0) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 5 )   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x340)  ; /* 14 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x340)  ; /* 13 way2  */
		   if (dval == 3 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x340)  ; /* 12 way2  */

		   if (dval == 2 )   cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x340)  ; /* 2  */
		   if (dval == 1 )   cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x340)  ; /* 1  */
		   if (dval == 0 )   cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x340)  ; /* 0  */

		   if (dval == 25)   cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x340)  ; /* 43 */
		   if (dval == 24)   cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x340)  ; /* 42 */
		   if (dval == 23)   cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x340)  ; /* 41 */
		   if (dval == 22)   cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x340)  ; /* 40 */
		   if (dval == 21)   cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x340)  ; /* 39 */
		   if (dval == 20)   cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x340)  ; /* 38 */
		   if (dval == 19)   cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x340)  ; /* 37 */
		   if (dval == 18)   cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x340)  ; /* 36 */
		   if (dval == 17)   cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x340)  ; /* 35 */
		   if (dval == 16)   cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x340)  ; /* 34 */
		   if (dval == 15)   cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x340)  ; /* 33 */
		   if (dval == 14)   cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x340)  ; /* 32 */
		   if (dval == 13)   cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x340)  ; /* 31 */
		   if (dval == 12)   cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x340)  ; /* 30 */
		   if (dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x340)  ; /* 29 */
		   if (dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x340)  ; /* 28 */
		   if (dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x340)  ; /* 27 */
		   if (dval == 8 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x340)  ; /* 26 */
		   if (dval == 7 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x340)  ; /* 25 */
		   if (dval == 6 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x340)  ; /* 24 */
	    }

	    if (lft_rght == 1) {
		   //						 +------- Invert
		   //						 :
		   //						 :	 +------ IO offset within subarray
		   //						 :	 :
		   //						 :	 :	 +----- Left or rigth offset
		   //		+--- Pattern IO 		 :	 :	 :
		   //		:				 :	 :	 :	 +----- subarray (0-3) OR subarray (4-7) offset
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 +----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :
		   //		:				 :	 :	 :	 :	 :	    +---- RAM_DATA
		   //		:				 :	 :	 :	 :	 :	    :
		   //		v				 v	 v	 v	 v	 v	    v
		   if (dval == 6 )   cval =  (((yval & 0x07)	   ) + 0x000 + 0x0D0 + 0x1A0 + 0x340)  ; /* 24 */
		   if (dval == 7 )   cval =  (((yval & 0x07)	   ) + 0x008 + 0x0D0 + 0x1A0 + 0x340)  ; /* 25 */
		   if (dval == 8 )   cval =  (((yval & 0x07)	   ) + 0x010 + 0x0D0 + 0x1A0 + 0x340)  ; /* 26 */
		   if (dval == 9 )   cval =  (((yval & 0x07)	   ) + 0x018 + 0x0D0 + 0x1A0 + 0x340)  ; /* 27 */
		   if (dval == 10)   cval =  (((yval & 0x07)	   ) + 0x020 + 0x0D0 + 0x1A0 + 0x340)  ; /* 28 */
		   if (dval == 11)   cval =  (((yval & 0x07)	   ) + 0x028 + 0x0D0 + 0x1A0 + 0x340)  ; /* 29 */
		   if (dval == 12)   cval =  (((yval & 0x07)	   ) + 0x030 + 0x0D0 + 0x1A0 + 0x340)  ; /* 30 */
		   if (dval == 13)   cval =  (((yval & 0x07)	   ) + 0x038 + 0x0D0 + 0x1A0 + 0x340)  ; /* 31 */
		   if (dval == 14)   cval =  (((yval & 0x07)	   ) + 0x040 + 0x0D0 + 0x1A0 + 0x340)  ; /* 32 */
		   if (dval == 15)   cval =  (((yval & 0x07)	   ) + 0x048 + 0x0D0 + 0x1A0 + 0x340)  ; /* 33 */
		   if (dval == 16)   cval =  (((yval & 0x07)	   ) + 0x050 + 0x0D0 + 0x1A0 + 0x340)  ; /* 34 */
		   if (dval == 17)   cval =  (((yval & 0x07)	   ) + 0x058 + 0x0D0 + 0x1A0 + 0x340)  ; /* 35 */
		   if (dval == 18)   cval =  (((yval & 0x07)	   ) + 0x060 + 0x0D0 + 0x1A0 + 0x340)  ; /* 36 */
		   if (dval == 19)   cval =  (((yval & 0x07)	   ) + 0x068 + 0x0D0 + 0x1A0 + 0x340)  ; /* 37 */
		   if (dval == 20)   cval =  (((yval & 0x07)	   ) + 0x070 + 0x0D0 + 0x1A0 + 0x340)  ; /* 38 */
		   if (dval == 21)   cval =  (((yval & 0x07)	   ) + 0x078 + 0x0D0 + 0x1A0 + 0x340)  ; /* 39 */
		   if (dval == 22)   cval =  (((yval & 0x07)	   ) + 0x080 + 0x0D0 + 0x1A0 + 0x340)  ; /* 40 */
		   if (dval == 23)   cval =  (((yval & 0x07)	   ) + 0x088 + 0x0D0 + 0x1A0 + 0x340)  ; /* 41 */
		   if (dval == 24)   cval =  (((yval & 0x07)	   ) + 0x090 + 0x0D0 + 0x1A0 + 0x340)  ; /* 42 */
		   if (dval == 25)   cval =  (((yval & 0x07)	   ) + 0x098 + 0x0D0 + 0x1A0 + 0x340)  ; /* 43 */

		   if (dval == 0 )   cval =  (((yval & 0x07)	   ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x340)  ; /* 0  */
		   if (dval == 1 )   cval =  (((yval & 0x07)	   ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x340)  ; /* 1  */
		   if (dval == 2 )   cval =  (((yval & 0x07)	   ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x340)  ; /* 2  */

		   if (dval == 3 )   cval =  (((yval & 0x07)	   ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x340)  ; /* 12 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07)	   ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x340)  ; /* 13 way2  */
		   if (dval == 5 )   cval =  (((yval & 0x07)	   ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x340)  ; /* 14 way2  */
	    }

	} /* SUB_ARRAY 4-7 */


    } /* BANK 7-6 */

    //*********************************************************************************************************************************************************

    if (bank == 5 || bank == 4) {

	if (sub_array >= 0 && sub_array <= 3) {

	    if (lft_rght == 0) {
		   //						+------- Invert
		   //						:
		   //						:	+------ IO offset within subarray
		   //						:	:
		   //						:	:	+----- Left or rigth offset
		   //		+--- Pattern IO 		:	:	:
		   //		:				:	:	:	+----- subarray (0-3) OR subarray (4-7) offset
		   //		:				:	:	:	:
		   //		:				:	:	:	:
		   //		:				:	:	:	:	+----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:	    +---- RAM_DATA
		   //		:				:	:	:	:	:	    :
		   //		v				v	v	v	v	v	    v
		   if (dval == 5 )   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x000 + 0x000)  ; /* 14 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x000 + 0x000)  ; /* 13 way2  */
		   if (dval == 3 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x000 + 0x000)  ; /* 12 way2  */

		   if (dval == 2 )   cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x000 + 0x000)  ; /* 2  */
		   if (dval == 1 )   cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x000 + 0x000)  ; /* 1  */
		   if (dval == 0 )   cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x000 + 0x000)  ; /* 0  */

		   if (dval == 25)   cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x000 + 0x000)  ; /* 43 */
		   if (dval == 24)   cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x000 + 0x000)  ; /* 42 */
		   if (dval == 23)   cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x000 + 0x000)  ; /* 41 */
		   if (dval == 22)   cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x000 + 0x000)  ; /* 40 */
		   if (dval == 21)   cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x000 + 0x000)  ; /* 39 */
		   if (dval == 20)   cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x000 + 0x000)  ; /* 38 */
		   if (dval == 19)   cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x000 + 0x000)  ; /* 37 */
		   if (dval == 18)   cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x000 + 0x000)  ; /* 36 */
		   if (dval == 17)   cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x000 + 0x000)  ; /* 35 */
		   if (dval == 16)   cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x000 + 0x000)  ; /* 34 */
		   if (dval == 15)   cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x000 + 0x000)  ; /* 33 */
		   if (dval == 14)   cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x000 + 0x000)  ; /* 32 */
		   if (dval == 13)   cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x000 + 0x000)  ; /* 31 */
		   if (dval == 12)   cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x000 + 0x000)  ; /* 30 */
		   if (dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x000 + 0x000)  ; /* 29 */
		   if (dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x000 + 0x000)  ; /* 28 */
		   if (dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x000 + 0x000)  ; /* 27 */
		   if (dval == 8 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x000 + 0x000)  ; /* 26 */
		   if (dval == 7 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x000 + 0x000)  ; /* 25 */
		   if (dval == 6 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x000 + 0x000)  ; /* 24 */
	    }

	    if (lft_rght == 1) {
		   //						+------- Invert
		   //						:
		   //						:	+------ IO offset within subarray
		   //						:	:
		   //						:	:	+----- Left or rigth offset
		   //		+--- Pattern IO 		:	:	:
		   //		:				:	:	:	+----- subarray (0-3) OR subarray (4-7) offset
		   //		:				:	:	:	:
		   //		:				:	:	:	:
		   //		:				:	:	:	:	+----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:	    +---- RAM_DATA
		   //		:				:	:	:	:	:	    :
		   //		v				v	v	v	v	v	    v
		   if (dval == 6 )   cval =  (((yval & 0x07)	   ) + 0x000 + 0x0D0 + 0x000 + 0x000)  ; /* 24 */
		   if (dval == 7 )   cval =  (((yval & 0x07)	   ) + 0x008 + 0x0D0 + 0x000 + 0x000)  ; /* 25 */
		   if (dval == 8 )   cval =  (((yval & 0x07)	   ) + 0x010 + 0x0D0 + 0x000 + 0x000)  ; /* 26 */
		   if (dval == 9 )   cval =  (((yval & 0x07)	   ) + 0x018 + 0x0D0 + 0x000 + 0x000)  ; /* 27 */
		   if (dval == 10)   cval =  (((yval & 0x07)	   ) + 0x020 + 0x0D0 + 0x000 + 0x000)  ; /* 28 */
		   if (dval == 11)   cval =  (((yval & 0x07)	   ) + 0x028 + 0x0D0 + 0x000 + 0x000)  ; /* 29 */
		   if (dval == 12)   cval =  (((yval & 0x07)	   ) + 0x030 + 0x0D0 + 0x000 + 0x000)  ; /* 30 */
		   if (dval == 13)   cval =  (((yval & 0x07)	   ) + 0x038 + 0x0D0 + 0x000 + 0x000)  ; /* 31 */
		   if (dval == 14)   cval =  (((yval & 0x07)	   ) + 0x040 + 0x0D0 + 0x000 + 0x000)  ; /* 32 */
		   if (dval == 15)   cval =  (((yval & 0x07)	   ) + 0x048 + 0x0D0 + 0x000 + 0x000)  ; /* 33 */
		   if (dval == 16)   cval =  (((yval & 0x07)	   ) + 0x050 + 0x0D0 + 0x000 + 0x000)  ; /* 34 */
		   if (dval == 17)   cval =  (((yval & 0x07)	   ) + 0x058 + 0x0D0 + 0x000 + 0x000)  ; /* 35 */
		   if (dval == 18)   cval =  (((yval & 0x07)	   ) + 0x060 + 0x0D0 + 0x000 + 0x000)  ; /* 36 */
		   if (dval == 19)   cval =  (((yval & 0x07)	   ) + 0x068 + 0x0D0 + 0x000 + 0x000)  ; /* 37 */
		   if (dval == 20)   cval =  (((yval & 0x07)	   ) + 0x070 + 0x0D0 + 0x000 + 0x000)  ; /* 38 */
		   if (dval == 21)   cval =  (((yval & 0x07)	   ) + 0x078 + 0x0D0 + 0x000 + 0x000)  ; /* 39 */
		   if (dval == 22)   cval =  (((yval & 0x07)	   ) + 0x080 + 0x0D0 + 0x000 + 0x000)  ; /* 40 */
		   if (dval == 23)   cval =  (((yval & 0x07)	   ) + 0x088 + 0x0D0 + 0x000 + 0x000)  ; /* 41 */
		   if (dval == 24)   cval =  (((yval & 0x07)	   ) + 0x090 + 0x0D0 + 0x000 + 0x000)  ; /* 42 */
		   if (dval == 25)   cval =  (((yval & 0x07)	   ) + 0x098 + 0x0D0 + 0x000 + 0x000)  ; /* 43 */

		   if (dval == 0 )   cval =  (((yval & 0x07)	   ) + 0x0A0 + 0x0D0 + 0x000 + 0x000)  ; /* 0  */
		   if (dval == 1 )   cval =  (((yval & 0x07)	   ) + 0x0A8 + 0x0D0 + 0x000 + 0x000)  ; /* 1  */
		   if (dval == 2 )   cval =  (((yval & 0x07)	   ) + 0x0B0 + 0x0D0 + 0x000 + 0x000)  ; /* 2  */

		   if (dval == 3 )   cval =  (((yval & 0x07)	   ) + 0x0B8 + 0x0D0 + 0x000 + 0x000)  ; /* 12 way2 */
		   if (dval == 4 )   cval =  (((yval & 0x07)	   ) + 0x0C0 + 0x0D0 + 0x000 + 0x000)  ; /* 13 way2 */
		   if (dval == 5 )   cval =  (((yval & 0x07)	   ) + 0x0C8 + 0x0D0 + 0x000 + 0x000)  ; /* 14 way2 */
	    }

	} /* SUB_ARRAY 0-3 */

	if (sub_array >= 4 && sub_array <= 7) {

	    if (lft_rght == 0) {
		   //						+------- Invert
		   //						:
		   //						:	+------ IO offset within subarray
		   //						:	:
		   //						:	:	+----- Left or rigth offset
		   //		+--- Pattern IO 		:	:	:
		   //		:				:	:	:	+----- subarray (0-3) OR subarray (4-7) offset
		   //		:				:	:	:	:
		   //		:				:	:	:	:
		   //		:				:	:	:	:	+----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:	    +---- RAM_DATA
		   //		:				:	:	:	:	:	    :
		   //		v				v	v	v	v	v	    v
		   if (dval == 5 )   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000 + 0x1A0 + 0x000)  ; /* 14 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000 + 0x1A0 + 0x000)  ; /* 13 way2  */
		   if (dval == 3 )   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000 + 0x1A0 + 0x000)  ; /* 12 way2  */

		   if (dval == 2 )   cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000 + 0x1A0 + 0x000)  ; /* 2  */
		   if (dval == 1 )   cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000 + 0x1A0 + 0x000)  ; /* 1  */
		   if (dval == 0 )   cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000 + 0x1A0 + 0x000)  ; /* 0  */

		   if (dval == 25)   cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000 + 0x1A0 + 0x000)  ; /* 43 */
		   if (dval == 24)   cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000 + 0x1A0 + 0x000)  ; /* 42 */
		   if (dval == 23)   cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000 + 0x1A0 + 0x000)  ; /* 41 */
		   if (dval == 22)   cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000 + 0x1A0 + 0x000)  ; /* 40 */
		   if (dval == 21)   cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000 + 0x1A0 + 0x000)  ; /* 39 */
		   if (dval == 20)   cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000 + 0x1A0 + 0x000)  ; /* 38 */
		   if (dval == 19)   cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000 + 0x1A0 + 0x000)  ; /* 37 */
		   if (dval == 18)   cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000 + 0x1A0 + 0x000)  ; /* 36 */
		   if (dval == 17)   cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000 + 0x1A0 + 0x000)  ; /* 35 */
		   if (dval == 16)   cval =  (((yval & 0x07) ^ 0x07) + 0x078 + 0x000 + 0x1A0 + 0x000)  ; /* 34 */
		   if (dval == 15)   cval =  (((yval & 0x07) ^ 0x07) + 0x080 + 0x000 + 0x1A0 + 0x000)  ; /* 33 */
		   if (dval == 14)   cval =  (((yval & 0x07) ^ 0x07) + 0x088 + 0x000 + 0x1A0 + 0x000)  ; /* 32 */
		   if (dval == 13)   cval =  (((yval & 0x07) ^ 0x07) + 0x090 + 0x000 + 0x1A0 + 0x000)  ; /* 31 */
		   if (dval == 12)   cval =  (((yval & 0x07) ^ 0x07) + 0x098 + 0x000 + 0x1A0 + 0x000)  ; /* 30 */
		   if (dval == 11)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A0 + 0x000 + 0x1A0 + 0x000)  ; /* 29 */
		   if (dval == 10)   cval =  (((yval & 0x07) ^ 0x07) + 0x0A8 + 0x000 + 0x1A0 + 0x000)  ; /* 28 */
		   if (dval == 9 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B0 + 0x000 + 0x1A0 + 0x000)  ; /* 27 */
		   if (dval == 8 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0B8 + 0x000 + 0x1A0 + 0x000)  ; /* 26 */
		   if (dval == 7 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C0 + 0x000 + 0x1A0 + 0x000)  ; /* 25 */
		   if (dval == 6 )   cval =  (((yval & 0x07) ^ 0x07) + 0x0C8 + 0x000 + 0x1A0 + 0x000)  ; /* 24 */
	    }

	    if (lft_rght == 1) {
		   //						+------- Invert
		   //						:
		   //						:	+------ IO offset within subarray
		   //						:	:
		   //						:	:	+----- Left or rigth offset
		   //		+--- Pattern IO 		:	:	:
		   //		:				:	:	:	+----- subarray (0-3) OR subarray (4-7) offset
		   //		:				:	:	:	:
		   //		:				:	:	:	:
		   //		:				:	:	:	:	+----------  bank (0,1) (2,3) (4,5) (6,7) offset
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:
		   //		:				:	:	:	:	:	    +---- RAM_DATA
		   //		:				:	:	:	:	:	    :
		   //		v				v	v	v	v	v	    v
		   if (dval == 6 )   cval =  (((yval & 0x07)	   ) + 0x000 + 0x0D0 + 0x1A0 + 0x000)  ; /* 24 */
		   if (dval == 7 )   cval =  (((yval & 0x07)	   ) + 0x008 + 0x0D0 + 0x1A0 + 0x000)  ; /* 25 */
		   if (dval == 8 )   cval =  (((yval & 0x07)	   ) + 0x010 + 0x0D0 + 0x1A0 + 0x000)  ; /* 26 */
		   if (dval == 9 )   cval =  (((yval & 0x07)	   ) + 0x018 + 0x0D0 + 0x1A0 + 0x000)  ; /* 27 */
		   if (dval == 10)   cval =  (((yval & 0x07)	   ) + 0x020 + 0x0D0 + 0x1A0 + 0x000)  ; /* 28 */
		   if (dval == 11)   cval =  (((yval & 0x07)	   ) + 0x028 + 0x0D0 + 0x1A0 + 0x000)  ; /* 29 */
		   if (dval == 12)   cval =  (((yval & 0x07)	   ) + 0x030 + 0x0D0 + 0x1A0 + 0x000)  ; /* 30 */
		   if (dval == 13)   cval =  (((yval & 0x07)	   ) + 0x038 + 0x0D0 + 0x1A0 + 0x000)  ; /* 31 */
		   if (dval == 14)   cval =  (((yval & 0x07)	   ) + 0x040 + 0x0D0 + 0x1A0 + 0x000)  ; /* 32 */
		   if (dval == 15)   cval =  (((yval & 0x07)	   ) + 0x048 + 0x0D0 + 0x1A0 + 0x000)  ; /* 33 */
		   if (dval == 16)   cval =  (((yval & 0x07)	   ) + 0x050 + 0x0D0 + 0x1A0 + 0x000)  ; /* 34 */
		   if (dval == 17)   cval =  (((yval & 0x07)	   ) + 0x058 + 0x0D0 + 0x1A0 + 0x000)  ; /* 35 */
		   if (dval == 18)   cval =  (((yval & 0x07)	   ) + 0x060 + 0x0D0 + 0x1A0 + 0x000)  ; /* 36 */
		   if (dval == 19)   cval =  (((yval & 0x07)	   ) + 0x068 + 0x0D0 + 0x1A0 + 0x000)  ; /* 37 */
		   if (dval == 20)   cval =  (((yval & 0x07)	   ) + 0x070 + 0x0D0 + 0x1A0 + 0x000)  ; /* 38 */
		   if (dval == 21)   cval =  (((yval & 0x07)	   ) + 0x078 + 0x0D0 + 0x1A0 + 0x000)  ; /* 39 */
		   if (dval == 22)   cval =  (((yval & 0x07)	   ) + 0x080 + 0x0D0 + 0x1A0 + 0x000)  ; /* 40 */
		   if (dval == 23)   cval =  (((yval & 0x07)	   ) + 0x088 + 0x0D0 + 0x1A0 + 0x000)  ; /* 41 */
		   if (dval == 24)   cval =  (((yval & 0x07)	   ) + 0x090 + 0x0D0 + 0x1A0 + 0x000)  ; /* 42 */
		   if (dval == 25)   cval =  (((yval & 0x07)	   ) + 0x098 + 0x0D0 + 0x1A0 + 0x000)  ; /* 43 */

		   if (dval == 0 )   cval =  (((yval & 0x07)	   ) + 0x0A0 + 0x0D0 + 0x1A0 + 0x000)  ; /* 0  */
		   if (dval == 1 )   cval =  (((yval & 0x07)	   ) + 0x0A8 + 0x0D0 + 0x1A0 + 0x000)  ; /* 1  */
		   if (dval == 2 )   cval =  (((yval & 0x07)	   ) + 0x0B0 + 0x0D0 + 0x1A0 + 0x000)  ; /* 2  */

		   if (dval == 3 )   cval =  (((yval & 0x07)	   ) + 0x0B8 + 0x0D0 + 0x1A0 + 0x000)  ; /*12 way2  */
		   if (dval == 4 )   cval =  (((yval & 0x07)	   ) + 0x0C0 + 0x0D0 + 0x1A0 + 0x000)  ; /*13 way2  */
		   if (dval == 5 )   cval =  (((yval & 0x07)	   ) + 0x0C8 + 0x0D0 + 0x1A0 + 0x000)  ; /*14 way2  */
	    }

	} /* SUB_ARRAY 4-7 */


    } /* BANK 5-4 */

    //*********************************************************************************************************************************************************

    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);
   
    if (!(cval>=0 && cval<=3327 && rval>=0 && rval<=1023)) {
      	printf ("\nti_L3Tag_way2_topo_scram: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

 int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for L3Tag_way2\n\n");

   FILE *ofp = fopen(fname,"w");

   fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
   //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",(0x01<<14),(0x01<<3),(26),(1024),(3328));
     
   for (int yy = 0; yy < 8; yy++)
     for (int dd = 0; dd < 26; dd++)
           for (int xx = 0; xx < (16384); xx++) {
                if (!ti_L3Tag_way2_topo_scram(xx,yy,dd,row,col)) {
		   result = FAIL;
		   fprintf(ofp,"ERROR");
		}
		fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col);
           }
  fclose (ofp);
  return result;
}

int main(int argc, char *argv[])
{
  char filename[BUFSIZE];

  if (argc != 2) {
	printf ("L3Tag_way2::ERROR - improper arguments passed\n");
	printf ("USAGE => \"L3Tag_way2 <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}
