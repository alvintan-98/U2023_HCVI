//******************************************************************************
//
//  File : l2tag_scram_PN_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   10/10/03	HaiT	Created Original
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
/*  ******************** L2TAG             ************************************  */
/*  ***************************************************************************  */
/*

   CR Space                    C9   C8   C7   C6  C5  C4  C3  C2  C1  C0
   XYD Space                   DA4  DA3  DA2  DA1 DA0 X11 X10 Y2  Y1  Y0
		                                              A12 A11 A10  
	
   CR Space                    R9   R8   R7   R6  R5  R4  R3  R2  R1  R0
   XYD Space         X11  X10  X9   X8   X7   X6  X5  X4  X3  X2  X1  X0
 		     A17  A16  A15  A14  A13  A9  A8  A7  A6  A5  A4  A3 
    
*/
static boolean ti_l2tag_topo_scram (int xval, int yval, int dval, int &rval, int &cval)
{
    int bit11,bit10,bit9,bit8,bit7 ;
    int way ;
    int sub_array ;
    int temp_row ;

            
    /* for DEBUG */
    if (DEBUG) printf ("\nti_l2tag_topo_scram: x=%d, y=%d, d=%d ",xval,yval,dval);

    xval &= 0xFFF;                                             /*  Clear all un-used bits for row     */
    yval &= 0x07;                                              /*  Clear all un-used bits for column  */
    dval &= 0x3F;                                              /*  Clear all un-used bits for data    */

    bit11 = ((xval & 0x800)>>10) ;
    bit10 = ((xval & 0x400)>>10) ;
    way = (bit11 | bit10) ;
    if (DEBUG) printf ("\nti_l2tag_topo_scram: way =%d ",way);

    bit9 = ((xval & 0x200)>>7) ;
    bit8 = ((xval & 0x100)>>7) ;
    bit7 = ((xval & 0x080)>>7) ;
    sub_array = (bit9 | bit8 | bit7) ;
    if (DEBUG) printf ("\nti_l2tag_topo_scram: sub_array =%d ",sub_array);

    temp_row = (xval & 0x07F) ;    /* find which row (0-127) within subarray */
    if (DEBUG) printf ("\nti_l2tag_topo_scram: temp_row =%d ",temp_row);

    //
    //                                                   +---- Invert 0-127 to 127-0
    //                                                   :         +------ subarray offset 0-7
    //                                                   :         :
    //                                                   v         v
    if (sub_array == 0)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x000)  ;                 /*  0     */
    if (sub_array == 1)  rval = (((temp_row & 0x07F)        ) + 0x080)  ;                 /*  128   */
    if (sub_array == 2)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x100)  ;                 /*  256   */
    if (sub_array == 3)  rval = (((temp_row & 0x07F)        ) + 0x180)  ;                 /*  384   */
    if (sub_array == 4)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x200)  ;                 /*  512   */
    if (sub_array == 5)  rval = (((temp_row & 0x07F)        ) + 0x280)  ;                 /*  640   */
    if (sub_array == 6)  rval = (((temp_row & 0x07F) ^ 0x07F) + 0x300)  ;                 /*  768   */
    if (sub_array == 7)  rval = (((temp_row & 0x07F)        ) + 0x380)  ;                 /*  896   */

    if (DEBUG) printf ("\nti_l2tag_topo_scram: rval=%d ",rval);

    if (way == 3) {
        //                                            +------- Invert
        //                                            :
        //                                            :       +------ IO offset within subarray
        //                                            :       :
        //                                            :       :       +----- WAY o-3 offset
        //           +--- Pattern IO                  :       :       :
        //           :                                :       :       :            +---- RAM_DATA
        //           v                                v       v       v            v
        if (dval == 5)   cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x000)     ; /* 5 */
        if (dval == 4)   cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x000)     ; /* 4 */
        if (dval == 3)   cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x000)     ; /* 3 */

        if (dval == 38)  cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x000)     ; /* 42 */
        if (dval == 37)  cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x000)     ; /* 41 */
        if (dval == 36)  cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x000)     ; /* 40 */
        if (dval == 35)  cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x000)     ; /* 39 */
        if (dval == 34)  cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x000)     ; /* 38 */
        if (dval == 33)  cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x000)     ; /* 37 */
        if (dval == 32)  cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x000)     ; /* 36 */
        if (dval == 31)  cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x000)     ; /* 35 */
        if (dval == 30)  cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x000)     ; /* 34 */
        if (dval == 29)  cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x000)     ; /* 33 */
        if (dval == 28)  cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x000)     ; /* 32 */
        if (dval == 27)  cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x000)     ; /* 31 */

        if (dval == 15)  cval =  (((yval & 0x07)       ) + 0x078 + 0x000)     ; /* 19 */
        if (dval == 16)  cval =  (((yval & 0x07)       ) + 0x080 + 0x000)     ; /* 20 */
        if (dval == 17)  cval =  (((yval & 0x07)       ) + 0x088 + 0x000)     ; /* 21 */
        if (dval == 18)  cval =  (((yval & 0x07)       ) + 0x090 + 0x000)     ; /* 22 */
        if (dval == 19)  cval =  (((yval & 0x07)       ) + 0x098 + 0x000)     ; /* 23 */
        if (dval == 20)  cval =  (((yval & 0x07)       ) + 0x0A0 + 0x000)     ; /* 24 */
        if (dval == 21)  cval =  (((yval & 0x07)       ) + 0x0A8 + 0x000)     ; /* 25 */
        if (dval == 22)  cval =  (((yval & 0x07)       ) + 0x0B0 + 0x000)     ; /* 26 */
        if (dval == 23)  cval =  (((yval & 0x07)       ) + 0x0B8 + 0x000)     ; /* 27 */
        if (dval == 24)  cval =  (((yval & 0x07)       ) + 0x0C0 + 0x000)     ; /* 28 */
        if (dval == 25)  cval =  (((yval & 0x07)       ) + 0x0C8 + 0x000)     ; /* 29 */
        if (dval == 26)  cval =  (((yval & 0x07)       ) + 0x0D0 + 0x000)     ; /* 30 */

        if (dval == 0 )  cval =  (((yval & 0x07)       ) + 0x0D8 + 0x000)     ; /* 0  */
        if (dval == 1 )  cval =  (((yval & 0x07)       ) + 0x0E0 + 0x000)     ; /* 1  */
        if (dval == 2 )  cval =  (((yval & 0x07)       ) + 0x0E8 + 0x000)     ; /* 2  */
    }

    if (way == 2) {
        //                                            +------- Invert
        //                                            :
        //                                            :       +------ IO offset within subarray
        //                                            :       :
        //                                            :       :       +----- WAY o-3 offset
        //           +--- Pattern                     :       :       :
        //           :                                :       :       :            +---- RAM_DATA
        //           v                                v       v       v            v
        if (dval == 14)  cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x0F0)     ; /* 14 */
        if (dval == 13)  cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x0F0)     ; /* 13 */
        if (dval == 12)  cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x0F0)     ; /* 12 */

        if (dval == 38)  cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x0F0)     ; /* 42 */
        if (dval == 37)  cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x0F0)     ; /* 41 */
        if (dval == 36)  cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x0F0)     ; /* 40 */
        if (dval == 35)  cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x0F0)     ; /* 39 */
        if (dval == 34)  cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x0F0)     ; /* 38 */
        if (dval == 33)  cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x0F0)     ; /* 37 */
        if (dval == 32)  cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x0F0)     ; /* 36 */
        if (dval == 31)  cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x0F0)     ; /* 35 */
        if (dval == 30)  cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x0F0)     ; /* 34 */
        if (dval == 29)  cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x0F0)     ; /* 33 */
        if (dval == 28)  cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x0F0)     ; /* 32 */
        if (dval == 27)  cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x0F0)     ; /* 31 */

        if (dval == 15)  cval =  (((yval & 0x07)       ) + 0x078 + 0x0F0)     ; /* 19 */
        if (dval == 16)  cval =  (((yval & 0x07)       ) + 0x080 + 0x0F0)     ; /* 20 */
        if (dval == 17)  cval =  (((yval & 0x07)       ) + 0x088 + 0x0F0)     ; /* 21 */
        if (dval == 18)  cval =  (((yval & 0x07)       ) + 0x090 + 0x0F0)     ; /* 22 */
        if (dval == 19)  cval =  (((yval & 0x07)       ) + 0x098 + 0x0F0)     ; /* 23 */
        if (dval == 20)  cval =  (((yval & 0x07)       ) + 0x0A0 + 0x0F0)     ; /* 24 */
        if (dval == 21)  cval =  (((yval & 0x07)       ) + 0x0A8 + 0x0F0)     ; /* 25 */
        if (dval == 22)  cval =  (((yval & 0x07)       ) + 0x0B0 + 0x0F0)     ; /* 26 */
        if (dval == 23)  cval =  (((yval & 0x07)       ) + 0x0B8 + 0x0F0)     ; /* 27 */
        if (dval == 24)  cval =  (((yval & 0x07)       ) + 0x0C0 + 0x0F0)     ; /* 28 */
        if (dval == 25)  cval =  (((yval & 0x07)       ) + 0x0C8 + 0x0F0)     ; /* 29 */
        if (dval == 26)  cval =  (((yval & 0x07)       ) + 0x0D0 + 0x0F0)     ; /* 30 */

        if (dval == 0 )  cval =  (((yval & 0x07)       ) + 0x0D8 + 0x0F0)     ; /* 0  */
        if (dval == 1 )  cval =  (((yval & 0x07)       ) + 0x0E0 + 0x0F0)     ; /* 1  */
        if (dval == 2 )  cval =  (((yval & 0x07)       ) + 0x0E8 + 0x0F0)     ; /* 2  */
    }

    if (way == 0) {
        //                                            +------- Invert
        //                                            :
        //                                            :       +------ IO offset within subarray
        //                                            :       :
        //                                            :       :       +----- WAY o-3 offset
        //           +--- Pattern                     :       :       :
        //           :                                :       :       :            +---- RAM_DATA
        //           v                                v       v       v            v
        if (dval == 2 )  cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x1E0)     ; /* 2  */
        if (dval == 1 )  cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x1E0)     ; /* 1  */
        if (dval == 0 )  cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x1E0)     ; /* 0  */

        if (dval == 26)  cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x1E0)     ; /* 30 */
        if (dval == 25)  cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x1E0)     ; /* 29 */
        if (dval == 24)  cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x1E0)     ; /* 28 */
        if (dval == 23)  cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x1E0)     ; /* 27 */
        if (dval == 22)  cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x1E0)     ; /* 26 */
        if (dval == 21)  cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x1E0)     ; /* 25 */
        if (dval == 20)  cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x1E0)     ; /* 24 */
        if (dval == 19)  cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x1E0)     ; /* 23 */
        if (dval == 18)  cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x1E0)     ; /* 22 */
        if (dval == 17)  cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x1E0)     ; /* 21 */
        if (dval == 16)  cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x1E0)     ; /* 20 */
        if (dval == 15)  cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x1E0)     ; /* 19 */

        if (dval == 27)  cval =  (((yval & 0x07)       ) + 0x078 + 0x1E0)     ; /* 31 */
        if (dval == 28)  cval =  (((yval & 0x07)       ) + 0x080 + 0x1E0)     ; /* 32 */
        if (dval == 29)  cval =  (((yval & 0x07)       ) + 0x088 + 0x1E0)     ; /* 33 */
        if (dval == 30)  cval =  (((yval & 0x07)       ) + 0x090 + 0x1E0)     ; /* 34 */
        if (dval == 31)  cval =  (((yval & 0x07)       ) + 0x098 + 0x1E0)     ; /* 35 */
        if (dval == 32)  cval =  (((yval & 0x07)       ) + 0x0A0 + 0x1E0)     ; /* 36 */
        if (dval == 33)  cval =  (((yval & 0x07)       ) + 0x0A8 + 0x1E0)     ; /* 37 */
        if (dval == 34)  cval =  (((yval & 0x07)       ) + 0x0B0 + 0x1E0)     ; /* 38 */
        if (dval == 35)  cval =  (((yval & 0x07)       ) + 0x0B8 + 0x1E0)     ; /* 39 */
        if (dval == 36)  cval =  (((yval & 0x07)       ) + 0x0C0 + 0x1E0)     ; /* 40 */
        if (dval == 37)  cval =  (((yval & 0x07)       ) + 0x0C8 + 0x1E0)     ; /* 41 */
        if (dval == 38)  cval =  (((yval & 0x07)       ) + 0x0D0 + 0x1E0)     ; /* 42 */

        if (dval == 6 )  cval =  (((yval & 0x07)       ) + 0x0D8 + 0x1E0)     ; /* 6  */
        if (dval == 7 )  cval =  (((yval & 0x07)       ) + 0x0E0 + 0x1E0)     ; /* 7  */
        if (dval == 8 )  cval =  (((yval & 0x07)       ) + 0x0E8 + 0x1E0)     ; /* 8  */
    }

    if (way == 1) {
        //                                            +------- Invert
        //                                            :
        //                                            :       +------ IO offset within subarray
        //                                            :       :
        //                                            :       :       +----- WAY o-3 offset
        //           +--- Pattern                     :       :       :
        //           :                                :       :       :            +---- RAM_DATA
        //           v                                v       v       v            v
        if (dval == 2 )  cval =  (((yval & 0x07) ^ 0x07) + 0x000 + 0x2D0)     ; /* 2  */
        if (dval == 1 )  cval =  (((yval & 0x07) ^ 0x07) + 0x008 + 0x2D0)     ; /* 1  */
        if (dval == 0 )  cval =  (((yval & 0x07) ^ 0x07) + 0x010 + 0x2D0)     ; /* 0  */

        if (dval == 26)  cval =  (((yval & 0x07) ^ 0x07) + 0x018 + 0x2D0)     ; /* 30 */
        if (dval == 25)  cval =  (((yval & 0x07) ^ 0x07) + 0x020 + 0x2D0)     ; /* 29 */
        if (dval == 24)  cval =  (((yval & 0x07) ^ 0x07) + 0x028 + 0x2D0)     ; /* 28 */
        if (dval == 23)  cval =  (((yval & 0x07) ^ 0x07) + 0x030 + 0x2D0)     ; /* 27 */
        if (dval == 22)  cval =  (((yval & 0x07) ^ 0x07) + 0x038 + 0x2D0)     ; /* 26 */
        if (dval == 21)  cval =  (((yval & 0x07) ^ 0x07) + 0x040 + 0x2D0)     ; /* 25 */
        if (dval == 20)  cval =  (((yval & 0x07) ^ 0x07) + 0x048 + 0x2D0)     ; /* 24 */
        if (dval == 19)  cval =  (((yval & 0x07) ^ 0x07) + 0x050 + 0x2D0)     ; /* 23 */
        if (dval == 18)  cval =  (((yval & 0x07) ^ 0x07) + 0x058 + 0x2D0)     ; /* 22 */
        if (dval == 17)  cval =  (((yval & 0x07) ^ 0x07) + 0x060 + 0x2D0)     ; /* 21 */
        if (dval == 16)  cval =  (((yval & 0x07) ^ 0x07) + 0x068 + 0x2D0)     ; /* 20 */
        if (dval == 15)  cval =  (((yval & 0x07) ^ 0x07) + 0x070 + 0x2D0)     ; /* 19 */

        if (dval == 27)  cval =  (((yval & 0x07)       ) + 0x078 + 0x2D0)     ; /* 31 */
        if (dval == 28)  cval =  (((yval & 0x07)       ) + 0x080 + 0x2D0)     ; /* 32 */
        if (dval == 29)  cval =  (((yval & 0x07)       ) + 0x088 + 0x2D0)     ; /* 33 */
        if (dval == 30)  cval =  (((yval & 0x07)       ) + 0x090 + 0x2D0)     ; /* 34 */
        if (dval == 31)  cval =  (((yval & 0x07)       ) + 0x098 + 0x2D0)     ; /* 35 */
        if (dval == 32)  cval =  (((yval & 0x07)       ) + 0x0A0 + 0x2D0)     ; /* 36 */
        if (dval == 33)  cval =  (((yval & 0x07)       ) + 0x0A8 + 0x2D0)     ; /* 37 */
        if (dval == 34)  cval =  (((yval & 0x07)       ) + 0x0B0 + 0x2D0)     ; /* 38 */
        if (dval == 35)  cval =  (((yval & 0x07)       ) + 0x0B8 + 0x2D0)     ; /* 39 */
        if (dval == 36)  cval =  (((yval & 0x07)       ) + 0x0C0 + 0x2D0)     ; /* 40 */
        if (dval == 37)  cval =  (((yval & 0x07)       ) + 0x0C8 + 0x2D0)     ; /* 41 */
        if (dval == 38)  cval =  (((yval & 0x07)       ) + 0x0D0 + 0x2D0)     ; /* 42 */

        if (dval == 9 )  cval =  (((yval & 0x07)       ) + 0x0D8 + 0x2D0)     ; /* 9  */
        if (dval == 10)  cval =  (((yval & 0x07)       ) + 0x0E0 + 0x2D0)     ; /* 10 */
        if (dval == 11)  cval =  (((yval & 0x07)       ) + 0x0E8 + 0x2D0)     ; /* 11 */
    }
  
    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);
   
    if (!(cval>=0 && cval<=959 && rval>=0 && rval<=1023)) {
      	printf ("\nti_l2tag_topo_scram: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

 int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for L2TAG\n\n");

   FILE *ofp = fopen(fname,"w");

   fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
   //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",(0x01<<12),(0x01<<3),(39),(1024),(960));
     
   for (int yy = 0; yy < 8; yy++)
    for (int dd = 0; dd < 39; dd++)
           for (int xx = 0; xx < (4096); xx++) {
                if (!ti_l2tag_topo_scram(xx,yy,dd,row,col)) {
		   result = FAIL;
		   fprintf(ofp,"ERROR");
		}

		if ((dd >= 6  && dd <= 8 )  && (xx >= 0    && xx <= 1023))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 0 */
		if ((dd >= 9  && dd <= 11)  && (xx >= 1024 && xx <= 2047))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 1 */
		if ((dd >= 12 && dd <= 14)  && (xx >= 2048 && xx <= 3071))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 2 */
		if ((dd >= 3  && dd <= 5 )  && (xx >= 3072 && xx <= 4095))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 3 */

		if ((dd >= 0 && dd <= 2) || (dd >= 15 && dd <= 38))         fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* WAY 0-3 */
            }
  fclose (ofp);
  return result;
}

int main(int argc, char *argv[])
{
  char filename[BUFSIZE];

  if (argc != 2) {
	printf ("L2TAG::ERROR - improper arguments passed\n");
	printf ("USAGE => \"L2TAG <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}
