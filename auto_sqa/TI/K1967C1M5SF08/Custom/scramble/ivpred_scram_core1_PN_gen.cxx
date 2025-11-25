//******************************************************************************
//
//  File : ivpred_scram_core1_PN_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   05/22/04	HaiT	Created Original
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
/*  ********************  IVPRED           ************************************  */
/*  ***************************************************************************  */
/*

   CR Space        C7  C6  C5  C4  C3  C2  C1  C0  ---> 144 columns
   XYD Space       DA2 DA1 DA0 Y4  Y3  Y2  Y1  Y0
		   	       A13 A12 A3  A2  A11 ---> RAM_ADDR
	
   CR Space        R6  R5  R4  R3  R2  R1  R0 ---> 128 rows
   XYD Space       X8  X7  X4  X3  X2  X1  X0
 		   A10 A9  A8  A7  A6  A5  A4 ---> RAM_ADDR
    
*/
static boolean ti_ivpred_topo_scram_core1 (int xval, int yval, int dval, int &rval, int &cval)
{

    int tmp , bit0_1 , bit2 , bit3 , bit4 ;
    int bit0_1_inv ;
    
    if (DEBUG) printf ("\nti_ivpred_topo_scram_core1: x=%d, y=%d, d=%d ",xval,yval,dval);

    xval &= 0x7F;                            /*  Clear all un-used bits for row     */
    yval &= 0x1F;                            /*  Clear all un-used bits for column  */
    dval &= 0x7;                             /*  Clear all un-used bits for data    */
       
    //                        +--- Invert
    //                        :
    //                        :
    //                        v
    //
    rval = (xval & 0x07F) ^ 0x07F ;
    
    if (DEBUG) printf ("\nti_ivpred_topo_scram_core1: rval=%d ",rval);
  
    bit0_1 = ((yval & 0x03)) ;
    bit2   = ((yval & 0x04)) ;
    bit3   = ((yval & 0x08)) ;
    bit4   = ((yval & 0x10)) ; 

    bit0_1_inv = ((bit0_1 & 0x03) ^ 0x03) ;
 
    tmp = (bit4 | bit3 | bit2 | bit0_1_inv) ;
    
    if (DEBUG) printf ("\nti_ivpred_topo_scram_core1: bit0_1 =%d, bit0_1_inv =%d, tmp =%d ",bit0_1,bit0_1_inv,tmp);
    //
    //                                       +--- offset for each IO
    //                                       :
    //                                       :               +--------- first column start at 
    //                                       :               :    +---- how many columns
    //                                       :               :    :
    //                                       v               v    v
    if (dval == 0)  cval = (tmp & 0x01F) + (0x000)    ; /*   0 --32 RAM_DATA_46 */
    if (dval == 1)  cval = (tmp & 0x01F) + (0x020)    ; /*  32 --32 RAM_DATA_47 */ 
    if (dval == 2) {
                    bit0_1 = ((yval & 0x01))    ;
                    bit2   = ((yval & 0x04)>>1) ;
                    bit3   = ((yval & 0x08)>>1) ;
                    bit4   = ((yval & 0x10)>>1) ; 
                    bit0_1_inv = ((bit0_1 & 0x01) ^ 0x01) ;
                    tmp = (bit4 | bit3 | bit2 | bit0_1_inv) ;
                    cval = (tmp & 0x01F) + (0x040)    ; /*  64 --16 RAM_DATA_50 */
     }
    if (dval == 3)  cval = (tmp & 0x01F) + (0x050)    ; /*  80 --32 RAM_DATA_48 */
    if (dval == 4)  cval = (tmp & 0x01F) + (0x070)    ; /* 112 --32 RAM_DATA_49 */ 
 
  
    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);
   
    if (!(cval>=0 && cval<=143 && rval>=0 && rval<=127)) {
      	printf ("\nti_ivpred_topo_scram_core1: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for ivpred\n\n");

  FILE *ofp = fopen(fname,"w");

  fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
  //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",128,32,5,128,144);
     

  for (int yy = 0; yy < 32; yy++)
     for (int dd = 0; dd < 5; dd++)
         for (int xx = 0; xx < (128); xx++) {
	   
                if (!ti_ivpred_topo_scram_core1(xx,yy,dd,row,col)) {
		   result = FAIL;
		   fprintf(ofp,"ERROR");
		}
		if (dd == 0 || dd == 1 || dd == 3 || dd == 4) {
		   fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col);
                }
		if (dd == 2 && col > 63 && col < 80) {
 		   if ((yy & 0x02) == 0)  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col);
                }
			
         }
  fclose (ofp);
  return result;
}

int main(int argc, char *argv[])
{
  char filename[BUFSIZE];

  if (argc != 2) {
	printf ("ivpred::ERROR - improper arguments passed\n");
	printf ("USAGE => \"ivpred <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}
