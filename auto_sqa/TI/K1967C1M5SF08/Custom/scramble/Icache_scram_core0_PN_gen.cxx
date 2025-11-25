//******************************************************************************
//
//  File : icache_scram_core0_PN_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   10/01/03	Hai T	Initial developed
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
/*  *********************************ICACHE************************************  */
/*  ***************************************************************************  */
/* 
Six Column bits (C0-C5) = 2^6 = 64 Columns per bit
Seven Row Bits (R0-R7) = 2^8 = 256 Rows (Top and bottom arrays) per bit

   CR Space        C9    C8    C7    C6    C5    C4    C3    C2    C1    C0
   XYD Space       DA3   DA2   DA1   DA0   Y5    Y4    Y3    Y2    Y1    Y0
		                           RA4   RA3   RA16  RA15  RA5   RA14
	
   CR Space        R7    R6    R5    R4    R3    R2    R1    R0
   XYD Space       X7    X6    X5    X4    X3    X2    X1    X0
 		   RA6   RA13  RA12  RA11  RA10  RA9   RA8   RA7 
*/
 
static boolean ti_icache_topo_scram (int xval, int yval, int dval, int &rval, int &cval)
{
    int bit8;       /* Determine Top or Bottom */
    int bit4;       /* Determine the right half or left half of bit 9 or 25 */

    /*for DEBUG*/
    if (DEBUG) printf ("\nti_icache_topo_scram: x=%d, y=%d, d=%d ",xval,yval,dval);

    // Make sure remove any un-wanted bits 
    dval &= 0x3F;
    yval &= 0x3F;
    xval &= 0xFF;

     /*                 <--- --->                                           <--- --->                                                                                    */
    /***************************************************************************************************/
    /*   16,   19,   22,xx  #    26,   29,   37,   40 #    35,   32,   13,   10 # xx ,   06,   03,   00 #   <------ PHYSICAL LOCATION FOR RAM_DATA's W/ R127 - R0	*/
    /*   16,   19,   22,xx  #    26,   29,   37,   40 #    35,   32,   13,   10 # xx ,   06,   03,   00 #   <------ PHYSICAL LOCATION FOR RAM_DATA's W/ R0   - R127	*/
    /***************************************************************************************************/
    /*   17,   20,   23,25l #    27,   30,   38,   41 #    36,   33,   14,   11 #  9l,   07,   04,   01 #   <------ PHYSICAL LOCATION FOR RAM_DATA's W/ R127 - R0	*/
    /*   17,   20,   23,25l #    27,   30,   38,   41 #    36,   33,   14,   11 #  9l,   07,   04,   01 #   <------ PHYSICAL LOCATION FOR RAM_DATA's W/ R0   - R127	*/
    /***************************************************************************************************/
    /*   18,   21,   24,25r #    28,   31,   39,   42 #    xx,   34,   15,   12 #  9r,   08,   05,   02 #   <------ PHYSICAL LOCATION FOR RAM_DATA's W/ R127 - R0	*/
    /*   18,   21,   24,25r #    28,   31,   39,   42 #    xx,   34,   15,   12 #  9r,   08,   05,   02 #   <------ PHYSICAL LOCATION FOR RAM_DATA's W/ R0   - R127	*/
    /***************************************************************************************************/
   
    bit8 = ((xval & 0x080)>>7) ;               /* bit8 = 0 if  0   =< xval <= 127  */
                                               /* bit8 = 1 if  128 =< xval <= 255  */

    bit4 = ((yval & 0x020)>>5) ;               /* bit4 = 0 if  0  =< yval <= 31  */
                                               /* bit4 = 1 if  32 =< yval <= 63  */
					       
    if (DEBUG) printf ("\nti_icache_topo_scram: bit8 = %d  ,  bit4 = %d",bit8,bit4);
   
    // For top half (Need offset & invert)   
    if (!(bit8)) {
         //                                                                                      +---------- Invert  
         //                                                                                      :
         //                                                                                      :       +------ offset in row direction
         //                                                                                      :       :	 
         //                                                                                      :       :
         //                                                                                      V       v 
         if (dval ==  0 || dval ==  3 || dval ==  6              )     rval = (((xval & 0x7F) ^ 0x7F)  + 0   ) ;
         if (dval ==  1 || dval ==  4 || dval ==  7              )     rval = (((xval & 0x7F) ^ 0x7F)  + 256 ) ;
         if (dval ==  2 || dval ==  5 || dval ==  8              )     rval = (((xval & 0x7F) ^ 0x7F)  + 512 ) ;
         if (                            dval ==  9  && bit4 == 0)     rval = (((xval & 0x7F) ^ 0x7F)  + 256 ) ;
         if (                            dval ==  9  && bit4 == 1)     rval = (((xval & 0x7F) ^ 0x7F)  + 512 ) ;
 	 
         if (dval == 10 || dval == 13 || dval == 32 || dval == 35)     rval = (((xval & 0x7F) ^ 0x7F)  + 0   ) ;
         if (dval == 11 || dval == 14 || dval == 33 || dval == 36)     rval = (((xval & 0x7F) ^ 0x7F)  + 256 ) ;
         if (dval == 12 || dval == 15 || dval == 34              )     rval = (((xval & 0x7F) ^ 0x7F)  + 512 ) ;

         if (dval == 40 || dval == 37 || dval == 29 || dval == 26)     rval = (((xval & 0x7F) ^ 0x7F)  + 0   ) ;
         if (dval == 41 || dval == 38 || dval == 30 || dval == 27)     rval = (((xval & 0x7F) ^ 0x7F)  + 256 ) ;
         if (dval == 42 || dval == 39 || dval == 31 || dval == 28)     rval = (((xval & 0x7F) ^ 0x7F)  + 512 ) ;

         if (              dval == 22 || dval == 19 || dval == 16)     rval = (((xval & 0x7F) ^ 0x7F)  + 0   ) ;
         if (              dval == 23 || dval == 20 || dval == 17)     rval = (((xval & 0x7F) ^ 0x7F)  + 256 ) ;
         if (              dval == 24 || dval == 21 || dval == 18)     rval = (((xval & 0x7F) ^ 0x7F)  + 512 ) ;
         if (dval == 25 && bit4 ==  0                            )     rval = (((xval & 0x7F) ^ 0x7F)  + 256 ) ;
         if (dval == 25 && bit4 ==  1                            )     rval = (((xval & 0x7F) ^ 0x7F)  + 512 ) ;
    }  
  
    // For bottom half (Need offset)
    if (bit8) {
         //                                                                                     +------ offset in row direction
         //                                                                                     :
         //                                                                                     :
         //                                                                                     :
         //                                                                                     :
         //                                                                                     v
         if (dval ==  0 || dval ==  3 || dval ==  6              )     rval = ((xval & 0x7F)) + 128 ;
         if (dval ==  1 || dval ==  4 || dval ==  7              )     rval = ((xval & 0x7F)) + 384 ;
         if (dval ==  2 || dval ==  5 || dval ==  8              )     rval = ((xval & 0x7F)) + 640 ;
         if (                            dval ==  9 && bit4 ==  0)     rval = ((xval & 0x7F)) + 384 ;
         if (                            dval ==  9 && bit4 ==  1)     rval = ((xval & 0x7F)) + 640 ;
 	 
         if (dval == 10 || dval == 13 || dval == 32 || dval == 35)     rval = ((xval & 0x7F)) + 128 ;
         if (dval == 11 || dval == 14 || dval == 33 || dval == 36)     rval = ((xval & 0x7F)) + 384 ;
         if (dval == 12 || dval == 15 || dval == 34              )     rval = ((xval & 0x7F)) + 640 ;

         if (dval == 40 || dval == 37 || dval == 29 || dval == 26)     rval = ((xval & 0x7F)) + 128 ;
         if (dval == 41 || dval == 38 || dval == 30 || dval == 27)     rval = ((xval & 0x7F)) + 384 ;
         if (dval == 42 || dval == 39 || dval == 31 || dval == 28)     rval = ((xval & 0x7F)) + 640 ;

         if (              dval == 22 || dval == 19 || dval == 16)     rval = ((xval & 0x7F)) + 128 ;
         if (              dval == 23 || dval == 20 || dval == 17)     rval = ((xval & 0x7F)) + 384 ;
         if (              dval == 24 || dval == 21 || dval == 18)     rval = ((xval & 0x7F)) + 640 ;
         if (dval == 25 && bit4 ==  0                            )     rval = ((xval & 0x7F)) + 384 ;
         if (dval == 25 && bit4 ==  1                            )     rval = ((xval & 0x7F)) + 640 ;
    }
   
    //                                                                        +-------------- Invert  
    //                                                                        :             
    //                                                                        :       +------ offset in column direction
    //                                                                        :       :
    //                                                                        :       :
    //                                                                        v       v
    if (dval ==  0 || dval ==  1 || dval ==  2)     cval = (((yval & 0x3F)       )  + 896 + 32 + 32 ) ;  /* add 32 + 32 to make bit #9 and #25 assumingly having 64 cols as other bits  */
    if (dval ==  3 || dval ==  4 || dval ==  5)     cval = (((yval & 0x3F)       )  + 832 + 32 + 32 ) ;
    if (dval ==  6 || dval ==  7 || dval ==  8)     cval = (((yval & 0x3F)       )  + 768 + 32 + 32 ) ; 
    if (dval ==  9 && bit4 ==  0 && bit8 ==  0)     cval = (((yval & 0x1F)       )  + 736 + 32 + 32 ) ;  /* For col  0-31  TOP . Note use #1F (instead of #3F) for eleminating bit4 */
    if (dval ==  9 && bit4 ==  1 && bit8 ==  0)     cval = (((yval & 0x1F)       )  + 736 + 32 + 32 ) ;  /* For col 32-63  TOP . Note use #1F (instead of #3F) for eliminating bit4 */
    if (dval ==  9 && bit4 ==  0 && bit8 ==  1)     cval = (((yval & 0x1F)       )  + 736 + 32 + 32 ) ;  /* For col  0-31  BOT . Note use #1F (instead of #3F) for eliminating bit4 */
    if (dval ==  9 && bit4 ==  1 && bit8 ==  1)     cval = (((yval & 0x1F)       )  + 736 + 32 + 32 ) ;  /* For col 32-63  BOT . Note use #1F (instead of #3F) for eliminating bit4 */
	 
    if (dval == 10 || dval == 11 || dval == 12)     cval = (((yval & 0x3F) ^ 0x3F)  + 672 + 32 ) ;       /* add 32 to make bit #9 assumingly having 64 cols as other bits  */
    if (dval == 13 || dval == 14 || dval == 15)     cval = (((yval & 0x3F) ^ 0x3F)  + 608 + 32 ) ;       /* add 32 to make bit #9 assumingly having 64 cols as other bits  */
    if (dval == 32 || dval == 33 || dval == 34)     cval = (((yval & 0x3F) ^ 0x3F)  + 544 + 32 ) ;       /* add 32 to make bit #9 assumingly having 64 cols as other bits  */
    if (dval == 35 || dval == 36              )     cval = (((yval & 0x3F) ^ 0x3F)  + 480 + 32 ) ;       /* add 32 to make bit #9 assumingly having 64 cols as other bits  */
 
    if (dval == 40 || dval == 41 || dval == 42)     cval = (((yval & 0x3F)       )  + 416 + 32 ) ;       /* add 32 to make bit #9 assumingly having 64 cols as other bits  */
    if (dval == 37 || dval == 38 || dval == 39)     cval = (((yval & 0x3F)       )  + 352 + 32 ) ;       /* add 32 to make bit #9 assumingly having 64 cols as other bits  */
    if (dval == 29 || dval == 30 || dval == 31)     cval = (((yval & 0x3F)       )  + 288 + 32 ) ;       /* add 32 to make bit #9 assumingly having 64 cols as other bits  */
    if (dval == 26 || dval == 27 || dval == 28)     cval = (((yval & 0x3F)       )  + 224 + 32 ) ;       /* add 32 to make bit #9 assumingly having 64 cols as other bits  */

    if (dval == 25 && bit4 ==  0 && bit8 ==  0)     cval = (((yval & 0x1F) ^ 0x1F)  + 192 ) ;  /* For col  0-31  TOP . Note use #1F (instead of #3F) for eleminating bit4 */
    if (dval == 25 && bit4 ==  1 && bit8 ==  0)     cval = (((yval & 0x1F) ^ 0x1F)  + 192 ) ;  /* For col 32-63  TOP . Note use #1F (instead of #3F) for eleminating bit4 */
    if (dval == 25 && bit4 ==  0 && bit8 ==  1)     cval = (((yval & 0x1F) ^ 0x1F)  + 192 ) ;  /* For col  0-31  BOT . Note use #1F (instead of #3F) for eleminating bit4 */
    if (dval == 25 && bit4 ==  1 && bit8 ==  1)     cval = (((yval & 0x1F) ^ 0x1F)  + 192 ) ;  /* For col 32-63  BOT . Note use #1F (instead of #3F) for eleminating bit4 */
    if (dval == 22 || dval == 23 || dval == 24)     cval = (((yval & 0x3F) ^ 0x3F)  + 128 ) ;
    if (dval == 19 || dval == 20 || dval == 21)     cval = (((yval & 0x3F) ^ 0x3F)  + 64  ) ;
    if (dval == 16 || dval == 17 || dval == 18)     cval = (((yval & 0x3F) ^ 0x3F)  + 0   ) ;
 
    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);

    if (!(cval>=0 && cval<=1023 && rval>=0 && rval<=767)) {
      	printf ("\nti_icache_topo_scram: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

 int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for Icache\n\n");

   FILE *ofp = fopen(fname,"w");

   fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
   //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",(0x01<<8),(0x01<<6),(43),(768),(1024));
 
   for (int yy = 0; yy < 64; yy++)
     for (int dd = 0; dd < 43; dd++)
            for (int xx = 0; xx < (256); xx++) {
                if (!ti_icache_topo_scram(xx,yy,dd,row,col)) {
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
	printf ("Icache::ERROR - improper arguments passed\n");
	printf ("USAGE => \"Icache <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}

