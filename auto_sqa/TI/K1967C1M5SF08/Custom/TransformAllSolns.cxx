// ****************************************************************************    
// * LTX FUSION VX250 Memory Test Program - V1.0    
// * Suported in enVision R10.8.3.1  - released in Kfab 1/30/2002    
// *    
// * TI PROPRIETARY - The code whithin this file is the property of     
// * Texas Instruments, Incorporated  - Sat Jan 19 12:05:03 CST 2002    
// *    
// * TESTER MODEL: LTX FUSION VX250 250 MHz    
// * TESTER FILE: JAGU33A1/PUTFILENAMEHERE.cxx    
// *    
// * Functions Declared:    
// * Functions called:    
// * Globals used:    
// * Dependencies:    
// * Comments:    
// *    
// *    
// * PLEASE BE COURTEOUS TO YOUR COLLEAGUES, please log any changes here,     
// * and add the same comments when you check the file in.  There are    
// * scripts running that use these comments.  Thanks.    
// *    
//******************************************************************************    
//    
//  Module : TransformAllSolns.cxx    
//  Purpose: Source file for TransformAllSolns    
//    
//******************************************************************************    
    
// IMPORT LIBRARIES ************************************************************    
    
#include "TransformAllSolns.hxx"    
#include "TransformAllSolns.mid"    
#include "TIRedundancySupport.hxx"    
const int   BUFSIZE = 4096;

//Declared, initialized and filled during TIredundancy    
//Solutions are available here through this vehicle.    
extern evS_RedundancyContainer RedundancyInfo;    
    
boolean UpdateSoln2(char * Spec, int value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

      sprintf(ExprToSend, "%d -> %s",value,Spec);

   if (InstantExpr((const char *)Spec, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {
	 printf("Set Spec in Transform:  %s\n\n",ExprToSend); 
         return TRUE;
       }
   } else { 
	printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}
     
// ---------------------------- PRE-SOLUTIONS ----------------------------------------------    
    
static int ti_t512_11_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_11_row_offset = 0;    
    int t512_11_col_offset = 0;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_11_row_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_11_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_11_col_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_11_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_12_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_12_row_offset = 256;    
    int t512_12_col_offset = 400;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_12_row_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_12_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_12_col_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_12_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_13_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_13_row_offset = 512;    
    int t512_13_col_offset = 800;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_13_row_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_13_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_13_col_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_13_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_21_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_21_row_offset = 768;    
    int t512_21_col_offset = 1200;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_21_row_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_21_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_21_col_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_21_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_22_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_22_row_offset = 1024;    
    int t512_22_col_offset = 1600;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_22_row_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_22_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_22_col_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_22_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_23_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_23_row_offset = 1280;    
    int t512_23_col_offset = 2000;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_23_row_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_23_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_23_col_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_23_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_dcache0_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int dcache_row_offset = 1536;    
    int dcache_col_offset = 2400;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( dcache_row_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_dcache0_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( dcache_col_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_dcache0_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_dcache1_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int dcache_row_offset = 3584;    
    int dcache_col_offset = 7008;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( dcache_row_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_dcache1_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:    
	     solnout = ( dcache_col_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_dcache1_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_icache0_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int icache_row_offset = 5632;    
    int icache_col_offset = 11616;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( icache_row_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_icache0_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
              
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( icache_col_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_icache0_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_icache1_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int icache_row_offset = 8704;    
    int icache_col_offset = 17760;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( icache_row_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_icache1_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( icache_col_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_icache1_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_l2dt0_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int l2dt_row_offset = 11776;    
    int l2dt_col_offset = 23904;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( l2dt_row_offset + soln);    
     
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2dt0_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( l2dt_col_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2dt0_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_l2dt1_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int l2dt_row_offset = 44544;    
    int l2dt_col_offset = 97632;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( l2dt_row_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2dt1_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( l2dt_col_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2dt1_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_l2tag_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int l2tag_row_offset = 77312;    
    int l2tag_col_offset = 171360;      
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( l2tag_row_offset + soln);    
                      
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2tag_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( l2tag_col_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2tag_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_l3tag_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int l3tag_row_offset = 81408;    
    int l3tag_col_offset = 179040;      
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( l3tag_row_offset + soln);    
                      
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l3tag_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( l3tag_col_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l3tag_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
     
// ---------------------------- POST-SOLUTIONS ----------------------------------------------    
    
static int ti_t512_11_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_11_row_post_offset = 500000 ;    
    int t512_11_col_post_offset = 500000 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_11_row_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_11_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_11_col_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_11_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_12_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_12_row_post_offset = 500256 ;    
    int t512_12_col_post_offset = 500400 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_12_row_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_12_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_12_col_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_12_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_13_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_13_row_post_offset = 500512 ;    
    int t512_13_col_post_offset = 500800 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_13_row_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_13_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_13_col_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_13_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_21_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_21_row_post_offset = 500768 ;    
    int t512_21_col_post_offset = 501200 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_21_row_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_21_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_21_col_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_21_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_22_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_22_row_post_offset = 501024 ;    
    int t512_22_col_post_offset = 501600 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_22_row_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_22_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_22_col_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_22_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_t512_23_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int t512_23_row_post_offset = 501280 ;    
    int t512_23_col_post_offset = 502000 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( t512_23_row_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_23_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( t512_23_col_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_t512_23_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_dcache0_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int dcache_row_post_offset = 501536 ;    
    int dcache_col_post_offset = 502400 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( dcache_row_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_dcache0_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
                    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( dcache_col_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_dcache0_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_dcache1_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int dcache_row_post_offset = 503584 ;    
    int dcache_col_post_offset = 507008 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( dcache_row_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_dcache1_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:    
	     solnout = ( dcache_col_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_dcache1_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}    
static int ti_icache0_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int icache_row_post_offset = 505632 ;    
    int icache_col_post_offset = 511616 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( icache_row_post_offset + soln);    
                    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_icache0_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
              
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( icache_col_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_icache0_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_icache1_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int icache_row_post_offset = 508704 ;    
    int icache_col_post_offset = 517760 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( icache_row_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_icache1_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:    
             solnout = ( icache_col_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_icache1_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_l2dt0_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int l2dt_row_post_offset = 511776 ;    
    int l2dt_col_post_offset = 523904 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( l2dt_row_post_offset + soln);    
     
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2dt0_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( l2dt_col_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2dt0_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_l2dt1_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int l2dt_row_post_offset = 544544 ;    
    int l2dt_col_post_offset = 597632 ;    
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( l2dt_row_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2dt1_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( l2dt_col_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2dt1_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_l2tag_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int l2tag_row_post_offset = 577312 ;    
    int l2tag_col_post_offset = 671360 ;      
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( l2tag_row_post_offset + soln);    
                      
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2tag_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( l2tag_col_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l2tag_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}     
static int ti_l3tag_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {    
    int l3tag_row_post_offset = 581408 ;    
    int l3tag_col_post_offset = 679040 ;      
    switch (type) {    
        case EVM_RowSoln:    
             solnout = ( l3tag_row_post_offset + soln);    
                      
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l3tag_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
        case EVM_ColSoln:		    
             solnout = ( l3tag_col_post_offset + soln);    
    
             printf("******************************************************************************************\n");    
             printf("<<<<<<< ti_l3tag_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);    
             printf("******************************************************************************************\n");               
    
             return ( solnout);    
                 
    }    
}      
//--------------------Array of pointers to above Transform functions------------    
EV_MemoryInfo ti_MemInfo[] = {    
    
// Pre-solutions    
    { "T512_11_bitmap_Redundancy"     			, ti_t512_11_soln_translate },    
    { "T512_12_bitmap_Redundancy"     			, ti_t512_12_soln_translate },    
    { "T512_13_bitmap_Redundancy"     			, ti_t512_13_soln_translate },    
    { "T512_21_bitmap_Redundancy"     			, ti_t512_21_soln_translate },    
    { "T512_22_bitmap_Redundancy"     			, ti_t512_22_soln_translate },    
    { "T512_23_bitmap_Redundancy"     			, ti_t512_23_soln_translate },    
    { "Icache_core0_bitmap_Redundancy"			, ti_icache0_soln_translate },    
    { "Icache_core1_bitmap_Redundancy"			, ti_icache1_soln_translate },    
    { "Dcache_core0_bitmap_Redundancy"			, ti_dcache0_soln_translate },    
    { "Dcache_core1_bitmap_Redundancy"			, ti_dcache1_soln_translate },    
    { "L2dt_core0_bitmap_Redundancy"  			, ti_l2dt0_soln_translate   },    
    { "L2dt_core1_bitmap_Redundancy"  			, ti_l2dt1_soln_translate   },    
    { "L2tag_bitmap_Redundancy"       			, ti_l2tag_soln_translate   },    
    { "L3tag_way03_bitmap_Redundancy" 			, ti_l3tag_soln_translate   },    
    { "T512_11_post_bitmap_Redundancy"                 , ti_t512_11_post_soln_translate },    
    { "T512_12_post_bitmap_Redundancy"                 , ti_t512_12_post_soln_translate },    
    { "T512_13_post_bitmap_Redundancy"                 , ti_t512_13_post_soln_translate },    
    { "T512_21_post_bitmap_Redundancy"                 , ti_t512_21_post_soln_translate },    
    { "T512_22_post_bitmap_Redundancy"                 , ti_t512_22_post_soln_translate },    
    { "T512_23_post_bitmap_Redundancy"                 , ti_t512_23_post_soln_translate },    
    { "Icache_core0_post_bitmap_Redundancy"            , ti_icache0_post_soln_translate },    
    { "Icache_core1_post_bitmap_Redundancy"            , ti_icache1_post_soln_translate },    
    { "Dcache_core0_post_bitmap_Redundancy"            , ti_dcache0_post_soln_translate },    
    { "Dcache_core1_post_bitmap_Redundancy"            , ti_dcache1_post_soln_translate },    
    { "L2dt_core0_post_bitmap_Redundancy"              , ti_l2dt0_post_soln_translate   },    
    { "L2dt_core1_post_bitmap_Redundancy"              , ti_l2dt1_post_soln_translate   },    
    { "L2tag_post_bitmap_Redundancy"                   , ti_l2tag_post_soln_translate   },    
    { "L3tag_way03_post_bitmap_Redundancy"  	       , ti_l3tag_post_soln_translate   },    
};    
    
//--------------------Misc functions-----------------------------------------    
int FindMem(const char *name)    
{    
    if (name != NULL) {    
        for (int ii = 0; ii < EV_DIM (ti_MemInfo); ii++) {   
            if (strstr (name, ti_MemInfo[ii].str)) {   
               //   printf("\n TI_MemINFO has returned the value = %d \n",ii);
                 return ii;    
            }
        }    
    }    
    return -1;    
}    
    
//--------------------------execute---------------------------------------------    
tr_float_t TransformAllSolns::Execute( void )    
{    
    
   int32 NumberOfBids = RedundancyInfo.LargestDefined();    
  //  printf("\n THe Total # of Bitmaps = %d \n", NumberOfBids);
   int rownum = 0; int colnum = 0;
   char ExprToSend[BUFSIZE];
   for (int BId = 0; BId < NumberOfBids ; BId++) {    
     // printf(" \n For BitMap ID # %d \n", BId);
      evS_VMRedContArray &RDC = RedundancyInfo[BId];    
      ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites    
      ev_SiteIterator nSites (&SelectedSites);    
      for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {    
       // printf(" \n The number of sites are being Executed \n ");
    
        evS_VMRedContSite &SiteRedunInfo = RDC[site -1];    
    
        int mem_num = FindMem(SiteRedunInfo.GetBitmapName());     
      //  if (mem_num < 0) {    
	   // printf("TransformSolns::ERROR - Couldn't find a solution transform function \    
           	       // for %s\nPlease add one, list it in ti_MemInfo array, and recompile.\n",    
           	       // SiteRedunInfo.GetBitmapName());     
   	   	// return(( tr_float_t )1.0 );     
	//   printf("\n ERROR IN BITMAP NAME, Please add one, list it in ti_MemInfo array \n"); 
	   // continue;    
	       
      //  }    
	    
	// This is set/run all the name of arrays you defined above    
        int (*t_func)(EV_RedunSolType &, int, int &) = ti_MemInfo[mem_num].redsoln_func;    
    
        int NumSolns = SiteRedunInfo.Largest_assigned();    
        for (int soln = 0; soln < NumSolns; soln++) {    
          int32 ret = 0; EV_RedunSolType SolnType; int32 Value;    
          SiteRedunInfo.GetSoln(soln, SolnType, Value);    
	  if (Value > -1) { //Valid solution    
            int32  elem = t_func(SolnType, Value, ret);    
                 //  printf("\n AFTER THE elem  = %d \n ", elem);
                 if (SolnType==EVM_RowSoln) {
                        if (rownum <64){
                        	sprintf(ExprToSend, "ROW%d",rownum);
                        	UpdateSoln2(ExprToSend,Value);
           			printf("\n Row Value = %d \n" , Value);
                        	rownum=rownum +1;
                        } else { return((int32 )5); }
                 }
                 else if (SolnType==EVM_ColSoln) {
                        if (colnum < 64) {
                        	sprintf(ExprToSend, "COL%d",colnum);
                        	UpdateSoln2(ExprToSend,Value);
           			printf("\n Col Value = %d \n" , Value);
                        	colnum= colnum+1;
                         } else { return((int32 )5); }

                 }   // Solntype
            if (!(SiteRedunInfo.SetSoln(soln, SolnType, ret))) {    
              printf("ERROR - DoRedundancy: Couldn't write array level solution");    
              return EV_Error;    
	    }    
          }  // Valid Soln    
        }  // for NumSolns    
      //Delete the repair info after use.
      // SiteRedunInfo.ZapSolns();
      } //for each site    
   } //For each BID    
    
   return(( tr_float_t )0.0 ); // default return.  Need to be replaced by programmer    
} // TransformAllSolns::Execute */    
    
//------------------------------------------------------------------------------    
void TransformAllSolns::StartUp( void )    
{    
} // TransformAllSolns::StartUp */    
    
//------------------------------------------------------------------------------    
boolean TransformAllSolns::ParamCheck( void )    
{    
   return(( boolean )TRUE );  // default return; need to be replaced by programmer    
} // TransformAllSolns::ParamCheck */    
    
//------------------------------------------------------------------------------    
void TransformAllSolns::Reset( void )    
{    
} // TransformAllSolns::Reset */    
    
//------------------------------------------------------------------------------    
const char* TransformAllSolns::CompileDate( void )    
{    
   return( __DATE__ " " __TIME__ );    
} // TransformAllSolns::CompileDate */    
    
