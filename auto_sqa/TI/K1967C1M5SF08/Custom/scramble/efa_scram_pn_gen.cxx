//******************************************************************************
//
//  File : EFA_scram_PN_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   12/27/03	HaiT	Created Original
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
/*  ********************      EFA          ************************************  */
/*  ***************************************************************************  */
/*

   CR Space                  C4  C3  C2  C1  C0
   XYD Space                 DA3 DA2 DA1 DA0 Y0
		                             A0  
	
   CR Space              R5  R4  R3  R2  R1  R0
   XYD Space             X5  X4  X3  X2  X1  X0
 		         A10 A9  A8  A7  A6  A5    
*/
static boolean ti_EFA_topo_scram (int xval, int yval, int dval, int &rval, int &cval)
{
    int temp ;
           
    /* for DEBUG */
    if (DEBUG) printf ("\nti_EFA_topo_scram: x=%d, y=%d, d=%d ",xval,yval,dval);

    xval &= 0x3F;                                              /*  Clear all un-used bits for row     */
    yval &= 0x01;                                              /*  Clear all un-used bits for column  */
    dval &= 0x1F;                                              /*  Clear all un-used bits for data    */
 
    rval = (xval & 0x03F) ;
       
    if (DEBUG) printf ("\nti_EFA_topo_scram: rval=%d ",rval);

    //$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
 
    if (dval == 31)    cval =  ((yval & 0x01) + 0x000 ) ; /* 0   */
    if (dval == 30)    cval =  ((yval & 0x01) + 0x001 ) ; /* 1   */
    if (dval == 29)    cval =  ((yval & 0x01) + 0x002 ) ; /* 2   */
    if (dval == 28)    cval =  ((yval & 0x01) + 0x003 ) ; /* 3   */
    if (dval == 27)    cval =  ((yval & 0x01) + 0x004 ) ; /* 4   */
    if (dval == 26)    cval =  ((yval & 0x01) + 0x005 ) ; /* 5   */
    if (dval == 25)    cval =  ((yval & 0x01) + 0x006 ) ; /* 6   */
    if (dval == 24)    cval =  ((yval & 0x01) + 0x007 ) ; /* 7   */
    if (dval == 23)    cval =  ((yval & 0x01) + 0x008 ) ; /* 8   */
    if (dval == 22)    cval =  ((yval & 0x01) + 0x009 ) ; /* 9   */
    if (dval == 21)    cval =  ((yval & 0x01) + 0x00A ) ; /* 10  */
    if (dval == 20)    cval =  ((yval & 0x01) + 0x00B ) ; /* 11  */
    if (dval == 19)    cval =  ((yval & 0x01) + 0x00C ) ; /* 12  */
    if (dval == 18)    cval =  ((yval & 0x01) + 0x00D ) ; /* 13  */
    if (dval == 17)    cval =  ((yval & 0x01) + 0x00E ) ; /* 14  */
    if (dval == 16)    cval =  ((yval & 0x01) + 0x00F ) ; /* 15  */
    if (dval == 15)    cval =  ((yval & 0x01) + 0x010 ) ; /* 16  */
    if (dval == 14)    cval =  ((yval & 0x01) + 0x011 ) ; /* 17  */
    if (dval == 13)    cval =  ((yval & 0x01) + 0x012 ) ; /* 18  */
    if (dval == 12)    cval =  ((yval & 0x01) + 0x013 ) ; /* 19  */
    if (dval == 11)    cval =  ((yval & 0x01) + 0x014 ) ; /* 20  */
    if (dval == 10)    cval =  ((yval & 0x01) + 0x015 ) ; /* 21  */
    if (dval ==  9)    cval =  ((yval & 0x01) + 0x016 ) ; /* 22  */
    if (dval ==  8)    cval =  ((yval & 0x01) + 0x017 ) ; /* 23  */
    if (dval ==  7)    cval =  ((yval & 0x01) + 0x018 ) ; /* 24  */
    if (dval ==  6)    cval =  ((yval & 0x01) + 0x019 ) ; /* 25  */
    if (dval ==  5)    cval =  ((yval & 0x01) + 0x01A ) ; /* 26  */
    if (dval ==  4)    cval =  ((yval & 0x01) + 0x01B ) ; /* 27  */
    if (dval ==  3)    cval =  ((yval & 0x01) + 0x01C ) ; /* 28  */
    if (dval ==  2)    cval =  ((yval & 0x01) + 0x01D ) ; /* 29  */
    if (dval ==  1)    cval =  ((yval & 0x01) + 0x01E ) ; /* 30  */
    if (dval ==  0)    cval =  ((yval & 0x01) + 0x01F ) ; /* 31  */

    //$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      
    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);
   
    if (!(cval>=0 && cval<= 31 && rval>=0 && rval<=63)) {
      	printf ("\nti_EFA_topo_scram: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

 int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for EFA\n\n");

   FILE *ofp = fopen(fname,"w");

   fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
   //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",(64),(1),(32),(64),(32));
     
   for (int yy = 0; yy < 1; yy++)
     for (int dd = 0; dd < 32; dd++)
           for (int xx = 0; xx < (64); xx++) {
                if (!ti_EFA_topo_scram(xx,yy,dd,row,col)) {
		   result = FAIL;
		   fprintf(ofp,"ERROR");
		}
                fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col); /* DATA */
           }
  fclose (ofp);
  return result;
}

int main(int argc, char *argv[])
{
  char filename[BUFSIZE];

  if (argc != 2) {
	printf ("EFA::ERROR - improper arguments passed\n");
	printf ("USAGE => \"EFA <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}
