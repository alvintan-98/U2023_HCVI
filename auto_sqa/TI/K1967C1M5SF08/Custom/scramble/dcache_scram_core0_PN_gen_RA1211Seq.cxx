//******************************************************************************
//
//  File : dcache_scram_core0_PN_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   10/03/03	HaiT	Created Original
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
/*  ********************  DCACHE           ************************************  */
/*  ***************************************************************************  */
/*

   CR Space        C9  C8  C7  C6  C5  C4  C3  C2  C1  C0
   XYD Space       DA5 DA4 DA3 DA2 DA1 DA0 Y3  Y2  Y1  Y0
		   		       A13 A12 A11 A1  A0 ---> RAM_ADDR
	
   CR Space        R9  R8  R7  R6  R5  R4  R3  R2  R1  R0
   XYD Space       X9  X8  X7  X6  X5  X4  X3  X2  X1  X0
 		       A3  A2  A8  A6  A5  A4  A10 A9  A7 ---> RAM_ADDR
    
*/
static boolean ti_dcache_topo_scram (int xval, int yval, int dval, int &rval, int &cval)
{

    int tmp,bit8,bit7,bit4;
    int dbit5,dbit4,dbit2,dgroup,dblock,dblock_inv;
    
    /* for DEBUG */
    if (DEBUG) printf ("\nti_dcache_topo_scram: x=%d, y=%d, d=%d ",xval,yval,dval);

    xval &= 0x1FF;                           /*  Clear all un-used bits for row     */
    yval &= 0x1F;                            /*  Clear all un-used bits for column  */
    dval &= 0x3F;                            /*  Clear all un-used bits for data    */
    

    bit8 = ((xval  & 0x100)>>8) ;                              /* Bit8 = #0 if xval =   0->127  */
                                                               /*      = #0 if xval = 128->255  */
                                                               /*      = #1 if xval = 256->383  */
                                                               /*      = #1 if xval = 384->511  */
    if (DEBUG) printf ("\nti_dcache_topo_scram: bit8=%d ",bit8);


    bit7 = ((xval & 0x080)>>7) ;                               /* Bit7 = #0 if xval =   0->127  */
                                                               /*      = #1 if xval = 128->255  */
                                                               /*      = #0 if xval = 256->383  */
                                                               /*      = #1 if xval = 384->511  */
    if (DEBUG) printf ("\nti_dcache_topo_scram: bit7=%d ",bit7);
							       
							       
    bit4 = ((yval & 0x10)>>4);                                 /* Bit4 = #000 if yval =   0->15   */
                                                               /*      = #001 if yval =  16->31   */
							       
    if (DEBUG) printf ("\nti_dcache_topo_scram: bit4=%d ",bit4);
    
    if (bit4 == 0) {

        // TOP HALF                                                         
        if ( (dval >=  8 && dval <= 11) || (dval >= 40 && dval <= 43) ||
             (dval >= 12 && dval <= 15) || (dval >= 44 && dval <= 47) || 
	     (dval >= 24 && dval <= 27) || (dval >= 56 && dval <= 59) ||
 	     (dval >= 28 && dval <= 31) || (dval >= 60 && dval <= 63)    )  {

             //                                                        +--- Invert
             //                                                        :           +---- Array offset
             //                                                        :           : 
             //                                                        :           :         +----- Block offset
             //                                                        :           :         :
             //                                                        v           v         v
	     // Array 00
             if ((bit8 == 0 && bit7 == 0))   rval = (((xval & 0x07F) ^ 0x07F) + (0x000) + (0x000)) ;

	     // Array 01
             if ((bit8 == 0 && bit7 == 1))   rval = ((xval & 0x07F)           + (0x080) + (0x000)) ;

	     // Array 10
             if ((bit8 == 1 && bit7 == 0))   rval = (((xval & 0x07F) ^ 0x07F) + (0x100) + (0x000)) ;
 
	     // Array 11
             if ((bit8 == 1 && bit7 == 1))   rval = ((xval & 0x07F)           + (0x180) + (0x000)) ;	       
        }

        // BOTTOM HALF                                                         
        if ( (dval >=  0 && dval <=  3) || (dval >= 32 && dval <= 35) ||
             (dval >=  4 && dval <=  7) || (dval >= 36 && dval <= 39) ||
 	     (dval >= 16 && dval <= 19) || (dval >= 48 && dval <= 51) ||
	     (dval >= 20 && dval <= 23) || (dval >= 52 && dval <= 55)    )  {

             //                                                        +--- Invert
             //                                                        :           +---- Array offset
             //                                                        :           : 
             //                                                        :           :         +----- Block offset
             //                                                        :           :         :
             //                                                        v           v         v
	     // Array 00
             if ((bit8 == 0 && bit7 == 0))   rval = (((xval & 0x07F) ^ 0x07F) + (0x000) + (0x200)) ;

	     // Array 01
             if ((bit8 == 0 && bit7 == 1))   rval = ((xval & 0x07F)           + (0x080) + (0x200)) ;

	     // Array 10
             if ((bit8 == 1 && bit7 == 0))   rval = (((xval & 0x07F) ^ 0x07F) + (0x100) + (0x200)) ;
 
	     // Array 11
             if ((bit8 == 1 && bit7 == 1))   rval = ((xval & 0x07F)           + (0x180) + (0x200)) ;
        }
    }
    
    
    if (bit4 == 1) {

        // TOP HALF                                                         
        if ( (dval == 1) || (dval == 3) || (dval == 5) || (dval == 7) )  {

             //                                                        +--- Invert
             //                                                        :           +---- Array offset
             //                                                        :           : 
             //                                                        :           :         +----- Block offset
             //                                                        :           :         :
             //                                                        v           v         v
	     // Array 00
             if ((bit8 == 0 && bit7 == 0))   rval = (((xval & 0x07F) ^ 0x07F) + (0x000) + (0x000)) ;

	     // Array 01
             if ((bit8 == 0 && bit7 == 1))   rval = ((xval & 0x07F)           + (0x080) + (0x000)) ;

	     // Array 10
             if ((bit8 == 1 && bit7 == 0))   rval = (((xval & 0x07F) ^ 0x07F) + (0x100) + (0x000)) ;
 
	     // Array 11
             if ((bit8 == 1 && bit7 == 1))   rval = ((xval & 0x07F)           + (0x180) + (0x000)) ;	       
        }

        // BOTTOM HALF      
        if ( (dval == 0) || (dval == 2) || (dval == 4) || (dval == 6) )  {
 
             //                                                        +--- Invert
             //                                                        :           +---- Array offset
             //                                                        :           : 
             //                                                        :           :         +----- Block offset
             //                                                        :           :         :
             //                                                        v           v         v
	     // Array 00
             if ((bit8 == 0 && bit7 == 0))   rval = (((xval & 0x07F) ^ 0x07F) + (0x000) + (0x200)) ;

	     // Array 01
             if ((bit8 == 0 && bit7 == 1))   rval = ((xval & 0x07F)           + (0x080) + (0x200)) ;

	     // Array 10
             if ((bit8 == 1 && bit7 == 0))   rval = (((xval & 0x07F) ^ 0x07F) + (0x100) + (0x200)) ;
 
	     // Array 11
             if ((bit8 == 1 && bit7 == 1))   rval = ((xval & 0x07F)           + (0x180) + (0x200)) ;
        }
    }
   
    if (DEBUG) printf ("\nti_dcache_topo_scram: rval=%d ",rval);
  
    dbit5 = ((dval & 0x20)>>3) ;
    dbit4 = ((dval & 0x10)>>3) ;
    dbit2 = ((dval & 0x04)>>2) ;
    dgroup = (dbit5 | dbit4 | dbit2) ;           /*  64 IO is required dbit <5:0> .   Use dbit <5,4,2>   */
    dblock = (dval & 0x03) ;                     /*  64 IO is required dbit <5:0> .   Use dbit <1:0>   */
    dblock_inv = ((dval & 0x03) ^ 0x03) ;
   
    if (DEBUG) printf ("\nti_dcache_topo_scram: dgroup =%d ",dgroup);
    if (DEBUG) printf ("\nti_dcache_topo_scram: dblock =%d ",dblock);
    if (DEBUG) printf ("\nti_dcache_topo_scram: dblock_inv =%d ",dblock_inv);


    if (bit4 == 0) {
           if (DEBUG) printf ("In bit4 = 0 loop");
      	   //                                             +-- Invert
	   //
	   //                                             :                      +--- offset within quadrant for each bit
	   //
	   //                                             :                      :                      +--- quadrant offset 
	   //
	   //                                             :                      :                      :         +--- offset for extra bit (0:7)
	   //                                             :                      :                      :         :
	   //                                             v                      v                      v         v   
//         if (dgroup == 0)      cval = ( ((yval & 0x0F)       ) + ((dblock_inv * 16) * 2) + (0x010) + (0x1B0)  + (0x010)  )    ;       /*     RAM_DATA  0 - 3  ,  8 - 11   CORE 1  */
//         if (dgroup == 4)      cval = ( ((yval & 0x0F)       ) + ((dblock_inv * 16) * 2)           + (0x1B0)  + (0x010)  )    ;       /*     RAM_DATA 32 - 35 , 40 - 43   CORE 1  */ 
	     
	   if (dgroup == 0)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((dblock    * 16) * 2)            + (0x000)  + (0x000)  )    ;       /*     RAM_DATA  0 - 3  ,  8 - 11   CORE 0  */
	   if (dgroup == 4)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((dblock    * 16) * 2) + (0x010)  + (0x000)  + (0x000)  )    ;       /*     RAM_DATA 32 - 35 , 40 - 43   CORE 0  */   
           //
 	   //                                             +-- Invert
	   //
	   //                                             :                      +--- offset within quadrant for each bit
	   //
	   //                                             :                      :                      +--- quadrant offset 
	   //
	   //                                             :                      :                      :         +--- offset for extra bit (0:7)
	   //                                             :                      :                      :         :
	   //                                             v                      v                      v         v   
//         if (dgroup == 1)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((dblock    * 16) * 2)            + (0x120)  + (0x000)  )    ;       /*     RAM_DATA  4 - 7  , 12 - 15   CORE 1  */
//         if (dgroup == 5)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((dblock    * 16) * 2) + (0x010)  + (0x120)  + (0x000)  )    ;       /*     RAM_DATA 36 - 39 , 44 - 47   CORE 1  */   
	   
	   if (dgroup == 1)      cval = ( ((yval & 0x0F)       ) + ((dblock_inv * 16) * 2) + (0x010) + (0x090)  + (0x010)  )    ;       /*     RAM_DATA  4 - 7  , 12 - 15   CORE 0  */
	   if (dgroup == 5)      cval = ( ((yval & 0x0F)       ) + ((dblock_inv * 16) * 2)           + (0x090)  + (0x010)  )    ;       /*     RAM_DATA 36 - 39 , 44 - 47   CORE 0  */   
           //
  	   //                                             +-- Invert
	   //
	   //                                             :                      +--- offset within quadrant for each bit
	   //
	   //                                             :                      :                      +--- quadrant offset 
	   //
	   //                                             :                      :                      :         +--- offset for extra bit (0:7)
	   //                                             :                      :                      :         :
	   //                                             v                      v                      v         v   
//         if (dgroup == 2)      cval = ( ((yval & 0x0F)       ) + ((dblock_inv * 16) * 2) + (0x010) + (0x090)  + (0x010)  )    ;       /*     RAM_DATA 16 - 19 , 24 - 27   CORE 1  */
//         if (dgroup == 6)      cval = ( ((yval & 0x0F)       ) + ((dblock_inv * 16) * 2)           + (0x090)  + (0x010)  )    ;       /*     RAM_DATA 48 - 51 , 56 - 59   CORE 1  */ 

           if (dgroup == 2)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((dblock    * 16) * 2)            + (0x120)  + (0x000)  )    ;       /*     RAM_DATA 16 - 19 , 24 - 27   CORE 0  */
           if (dgroup == 6)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((dblock    * 16) * 2) + (0x010)  + (0x120)  + (0x000)  )    ;       /*     RAM_DATA 48 - 51 , 56 - 59   CORE 0  */   
  	   //                                             +-- Invert
	   //
	   //                                             :                      +--- offset within quadrant for each bit
	   //
	   //                                             :                      :                      +--- quadrant offset 
	   //
	   //                                             :                      :                      :         +--- offset for extra bit (0:7)
	   //                                             :                      :                      :         :
	   //                                             v                      v                      v         v   
//         if (dgroup == 3)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((dblock    * 16) * 2)            + (0x000)  + (0x000)  )    ;       /*     RAM_DATA 20 - 23 , 28 - 31   CORE 1  */
//         if (dgroup == 7)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((dblock    * 16) * 2) + (0x010)  + (0x000)  + (0x000)  )    ;       /*     RAM_DATA 52 - 55 , 60 - 63   CORE 1  */   

           if (dgroup == 3)      cval = ( ((yval & 0x0F)       ) + ((dblock_inv * 16) * 2) + (0x010) + (0x1B0)  + (0x010)  )    ;       /*     RAM_DATA 20 - 23 , 28 - 31   CORE 0  */
           if (dgroup == 7)      cval = ( ((yval & 0x0F)       ) + ((dblock_inv * 16) * 2)           + (0x1B0)  + (0x010)  )    ;       /*     RAM_DATA 52 - 55 , 60 - 63   CORE 0  */ 
    }
    
    if (bit4 == 1) {
           if (DEBUG) printf ("In bit4 = 1 loop");

 	   //                                             +-- Invert
	   //
	   //                                             :                      +--- offset within quadrant for each bit
	   //
	   //                                             :                      :                      +--- quadrant offset 
	   //
	   //                                             :                      :                      :         
	   //                                             :                      :                      :        
	   //                                             v                      v                      v    
//         if (dval == 0)      cval = ( ((yval & 0x0F)       )                                     + (0x1B0)   )    ;       /*     RAM_DATA 0   CORE 1  */
	   if (dval == 0)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((4          * 16) * 2)           + (0x000)   )    ;       /*     RAM_DATA 0   CORE 0  */   
 	   
//         if (dval == 1)      cval = ( ((yval & 0x0F)       )                                     + (0x1B0)   )    ;       /*     RAM_DATA 1   CORE 1  */   
	   if (dval == 1)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((4          * 16) * 2)           + (0x000)   )    ;       /*     RAM_DATA 1   CORE 0  */

//         if (dval == 4)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((4          * 16) * 2)           + (0x120)   )    ;       /*     RAM_DATA 4   CORE 1  */
           if (dval == 4)      cval = ( ((yval & 0x0F)       )                                     + (0x090)   )    ;       /*     RAM_DATA 4   CORE 0  */   
	   
//         if (dval == 5)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((4          * 16) * 2)           + (0x120)   )    ;       /*     RAM_DATA 5   CORE 1  */   
           if (dval == 5)      cval = ( ((yval & 0x0F)       )                                     + (0x090)   )    ;       /*     RAM_DATA 5   CORE 0  */
	   
//         if (dval == 2)      cval = ( ((yval & 0x0F)       )                                     + (0x090)   )    ;       /*     RAM_DATA 2   CORE 1  */
           if (dval == 2)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((4          * 16) * 2)           + (0x120)   )    ;       /*     RAM_DATA 2   CORE 0  */
	   
//         if (dval == 3)      cval = ( ((yval & 0x0F)       )                                     + (0x090)   )    ;       /*     RAM_DATA 3   CORE 1  */   
           if (dval == 3)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((4          * 16) * 2)           + (0x120)   )    ;       /*     RAM_DATA 3   CORE 0  */
	   
//         if (dval == 6)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((4          * 16) * 2)           + (0x000)   )    ;       /*     RAM_DATA 6   CORE 1  */
           if (dval == 6)      cval = ( ((yval & 0x0F)       )                                     + (0x1B0)   )    ;       /*     RAM_DATA 6   CORE 0  */   
	   
//         if (dval == 7)      cval = ( ((yval & 0x0F) ^ 0x0F) + ((4          * 16) * 2)           + (0x000)   )    ;       /*     RAM_DATA 7   CORE 1  */   
           if (dval == 7)      cval = ( ((yval & 0x0F)       )                                     + (0x1B0)   )    ;       /*     RAM_DATA 7   CORE 0  */
    }
    
    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);
   
    if (!(cval>=0 && cval<=575 && rval>=0 && rval<=1023)) {
      	printf ("\nti_dcache_topo_scram: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for Dcache\n\n");

   FILE *ofp = fopen(fname,"w");

   fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
   //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",512,32,64,1024,576);
     

   for (int yy = 0; yy < 32; yy++)
   for (int dd = 0; dd < 64; dd++)
         for (int xx = 0; xx < (512); xx++) {
	   
                if (!ti_dcache_topo_scram(xx,yy,dd,row,col)) {
		   result = FAIL;
		   fprintf(ofp,"ERROR");
		}
		
		// RAM_DATA <8:63> has only 16 columns
		if (yy <= 15)  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col);
		
		// RAM_DATA <0:7>  has only 32 columns
		if ( (yy >= 16) && (dd >= 0 && dd <= 7) )  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col);
	
            }
  fclose (ofp);
  return result;
}

int main(int argc, char *argv[])
{
  char filename[BUFSIZE];

  if (argc != 2) {
	printf ("Dcache::ERROR - improper arguments passed\n");
	printf ("USAGE => \"Dcache <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}

