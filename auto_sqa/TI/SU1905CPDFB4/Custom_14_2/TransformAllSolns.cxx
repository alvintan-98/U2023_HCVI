// ****************************************************************************
// * LTX FUSION VX250 Memory Test Program - V1.0
// * Suported in enVision R10.8.3.1  - released in Kfab 1/30/2002
// *
// * TI PROPRIETARY - The code whithin this file is the property of 
// * Texas Instruments, Incorporated  - Sat Jan 19 12:05:03 CST 2002
// *
// * TESTER MODEL: LTX FUSION VX250 250 MHz
// * TESTER FILE: NIAU32A1/PUTFILENAMEHERE.cxx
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
#include "RedundancySupport.hxx"

//Declared, initialized and filled during TIredundancy
//Solutions are available here through this vehicle.
extern evS_RedundancyContainer RedundancyInfo;

 
// ---------------------------- PRE-SOLUTIONS ----------------------------------------------
//************************************************************************************************************************************
//*						Pre Repair Unique Solution Conversion
//************************************************************************************************************************************

static int ti_dcache_core0_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core0_row_offset = 0;
    int dcache_core0_col_offset = 0;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core0_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core0_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core0_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core0_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core1_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core1_row_offset = 256;
    int dcache_core1_col_offset = 576;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core1_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core1_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core1_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core1_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core2_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core2_row_offset = 512;
    int dcache_core2_col_offset = 1152;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core2_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core2_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core2_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core2_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core3_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core3_row_offset = 768;
    int dcache_core3_col_offset = 1728;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core3_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core3_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core3_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core3_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core4_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core4_row_offset = 1024;
    int dcache_core4_col_offset = 2304;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core4_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core4_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core4_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core4_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core5_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core5_row_offset = 1280;
    int dcache_core5_col_offset = 2880;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core5_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core5_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core5_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core5_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core6_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core6_row_offset = 1536;
    int dcache_core6_col_offset = 3456;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core6_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core6_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core6_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core6_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core7_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core7_row_offset = 1792;
    int dcache_core7_col_offset = 4032;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core7_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core7_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core7_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core7_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core0_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core0_row_offset = 3000;
    int icache_core0_col_offset = 5000;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core0_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core0_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core0_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core0_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core1_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core1_row_offset = 3512;
    int icache_core1_col_offset = 6088;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core1_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core1_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core1_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core1_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core2_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core2_row_offset = 4024;
    int icache_core2_col_offset = 7176;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core2_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core2_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core2_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core2_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core3_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core3_row_offset = 4536;
    int icache_core3_col_offset = 8264;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core3_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core3_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core3_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core3_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core4_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core4_row_offset = 5048;
    int icache_core4_col_offset = 9352;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core4_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core4_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core4_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core4_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core5_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core5_row_offset = 5560;
    int icache_core5_col_offset = 10440;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core5_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core5_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core5_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core5_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core6_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core6_row_offset = 6072;
    int icache_core6_col_offset = 11528;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core6_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core6_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core6_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core6_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core7_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core7_row_offset = 6584;
    int icache_core7_col_offset = 12616;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core7_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core7_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core7_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core7_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}

static int ti_sctag0_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int sctag0_row_offset = 8000;
    int sctag0_col_offset = 14000;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( sctag0_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag0_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( sctag0_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag0_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_sctag1_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int sctag1_row_offset = 9536;
    int sctag1_col_offset = 16688;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( sctag1_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag1_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( sctag1_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag1_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_sctag2_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int sctag2_row_offset = 11072;
    int sctag2_col_offset = 19376;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( sctag2_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag2_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( sctag2_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag2_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_sctag3_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int sctag3_row_offset = 12608;
    int sctag3_col_offset = 22064;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( sctag3_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag3_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( sctag3_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag3_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_scdata3_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int scdata3_row_offset = 51864;
    int scdata3_col_offset = 69928;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( scdata3_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata3_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( scdata3_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata3_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_scdata2_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int scdata2_row_offset = 39576;
    int scdata2_col_offset = 54952;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( scdata2_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata2_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( scdata2_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata2_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_scdata1_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int scdata1_row_offset = 27288;
    int scdata1_col_offset = 39976;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( scdata1_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata1_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( scdata1_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata1_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_scdata0_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int scdata0_row_offset = 15000;
    int scdata0_col_offset = 25000;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( scdata0_row_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata0_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( scdata0_col_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata0_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
// ---------------------------- POST-SOLUTIONS ----------------------------------------------
//************************************************************************************************************************************
//*						Post Repair Unique Solution Conversion
//************************************************************************************************************************************
static int ti_dcache_core0_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core0_row_post_offset = 100000;
    int dcache_core0_col_post_offset = 100000;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core0_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core0_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core0_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core0_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core1_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core1_row_post_offset = 100256;
    int dcache_core1_col_post_offset = 100576;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core1_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core1_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core1_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core1_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core2_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core2_row_post_offset = 100512;
    int dcache_core2_col_post_offset = 101152;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core2_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core2_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core2_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core2_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core3_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core3_row_post_offset = 100768;
    int dcache_core3_col_post_offset = 101728;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core3_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core3_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core3_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core3_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core4_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core4_row_post_offset = 101024;
    int dcache_core4_col_post_offset = 102304;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core4_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core4_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core4_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core4_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core5_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core5_row_post_offset = 101280;
    int dcache_core5_col_post_offset = 102880;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core5_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core5_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core5_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core5_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core6_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core6_row_post_offset = 101536;
    int dcache_core6_col_post_offset = 103456;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core6_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core6_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core6_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core6_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_dcache_core7_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int dcache_core7_row_post_offset = 101792;
    int dcache_core7_col_post_offset = 104032;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( dcache_core7_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core7_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( dcache_core7_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_dcache_core7_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core0_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core0_row_post_offset = 103000;
    int icache_core0_col_post_offset = 105000;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core0_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core0_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core0_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core0_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core1_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core1_row_post_offset = 103512;
    int icache_core1_col_post_offset = 106088;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core1_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core1_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core1_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core1_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core2_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core2_row_post_offset = 104024;
    int icache_core2_col_post_offset = 107176;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core2_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core2_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core2_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core2_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core3_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core3_row_post_offset = 104536;
    int icache_core3_col_post_offset = 108264;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core3_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core3_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core3_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core3_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core4_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core4_row_post_offset = 105048;
    int icache_core4_col_post_offset = 109352;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core4_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core4_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core4_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core4_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core5_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core5_row_post_offset = 105560;
    int icache_core5_col_post_offset = 1010440;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core5_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core5_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core5_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core5_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core6_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core6_row_post_offset = 106072;
    int icache_core6_col_post_offset = 111528;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core6_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core6_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core6_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core6_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_icache_core7_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int icache_core7_row_post_offset = 106584;
    int icache_core7_col_post_offset = 112616;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( icache_core7_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core7_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( icache_core7_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_icache_core7_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}

static int ti_sctag0_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int sctag0_row_post_offset = 108000;
    int sctag0_col_post_offset = 114000;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( sctag0_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag0_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( sctag0_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag0_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_sctag1_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int sctag1_row_post_offset = 109536;
    int sctag1_col_post_offset = 116688;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( sctag1_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag1_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( sctag1_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag1_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_sctag2_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int sctag2_row_post_offset = 111072;
    int sctag2_col_post_offset = 119376;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( sctag2_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag2_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( sctag2_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag2_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_sctag3_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int sctag3_row_post_offset = 112608;
    int sctag3_col_post_offset = 122064;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( sctag3_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag3_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( sctag3_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_sctag3_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_scdata3_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int scdata3_row_post_offset = 151864;
    int scdata3_col_post_offset = 169928;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( scdata3_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata3_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( scdata3_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata3_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_scdata2_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int scdata2_row_post_offset = 139576;
    int scdata2_col_post_offset = 154952;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( scdata2_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata2_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( scdata2_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata2_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_scdata1_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int scdata1_row_post_offset = 127288;
    int scdata1_col_post_offset = 139976;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( scdata1_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata1_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( scdata1_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata1_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}
static int ti_scdata0_post_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int scdata0_row_post_offset = 115000;
    int scdata0_col_post_offset = 125000;
    switch (type) {
        case EVM_RowSoln:
             solnout = ( scdata0_row_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata0_post_soln_translate called >>>>>> Row-soln = %d  and  Row-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           
                
             return ( solnout);
             break;
        case EVM_ColSoln:
             solnout = ( scdata0_col_post_offset + soln);
                
             printf("******************************************************************************************\n");
             printf("<<<<<<< ti_scdata0_post_soln_translate called >>>>>> Column-soln = %d  and  Column-solnout = %d \n",soln,solnout);
             printf("******************************************************************************************\n");           

             return ( solnout);
             break;
    }
}



//--------------------Array of pointers to above Transform functions------------
EV_MemoryInfo ti_MemInfo[] = {
    { "Dcache_core0_bitmap_Redundancy"          , ti_dcache_core0_soln_translate },
    { "Dcache_core1_bitmap_Redundancy"          , ti_dcache_core1_soln_translate },
    { "Dcache_core2_bitmap_Redundancy"          , ti_dcache_core2_soln_translate },
    { "Dcache_core3_bitmap_Redundancy"          , ti_dcache_core3_soln_translate },
    { "Dcache_core4_bitmap_Redundancy"          , ti_dcache_core4_soln_translate },
    { "Dcache_core5_bitmap_Redundancy"          , ti_dcache_core5_soln_translate },
    { "Dcache_core6_bitmap_Redundancy"          , ti_dcache_core6_soln_translate },
    { "Dcache_core7_bitmap_Redundancy"          , ti_dcache_core7_soln_translate },
    { "Icache_core0_bitmap_Redundancy"          , ti_icache_core0_soln_translate },
    { "Icache_core1_bitmap_Redundancy"          , ti_icache_core1_soln_translate },
    { "Icache_core2_bitmap_Redundancy"          , ti_icache_core2_soln_translate },
    { "Icache_core3_bitmap_Redundancy"          , ti_icache_core3_soln_translate },
    { "Icache_core4_bitmap_Redundancy"          , ti_icache_core4_soln_translate },
    { "Icache_core5_bitmap_Redundancy"          , ti_icache_core5_soln_translate },
    { "Icache_core6_bitmap_Redundancy"          , ti_icache_core6_soln_translate },
    { "Icache_core7_bitmap_Redundancy"          , ti_icache_core7_soln_translate },
    { "sctag0_bitmap_Redundancy"                , ti_sctag0_soln_translate },
    { "sctag1_bitmap_Redundancy"                , ti_sctag1_soln_translate },
    { "sctag2_bitmap_Redundancy"                , ti_sctag2_soln_translate },    
    { "sctag3_bitmap_Redundancy"                , ti_sctag3_soln_translate },
    { "Scdata3_Global_BM"       	        , ti_scdata3_soln_translate },
    { "Scdata2_Global_BM"       	        , ti_scdata2_soln_translate },
    { "Scdata1_Global_BM"       	        , ti_scdata1_soln_translate },
    { "Scdata0_Global_BM"       	        , ti_scdata0_soln_translate },
    { "Dcache_core0_post_bitmap_Redundancy"     , ti_dcache_core0_post_soln_translate },
    { "Dcache_core1_post_bitmap_Redundancy"     , ti_dcache_core1_post_soln_translate },
    { "Dcache_core2_post_bitmap_Redundancy"     , ti_dcache_core2_post_soln_translate },
    { "Dcache_core3_post_bitmap_Redundancy"     , ti_dcache_core3_post_soln_translate },
    { "Dcache_core4_post_bitmap_Redundancy"     , ti_dcache_core4_post_soln_translate },
    { "Dcache_core5_post_bitmap_Redundancy"     , ti_dcache_core5_post_soln_translate },
    { "Dcache_core6_post_bitmap_Redundancy"     , ti_dcache_core6_post_soln_translate },
    { "Dcache_core7_post_bitmap_Redundancy"     , ti_dcache_core7_post_soln_translate },
    { "Icache_core0_post_bitmap_Redundancy"     , ti_icache_core0_post_soln_translate },
    { "Icache_core1_post_bitmap_Redundancy"     , ti_icache_core1_post_soln_translate },
    { "Icache_core2_post_bitmap_Redundancy"     , ti_icache_core2_post_soln_translate },
    { "Icache_core3_post_bitmap_Redundancy"     , ti_icache_core3_post_soln_translate },
    { "Icache_core4_post_bitmap_Redundancy"     , ti_icache_core4_post_soln_translate },
    { "Icache_core5_post_bitmap_Redundancy"     , ti_icache_core5_post_soln_translate },
    { "Icache_core6_post_bitmap_Redundancy"     , ti_icache_core6_post_soln_translate },
    { "Icache_core7_post_bitmap_Redundancy"     , ti_icache_core7_post_soln_translate },
    { "sctag0_post_bitmap"                      , ti_sctag0_post_soln_translate },
    { "sctag1_post_bitmap"                      , ti_sctag1_post_soln_translate },
    { "sctag2_post_bitmap"                      , ti_sctag2_post_soln_translate },    
    { "sctag3_post_bitmap"                      , ti_sctag3_post_soln_translate },
    { "Scdata3_Global_BM_Post"		        , ti_scdata3_post_soln_translate },
    { "Scdata2_Global_BM_Post"		        , ti_scdata2_post_soln_translate },
    { "Scdata1_Global_BM_Post"		        , ti_scdata1_post_soln_translate },
    { "Scdata0_Global_BM_Post"		        , ti_scdata0_post_soln_translate },
};

//--------------------Misc functions-----------------------------------------
int FindMem(const char *name)
{
    if (name != NULL) {
        for (int ii = 0; ii < EV_DIM (ti_MemInfo); ii++) {
            if (strstr (name, ti_MemInfo[ii].str))
                 return ii;
        }
    }
    return -1;
}

//--------------------------execute---------------------------------------------
tr_float_t TransformAllSolns::Execute( void )
{

   int32 NumberOfBids = RedundancyInfo.LargestDefined();
   for (int BId = 0; BId < NumberOfBids ; BId++) {
      evS_VMRedContArray &RDC = RedundancyInfo[BId];
      ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
      ev_SiteIterator nSites (&SelectedSites);
      for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {

        evS_VMRedContSite &SiteRedunInfo = RDC[site -1];

        int mem_num = FindMem(SiteRedunInfo.GetBitmapName()); 
        if (mem_num < 0) {
	   //EV_ASSERT1(0,"TransformAllSolns::ERROR - Couldn't find a solution transform function \
           //	       for %s\nPlease add one, list it in ti_MemInfo array, and recompile.\n",
           //	       SiteRedunInfo.GetBitmapName()); 
   	   //	return(( tr_float_t )1.0 ); 
	
	   continue;
	   
        }
	
	// This is set/run all the name of arrays you defined above
        int (*t_func)(EV_RedunSolType &, int, int &) = ti_MemInfo[mem_num].redsoln_func;

        int NumSolns = SiteRedunInfo.Largest_assigned();

        for (int soln = 0; soln < NumSolns; soln++) {
          int32 ret = 0; EV_RedunSolType SolnType; int32 Value;
          SiteRedunInfo.GetSoln(soln, SolnType, Value);
	  if (Value > -1) { //Valid solution
            int32  elem = t_func(SolnType, Value, ret);
            if (!(SiteRedunInfo.SetSoln(soln, SolnType, ret))) {
              printf("ERROR - DoRedundancy: Couldn't write array level solution");
              return EV_Error;
	    }
          }
        }
 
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

