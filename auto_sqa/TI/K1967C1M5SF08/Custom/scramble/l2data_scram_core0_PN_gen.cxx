//******************************************************************************
//
//  File : l2data_scram_core0_PN_gen.cxx
//
//   Revision History:
//   ------------------
//   When	Who	What
//   11/04/03	HaiT	Created Original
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
/*  ********************  l2data_core0     ************************************  */
/*  ***************************************************************************  */
/*

   CR Space             C11  C10  C9  C8  C7  C6  C5  C4  C3  C2  C1  C0
   XYD Space            DA5  DA4  DA3 DA2 DA1 DA0 X12 Y4  Y3  Y2  Y1  Y0
                                                      A18 A17 A16 A8  A7 ---> RAM_ADDR
	
   CR Space             R11  R10  R9  R8  R7  R6  R5  R4  R3  R2  R1  R0
   XYD Space       X12  X11  X10  X9  X8  X7  X6  X5  X4  X3  X2  X1  X0
 		   A0   A2   A4   A3  A6  A5  A15 A14 A13 A12 A11 A10 A9 ---> RAM_ADDR
    
*/
static boolean ti_l2data_core0_topo_scram (int xval, int yval, int dval, int &rval, int &cval)
{
    int bank_group,chunk_bit,l_block,l_block_inv,s_block,s_block_inv,bit4;
    
    int dbit5,dbit4,dbit2,dgroup,dblock,dblock_inv;
    
    /* for DEBUG */
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: x=%d, y=%d, d=%d ",xval,yval,dval);

    xval &= 0x1FFF;                          /*  Clear all un-used bits for row     */
    yval &= 0x1F;                            /*  Clear all un-used bits for column  */
    dval &= 0x3F;                            /*  Clear all un-used bits for data    */
    
    bank_group = (((xval & 0x1000)>>12)) ;   /*  banks = 0 if bank 4-7    */
                                             /*        = 1 if bank 0-3    */

    
    
    chunk_bit = ((xval & 0x0800)>>11) ;                         /* chunk_bit = 0 if xval = 0    -> 2047 / 4096 -> 6143 */
                                                                /* chunk_bit = 1 if xval = 2048 -> 4095 / 6144 -> 8191 */
								
								
                                                                /*                       <---------- bank 0-3 -------><----------- bank 4-7 -------> */
                                                                /*                       <-- chunk0 --><--- chunk1 --><--- chunk0 --><--- chunk1 --> */
    l_block = (((xval & 0x0400)>>9) | ((xval & 0x0200)>>9)) ;   /* l_block = 0 if xval = 0    -> 511  / 2048 -> 2559 / 4096 -> 4607 / 6144 -> 6655 */
                                                                /*           1 if xval = 512  -> 1023 / 2560 -> 3071 / 4608 -> 5119 / 6656 -> 7167 */
                                                                /*           2 if xval = 1024 -> 1535 / 3072 -> 3583 / 5120 -> 5631 / 7168 -> 7679 */
                                                                /*           3 if xval = 1536 -> 2047 / 3584 -> 4095 / 5632 -> 6143 / 7680 -> 8191 */
    l_block_inv = ((l_block & 0x0003) ^ 0x0003) ;    

    s_block = (((xval & 0x0100)>>7) | ((xval & 0x0080)>>7)) ;   /*                              */

    s_block_inv = ((s_block & 0x0003) ^ 0x0003) ;    
    
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: bank_group =%d ",bank_group);
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: chunk_bit =%d ",chunk_bit);
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: l_block =%d ",l_block);
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: l_block_inv =%d ",l_block_inv);
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: s_block =%d ",s_block);
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: s_block_inv =%d ",s_block_inv);
    
//    if (DEBUG) printf ("\nti_l2data_core0_topo_scram:           xval =%d ",xval);
//    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: xval_AND_0x07F =%d ",(xval & 0x07F));
//    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: xval_AND_0x07F_inv =%d ",((xval & 0x07F)^ 0x07F)  );
   
    
    
    bit4 = ((yval & 0x10)>>4);                                 /* Bit4 = #000 if yval =   0->15   */
                                                               /*      = #001 if yval =  16->31   */
							       
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: bit4=%d ",bit4);
     
    // ***************************************************************************************************************************************************
     
    if (bit4 == 0) {

        // CHUNK = 0 TOP HALF     
	if (chunk_bit == 0) {
	     
	     if (l_block == 3) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 3)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 0) + (0x000)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 0) + (0x000)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 0) + (0x000)) ;
                         if (s_block == 0)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 0) + (0x000)) ;     
             }
	     if (l_block == 2) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 0)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 1) + (0x000)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 1) + (0x000)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 1) + (0x000)) ;
                         if (s_block == 3)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 1) + (0x000)) ;     
             }
	     if (l_block == 1) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 3)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 2) + (0x000)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 2) + (0x000)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 2) + (0x000)) ;
                         if (s_block == 0)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 2) + (0x000)) ;     
             }
	     if (l_block == 0) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 0)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 3) + (0x000)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 3) + (0x000)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 3) + (0x000)) ;
                         if (s_block == 3)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 3) + (0x000)) ;     
             }
	      
	   
	}
	

        // CHUNK= 1 BOTTOM HALF  
	if (chunk_bit == 1) {  

	     if (l_block == 0) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 3)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 0) + (0x800)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 0) + (0x800)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 0) + (0x800)) ;
                         if (s_block == 0)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 0) + (0x800)) ;     
             }
	     if (l_block == 1) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 0)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 1) + (0x800)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 1) + (0x800)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 1) + (0x800)) ;
                         if (s_block == 3)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 1) + (0x800)) ;     
             }
	     if (l_block == 2) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 3)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 2) + (0x800)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 2) + (0x800)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 2) + (0x800)) ;
                         if (s_block == 0)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 2) + (0x800)) ;     
             }
	     if (l_block == 3) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 0)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 3) + (0x800)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 3) + (0x800)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 3) + (0x800)) ;
                         if (s_block == 3)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 3) + (0x800)) ;     
             }
	                                                     
 	}
	
    }
       
    // ***************************************************************************************************************************************************
    
    if (bit4 == 1) {
    
//     Modified below line for new doc about ECC bits    
//    if (  ((dval >= 0 && dval <= 4) && (xval >= 4096 && xval <= 8191))   ||   ((dval >= 5 && dval <= 8) && (xval >= 0 && xval <= 4095))  ) {

      if (  ((dval >= 9 && dval <= 13))   ||   ((dval >= 14 && dval <= 17))  ) {

   
        // CHUNK = 0 TOP HALF     
	if (chunk_bit == 0) {
 	     
	     if (l_block == 3) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 3)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 0) + (0x000)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 0) + (0x000)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 0) + (0x000)) ;
                         if (s_block == 0)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 0) + (0x000)) ;     
             }
	     if (l_block == 2) {
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 0)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 1) + (0x000)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 1) + (0x000)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 1) + (0x000)) ;
                         if (s_block == 3)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 1) + (0x000)) ;     
             }
	     if (l_block == 1) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 3)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 2) + (0x000)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 2) + (0x000)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 2) + (0x000)) ;
                         if (s_block == 0)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 2) + (0x000)) ;     
             }
	     if (l_block == 0) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 0)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 3) + (0x000)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 3) + (0x000)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 3) + (0x000)) ;
                         if (s_block == 3)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 3) + (0x000)) ;     
             }
	      
	   
	}

        // CHUNK= 1 BOTTOM HALF  
	if (chunk_bit == 1) {  

	     if (l_block == 0) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 3)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 0) + (0x800)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 0) + (0x800)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 0) + (0x800)) ;
                         if (s_block == 0)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 0) + (0x800)) ;     
             }
	     if (l_block == 1) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 0)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 1) + (0x800)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 1) + (0x800)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 1) + (0x800)) ;
                         if (s_block == 3)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 1) + (0x800)) ;     
             }
	     if (l_block == 2) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 3)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 2) + (0x800)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 2) + (0x800)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 2) + (0x800)) ;
                         if (s_block == 0)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 2) + (0x800)) ;     
             }
	     if (l_block == 3) {	     
                         //                                                        +--- Invert
			 //                                                        :
			 //                                                        :             +----- Small_block offset (0x080)
			 //                                                        :             :
                         //                                                        :             :               +---- Large_block offset (0x200)
                         //                                                        :             :               : 
                         //                                                        :             :               :             +----- Chunk offset (0x800)
                         //                                                        :             :               :             :
                         //                                                        v             v               v             v
	                 // 
                         if (s_block == 0)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 0) + ((0x200) * 3) + (0x800)) ;
                         if (s_block == 1)               rval = (((xval & 0x07F)        ) + ((0x080) * 1) + ((0x200) * 3) + (0x800)) ;
                         if (s_block == 2)               rval = (((xval & 0x07F) ^ 0x07F) + ((0x080) * 2) + ((0x200) * 3) + (0x800)) ;
                         if (s_block == 3)               rval = (((xval & 0x07F)        ) + ((0x080) * 3) + ((0x200) * 3) + (0x800)) ;     
             }
	                                                     
 	}
	
      }
 
    }

    // ***************************************************************************************************************************************************
   
    if (DEBUG) printf ("\nti_l2data_core0_topo_scram: rval=%d ",rval);
   
  
    // BANK 7-4
    if (bank_group == 0 ) {
    
       	   //                                                 +-- Invert
	   //                                                 :
	   //                                                 :                 +--- offset within subarray for each bit (#0x10 = 16 columns)
	   //                                                 :                 :
	   //                                                 :                 :               +--- bank offset (#0x120 = 288 colums)
	   //                                                 :                 :               :
	   //                                                 :                 :               :
	   //                                                 :                 :               :
	   //                                                 v                 v               v   
	   // ------------------------------- BANK 7 -------------------------------------------------------
	   if (dval == 63 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 1 )  + (0x120 * 0)  )    ; 
	   if (dval == 62 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 2 )  + (0x120 * 0)  )    ; 
	   if (dval == 61 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 3 )  + (0x120 * 0)  )    ; 
	   if (dval == 60 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 4 )  + (0x120 * 0)  )    ; 
	   if (dval == 59 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 5 )  + (0x120 * 0)  )    ; 
	   if (dval == 58 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 6 )  + (0x120 * 0)  )    ; 
	   if (dval == 57 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 7 )  + (0x120 * 0)  )    ; 
	   if (dval == 56 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 8 )  + (0x120 * 0)  )    ; 
		
	   if (dval == 48 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 9 )  + (0x120 * 0)  )    ; 
	   if (dval == 49 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 10)  + (0x120 * 0)  )    ; 
	   if (dval == 50 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 11)  + (0x120 * 0)  )    ; 
	   if (dval == 51 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 12)  + (0x120 * 0)  )    ; 
	   if (dval == 52 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 13)  + (0x120 * 0)  )    ; 
	   if (dval == 53 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 14)  + (0x120 * 0)  )    ; 
	   if (dval == 54 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 15)  + (0x120 * 0)  )    ; 
	   if (dval == 55 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 16)  + (0x120 * 0)  )    ;
           // Updated dval=8 to dval=17 02-09-2004 
//	   if (dval == 17 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 0)  )    ;
	   // ------------------------------- BANK 6 -------------------------------------------------------
	   if (dval == 47 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 1 )  + (0x120 * 1)  )    ; 
	   if (dval == 46 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 2 )  + (0x120 * 1)  )    ; 
	   if (dval == 45 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 3 )  + (0x120 * 1)  )    ; 
	   if (dval == 44 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 4 )  + (0x120 * 1)  )    ; 
	   if (dval == 43 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 5 )  + (0x120 * 1)  )    ; 
	   if (dval == 42 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 6 )  + (0x120 * 1)  )    ; 
	   if (dval == 41 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 7 )  + (0x120 * 1)  )    ; 
	   if (dval == 40 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 8 )  + (0x120 * 1)  )    ; 
		
	   if (dval == 32 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 9 )  + (0x120 * 1)  )    ; 
	   if (dval == 33 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 10)  + (0x120 * 1)  )    ; 
	   if (dval == 34 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 11)  + (0x120 * 1)  )    ; 
	   if (dval == 35 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 12)  + (0x120 * 1)  )    ; 
	   if (dval == 36 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 13)  + (0x120 * 1)  )    ; 
	   if (dval == 37 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 14)  + (0x120 * 1)  )    ; 
	   if (dval == 38 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 15)  + (0x120 * 1)  )    ; 
	   if (dval == 39 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 16)  + (0x120 * 1)  )    ; 
           // Updated dval=7 to dval=16 02-09-2004 
//	   if (dval == 16 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 1)  )    ; 
	   // ------------------------------- BANK 5 -------------------------------------------------------
 	   if (dval == 31 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 1 )  + (0x120 * 2)  )    ; 
	   if (dval == 30 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 2 )  + (0x120 * 2)  )    ; 
	   if (dval == 29 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 3 )  + (0x120 * 2)  )    ; 
	   if (dval == 28 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 4 )  + (0x120 * 2)  )    ; 
	   if (dval == 27 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 5 )  + (0x120 * 2)  )    ; 
	   if (dval == 26 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 6 )  + (0x120 * 2)  )    ; 
	   if (dval == 25 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 7 )  + (0x120 * 2)  )    ; 
	   if (dval == 24 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 8 )  + (0x120 * 2)  )    ; 
		
	   if (dval == 16 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 9 )  + (0x120 * 2)  )    ; 
	   if (dval == 17 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 10)  + (0x120 * 2)  )    ; 
	   if (dval == 18 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 11)  + (0x120 * 2)  )    ; 
	   if (dval == 19 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 12)  + (0x120 * 2)  )    ; 
	   if (dval == 20 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 13)  + (0x120 * 2)  )    ; 
	   if (dval == 21 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 14)  + (0x120 * 2)  )    ; 
	   if (dval == 22 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 15)  + (0x120 * 2)  )    ; 
	   if (dval == 23 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 16)  + (0x120 * 2)  )    ; 
           // Updated dval=6 to dval=15 02-09-2004 
//	   if (dval == 15 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 2)  )    ; 
	   // ------------------------------- BANK 4 -------------------------------------------------------
 	   if (dval == 15 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 1 )  + (0x120 * 3)  )    ; 
	   if (dval == 14 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 2 )  + (0x120 * 3)  )    ; 
	   if (dval == 13 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 3 )  + (0x120 * 3)  )    ; 
	   if (dval == 12 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 4 )  + (0x120 * 3)  )    ; 
	   if (dval == 11 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 5 )  + (0x120 * 3)  )    ; 
	   if (dval == 10 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 6 )  + (0x120 * 3)  )    ; 
	   if (dval == 9  && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 7 )  + (0x120 * 3)  )    ; 
	   if (dval == 8  && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 8 )  + (0x120 * 3)  )    ; 
		
	   if (dval == 0  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 9 )  + (0x120 * 3)  )    ; 
	   if (dval == 1  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 10)  + (0x120 * 3)  )    ; 
	   if (dval == 2  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 11)  + (0x120 * 3)  )    ; 
	   if (dval == 3  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 12)  + (0x120 * 3)  )    ; 
	   if (dval == 4  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 13)  + (0x120 * 3)  )    ; 
	   if (dval == 5  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 14)  + (0x120 * 3)  )    ; 
	   if (dval == 6  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 15)  + (0x120 * 3)  )    ; 
	   if (dval == 7  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 16)  + (0x120 * 3)  )    ; 
           // Updated dval=5 to dval=14 02-09-2004 
//	   if (dval == 14 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 3)  )    ; 
	   // ----------------------------------------------------------------------------------------------
   
    }

    // BANK 3-0
    if (bank_group == 1 ) {
    
       	   //                                                 +-- Invert
	   //                                                 :
	   //                                                 :                 +--- offset within subarray for each bit (#0x10 = 16 columns)
	   //                                                 :                 :
	   //                                                 :                 :               +--- bank offset (#0x120 = 288 colums)
	   //                                                 :                 :               :
	   //                                                 :                 :               :           +------ bank_group offset (#0x480 = 1152 columns)
	   //                                                 :                 :               :           :
	   //                                                 v                 v               v           v
	   // ------------------------------- BANK 3 -------------------------------------------------------
	   if (dval == 63 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 1 )  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 62 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 2 )  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 61 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 3 )  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 60 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 4 )  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 59 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 5 )  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 58 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 6 )  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 57 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 7 )  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 56 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 8 )  + (0x120 * 0) + (0x480) )    ; 
		
	   if (dval == 48 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 9 )  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 49 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 10)  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 50 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 11)  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 51 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 12)  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 52 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 13)  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 53 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 14)  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 54 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 15)  + (0x120 * 0) + (0x480) )    ; 
	   if (dval == 55 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 16)  + (0x120 * 0) + (0x480) )    ; 
           // Updated dval=4 to dval=13 02-09-2004 
//	   if (dval == 13 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 0) + (0x480) )    ; 
	   // ------------------------------- BANK 2 -------------------------------------------------------
	   if (dval == 47 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 1 )  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 46 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 2 )  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 45 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 3 )  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 44 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 4 )  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 43 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 5 )  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 42 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 6 )  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 41 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 7 )  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 40 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 8 )  + (0x120 * 1) + (0x480) )    ; 
		
	   if (dval == 32 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 9 )  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 33 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 10)  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 34 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 11)  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 35 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 12)  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 36 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 13)  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 37 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 14)  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 38 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 15)  + (0x120 * 1) + (0x480) )    ; 
	   if (dval == 39 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 16)  + (0x120 * 1) + (0x480) )    ; 
           // Updated dval=3 to dval=12 02-09-2004 
//	   if (dval == 12 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 1) + (0x480) )    ; 
	   // ------------------------------- BANK 1 -------------------------------------------------------
 	   if (dval == 31 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 1 )  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 30 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 2 )  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 29 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 3 )  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 28 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 4 )  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 27 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 5 )  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 26 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 6 )  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 25 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 7 )  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 24 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 8 )  + (0x120 * 2) + (0x480) )    ; 
		
	   if (dval == 16 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 9 )  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 17 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 10)  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 18 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 11)  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 19 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 12)  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 20 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 13)  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 21 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 14)  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 22 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 15)  + (0x120 * 2) + (0x480) )    ; 
	   if (dval == 23 && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 16)  + (0x120 * 2) + (0x480) )    ; 
           // Updated dval=2 to dval=11 02-09-2004 
//	   if (dval == 11 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 2) + (0x480) )    ; 
	   // ------------------------------- BANK 0 -------------------------------------------------------
           // Updated dval=1 to dval=10 02-09-2004 
// 	   if (dval == 10 && bit4 == 1)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 0 )  + (0x120 * 3) + (0x480) )    ; 	   
 	   if (dval == 15 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 1 )  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 14 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 2 )  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 13 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 3 )  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 12 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 4 )  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 11 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 5 )  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 10 && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 6 )  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 9  && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 7 )  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 8  && bit4 == 0)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 8 )  + (0x120 * 3) + (0x480) )    ; 
		
	   if (dval == 0  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 9 )  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 1  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 10)  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 2  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 11)  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 3  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 12)  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 4  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 13)  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 5  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 14)  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 6  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 15)  + (0x120 * 3) + (0x480) )    ; 
	   if (dval == 7  && bit4 == 0)  cval = ( ((yval & 0x0F)       ) + (0x10 * 16)  + (0x120 * 3) + (0x480) )    ; 
           // Updated dval=0 to dval=9 02-09-2004 
//	   if (dval == 9  && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 3) + (0x480) )    ; 
	   // ----------------------------------------------------------------------------------------------
    
    }
     
    if (dval == 17 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 0)  )    ;
    if (dval == 16 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 1)  )    ; 
    if (dval == 15 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 2)  )    ; 
    if (dval == 14 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 3)  )    ; 
    if (dval == 13 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 0) + (0x480) )    ; 
    if (dval == 12 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 1) + (0x480) )    ; 
    if (dval == 11 && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 2) + (0x480) )    ; 
    if (dval == 10 && bit4 == 1)  cval = ( ((yval & 0x0F) ^ 0x0F) + (0x10 * 0 )  + (0x120 * 3) + (0x480) )    ; 	   
    if (dval == 9  && bit4 == 1)  cval = ( ((yval & 0x0F)       ) + (0x10 * 17)  + (0x120 * 3) + (0x480) )    ; 
        
    /*for DEBUG*/
    if (DEBUG) printf ("-> row=%d, col=%d", rval,cval);
   
    if (!(cval>=0 && cval<=2303 && rval>=0 && rval<=4095)) {
      	printf ("\nti_l2data_core0_topo_scram: value out of bounds:row=%d, col=%d",rval,cval);
	return FALSE;
    }

 return TRUE;
}

int SimTransform (char * fname) {
  int result = PASS;
  int row,col;

  if (DEBUG) printf("SimTransform: Simulating fails for l2data_core0\n\n");

   FILE *ofp = fopen(fname,"w");

   fprintf(ofp, "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n");
   //Note:  These values need to match up with memory descriptor. 
  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",8192,32,64,4096,2304);
     

   for (int yy = 0; yy < 32; yy++)
     for (int dd = 0; dd < 64; dd++)
         for (int xx = 0; xx < (8192); xx++) {
	   
                if (!ti_l2data_core0_topo_scram(xx,yy,dd,row,col)) {
		   result = FAIL;
		   fprintf(ofp,"ERROR");
		}
 		
		// RAM_DATA <9:63> has only 16 columns
		if (yy <= 15)  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col);
		
                // Updated below 2 lines below on 02-09-2004 for new doc about ECC bits
 		if ((dd >= 9 && dd <= 17) && (yy >= 16 && yy <= 31) && (xx >= 0 && xx <= 4095))  fprintf(ofp, "%d\t%d\t%d\t%d\t%d\n",xx,yy,dd,row,col);
 	
            }
  fclose (ofp);
  return result;
}

int main(int argc, char *argv[])
{
  char filename[BUFSIZE];

  if (argc != 2) {
	printf ("l2data_core0::ERROR - improper arguments passed\n");
	printf ("USAGE => \"L2data_core0 <output_filename>\"\n");
	exit (0);
  }

  strcpy(filename,argv[1]);

  SimTransform(filename);

}
