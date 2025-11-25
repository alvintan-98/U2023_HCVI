//******************************************************************************
//
//  File : T512_scram_core1_PN_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   12/01/03	HaiT	Created Original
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
/*  ******************** T512_core1        ************************************  */
/*  ***************************************************************************  */
/*

   CR Space          C7   C6  C5  C4  C3  C2  C1  C0
   XYD Space         DA4  DA3 DA2 DA1 DA0 Y2  Y1  Y0
		                          A9  A8  A7  
	
   CR Space          R6  R5  R4  R3  R2  R1  R0
   XYD Space         X6  X5  X4  X3  X2  X1  X0
 		     A6  A5  A4  A3  A2  A1  A0    
*/
static boolean ti_T512_core1_topo_scram (int xval, int yval, int dval, int &rval, int &cval)
{
    int temp ;
           
    /* for DEBUG */
    if (DEBUG) printf ("\nti_T512_core1_topo_scram: x=%d, y=%d, d=%d ",xval,yval,dval);

    xval &= 0x7F;                                              /*  Clear all un-used bits for row     */
    yval &= 0x07;                                              /*  Clear all un-used bits for column  */
    dval &= 0x3F;                                              /*  Clear all un-used bits for data    */
 
    // For DATA                                                   v                        
    if (yval >= 0 && yval <= 3) {
       if ( (dval == 0) || (dval == 2) || (dval == 4) || (dval == 46) || (dval == 47) || (dval == 60) )   rval = ((xval & 0x07F) ^ 0x07F) + 0x000 ;
       if   (dval >= 13 &&  dval <= 27)                                                                   rval = ((xval & 0x07F) ^ 0x07F) + 0x000 ;

       if ( (dval == 1) || (dval == 3 ) || (dval == 5) || (dval == 48) || (dval == 59) )                  rval = ((xval & 0x07F)        ) + 0x080 ;
       if ( (dval >= 61 &&  dval <= 62) || (dval >= 28 && dval <= 42) )                                   rval = ((xval & 0x07F)        ) + 0x080 ;
     }

    // For TAG
    if (yval >= 4 && yval <= 7) {
       if ((dval >= 0  && dval <= 12) || (dval >= 21 && dval <= 35))   rval = ((xval & 0x07F) ^ 0x07F) + 0x000 ;
       if  (dval >= 36 && dval <= 63)                                  rval = ((xval & 0x07F)        ) + 0x080 ;
    }

       
    if (DEBUG) printf ("\nti_T512_core1_topo_scram: rval=%d ",rval);

    //$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
 
    // For DATA
    if (yval >= 0 && yval <= 3) {

	// TOP TOP TOP TOP
	//					       +------- Invert
	//					       :
	//					       :       +------ IO offset within subarray
	//					       :       :
	//					       :       :
	//	     +--- Pattern IO		       :       :
	//	     :	  or			       :       :
	//	     :	  RAM_DATA		       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     v				       v       v
	if (dval == 2 )    cval =  (((yval & 0x03) ^ 0x03) + 0x000 ) ; /* 0   */
	if (dval == 4 )    cval =  (((yval & 0x03) ^ 0x03) + 0x004 ) ; /* 4   */
	if (dval == 13)    cval =  (((yval & 0x03) ^ 0x03) + 0x008 ) ; /* 8   */
	if (dval == 14)    cval =  (((yval & 0x03) ^ 0x03) + 0x00C ) ; /* 12  */
	if (dval == 15)    cval =  (((yval & 0x03) ^ 0x03) + 0x010 ) ; /* 16  */
	if (dval == 16)    cval =  (((yval & 0x03) ^ 0x03) + 0x014 ) ; /* 20  */
	if (dval == 17)    cval =  (((yval & 0x03) ^ 0x03) + 0x018 ) ; /* 24  */
	if (dval == 18)    cval =  (((yval & 0x03) ^ 0x03) + 0x01C ) ; /* 28  */
	if (dval == 19)    cval =  (((yval & 0x03) ^ 0x03) + 0x020 ) ; /* 32  */
	if (dval == 20)    cval =  (((yval & 0x03) ^ 0x03) + 0x024 ) ; /* 36  */
	if (dval == 21)    cval =  (((yval & 0x03) ^ 0x03) + 0x028 ) ; /* 40  */
	if (dval == 22)    cval =  (((yval & 0x03) ^ 0x03) + 0x02C ) ; /* 44  */
	if (dval == 23)    cval =  (((yval & 0x03) ^ 0x03) + 0x030 ) ; /* 48  */
	if (dval == 24)    cval =  (((yval & 0x03) ^ 0x03) + 0x034 ) ; /* 52  */
	if (dval == 25)    cval =  (((yval & 0x03) ^ 0x03) + 0x038 ) ; /* 56  */
	if (dval == 26)    cval =  (((yval & 0x03) ^ 0x03) + 0x03C ) ; /* 60  */
	if (dval == 27)    cval =  (((yval & 0x03) ^ 0x03) + 0x040 ) ; /* 64  */
	if (dval == 47)    cval =  (((yval & 0x03) ^ 0x03) + 0x044 ) ; /* 68  */
	if (dval == 60)    cval =  (((yval & 0x03) ^ 0x03) + 0x048 ) ; /* 72  */
	if (dval == 46)    cval =  (((yval & 0x03) ^ 0x03) + 0x050 ) ; /* 80  */
	if (dval == 0 )    cval =  (((yval & 0x03) ^ 0x03) + 0x0C4 ) ; /* 196 */

	// BOT BOT BOT BOT
	//					       +------- Invert
	//					       :
	//					       :       +------ IO offset within subarray
	//					       :       :
	//					       :       :
	//	     +--- Pattern IO		       :       :
	//	     :	  or			       :       :
	//	     :	  RAM_DATA		       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     v				       v       v
	if (dval == 1 )    cval =  (((yval & 0x03) ^ 0x03) + 0x000 ) ; /* 0   */
	if (dval == 3 )    cval =  (((yval & 0x03) ^ 0x03) + 0x004 ) ; /* 4   */
	if (dval == 5 )    cval =  (((yval & 0x03) ^ 0x03) + 0x008 ) ; /* 8   */
	if (dval == 28)    cval =  (((yval & 0x03) ^ 0x03) + 0x00C ) ; /* 12  */
	if (dval == 29)    cval =  (((yval & 0x03) ^ 0x03) + 0x010 ) ; /* 16  */
	if (dval == 30)    cval =  (((yval & 0x03) ^ 0x03) + 0x014 ) ; /* 20  */
	if (dval == 31)    cval =  (((yval & 0x03) ^ 0x03) + 0x018 ) ; /* 24  */
	if (dval == 32)    cval =  (((yval & 0x03) ^ 0x03) + 0x01C ) ; /* 28  */
	if (dval == 33)    cval =  (((yval & 0x03) ^ 0x03) + 0x020 ) ; /* 32  */
	if (dval == 34)    cval =  (((yval & 0x03) ^ 0x03) + 0x024 ) ; /* 36  */
	if (dval == 35)    cval =  (((yval & 0x03) ^ 0x03) + 0x028 ) ; /* 40  */
	if (dval == 36)    cval =  (((yval & 0x03) ^ 0x03) + 0x02C ) ; /* 44  */
	if (dval == 37)    cval =  (((yval & 0x03) ^ 0x03) + 0x030 ) ; /* 48  */
	if (dval == 38)    cval =  (((yval & 0x03) ^ 0x03) + 0x034 ) ; /* 52  */
	if (dval == 39)    cval =  (((yval & 0x03) ^ 0x03) + 0x038 ) ; /* 56  */
	if (dval == 40)    cval =  (((yval & 0x03) ^ 0x03) + 0x03C ) ; /* 60  */
	if (dval == 41)    cval =  (((yval & 0x03) ^ 0x03) + 0x040 ) ; /* 64  */
	if (dval == 42)    cval =  (((yval & 0x03) ^ 0x03) + 0x044 ) ; /* 68  */
	if (dval == 59)    cval =  (((yval & 0x03) ^ 0x03) + 0x048 ) ; /* 72  */
	if (dval == 61)    cval =  (((yval & 0x03) ^ 0x03) + 0x04C ) ; /* 76  */
	if (dval == 62)    cval =  (((yval & 0x03) ^ 0x03) + 0x050 ) ; /* 80  */
	if (dval == 48)    cval =  (((yval & 0x03) ^ 0x03) + 0x054 ) ; /* 84  */

    }

    // For TAG
    if (yval >= 4 && yval <= 7) {

	// TOP TOP TOP TOP
	//					       +------- Invert
	//					       :
	//					       :       +------ IO offset within subarray
	//					       :       :
	//					       :       :
	//	     +--- Pattern IO		       :       :
	//	     :	  or			       :       :
	//	     :	  RAM_DATA		       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     v				       v       v
	if (dval == 21)    cval =  (((yval & 0x03) ^ 0x03) + 0x054 ) ; /*  84  */
	if (dval == 22)    cval =  (((yval & 0x03) ^ 0x03) + 0x058 ) ; /*  88  */
	if (dval == 23)    cval =  (((yval & 0x03) ^ 0x03) + 0x05C ) ; /*  92  */
	if (dval == 24)    cval =  (((yval & 0x03) ^ 0x03) + 0x060 ) ; /*  96  */
	if (dval == 25)    cval =  (((yval & 0x03) ^ 0x03) + 0x064 ) ; /*  100 */
	if (dval == 26)    cval =  (((yval & 0x03) ^ 0x03) + 0x068 ) ; /*  104 */
	if (dval == 27)    cval =  (((yval & 0x03) ^ 0x03) + 0x06C ) ; /*  108 */
	if (dval == 28)    cval =  (((yval & 0x03) ^ 0x03) + 0x070 ) ; /*  112 */
	if (dval == 29)    cval =  (((yval & 0x03) ^ 0x03) + 0x074 ) ; /*  116 */
	if (dval == 30)    cval =  (((yval & 0x03) ^ 0x03) + 0x078 ) ; /*  120 */
	if (dval == 31)    cval =  (((yval & 0x03) ^ 0x03) + 0x07C ) ; /*  124 */
	if (dval == 32)    cval =  (((yval & 0x03) ^ 0x03) + 0x080 ) ; /*  128 */
	if (dval == 33)    cval =  (((yval & 0x03) ^ 0x03) + 0x084 ) ; /*  132 */
	if (dval == 34)    cval =  (((yval & 0x03) ^ 0x03) + 0x088 ) ; /*  136 */
	if (dval == 35)    cval =  (((yval & 0x03) ^ 0x03) + 0x08C ) ; /*  140 */
	if (dval == 0 )    cval =  (((yval & 0x03) ^ 0x03) + 0x090 ) ; /*  144 */
	if (dval == 1 )    cval =  (((yval & 0x03) ^ 0x03) + 0x094 ) ; /*  148 */
	if (dval == 2 )    cval =  (((yval & 0x03) ^ 0x03) + 0x098 ) ; /*  152 */
	if (dval == 3 )    cval =  (((yval & 0x03) ^ 0x03) + 0x09C ) ; /*  156 */
	if (dval == 4 )    cval =  (((yval & 0x03) ^ 0x03) + 0x0A0 ) ; /*  160 */
	if (dval == 5 )    cval =  (((yval & 0x03) ^ 0x03) + 0x0A4 ) ; /*  164 */
	if (dval == 6 )    cval =  (((yval & 0x03) ^ 0x03) + 0x0A8 ) ; /*  168 */
	if (dval == 7 )    cval =  (((yval & 0x03) ^ 0x03) + 0x0AC ) ; /*  172 */
	if (dval == 8 )    cval =  (((yval & 0x03) ^ 0x03) + 0x0B0 ) ; /*  176 */
	if (dval == 9 )    cval =  (((yval & 0x03) ^ 0x03) + 0x0B4 ) ; /*  180 */
	if (dval == 10)    cval =  (((yval & 0x03) ^ 0x03) + 0x0B8 ) ; /*  184 */
	if (dval == 11)    cval =  (((yval & 0x03) ^ 0x03) + 0x0BC ) ; /*  188 */
	if (dval == 12)    cval =  (((yval & 0x03) ^ 0x03) + 0x0C0 ) ; /*  192 */

	// BOT BOT BOT BOT
	//					       +------- Invert
	//					       :
	//					       :       +------ IO offset within subarray
	//					       :       :
	//					       :       :
	//	     +--- Pattern IO		       :       :
	//	     :	  or			       :       :
	//	     :	  RAM_DATA		       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     :				       :       :
	//	     v				       v       v
	if (dval == 36)    cval =  (((yval & 0x03) ^ 0x03) + 0x058 ) ; /*   88	 */
	if (dval == 37)    cval =  (((yval & 0x03) ^ 0x03) + 0x05C ) ; /*   92	 */
	if (dval == 38)    cval =  (((yval & 0x03) ^ 0x03) + 0x060 ) ; /*   96	 */
	if (dval == 39)    cval =  (((yval & 0x03) ^ 0x03) + 0x064 ) ; /*   100  */
	if (dval == 40)    cval =  (((yval & 0x03) ^ 0x03) + 0x068 ) ; /*   104  */
	if (dval == 41)    cval =  (((yval & 0x03) ^ 0x03) + 0x06C ) ; /*   108  */
	if (dval == 42)    cval =  (((yval & 0x03) ^ 0x03) + 0x070 ) ; /*   112  */
	if (dval == 43)    cval =  (((yval & 0x03) ^ 0x03) + 0x074 ) ; /*   116  */
	if (dval == 44)    cval =  (((yval & 0x03) ^ 0x03) + 0x078 ) ; /*   120  */
	if (dval == 45)    cval =  (((yval & 0x03) ^ 0x03) + 0x07C ) ; /*   124  */
	if (dval == 46)    cval =  (((yval & 0x03) ^ 0x03) + 0x080 ) ; /*   128  */
	if (dval == 47)    cval =  (((yval & 0x03) ^ 0x03) + 0x084 ) ; /*   132  */
	if (dval == 48)    cval =  (((yval & 0x03) ^ 0x03) + 0x088 ) ; /*   136  */
	if (dval == 49)    cval =  (((yval & 0x03) ^ 0x03) + 0x08C ) ; /*   140  */
	if (dval == 50)    cval =  (((yval & 0x03) ^ 0x03) + 0x090 ) ; /*   144  */
	if (dval == 51)    cval =  (((yval & 0x03) ^ 0x03) + 0x094 ) ; /*   148  */
	if (dval == 52)    cval =  (((yval & 0x03) ^ 0x03) + 0x098 ) ; /*   152  */
	if (dval == 53)    cval =  (((yval & 0x03) ^ 0x03) + 0x09C ) ; /*   156  */
	if (dval == 54)    cval =  (((yval & 0x03) ^ 0x03) + 0x0A0 ) ; /*   160  */
	if (dval == 55)    cval =  (((yval & 0x03) ^ 0x03) + 0x0A4 ) ; /*   164  */
	if (dval == 56)    cval =  (((yval & 0x03) ^ 0x03) + 0x0A8 ) ; /*   168  */
	if (dval == 57)    cval =  (((yval & 0x03) ^ 0x03) + 0x0AC ) ; /*   172  */
	if (dval == 58)    cval =  (((yval & 0x03) ^ 0x03) + 0x0B0 ) ; /*   176  */
	if (dval == 59)    cval =  (((yval & 0x03) ^ 0x03) + 0x0B4 ) ; /*   180  */
	if (dval == 60)    cval =  (((yval & 0x03) ^ 0x03) + 0x0B8 ) ; /*   184  */
	if (dval == 61)    cval =  (((yval & 0x03) ^ 0x03) + 0x0BC ) ; /*   188  */
	if (dval == 62)    cval =  (((yval & 0x03) ^ 0x03) + 0x0C0 ) ; /*   192  */
	if (dval == 63)    cval =  (((yval & 0x03) ^ 0x03) + 0x0C4 ) ; /*   196  */

    }

    //$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      
    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);
   
    if (!(cval>=0 && cval<=199 && rval>=0 && rval<=255)) {
      	printf ("\nti_T512_core1_topo_scram: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

 int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for T512_core1\n\n");

   FILE *ofp = fopen(fname,"w");

   fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
   //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",(128),(8),(64),(256),(200));
     
   for (int yy = 0; yy < 8; yy++)
     for (int dd = 0; dd < 64; dd++)
           for (int xx = 0; xx < (128); xx++) {
                if (!ti_T512_core1_topo_scram(xx,yy,dd,row,col)) {
		   result = FAIL;
		   fprintf(ofp,"ERROR");
		}
                if (yy >= 0 && yy <= 3) {
                   if (dd >= 0   && dd <= 5 )  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* DATA */
                   if (dd >= 13  && dd <= 42)  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /*      */
                   if (dd >= 46  && dd <= 48)  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /*      */
                   if (dd >= 59  && dd <= 62)  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /*      */
                }
		if (yy >= 4 && yy <= 7) {
                   if (dd >= 0   && dd <= 12)  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* TAG */
                   if (dd >= 21  && dd <= 63)  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /*     */
                }

           }
  fclose (ofp);
  return result;
}

int main(int argc, char *argv[])
{
  char filename[BUFSIZE];

  if (argc != 2) {
	printf ("T512_core1::ERROR - improper arguments passed\n");
	printf ("USAGE => \"T512_core1 <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}
