#include <RunTimeData.hxx>

//#include "REDDRAGONCalVector2Port.h"
#include "REDDRAGONCal2Port.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                     // for GNUPlotSV
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/complexMathSV.h"
#include "common/support/arrayManipulationSV.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"


#include <iostream> //For math testing purposes only

using namespace DCV;
using namespace REDDRAGON;


void Two_Port_Common::Build_12_error_terms (double* Twelve_terms_2_port_c, double* e_terms_1_port_src, double* e_terms_1_port_msr, double* e_2_terms)
//Pack up the full 12 term error model for 2 ports from 3 1-port error terms and remaining 6 2-port e-terms 
{ 
   Twelve_terms_2_port_c [2*EDF-0  ] = e_terms_1_port_src     [0];  // e00
   Twelve_terms_2_port_c [2*EDF+1  ] = e_terms_1_port_src     [1];  // e00
   Twelve_terms_2_port_c [2*ERF-0  ] = e_terms_1_port_src     [4];  // erf
   Twelve_terms_2_port_c [2*ERF+1  ] = e_terms_1_port_src     [5];  // erf
   Twelve_terms_2_port_c [2*ESF-0  ] = e_terms_1_port_src     [2];  // e11
   Twelve_terms_2_port_c [2*ESF+1  ] = e_terms_1_port_src     [3];  // e11

   Twelve_terms_2_port_c [2*E30_l-0] = e_2_terms              [0];  // e30
   Twelve_terms_2_port_c [2*E30_l+1] = e_2_terms              [1];  // e30
   Twelve_terms_2_port_c [2*ELF-0  ] = e_2_terms              [4];  // e22
   Twelve_terms_2_port_c [2*ELF+1  ] = e_2_terms              [5];  // e22
   Twelve_terms_2_port_c [2*ETF-0  ] = e_2_terms              [6];  // e10e32
   Twelve_terms_2_port_c [2*ETF+1  ] = e_2_terms              [7];  // e10e32
                                                        
   Twelve_terms_2_port_c [2*EDR-0  ] = e_terms_1_port_msr     [0];  // e33
   Twelve_terms_2_port_c [2*EDR+1  ] = e_terms_1_port_msr     [1];  // e33
   Twelve_terms_2_port_c [2*ERR_-0 ] = e_terms_1_port_msr     [4];  // err  -- e23e32
   Twelve_terms_2_port_c [2*ERR_+1 ] = e_terms_1_port_msr     [5];  // err  -- e23e32
   Twelve_terms_2_port_c [2*ESR-0  ] = e_terms_1_port_msr     [2];  // e22_r
   Twelve_terms_2_port_c [2*ESR+1  ] = e_terms_1_port_msr     [3];  // e22_r

   Twelve_terms_2_port_c [2*E03_l-0] = e_2_terms              [2];   // e03_
   Twelve_terms_2_port_c [2*E03_l+1] = e_2_terms              [3];   // e03_
   Twelve_terms_2_port_c [2*ELR-0  ] = e_2_terms              [8];   // e11r
   Twelve_terms_2_port_c [2*ELR+1  ] = e_2_terms              [9];   // e11r
   Twelve_terms_2_port_c [2*ETR-0  ] = e_2_terms              [10]; // e23e01
   Twelve_terms_2_port_c [2*ETR+1  ] = e_2_terms              [11]; // e23e01
}
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Two_Port_Common::ConvertToPolarForm(int msrRange, const bool isSwept)
{
    if(ReddragonTrace) cout << "---------------------------ConvertErrorTermsToPolarForm( " << numFreqs << ")----------------------- " << endl;

    for( int m = 0; m < numFreqs; m++ )
    {
        magS11meas[m] = (S11meas[2 * m] * S11meas[2 * m] + S11meas[2 * m + 1] * S11meas[2 * m + 1]) + 1e-21;
        phaseS11meas[m] = atan2(S11meas[2 * m + 1], S11meas[2 * m]);
        magS21meas[m] = (S21meas[2 * m] * S21meas[2 * m] + S21meas[2 * m + 1] * S21meas[2 * m + 1]) + 1e-21;
        phaseS21meas[m] = atan2(S21meas[2 * m + 1], S21meas[2 * m]);
        magS12meas[m] = (S12meas[2 * m] * S12meas[2 * m] + S12meas[2 * m + 1] * S12meas[2 * m + 1]) + 1e-21;
        phaseS12meas[m] = atan2(S12meas[2 * m + 1], S12meas[2 * m]);
        magS22meas[m] = (S22meas[2 * m] * S22meas[2 * m] + S22meas[2 * m + 1] * S22meas[2 * m + 1]) + 1e-21;
        phaseS22meas[m] = atan2(S22meas[2 * m + 1], S22meas[2 * m]);        

        magE22[m] = (e22[2 * m] * e22[2 * m] + e22[2 * m + 1] * e22[2 * m + 1]) + 1e-21;
        phaseE22[m] = atan2(e22[2 * m + 1], e22[2 * m]);
        magE10E32[m] = (e10e32[2 * m] * e10e32[2 * m] + e10e32[2 * m + 1] * e10e32[2 * m + 1]) + 1e-21;
        phaseE10E32[m] = atan2(e10e32[2 * m + 1], e10e32[2 * m]);
        magE11r[m] = (e11r[2 * m] * e11r[2 * m] + e11r[2 * m + 1] * e11r[2 * m + 1]) + 1e-21;
        phaseE11r[m] = atan2(e11r[2 * m + 1], e11r[2 * m]);
        magE23E01[m] = (e23e01[2 * m] * e23e01[2 * m] + e23e01[2 * m + 1] * e23e01[2 * m + 1]) + 1e-21;
        phaseE23E01[m] = atan2(e23e01[2 * m + 1], e23e01[2 * m]);

        if(!isSwept)
        {
            magE30  [m] = (e30[2 * m] * e30[2 * m] + e30[2 * m + 1] * e30[2 * m + 1]) + 1e-21;
            phaseE30[m] = atan2(e30[2 * m + 1], e30[2 * m]);

            magE03  [m] = (e03[2 * m] * e03[2 * m] + e03[2 * m + 1] * e03[2 * m + 1]) + 1e-21;
            phaseE03[m] = atan2(e03[2 * m + 1], e03[2 * m]);
        }
        
    }

    ArrayLog10(numFreqs, magS11meas, magS11meas);
    ArrayLog10(numFreqs, magS21meas, magS21meas);
    ArrayLog10(numFreqs, magS12meas, magS12meas);
    ArrayLog10(numFreqs, magS22meas, magS22meas);

    ArrayScalarMultiply(numFreqs, magS11meas, 10.0, magS11meas);
    ArrayScalarMultiply(numFreqs, magS21meas, 10.0, magS21meas);
    ArrayScalarMultiply(numFreqs, magS12meas, 10.0, magS12meas);
    ArrayScalarMultiply(numFreqs, magS22meas, 10.0, magS22meas);   

    ArrayLog10(numFreqs, magE22, magE22);
    ArrayLog10(numFreqs, magE10E32, magE10E32);
    ArrayLog10(numFreqs, magE11r, magE11r);
    ArrayLog10(numFreqs, magE23E01, magE23E01);
    
    if(!isSwept)
    {
        ArrayLog10(numFreqs, magE30, magE30);
        ArrayLog10(numFreqs, magE03, magE03);
    }
    
    ArrayScalarMultiply(numFreqs, magE22, 10.0, magE22);
    ArrayScalarMultiply(numFreqs, magE10E32, 10.0, magE10E32);
    ArrayScalarMultiply(numFreqs, magE11r, 10.0, magE11r);
    ArrayScalarMultiply(numFreqs, magE23E01, 10.0, magE23E01);
    
    if(!isSwept)
    {
        ArrayScalarMultiply(numFreqs, magE30, 10.0, magE30);
        ArrayScalarMultiply(numFreqs, magE03, 10.0, magE03);
    }
    
    MagS11DataArrayS1D[msrRange - 1] = magS11meas;
    PhaseS11DataArrayS1D[msrRange - 1] = phaseS11meas;
    MagS21DataArrayS1D[msrRange - 1] = magS21meas;
    PhaseS21DataArrayS1D[msrRange - 1] = phaseS21meas;
    MagS12DataArrayS1D[msrRange - 1] = magS12meas;
    PhaseS12DataArrayS1D[msrRange - 1] = phaseS12meas;
    MagS22DataArrayS1D[msrRange - 1] = magS22meas;
    PhaseS22DataArrayS1D[msrRange - 1] = phaseS22meas;

    MagE22DataArrayS1D[msrRange - 1] = magE22;
    PhaseE22DataArrayS1D[msrRange - 1] = phaseE22;
    MagE10E32DataArrayS1D[msrRange - 1] = magE10E32;
    PhaseE10E32DataArrayS1D[msrRange - 1] = phaseE10E32;
    MagE11rDataArrayS1D[msrRange - 1] = magE11r;
    PhaseE11rDataArrayS1D[msrRange - 1] = phaseE11r;
    MagE23E01DataArrayS1D[msrRange - 1] = magE23E01;
    PhaseE23E01DataArrayS1D[msrRange - 1] = phaseE23E01;

    if(!isSwept)
    {
        MagE30DataArrayS1D  [msrRange - 1] = magE30;
        PhaseE30DataArrayS1D[msrRange - 1] = phaseE30;
        MagE03DataArrayS1D  [msrRange - 1] = magE03;
        PhaseE03DataArrayS1D[msrRange - 1] = phaseE03;
    }
    
    
} // ConvertErrorTermsToPolarForm()

void Two_Port_Common::Reverse_2_port_terms_c_d (double* e_terms_in, double* rev_terms_2_port_c)
{
//[0:11 ] = [12:23]
//[12:23] = [0:11 ]
    
    int secAry = 1;
    for( int i=0; i<2; ++i, --secAry)
        for(int j=0; j<12; ++j)
            rev_terms_2_port_c[i*12 + j] = e_terms_in[secAry*12 + j];

    if (ReddragonTrace)
    {
        printf( "\t2-Port 12 E-Terms Orig Direction...\n\t");
        for (int term=0; term<24; ++term)
            printf( "%f\t", e_terms_in[term]);
        printf( "\n\t2-Port 12 E-Terms Rvrs Direction...\n\t");
        for (int term=0; term<24; ++term)
            printf( "%f\t", rev_terms_2_port_c[term]);
        printf ("\n");    
    }
            
} //Reverse_2_port_terms_c_d()

void Two_Port_Common::CalcPredictedPairs_error_terms (int src_port_1, int msr_port_1, double* e_terms_1c, int src_port_2, int msr_port_2, double* e_terms_2c, double* e_terms_outc)
{
//Calculate the "predicted" a.k.a. mathematically derived Error Terms S1-->M2 for S1-->M1 & S2 (M1)--> M2
    
    if (ReddragonTrace) printf ("CalcPredictedPairs_error_terms\n");
    double* used_terms_1c;
    double* used_terms_2c;
    double rev_e_terms_1c[24] {0.0};
    double rev_e_terms_2c[24] {0.0};
    
    for (int e=0; e<24; ++e)
        e_terms_outc[e]=0.0; //Init to zero

    //Find the common port between pairs to link up the math in correct order        
    bool found_common = false;
    int common_port__       = src_port_1;
    if      (common_port__   == src_port_2) 
            found_common    = true;
    else if (common_port__   == msr_port_2) 
            found_common    = true;

    if (!found_common )
    {
       common_port__        = msr_port_1;
       if      (common_port__== src_port_2) 
               found_common = true;
       else if (common_port__== msr_port_2) 
               found_common = true;
    }
    
    //need to reference src ports and msr ports                                         
    int port_swap = 0;
    if      (msr_port_1     == common_port__ )  //was src_port  eg [1,3]   [1,5] or [2,4] [2,8] = [4,8]
            used_terms_1c  = e_terms_1c;
    else  
    {       //swapped
            Reverse_2_port_terms_c_d (e_terms_1c, rev_e_terms_1c);

            used_terms_1c  = rev_e_terms_1c;
            port_swap      = msr_port_1;
            msr_port_1     = src_port_1;
            src_port_1     = port_swap;
    }    

    if      (src_port_2    == common_port__ )
            used_terms_2c  = e_terms_2c;
    else
    {
            Reverse_2_port_terms_c_d (e_terms_2c, rev_e_terms_2c);

            used_terms_2c  = rev_e_terms_2c;
            port_swap      = msr_port_2;
            msr_port_2     = src_port_2;
            src_port_2     = port_swap;
    }

    //data set 1 for eterms 1   src_port_1  to msr_port_1
    double rho_switch_msr_c[2] {0.0,0.0};
    double rho_switch_msr_p[2] {0.0,0.0};
    double rho_switch_src_c[2] {0.0,0.0};
    double rho_switch_src_p[2] {0.0,0.0};
    double numer[2] {0.0,0.0};
    double denom[2] {0.0,0.0};

    /*
    numer = (used_terms_1c [2*ELF-1:2*ELF] - used_terms_1c [2*ESR-1:2*ESR]);
    denom = complex_multiply (numer, used_terms_1c [2*EDR-1:2*EDR]) + used_terms_1c [2*ERR_-1:2*ERR_];
    //measure port switch   msr_port_1
    rho_switch_msr_c = complex_divide (numer, denom)
    rho_switch_msr_p = cartesian_to_polar (rho_switch_msr_c, true)
    */
    double term1 [2] {0.0,0.0};
    double term2 [2] {0.0,0.0};
    term1[0] = used_terms_1c [2*ELF-0];
    term1[1] = used_terms_1c [2*ELF+1];
    term2[0] = used_terms_1c [2*ESR-0];
    term2[1] = used_terms_1c [2*ESR+1];
    ComplexSubtract (2, term1, term2, numer);

    term1[0] = used_terms_1c [2*EDR-0];
    term1[1] = used_terms_1c [2*EDR+1];
    ComplexMultiply(2, numer, term1, denom);
    term2[0] = used_terms_1c [2*ERR_-0];
    term2[1] = used_terms_1c [2*ERR_+1];
    ComplexAdd (2, denom, term2, term1);
    denom[0] = term1[0];
    denom[1] = term1[1];
    
    ComplexDivide    (2, numer, denom, rho_switch_msr_c);
    CartesianToPolar (2, rho_switch_msr_c, rho_switch_msr_p);
    
    //data set 2 for eterms 2   src_port_2  to msr_port_2
    /*
    numer                                = (used_terms_2c [2*ELR-1:2*ELR] - used_terms_2c [2*ESF-1:2*ESF])   -- 
    denom                                = complex_multiply (numer, used_terms_2c [2*EDF-1:2*EDF]) + used_terms_2c [2*ERF-1:2*ERF]
    //source port switch    src_port_2
    rho_switch_src_c                     = complex_divide (numer, denom)
    rho_switch_src_p                     = cartesian_to_polar (rho_switch_src_c, true)
    */
    term1[0] = used_terms_2c [2*ELR-0];
    term1[1] = used_terms_2c [2*ELR+1];
    term2[0] = used_terms_2c [2*ESF-0];
    term2[1] = used_terms_2c [2*ESF+1];
    ComplexSubtract (2, term1, term2, numer);

    term1[0] = used_terms_2c [2*EDF-0];
    term1[1] = used_terms_2c [2*EDF+1];
    ComplexMultiply(2, numer, term1, denom);
    term2[0] = used_terms_2c [2*ERF-0];
    term2[1] = used_terms_2c [2*ERF+1];
    ComplexAdd (2, denom, term2, term1);
    denom[0] = term1[0];
    denom[1] = term1[1];
    
    ComplexDivide    (2, numer, denom, rho_switch_src_c);
    CartesianToPolar (2, rho_switch_src_c, rho_switch_src_p);

    double rho_src_common_c_sqrd [2] {0.0, 0.0};
    double rho_src_common_p_sqrd [2] {0.0, 0.0};
    if (msr_port_1 == common_port__ && src_port_2 == common_port__)
    {
       //rho_src_common_c_sqrd = complex_multiply (rho_switch_msr_c, rho_switch_src_c)
       //rho_src_common_p_sqrd = cartesian_to_polar (rho_src_common_c_sqrd, true )
        ComplexMultiply  (2, rho_switch_msr_c, rho_switch_src_c, rho_src_common_c_sqrd);
        CartesianToPolar (2, rho_src_common_c_sqrd, rho_src_common_p_sqrd);

       /*
       if sgn(rho_src_common_p_sqrd [2]) = sgn (rho_switch_msr_p[2]) and sgn(rho_src_common_p_sqrd [2]) = sgn (rho_switch_src_p [2])
         --no sign change    
       else
          if rho_switch_msr_p      [2]   > 0.0 then
             rho_src_common_p_sqrd [2]   = rho_src_common_p_sqrd [2]+360.0
          else                           
             rho_src_common_p_sqrd [2]   = rho_src_common_p_sqrd [2]-360.0
          end_if                         
       end_if
       */
       
        //Fix the sign inversion
        if (!(rho_src_common_p_sqrd [1]*rho_switch_msr_p[1]>0.0) && (rho_src_common_p_sqrd [1] * rho_switch_src_p [1] >0.0))
        {
            if (ReddragonTrace) printf ("\tRho sign inversion\n");
            if (rho_switch_msr_p      [1]   > 0.0)
                rho_src_common_p_sqrd [1]   = rho_src_common_p_sqrd [1]+360.0;
            else                           
                rho_src_common_p_sqrd [1]   = rho_src_common_p_sqrd [1]-360.0;
        }
    }
    else                                 
    {
        //rho_src_common_c_sqrd             = complex_multiply (rho_switch_msr_c, rho_switch_src_c)
        //rho_src_common_p_sqrd             = cartesian_to_polar (rho_src_common_c_sqrd, true )
        ComplexMultiply  (2, rho_switch_msr_c, rho_switch_src_c, rho_src_common_c_sqrd);
        CartesianToPolar (2, rho_src_common_c_sqrd, rho_src_common_p_sqrd);
    }                               
    
    double rho_src_common_c [2] {0.0,0.0};
    double rho_src_common_p [2] {0.0,0.0};
    rho_src_common_p [0] = MATH.Sqrt (rho_src_common_p_sqrd [0] );

    //might need to correct later potential error in sqr root phase of 180 degress
    rho_src_common_p [0] = (rho_src_common_p_sqrd [0] )/2.0;
    //rho_src_common_c     = polar_to_cartesian ( rho_src_common_p, true)
    PolarToCartesian (2, rho_src_common_p, rho_src_common_c);
    
    double one_c [2] {0.0,0.0};
    one_c [0]  = 1.0;
    one_c [1]  = 0.0;
    
    //x__1c = (one_c - complex_multiply (used_terms_1c [2*EDR-1:2*EDR], rho_switch_msr_c))  --
    double x__1c [2] {0.0,0.0};
    double y__1c [2] {0.0,0.0};
    term1[0] = used_terms_1c [2*EDR-0];
    term1[1] = used_terms_1c [2*EDR+1];

    ComplexMultiply(2, term1, rho_switch_msr_c, term2);
    ComplexSubtract(2, one_c, term2, x__1c);  

    //y__1c = (one_c - complex_multiply (used_terms_1c [2*EDF-1:2*EDF], rho_switch_src_c))  -- 
    term1[0] = used_terms_1c [2*EDF-0];
    term1[1] = used_terms_1c [2*EDF+1];
    ComplexMultiply(2, term1, rho_switch_src_c, term2);
    ComplexSubtract(2, one_c, term2, y__1c);  

    //out_src_p    
    e_terms_outc [2*EDF-0]   = used_terms_1c  [2*EDF-0]; 
    e_terms_outc [2*EDF+1]   = used_terms_1c  [2*EDF+1]; 
    e_terms_outc [2*ERF-0]   = used_terms_1c  [2*ERF-0];
    e_terms_outc [2*ERF+1]   = used_terms_1c  [2*ERF+1];
    e_terms_outc [2*ESF-0]   = used_terms_1c  [2*ESF-0];
    e_terms_outc [2*ESF+1]   = used_terms_1c  [2*ESF+1];

    //out_msr_p    
    e_terms_outc [2*EDR-0]   = used_terms_2c  [2*EDR-0 ];  
    e_terms_outc [2*EDR+1]   = used_terms_2c  [2*EDR+1 ];  
    e_terms_outc [2*ERR_-0]  = used_terms_2c  [2*ERR_-0];
    e_terms_outc [2*ERR_+1]  = used_terms_2c  [2*ERR_+1];
    e_terms_outc [2*ESR-0]   = used_terms_2c  [2*ESR-0 ];
    e_terms_outc [2*ESR+1]   = used_terms_2c  [2*ESR+1 ];

    e_terms_outc [2*E30_l-0] = used_terms_2c  [2*E30_l-0]; 
    e_terms_outc [2*E30_l+1] = used_terms_2c  [2*E30_l+1]; 
    e_terms_outc [2*ELF-0]   = used_terms_2c  [2*ELF-0  ]; 
    e_terms_outc [2*ELF+1]   = used_terms_2c  [2*ELF+1  ]; 

    double var_cart_1 [2] {0.0,0.0};
    double var_cart_2 [2] {0.0,0.0};
    double var_cart_3 [2] {0.0,0.0};
    double var_cart_4 [2] {0.0,0.0};
    double var_cart_5 [2] {0.0,0.0};
    double var_cart_6 [2] {0.0,0.0};
    double var_cart_7 [2] {0.0,0.0};
    double var_cart_8 [2] {0.0,0.0};
    if (msr_port_1 == common_port__ && src_port_2 == common_port__ )
    {
       var_cart_1[0] = used_terms_1c  [2*ETF-0];
       var_cart_1[1] = used_terms_1c  [2*ETF+1];
       var_cart_2[0] = used_terms_2c  [2*ETF-0];
       var_cart_2[1] = used_terms_2c  [2*ETF+1];
       ComplexMultiply (2, var_cart_1, var_cart_2, var_cart_3);
       var_cart_4[0] = used_terms_1c  [2*ERR_-0];
       var_cart_4[1] = used_terms_1c  [2*ERR_+1];

       ComplexMultiply (2, var_cart_3, x__1c, var_cart_5);
       ComplexDivide   (2, var_cart_5, var_cart_4, var_cart_7);
    }
    
    e_terms_outc [2*ETF-0] = var_cart_7[0];
    e_terms_outc [2*ETF+1] = var_cart_7[1];
    
    e_terms_outc [2*EDR-0 ] = used_terms_2c  [2*EDR-0];
    e_terms_outc [2*EDR+1 ] = used_terms_2c  [2*EDR+1]; 
    e_terms_outc [2*ERR_-0] = used_terms_2c  [2*ERR_-0]; 
    e_terms_outc [2*ERR_+1] = used_terms_2c  [2*ERR_+1]; 
    e_terms_outc [2*ESR-0 ] = used_terms_2c  [2*ESR-0]; 
    e_terms_outc [2*ESR+1 ] = used_terms_2c  [2*ESR+1]; 
                                                                                 
    e_terms_outc [2*E03_l-0] = used_terms_2c  [2*E03_l-0];
    e_terms_outc [2*E03_l+1] = used_terms_2c  [2*E03_l+1];
    e_terms_outc [2*ELR-0  ] = used_terms_1c  [2*ELR-0  ]; 
    e_terms_outc [2*ELR+1  ] = used_terms_1c  [2*ELR+1  ]; 

    var_cart_1[0] = used_terms_1c  [2*ETR-0];
    var_cart_1[1] = used_terms_1c  [2*ETR+1];
    var_cart_2[0] = used_terms_2c  [2*ETR-0];
    var_cart_2[1] = used_terms_2c  [2*ETR+1];

    if ( msr_port_1 == common_port__ && src_port_2  == common_port__ )
    {
       var_cart_1[0] = used_terms_1c  [2*ETR-0];
       var_cart_1[1] = used_terms_1c  [2*ETR+1 ];
       var_cart_2[0] = used_terms_2c  [2*ETR-0];
       var_cart_2[1] = used_terms_2c  [2*ETR+1];
       ComplexMultiply (2,var_cart_1, var_cart_2, var_cart_3);

       ComplexMultiply (2, var_cart_3, x__1c, var_cart_5);
       var_cart_4[0] = used_terms_1c  [2*ERR_-0];
       var_cart_4[1] = used_terms_1c  [2*ERR_+1];
       ComplexDivide  (2, var_cart_5, var_cart_4, var_cart_8);

    }
    e_terms_outc [2*ETR-0] = var_cart_8[0];
    e_terms_outc [2*ETR+1] = var_cart_8[1];
} //CalcPredictedPairs_error_terms()

//---------------------------------------------------------------------------------------------------------------
// Resize and initialize static structured varables
//---------------------------------------------------------------------------------------------------------------
void Two_Port_Common::ResizeAndInitializeStructuredVarables(UnsignedS numPorts, const bool isSwept)
{
    //if(true) cout << "---------------------------ResizeAndInitializeStructuredVarables( " << numPorts << ", " << numFreqs << ")----------------------- " << endl;
    e00.Resize(numFreqs * 2);
    e11.Resize(numFreqs * 2);
    e10e01.Resize(numFreqs * 2);
    e10e32.Resize(numFreqs * 2);
    e30.Resize(numFreqs * 2);
    e22.Resize(numFreqs * 2);

    e33.Resize(numFreqs * 2);
    e11r.Resize(numFreqs * 2);
    e22r.Resize(numFreqs * 2);
    e23e32.Resize(numFreqs * 2);
    e23e01.Resize(numFreqs * 2);
    e03.Resize(numFreqs * 2);
    deltaSstd.Resize(numFreqs * 2);
    S11std.Resize(numFreqs * 2);
    S21std.Resize(numFreqs * 2);
    S12std.Resize(numFreqs * 2);
    S22std.Resize(numFreqs * 2);
//std::cout << "All good so far " << std::endl;
    S11meas.Resize(numFreqs * 2);
    S21meas.Resize(numFreqs * 2);
    S12meas.Resize(numFreqs * 2);
    S22meas.Resize(numFreqs * 2);

    magS11meas.Resize(numFreqs, 0.0);
    phaseS11meas.Resize(numFreqs, 0.0);
    magS21meas.Resize(numFreqs, 0.0);
    phaseS21meas.Resize(numFreqs, 0.0);
    magS12meas.Resize(numFreqs, 0.0);
    phaseS12meas.Resize(numFreqs, 0.0);
    magS22meas.Resize(numFreqs, 0.0);
    phaseS22meas.Resize(numFreqs, 0.0);    

    magE22.Resize(numFreqs, 0.0);
    phaseE22.Resize(numFreqs, 0.0);
    magE10E32.Resize(numFreqs, 0.0);
    phaseE10E32.Resize(numFreqs, 0.0);
    magE11r.Resize(numFreqs, 0.0);
    phaseE11r.Resize(numFreqs, 0.0);
    magE23E01.Resize(numFreqs, 0.0);
    phaseE23E01.Resize(numFreqs, 0.0);
//std::cout << "All good before !isSwept " << std::endl;
    if(!isSwept)
    {
        magE30.Resize(numFreqs, 0.0);
        phaseE30.Resize(numFreqs, 0.0);
        magE03.Resize(numFreqs, 0.0);
        phaseE03.Resize(numFreqs, 0.0);
    }
//std::cout << "All good after " << std::endl;
    // plot variables
    xData.Resize(numFreqs, SV_CONTENT_LOSE);
    yData.Resize(numFreqs, SV_CONTENT_LOSE);

    currentXYdata.Resize(2, numFreqs, SV_CONTENT_LOSE);  // XY plot series
    XYheader.Resize(2, "");

    // x-axis indices
    for( UnsignedS i = 0; i < msrFreqs.GetSize(); ++i ) xData[i] = msrFreqs[i] / 1e6; //numFreqs

    compareXYdata.Resize(3, numFreqs, SV_CONTENT_LOSE);  // XY plot series per port
    compareXYheader.Resize(3, "");

    MagS11DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    PhaseS11DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    MagS21DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    PhaseS21DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    MagS12DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    PhaseS12DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    MagS22DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    PhaseS22DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);

    MagE22DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    PhaseE22DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    MagE10E32DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    PhaseE10E32DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    MagE11rDataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    PhaseE11rDataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    MagE23E01DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    PhaseE23E01DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);

    if(!isSwept)
    {
        MagE30DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
        PhaseE30DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
        MagE03DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
        PhaseE03DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
    }

} // ResizeAndInitializeStructuredVarables()

void Two_Port_Common::GetTwoPortTaskLimits()
{
    GetTaskLimits("E22_Magnitude", E22_Magnitude_expected, E22_Magnitude_loTol, E22_Magnitude_hiTol, E22_Magnitude_expected, E22_Magnitude_loTol, E22_Magnitude_hiTol);
    GetTaskLimits("E22_Phase", E22_Phase_expected, E22_Phase_loTol, E22_Phase_hiTol, E22_Phase_expected, E22_Phase_loTol, E22_Phase_hiTol);    
    GetTaskLimits("E10E32_Magnitude", E10E32_Magnitude_expected, E10E32_Magnitude_loTol, E10E32_Magnitude_hiTol, E10E32_Magnitude_expected, E10E32_Magnitude_loTol, E10E32_Magnitude_hiTol);
    GetTaskLimits("E10E32_Phase", E10E32_Phase_expected, E10E32_Phase_loTol, E10E32_Phase_hiTol, E10E32_Phase_expected, E10E32_Phase_loTol, E10E32_Phase_hiTol);    
    GetTaskLimits("E11r_Magnitude", E11r_Magnitude_expected, E11r_Magnitude_loTol, E11r_Magnitude_hiTol, E11r_Magnitude_expected, E11r_Magnitude_loTol, E11r_Magnitude_hiTol);
    GetTaskLimits("E11r_Phase", E11r_Phase_expected, E11r_Phase_loTol, E11r_Phase_hiTol, E11r_Phase_expected, E11r_Phase_loTol, E11r_Phase_hiTol);    
    GetTaskLimits("E23E01_Magnitude", E23E01_Magnitude_expected, E23E01_Magnitude_loTol, E23E01_Magnitude_hiTol, E23E01_Magnitude_expected, E23E01_Magnitude_loTol, E23E01_Magnitude_hiTol);
    GetTaskLimits("E23E01_Phase", E23E01_Phase_expected, E23E01_Phase_loTol, E23E01_Phase_hiTol, E23E01_Phase_expected, E23E01_Phase_loTol, E23E01_Phase_hiTol);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Determine Brick # (1 to 2), Port Module # (1 to 4), Port Path # (1 to 4) on Port Module
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Two_Port_Common::Set_Brick_PortModule_PortPath_Variables(PinML mpins)
{
    if(ReddragonTrace) cout << "---------------------------Set_Brick_PortModule_PortPath_Variables( " << mpins << ")----------------------- " << endl;

    utl_IPinML ipins;
    utl_IPinMLIter ipinsIter;

    // determine the Brick, Port Module, and Port Path for internal pin
    ipins = UTL_GetInternalPinML(mpins);
    for( ipinsIter = ipins.Begin(); !ipinsIter.End(); ipinsIter++ )
    {
        RF_PORT portInst = (RF_PORT)((*ipinsIter).GetBoardChannel());

        // determine the Brick, Port Module, and Port Path for internal pin
        if(ipinsIter == ipins.Begin())
        {
            PinIndex = (*ipinsIter).GetPinIndex(); // keys off of first pin
            BrickNum = REDDRAGON_BRICK_PORT(portInst);
            PortModuleNum = REDDRAGON_PORT_MOD_PORT(portInst);
            PortModulePortNum = REDDRAGON_MUX_MOD_PORT(portInst);
            PortNum = portInst;

            if(ReddragonTrace) cout << "BrickNum " << BrickNum << ", PortModuleNum " << PortModuleNum << ", PortModulePortNum " << PortModulePortNum << ", PortNum " << PortNum << endl;
        }
        else // determine the PairedBrick, PairedPort Module, and PairedPort Path for internal pin
        {
            PairedBrickNum = REDDRAGON_BRICK_PORT(portInst);
            PairedPortModuleNum = REDDRAGON_PORT_MOD_PORT(portInst);
            PairedPortModulePortNum = REDDRAGON_MUX_MOD_PORT(portInst);
            PairedPortNum = portInst;

            if(ReddragonTrace) cout << "PairedBrickNum " << PairedBrickNum << ", PairedPortModuleNum " << PairedPortModuleNum << ", PairedPortModulePortNum " << PairedPortModulePortNum << ", PairedPortNum " << PairedPortNum << endl;
        }
    } // for (ipinsIter
}//Set_Brick_PortModule_PortPath_Variables()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Two_Port_Common::TerminateOutputsOfAllMuxes()
{
    if(ReddragonTrace) cout << "---------------------------TerminateOutputsOfAllMuxes Brick" << BrickNum << " ----------------------- " << endl;

    BoolS1D termMux(4, true);
    RFDIAG.SetMuxOutputTerminated(BrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 3, termMux);  // terminateRF.ReadPower(mpins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems

    // sets up all port modules to a known state (port terminated, bypass amplifiers, and filters)
    RFDIAG.ResetPort(BrickNum, 1);
    RFDIAG.ResetPort(BrickNum, 2);
    RFDIAG.ResetPort(BrickNum, 3);
    RFDIAG.ResetPort(BrickNum, 4);

    if(PairedBrickNum != BrickNum)
    {
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 3, termMux);  // terminateRF.ReadPower(mpins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems

        RFDIAG.ResetPort(PairedBrickNum, 1);
        RFDIAG.ResetPort(PairedBrickNum, 2);
        RFDIAG.ResetPort(PairedBrickNum, 3);
        RFDIAG.ResetPort(PairedBrickNum, 4);
    }
    if(!using_sim) TIME.Wait(2e-3);
}//TerminateOutputsOfAllMuxes()

//  DEBUG code which allows for independent (non-AutoCal) Loadboard & Vector Standards to seamlessly integrate into our Cal & Verify Routines
//  to use, skip the loaboard check in SMC+, you will need to change <Loadboard>DRAGONRF_AUTOCAL_LB</Loadboard> in the cal or verify xml 
//  to <Loadboard>Optional</Loadboard>, select the cal or verify task from the optional loadboard menu in SMC+, 
//  and uncheck the useAlb char param in cal or verify setup go to /vobs/idrivers/support_lib/rf/rfAutoCal_CommonLbrds.h 
//  and uncomment #define VECTOR2_DEBUG to allow testing of non-standard AutoCal with Swept/Vector 1 & 2-Port
//  Just follow the same naming conventions for port pairs and Cal or Verify will use the *s2p files 
//  in the LB_INFO_DEBUG_PATH directory "/tmp/RF32AUTOLB_DEBUG/" in rfAutoCal_CommonLbrds.cpp

int Two_Port_Common::PromptUser( PinML msrPort, PinML msrPairedPort, int calStd )
{
    //This is for use of debug and manual cal standards.  Modify /vobs/idrivers/support_lib/rf/rf_lb_main.h to use it
    //  useAlb parameter is in Setup char params
    StringS soltText;
    if (calStd == 0)
        soltText = "50OHM";
    else
        soltText = "THRU";

    //Prompts for manual standards
    StringS stringval;
    StringS promptUser = "==> put ";
    promptUser += soltText;
    promptUser += " On end of cable for port ";
    promptUser += msrPort[0].GetText();
    promptUser += ", and ";
    promptUser += msrPairedPort[0].GetText();
    
    while(!(stringval == "c" || stringval == "C"))
    {
        IO.Print(IO.Stdout, promptUser + "\nType \"c\"  and hit ENTER to continue to next loop, else hit ENTER to abort \n");
        IO.Print(IO.Stdout, "");
        IO.Scan(IO.Stdin, "%s", stringval);
        if(stringval == "c" || stringval == "C")
            return 1;
        else
            return 0;
    } // while... Prompt
    
    return 0;
}

void Two_Port_Common::calc_multiS_nonDirectPaths(bool EnableMultiportSPars, IntS numPorts, const bool isSwept)
{

    //char param to allow selecting specific freqs in engdev mode
    double myFreqs[] = {1.0e9, 2.0e9, 3.0e9, 4.0e9, 5.0e9, 6.0e9, 7.0e9, 8.0e9, 8.5e9};
    
    unsigned int portsIndex = 0;
    bool alreadyDerived[32][32] = {false};
    
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++, portsIndex++ ) //TODO determine which cal list is being used SWEPT / VECTOR 
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML msrPairedPorts = calStruct.PairedPort;
        FloatM1D freqList = calStruct.FrequencyList;

        PinM msrPin = msrPorts[0];
        PinM msrPairedPin = msrPairedPorts[0];

        //Multiport S-Pars; check if Direct Cal Pair
        IntM msrPinIntM = msrPin.GetSlotChannel();
        int msrPinInt = msrPinIntM[SITE_1]; 
        IntM msrPinPairIntM = msrPairedPin.GetSlotChannel();
        int msrPinPairInt = msrPinPairIntM[SITE_1]; 
        
        if(!REDDRAGONBase::isPortSelected(msrPinInt)){
            cout << "Measure port " << msrPinInt << " not selected, skipping." << endl;
            continue;
        }
            
        if (ReddragonTrace) printf( "\tMulti-S CalListIter index %d Port %d and Pair Port %d\n", portsIndex, msrPinInt, msrPinPairInt);
        BoolS isDirectPair = REDDRAGON::REDDRAGON_SUPPORT::IsDirectV2PCalPair(msrPinInt, msrPinPairInt);
        if (!isDirectPair  && EnableMultiportSPars) 
        {
            if (alreadyDerived[msrPinInt-1][msrPinPairInt-1] || alreadyDerived[msrPinPairInt-1][msrPinInt-1])
            {
                if (ReddragonTrace || DumpFreqList) printf( "\t\t%d-%d *Previously derived, skipping math*\n", msrPinInt, msrPinPairInt);
                continue; //We already derived the inner path somewhere else, no need to duplicate math
            }
            
            StringS derivDlogInfo = "";
            if (ReddragonTrace || DumpFreqList) printf( "\n**START: Multiport S-Parameter Derivation for Ports %d \t %d\n", msrPinInt, msrPinPairInt);

            std::vector<int> innerList = REDDRAGON::REDDRAGON_SUPPORT::RetrieveDerivationPath(isSwept, msrPinInt, msrPinPairInt);

            int szOf = innerList.size();    
            if (ReddragonTrace) printf( "\t Derivation requires %d layers.  Valid minimum is 3, max is 6.\n", szOf);
            if (szOf>=3 && szOf <=6)  //CV TODO: MAX MULTIS DERIV PATHS+1
            {
                derivDlogInfo = "Multiport_S-Params_DerivPath";
                for (int d=0; d<szOf-2; ++d)
                {                            
                    int portA = innerList[0]  +1;//Always hold the first port
                    int portB = innerList[d+1]+1;//Ports and data are 0 based, add 1
                    int portC = innerList[d+2]+1;
                    
                    IntS portAIntS = portA;
                    IntS portBIntS = portB;
                    IntS portCIntS = portC;
                    
                    if (ReddragonTrace) printf( "\t\t Derivation: %d \t Ports A, B, C \t%d\t%d\t%d\n", d, portA, portB, portC);
                    derivDlogInfo += "_" + portAIntS.GetText();
                    derivDlogInfo += "_" + portBIntS.GetText();
                    derivDlogInfo += "_" + portCIntS.GetText();
                    if (ReddragonTrace) 
                    {
                        cout<< derivDlogInfo;
                    }

                    if(OverrideFreqList)
                    {
                        if (SelectedOverrideFreq == 0.0)
                            msrFreqs = myFreqs;
                        else
                            msrFreqs.Resize(1, SelectedOverrideFreq);
                    }
                    else
                    {
                        msrFreqs = freqList[SITE_1];
                    }
                    numFreqs = msrFreqs.GetSize();
                    ResizeAndInitializeStructuredVarables(numPorts, isSwept);
                    
                    if (alreadyDerived[portA-1][portC-1] || alreadyDerived[portC-1][portA-1])
                    {
                        if (ReddragonTrace || DumpFreqList) printf( "\t\t%d-%d *Previously derived, skipping math*\n", portA, portC);
                        continue; //We already derived the inner path somewhere else, no need to duplicate math
                    }
                    else
                    {
                        alreadyDerived[portA-1][portC-1] = true;
                        alreadyDerived[portC-1][portA-1] = true;
                    }
                    
                    if(!isSwept) //calc Vector error terms
                    {
                    
                        //Get derived terms for measure ranges/ combinations of
                        for(unsigned int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
                        {
                            // allow for selecting an individual msrRange (skip non-selected msrRange)
                            if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;
                            
                            // Receive path for port 1
                            RFRcvPathS msrPath1 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) >> 1));
                                                      
                            // Receive path for port 2
                            RFRcvPathS msrPath2 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) & 1));
                            
                            //Receive path for common port
                            RFRcvPathS msrPathB = msrPath1;  //For mixed measure ranges (i.e. msrPath1 != msrPath2), is there an optional way to choose msrPathB?
                            //msrPath2  = msrPath1;
                        
                        
                            //Derivation performed on a per freq basis, so loop over the list
                            for (int f=0; f<numFreqs; ++f)
                            {
                                //Grab the 1-Port terms
                                bool hasFactorA = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM), portA, msrPath2, 0, 0, 0, 0, 0, 0, msrFreqs[f]);
                                bool hasFactorB = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM), portB, msrPath2, 0, 0, 0, 0, 0, 0, msrFreqs[f]);
                                bool hasFactorC = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM), portC, msrPath2, 0, 0, 0, 0, 0, 0, msrFreqs[f]);
                                bool hasFactorAB = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM), portA, portB, msrPath1, msrPathB, 0, 0, 0, 0, msrFreqs[f]);
                                bool hasFactorAC = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM), portB, portC, msrPathB, msrPath2, 0, 0, 0, 0, msrFreqs[f]);   

                                double* etermsA;
                                double* etermsB;
                                double* etermsC;
                                double* etermsAB_inner6;
                                double* etermsBC_inner6;
                                if((hasFactorA && hasFactorB && hasFactorC && hasFactorAB && hasFactorAC) || (using_sim))
                                {
                                    //CALC error terms (OPIED FROM VECTOR)
                                    //TODO make sure code conversion is up to swept standard
                                    etermsA = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM), portA, msrPath1, 0, 0, 0, 0, 0, 0, msrFreqs[f], false); 
                                    etermsB = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM), portB, msrPathB, 0, 0, 0, 0, 0, 0, msrFreqs[f], false);
                                    etermsC = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM), portC, msrPath2, 0, 0, 0, 0, 0, 0, msrFreqs[f], false);
                                    
                                    //Grab the 2-Port inner terms
                                    etermsAB_inner6 = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM), portA, portB, msrPath1, msrPathB, 0, 0, 0, 0, msrFreqs[f], false);
                                    etermsBC_inner6 = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM), portB, portC, msrPathB, msrPath2, 0, 0, 0, 0, msrFreqs[f], false);
                                }
                                if(!using_sim && (!hasFactorA || !hasFactorB || !hasFactorC || !hasFactorAB || !hasFactorAC || 
                                    !etermsA || !etermsB || !etermsC || !etermsAB_inner6 || !etermsBC_inner6))
                                {
                                   
                                  
                                    char key[100];
                                    sprintf(key,"%d:%d:%d:%d:%d:%d", portA, portB, portC,  (int)msrPath1, (int)msrPath2, (int)msrPathB);
                                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid vector multiport calfactor", UTL_VOID, NO_SITES, "portA:portB:portC:Path1:Path2:PathB", StringS(key), 
                                        "Frequency", FloatS(msrFreqs[f]), __FILE__, __LINE__);
                                    
                                }
                                
                                if (ReddragonTrace)
                                {
                                    printf( "\t1-Port 3 E-Terms...\n");
                                    printf( "\t\t(%d,%d,%f) e00_EDF=[%f][%f] e11_ESF=[%f][%f] e10e01_ERF=[%f][%f]\n", portA, (int)msrPath1, msrFreqs[f], etermsA[0], etermsA[1], etermsA[2], etermsA[3], etermsA[4], etermsA[5]);
                                    printf( "\t\t(%d,%d,%f) e00_EDF=[%f][%f] e11_ESF=[%f][%f] e10e01_ERF=[%f][%f]\n", portB, (int)msrPathB, msrFreqs[f], etermsB[0], etermsB[1], etermsB[2], etermsB[3], etermsB[4], etermsB[5]);
                                    printf( "\t\t(%d,%d,%f) e00_EDF=[%f][%f] e11_ESF=[%f][%f] e10e01_ERF=[%f][%f]\n", portC, (int)msrPath2, msrFreqs[f], etermsC[0], etermsC[1], etermsC[2], etermsC[3], etermsC[4], etermsC[5]);
                                }
                                
                                if (ReddragonTrace)
                                {
                                    printf( "\t2-Port Inner 6 E-Terms...\n");
                                    printf( "\t\t(%d,%d,%d,%f) e30_E30=[%f][%f] e03_E03=[%f][%f] e22_ELF=[%f][%f] e10e32_ETF=[%f][%f] e11_ELR=[%f][%f] e23e01_ETR=[%f][%f]\n",
                                             portA, portB, (int)msrPath1, msrFreqs[f], etermsAB_inner6[0], etermsAB_inner6[1], etermsAB_inner6[2], etermsAB_inner6[3], 
                                             etermsAB_inner6[4], etermsAB_inner6[5], etermsAB_inner6[6], etermsAB_inner6[7], etermsAB_inner6[8], etermsAB_inner6[9],
                                             etermsAB_inner6[10], etermsAB_inner6[11]);
                                    printf( "\t\t(%d,%d,%d,%f) e30_E30=[%f][%f] e03_E03=[%f][%f] e22_ELF=[%f][%f] e10e32_ETF=[%f][%f] e11_ELR=[%f][%f] e23e01_ETR=[%f][%f]\n",
                                             portB, portC, (int)msrPath1, msrFreqs[f], etermsBC_inner6[0], etermsBC_inner6[1], etermsBC_inner6[2], etermsBC_inner6[3], 
                                             etermsBC_inner6[4], etermsBC_inner6[5], etermsBC_inner6[6], etermsBC_inner6[7], etermsBC_inner6[8], etermsBC_inner6[9],
                                             etermsBC_inner6[10], etermsBC_inner6[11]);
                                }
                                
                                //Pack the terms into full 12 Error Terms [24 Cartesian]                    
                                double etermsAtoB [24] {0.0};
                                double etermsBtoC [24] {0.0};
                                IF_TESTER Build_12_error_terms (etermsAtoB, etermsA, etermsB, etermsAB_inner6);
                                
                                IF_TESTER Build_12_error_terms (etermsBtoC, etermsB, etermsC, etermsBC_inner6);
                                
                                if (ReddragonTrace)
                                {
                                    printf( "\t2-Port 12 E-Terms Packed...\n");
                                    printf( "\t\t(%d,%d) \t", portA, portB );
                                    for (int term=0; term<24; ++term)
                                        printf( "%f\t", etermsAtoB[term]);
                                    printf( "\n\t\t(%d,%d) \t", portB, portC );
                                    for (int term=0; term<24; ++term)
                                        printf( "%f\t", etermsBtoC[term]);
                                    printf ("\n");    
                                }
                                
                                //Calc A-->C
                                double etermsAtoC [24] {0.0};
                                
                                CalcPredictedPairs_error_terms (portA, portB, etermsAtoB, portB, portC, etermsBtoC, etermsAtoC);
                                
                                if (ReddragonTrace) cout << "\t\tCalculated Predicted Pairs.\n";
                                                            
                                //Store A-->C
                                //Re-use DirectCal routines - stuff arrays and log outside frequency loop                                                       
                                e30     [f * 2    ] = etermsAtoC[2*E30_l-0];
                                e30     [f * 2 + 1] = etermsAtoC[2*E30_l+1];
                                e03     [f * 2    ] = etermsAtoC[2*E03_l-0];
                                e03     [f * 2 + 1] = etermsAtoC[2*E03_l+1];
                                e22     [f * 2    ] = etermsAtoC[2*ELF-0  ];
                                e22     [f * 2 + 1] = etermsAtoC[2*ELF+1  ];
                                e10e32  [f * 2    ] = etermsAtoC[2*ETF-0  ];
                                e10e32  [f * 2 + 1] = etermsAtoC[2*ETF+1  ];
                                e11r    [f * 2    ] = etermsAtoC[2*ELR-0  ];
                                e11r    [f * 2 + 1] = etermsAtoC[2*ELR+1  ];
                                e23e01  [f * 2    ] = etermsAtoC[2*ETR-0  ];
                                e23e01  [f * 2 + 1] = etermsAtoC[2*ETR+1  ];
                                if (ReddragonTrace) cout << "\t\tTemp Derived E-Terms stored.\n";                        
                            }//End of Freq Loop
                            
                            PinM msrPinA       = GetGabPin( portA );
                            PinM msrPairedPinC = GetGabPin( portC );
                            //---------------------------------------------------------------------------------------------------------------
                            // Save error terms as calfactors
                            //---------------------------------------------------------------------------------------------------------------       
                            SetCalFactors_Vector(msrPinA, msrPairedPinC, msrPath1, msrPath2);
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Convert error terms from cartesian to polar form for datalogging and ploting
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            ConvertToPolarForm(msrRange, isSwept);
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Datalog Error Terms
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            DatalogErrorTerms(msrPinA, msrPairedPinC, msrRange, isSwept, isDirectPair, derivDlogInfo);         
                        }//End of Measure Range Loop
                        
                    }//!swept
                    else //calc Swept error terms
                    {
                        if(DumpFreqList || ReddragonTrace)
                        {
                            printf("sweep list (multiport derivation %d-%d, midport %d):\n", portA, portC, portB);
                            for(int i = 0; i < freqList.GetSize(); ++i)
                                cout << "\tstart: " << freqList[i] << ",\t stop: " << calStruct.OptFreqList[SITE_1][i] << ",\t step: " << calStruct.OptFreqStep[SITE_1][i] << endl;
                        }
                                                    
                        for( int sweep = 0; sweep < calStruct.FrequencyList.GetSize(); ++sweep)
                        {
                            
                            FloatS start, stop, step;
                            
                            start = calStruct.FrequencyList[SITE_1][sweep], stop = calStruct.OptFreqList[SITE_1][sweep], step = calStruct.OptFreqStep[SITE_1][sweep];
                            
                            //skip freqs greater than 8.5GHz or 6GHz depending on generator                    
                            double maxFreq = RFDIAG.GetMaxSourceFrequency();
                            if(maxFreq > 8.5e9) maxFreq = 8.5e9;
                            
                            if((start >= maxFreq) || (start + step > maxFreq) || (stop > maxFreq && fmod(maxFreq - start, step) != 0))
                                continue;
                            else if(stop > maxFreq)
                                stop = maxFreq;
                            
                            RFDIAG.BuildSweptMeasureFrequencyPlan(start, stop, step);
                            REDDRAGON::SweptMeasureReadDataStruct centerData = REDDRAGON_SUPPORT::GetSweptMeasureReadData();
                            numFreqs = centerData.m_frequencies.GetSize();
                            msrFreqs = centerData.m_frequencies;
                            ResizeAndInitializeStructuredVarables(numPorts, isSwept);
                                
                                //Get derived terms for measure ranges/ combinations of
                            for(unsigned int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
                            {
                                // allow for selecting an individual msrRange (skip non-selected msrRange)
                                if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;
                                
                                // Receive path for port 1
                                RFRcvPathS msrPath1 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) >> 1));
                                                          
                                // Receive path for port 2
                                RFRcvPathS msrPath2 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) & 1));
                                
                                //Receive path for common port
                                RFRcvPathS msrPathB = msrPath1;  //For mixed measure ranges (i.e. msrPath1 != msrPath2), is there an optional way to choose msrPathB?
                                //msrPath2  = msrPath1;
                                
                                // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
                                for (int sweepNum=0; sweepNum < centerData.numSweepsRequired; sweepNum++)
                                {
                                    int sweepOffset = centerData.FreqOffsets[sweepNum];
                            
                                    // loop center freq
                                    for( int bandIndex = 0; bandIndex < centerData.m_numCenterFreqs; ++bandIndex) 
                                    {
                                        double centerFreq = centerData.m_centerFreqs[bandIndex] + sweepOffset; 
                                                        
                                        //loop number of measurements for that center freq
                                        for (int stepIndex = 0; stepIndex < centerData.m_bandStepCounts[bandIndex]; ++stepIndex) 
                                        {
                                            //calc MSB LSB index and Loop
                                            for(int dual = 0; dual < 2; ++dual)
                                            {            
                                                //index of the rfFreq 
                                                int freqIndex; 
                                                //index to map each rfFreq to its corresponding center freq. represents how many 250kHz steps each rfFreq is away from the center freq.
                                                unsigned int ddcIndex; 
                                                
                                                if(dual == 0)
                                                {                        
                                                    freqIndex = centerData.m_freqIndex[bandIndex][stepIndex].first + sweepNum;
                                                        
                                                    //if right side band, use the right side index
                                                    if(centerData.m_bandPosition[bandIndex][stepIndex] == 1)
                                                        ddcIndex = centerData.m_bandStepData[bandIndex][stepIndex] + 380;
                                                    else
                                                        //can't use negative calfactors, so map low side bands from 0-380 (center at 380)
                                                        ddcIndex = 380 - centerData.m_bandStepData[bandIndex][stepIndex];    
                                                }    
                                                else
                                                {
                                                    freqIndex = centerData.m_freqIndex[bandIndex][stepIndex].second;
                                                    //if right side index is 0, this is center freq which is not dual band, skip it
                                                    if(freqIndex == 0) continue; 
                                                    freqIndex += sweepNum;
                                                    
                                                    //can't use negative calfactors, so map high side bands from 381-760
                                                    ddcIndex = centerData.m_bandStepData[bandIndex][stepIndex] + 380;
                                                }
                                                
                                                if(freqIndex >= numFreqs) continue;
                                                
                                                unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                                                unsigned short LSBIndex = ddcIndex & 0xFF;
                                                
                                                bool hasFactorA = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), portA, msrPath2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq);
                                                bool hasFactorB = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), portB, msrPath2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq);
                                                bool hasFactorC = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), portC, msrPath2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq);
                                                bool hasFactorAB = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM), portA, portB, msrPath1, msrPathB, MSBIndex, LSBIndex, 0, 0, centerFreq);
                                                bool hasFactorAC = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM), portB, portC, msrPathB, msrPath2, MSBIndex, LSBIndex, 0, 0, centerFreq);   
                                                
                                                double* etermsA;
                                                double* etermsB;
                                                double* etermsC;
                                                double* etermsAB_inner6;
                                                double* etermsBC_inner6;
                                                
                                                if((hasFactorA && hasFactorB && hasFactorC && hasFactorAB && hasFactorAC) || (using_sim))
                                                {
                                                    etermsA = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), portA, msrPath1, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false); 
                                                    etermsB = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), portB, msrPathB, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false);
                                                    etermsC = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), portC, msrPath2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false);
                                                    
                                                    //Grab the 2-Port inner terms
                                                    etermsAB_inner6 = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM), portA, portB, msrPath1, msrPathB, MSBIndex, LSBIndex, 0, 0, centerFreq, false);
                                                    etermsBC_inner6 = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM), portB, portC, msrPathB, msrPath2, MSBIndex, LSBIndex, 0, 0, centerFreq, false);
                                                }
                                                if(!using_sim && (!hasFactorA || !hasFactorB || !hasFactorC || !hasFactorAB || !hasFactorAC || 
                                                    !etermsA || !etermsB || !etermsC || !etermsAB_inner6 || !etermsBC_inner6))
                                                {
                                                    
                                                    char key[100];
                                                    sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", portA, portB, portC,  (int)msrPath1, (int)msrPath2, (int)msrPathB,  MSBIndex, LSBIndex);
                                                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid swept multiport calfactor", UTL_VOID, NO_SITES, "portA:portB:portC:Path1:Path2:PathB:MSBIndex:LSBIndex", StringS(key), 
                                                        "Center Frequency", FloatS(centerFreq), "RF Frequency", FloatS(centerFreq + (((MSBIndex << 8) | LSBIndex)-380)*250000), __FILE__, __LINE__);
                                                
                                                }   
                                                    
                                                if(ReddragonTrace)//ReddragonTrace
                                                {
                                                    printf( "Swept:\n");
                                                    printf( "\t1-Port 3 E-Terms...\n");
                                                    printf( "\t\t(%d,%d,%f) e00_EDF=[%f][%f] e11_ESF=[%f][%f] e10e01_ERF=[%f][%f]\n", portA, (int)msrPath1, msrFreqs[freqIndex], etermsA[0], etermsA[1], etermsA[2], etermsA[3], etermsA[4], etermsA[5]);
                                                    printf( "\t\t(%d,%d,%f) e00_EDF=[%f][%f] e11_ESF=[%f][%f] e10e01_ERF=[%f][%f]\n", portB, (int)msrPathB, msrFreqs[freqIndex], etermsB[0], etermsB[1], etermsB[2], etermsB[3], etermsB[4], etermsB[5]);
                                                    printf( "\t\t(%d,%d,%f) e00_EDF=[%f][%f] e11_ESF=[%f][%f] e10e01_ERF=[%f][%f]\n", portC, (int)msrPath2, msrFreqs[freqIndex], etermsC[0], etermsC[1], etermsC[2], etermsC[3], etermsC[4], etermsC[5]);
                                                }
                                                
                                                
                                                if (ReddragonTrace)
                                                {
                                                    printf( "\t2-Port Inner 6 E-Terms...\n");
                                                    printf( "\t\t(%d,%d,%d,%f) e30_E30=[%f][%f] e03_E03=[%f][%f] e22_ELF=[%f][%f] e10e32_ETF=[%f][%f] e11_ELR=[%f][%f] e23e01_ETR=[%f][%f]\n",
                                                             portA, portB, (int)msrPath1, msrFreqs[freqIndex], etermsAB_inner6[0], etermsAB_inner6[1], etermsAB_inner6[2], etermsAB_inner6[3], 
                                                             etermsAB_inner6[4], etermsAB_inner6[5], etermsAB_inner6[6], etermsAB_inner6[7], etermsAB_inner6[8], etermsAB_inner6[9],
                                                             etermsAB_inner6[10], etermsAB_inner6[11]);
                                                    printf( "\t\t(%d,%d,%d,%f) e30_E30=[%f][%f] e03_E03=[%f][%f] e22_ELF=[%f][%f] e10e32_ETF=[%f][%f] e11_ELR=[%f][%f] e23e01_ETR=[%f][%f]\n",
                                                             portB, portC, (int)msrPath1, msrFreqs[freqIndex], etermsBC_inner6[0], etermsBC_inner6[1], etermsBC_inner6[2], etermsBC_inner6[3], 
                                                             etermsBC_inner6[4], etermsBC_inner6[5], etermsBC_inner6[6], etermsBC_inner6[7], etermsBC_inner6[8], etermsBC_inner6[9],
                                                             etermsBC_inner6[10], etermsBC_inner6[11]);
                                                }
                                                
                    
                                                //Pack the terms into full 12 Error Terms [24 Cartesian]                    
                                                double etermsAtoB [24] {0.0};
                                                double etermsBtoC [24] {0.0};
                                                IF_TESTER Build_12_error_terms (etermsAtoB, etermsA, etermsB, etermsAB_inner6);
                                                IF_TESTER Build_12_error_terms (etermsBtoC, etermsB, etermsC, etermsBC_inner6);
                                                if (ReddragonTrace)
                                                {
                                                    printf( "\t2-Port 12 E-Terms Packed...\n");
                                                    printf( "\t\t(%d,%d) \t", portA, portB );
                                                    for (int term=0; term<24; ++term)
                                                        printf( "%f\t", etermsAtoB[term]);
                                                    printf( "\n\t\t(%d,%d) \t", portB, portC );
                                                    for (int term=0; term<24; ++term)
                                                        printf( "%f\t", etermsBtoC[term]);
                                                    printf ("\n");    
                                                }
                                                
                                                //Calc A-->C
                                                double etermsAtoC [24] {0.0};
                                                CalcPredictedPairs_error_terms (portA, portB, etermsAtoB, portB, portC, etermsBtoC, etermsAtoC);
                                                if (ReddragonTrace) cout << "\t\tCalculated Predicted Pairs.\n";
                                                                            
                                                //Store A-->C
                                                //Re-use DirectCal routines - stuff arrays and log outside frequency loop                                                       
                                                e30     [freqIndex * 2    ] = etermsAtoC[2*E30_l-0];
                                                e30     [freqIndex * 2 + 1] = etermsAtoC[2*E30_l+1];
                                                e03     [freqIndex * 2    ] = etermsAtoC[2*E03_l-0];
                                                e03     [freqIndex * 2 + 1] = etermsAtoC[2*E03_l+1];
                                                e22     [freqIndex * 2    ] = etermsAtoC[2*ELF-0  ];
                                                e22     [freqIndex * 2 + 1] = etermsAtoC[2*ELF+1  ];
                                                e10e32  [freqIndex * 2    ] = etermsAtoC[2*ETF-0  ];
                                                e10e32  [freqIndex * 2 + 1] = etermsAtoC[2*ETF+1  ];
                                                e11r    [freqIndex * 2    ] = etermsAtoC[2*ELR-0  ];
                                                e11r    [freqIndex * 2 + 1] = etermsAtoC[2*ELR+1  ];
                                                e23e01  [freqIndex * 2    ] = etermsAtoC[2*ETR-0  ];
                                                e23e01  [freqIndex * 2 + 1] = etermsAtoC[2*ETR+1  ];
                                                if (ReddragonTrace) cout << "\t\tTemp Derived E-Terms stored.\n";
                                            
                                            }//dual Loop
                                            
                                        }//stepIndex Loop
                                        
                                    }//bandIndex Loop
                                    
                                }//sweepNum Loop
                                                  
                                PinM msrPinA       = GetGabPin( portA );
                                PinM msrPairedPinC = GetGabPin( portC );
                                    
                                //---------------------------------------------------------------------------------------------------------------
                                // Save error terms as calfactors
                                //---------------------------------------------------------------------------------------------------------------
                                SetCalFactors_Swept(msrPinA, msrPairedPinC, msrPath1, msrPath2, centerData);
                   
                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                // Convert error terms from cartesian to polar form for datalogging and ploting
                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                ConvertToPolarForm(msrRange, isSwept);
                   
                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                // Datalog Error Terms
                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                DatalogErrorTerms(msrPinA, msrPairedPinC, msrRange, isSwept, isDirectPair, derivDlogInfo);
                                
                            }//msrRange
           
                        }//sweep
                        
                    }//isSwept 

                }//End of Derivation Layers (d < szof)

            }//if szof
            else
            {//Derivation Path contains wrong size
                //Something is wrong here
                if (ReddragonTrace) printf( "\t Derivation **FAILED**, did not contain proper length of derivation paths.\n");
                for (int d=0; d<szOf-2; ++d)
                {                            
                    int portA = innerList[d]  +1;
                    int portB = innerList[d+1]+1;
                    int portC = innerList[d+2]+1;
                    
                    if (ReddragonTrace) printf( "\t\t Derivation: %d \t Ports A, B, C \t%d\t%d\t%d\n", d, portA, portB, portC);
                }
            }   

        }//!isDirectPair, run calcs above    
        
        #ifdef MATH_TEST
            break;  //**Math Test only; avoid ALL/ALL
        #endif    

    }//For... RFCalPortFreqList MULTIPORT
    
}//calc_multiS_nonDirectPaths()

//--------------------------------------------------------------------------------------------------
// Set Vector Calibration factors
//-------------------------------------------------------------------------------------------------
void Two_Port_Common::SetCalFactors_Vector(PinM msrPin, PinM msrPairedPin, RFRcvPathS msrPath1, RFRcvPathS msrPath2)
{
    // Set functions for Vector cal:
    // REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM,
    //  1) CalValues[0]  = Port-1 Leakage, Real e30
    //  2) CalValues[1]  = Port-1 Leakage, Img  e30
    //  3) CalValues[2]  = Port-2 Leakage, Real e03
    //  4) CalValues[3]  = Port-2 Leakage, Img  e03
    //  5) CalValues[4]  = Port-2 Match w.r.t. Port-1, Real e22
    //  6) CalValues[5]  = Port-2 Match w.r.t. Port-1, Img  e22
    //  7) CalValues[6]  = Transmission Tracking w.r.t. Port-1, Real e10e32
    //  8) CalValues[7]  = Transmission Tracking w.r.t. Port-1, Img  e10e32
    //  9) CalValues[8]  = Port-1 Match w.r.t. Port-2, Real e11r
    // 10) CalValues[9]  = Port-1 Match w.r.t. Port-2, Img  e11r
    // 11) CalValues[10] = Transmission Tracking w.r.t. Port-2, Real e23e01
    // 12) CalValues[11] = Transmission Tracking w.r.t. Port-2, Img  e23e01
    // Keys: Port, RF Measure Range (1/2/3), Digitizer, Frequency

    double CalValues[12];
    double calFreq;
    IntM ch1M = msrPin.GetSlotChannel();
    int port = ch1M[SITE_1];
    IntM ch2M = msrPairedPin.GetSlotChannel();
    int pairedPort = ch2M[SITE_1];
    
    for( int m = 0; m < msrFreqs.GetSize(); m++ )
    {
        calFreq = msrFreqs[m];
        CalValues[0] = e30[m * 2];      //real
        CalValues[1] = e30[m * 2 + 1];    //imaginary
        CalValues[2] = e03[m * 2];      //real
        CalValues[3] = e03[m * 2 + 1];    //imaginary
        CalValues[4] = e22[m * 2];      //real
        CalValues[5] = e22[m * 2 + 1];    //imaginary
        CalValues[6] = e10e32[m * 2];   //real
        CalValues[7] = e10e32[m * 2 + 1]; //imaginary
        CalValues[8] = e11r[m * 2];     //real
        CalValues[9] = e11r[m * 2 + 1];   //imaginary
        CalValues[10] = e23e01[m * 2];  //real
        CalValues[11] = e23e01[m * 2 + 1]; //imaginary


        if (ReddragonTrace)
        {
            printf( "(%d,%d,%d,%d,%f) e30=[%f][%f] e03=[%f][%f] e22=[%f][%f] e10e32=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f]\n", port, pairedPort, (int)msrPath1, (int)msrPath2,
                                    calFreq, CalValues[0], CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5], CalValues[6],
                                    CalValues[7], CalValues[8], CalValues[9], CalValues[10], CalValues[11]);
        }
        pREDDRAGONCalObj->Set( RFFactorTypeS(REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM), port, pairedPort, msrPath1, msrPath2, 0, 0, 0, 0, calFreq, CalValues); 

        if (ReddragonTrace)
        {
             //Lenny's order
             printf( "%d\t%d\t%f\t %f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\n", port, pairedPort, calFreq, CalValues[0], CalValues[1], CalValues[4], CalValues[5], 
                    CalValues[6], CalValues[7], CalValues[2], CalValues[3], CalValues[8], CalValues[9], CalValues[10], CalValues[11]);
        }

        // save error terms that are opposite to calibration orientation
        // calibration os performed in one orientation (ex. ports 1 to 3) but the opposite error terms (ex. e30 and e03) are swapped for the opposite orientation (ex. ports 3 to 1)
        CalValues[0] = e03[m * 2];      //real
        CalValues[1] = e03[m * 2 + 1];    //imaginary
        CalValues[2] = e30[m * 2];      //real
        CalValues[3] = e30[m * 2 + 1];    //imaginary
        CalValues[4] = e11r[m * 2];     //real
        CalValues[5] = e11r[m * 2 + 1];   //imaginary
        CalValues[6] = e23e01[m * 2];   //real
        CalValues[7] = e23e01[m * 2 + 1]; //imaginary
        CalValues[8] = e22[m * 2];      //real
        CalValues[9] = e22[m * 2 + 1];    //imaginary
        CalValues[10] = e10e32[m * 2];  //real
        CalValues[11] = e10e32[m * 2 + 1]; //imaginary

        if (ReddragonTrace)
        {
            printf( "(%d,%d,%d,%d,%f) e03=[%f][%f] e30=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f] e22=[%f][%f] e10e32=[%f][%f]\n", pairedPort, port, (int)msrPath2, (int)msrPath1,
                                    calFreq, CalValues[0], CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5], CalValues[6],
                                    CalValues[7], CalValues[8], CalValues[9], CalValues[10], CalValues[11]);
        }
        pREDDRAGONCalObj->Set( RFFactorTypeS(REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM), pairedPort, port, msrPath2, msrPath1, 0, 0, 0, 0, calFreq, CalValues); 

    }
}

//--------------------------------------------------------------------------------------------------
// Set Swept Calibration factors
//-------------------------------------------------------------------------------------------------
void Two_Port_Common::SetCalFactors_Swept(PinM msrPin, PinM msrPairedPin, RFRcvPathS msrPath1, RFRcvPathS msrPath2, REDDRAGON::SweptMeasureReadDataStruct centerData)
{
    // Set functions for Swept cal:
    // REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM,
    //  1) CalValues[0]  = Port-1 Leakage, Real e30
    //  2) CalValues[1]  = Port-1 Leakage, Img  e30
    //  3) CalValues[2]  = Port-2 Leakage, Real e03
    //  4) CalValues[3]  = Port-2 Leakage, Img  e03
    //  5) CalValues[4]  = Port-2 Match w.r.t. Port-1, Real e22
    //  6) CalValues[5]  = Port-2 Match w.r.t. Port-1, Img  e22
    //  7) CalValues[6]  = Transmission Tracking w.r.t. Port-1, Real e10e32
    //  8) CalValues[7]  = Transmission Tracking w.r.t. Port-1, Img  e10e32
    //  9) CalValues[8]  = Port-1 Match w.r.t. Port-2, Real e11r
    // 10) CalValues[9]  = Port-1 Match w.r.t. Port-2, Img  e11r
    // 11) CalValues[10] = Transmission Tracking w.r.t. Port-2, Real e23e01
    // 12) CalValues[11] = Transmission Tracking w.r.t. Port-2, Img  e23e01
    // Keys: Port, RF Measure Range (1/2/3), Digitizer, Frequency
    
    double CalValues[12];
    double rfFreq;
    IntM ch1M = msrPin.GetSlotChannel();
    int port = ch1M[SITE_1];
    IntM ch2M = msrPairedPin.GetSlotChannel();
    int pairedPort = ch2M[SITE_1];
    
    // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
    for (int sweepNum=0; sweepNum < centerData.numSweepsRequired; sweepNum++)
    {
        int sweepOffset = centerData.FreqOffsets[sweepNum];
    
        // loop center freq
        for( int bandIndex = 0; bandIndex < centerData.m_numCenterFreqs; ++bandIndex) 
        {
            double centerFreq = centerData.m_centerFreqs[bandIndex] + sweepOffset;    
                            
            //loop number of measurements for that center freq
            for (int stepIndex = 0; stepIndex < centerData.m_bandStepCounts[bandIndex]; ++stepIndex) 
            {
                for(int dual = 0; dual < 2; ++dual)
                {            
                    //index of the rfFreq 
                    int freqIndex; 
                    //index to map each rfFreq to its corresponding center freq. represents how many 250kHz steps each rfFreq is away from the center freq.
                    unsigned int ddcIndex; 
    
                    if(dual == 0)
                    {                        
                        freqIndex = centerData.m_freqIndex[bandIndex][stepIndex].first + sweepNum;
                            
                        //if right side band, use the right side index
                        if(centerData.m_bandPosition[bandIndex][stepIndex] == 1)
                            ddcIndex = centerData.m_bandStepData[bandIndex][stepIndex] + 380;
                        else
                            //can't use negative calfactors, so map low side bands from 0-380 (center at 380)
                            ddcIndex = 380 - centerData.m_bandStepData[bandIndex][stepIndex];    
                    }    
                    else
                    {
                        freqIndex = centerData.m_freqIndex[bandIndex][stepIndex].second;
                        //if right side index is 0, this is center freq which is not dual band, skip it
                        if(freqIndex == 0) continue; 
                        freqIndex += sweepNum;
                        //can't use negative calfactors, so map high side bands from 381-760
                        ddcIndex = centerData.m_bandStepData[bandIndex][stepIndex] + 380;
                    }
                    
                    //if storeIndex + sweep Offset would try to populate beyond size of result array,
                    //skip it (this happens when freqStep < 250KHz, the sweep loop might set an offset that goes beyond stopFreq
                    if(freqIndex >= numFreqs) continue; 
                                            
                    //rfFreq = msrFreqs[freqIndex];
                    CalValues[0] = e30[freqIndex * 2];      //real
                    CalValues[1] = e30[freqIndex * 2 + 1];    //imaginary
                    CalValues[2] = e03[freqIndex * 2];      //real
                    CalValues[3] = e03[freqIndex * 2 + 1];    //imaginary
                    CalValues[4] = e22[freqIndex * 2];      //real
                    CalValues[5] = e22[freqIndex * 2 + 1];    //imaginary
                    CalValues[6] = e10e32[freqIndex * 2];   //real
                    CalValues[7] = e10e32[freqIndex * 2 + 1]; //imaginary
                    CalValues[8] = e11r[freqIndex * 2];     //real
                    CalValues[9] = e11r[freqIndex * 2 + 1];   //imaginary
                    CalValues[10] = e23e01[freqIndex * 2];  //real
                    CalValues[11] = e23e01[freqIndex * 2 + 1]; //imaginary
                    
                    //each key can only hold 8 bits, but since our ddcIndex goes up to decimal 760, we need 10 bits to
                    //store the entire key, so shift the most significant 2 bits into the first key, and the least
                    //significant 8 bits into the second key.
                    unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                    unsigned short LSBIndex = ddcIndex & 0xFF;
            
                    if (ReddragonTrace && RFDumpTrace)
                    {
                        printf( "2PORTCALF: (%d,%d,%d,%d,%u,%u,%u,%f,%f) \ne30=[%f][%f] e03=[%f][%f] e22=[%f][%f] e10e32=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f]\n\n", port, pairedPort, (int)msrPath1, (int)msrPath2,
                                                ddcIndex, MSBIndex, LSBIndex, centerFreq, rfFreq, CalValues[0], CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5], CalValues[6],
                                                CalValues[7], CalValues[8], CalValues[9], CalValues[10], CalValues[11]);
                    }
                    pREDDRAGONCalObj->Set( RFFactorTypeS(REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM), port, pairedPort, msrPath1, msrPath2, MSBIndex, LSBIndex, 0, 0, centerFreq, CalValues);                   
            
                    // save error terms that are opposite to calibration orientation
                    // calibration os performed in one orientation (ex. ports 1 to 3) but the opposite error terms (ex. e30 and e03) are swapped for the opposite orientation (ex. ports 3 to 1)
                    CalValues[0] = e03[freqIndex * 2];      //real
                    CalValues[1] = e03[freqIndex * 2 + 1];    //imaginary
                    CalValues[2] = e30[freqIndex * 2];      //real
                    CalValues[3] = e30[freqIndex * 2 + 1];    //imaginary
                    CalValues[4] = e11r[freqIndex * 2];     //real
                    CalValues[5] = e11r[freqIndex * 2 + 1];   //imaginary
                    CalValues[6] = e23e01[freqIndex * 2];   //real
                    CalValues[7] = e23e01[freqIndex * 2 + 1]; //imaginary
                    CalValues[8] = e22[freqIndex * 2];      //real
                    CalValues[9] = e22[freqIndex * 2 + 1];    //imaginary
                    CalValues[10] = e10e32[freqIndex * 2];  //real
                    CalValues[11] = e10e32[freqIndex * 2 + 1]; //imaginary
            
                    if (ReddragonTrace && RFDumpTrace)
                    {
                        printf( "(%d,%d,%d,%d,%u,%u,%u,%f,%f) \ne03=[%f][%f] e30=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f] e22=[%f][%f] e10e32=[%f][%f]\n\n", pairedPort, port, (int)msrPath2, (int)msrPath1,
                                                ddcIndex, MSBIndex, LSBIndex, centerFreq, rfFreq, CalValues[0], CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5], CalValues[6],
                                                CalValues[7], CalValues[8], CalValues[9], CalValues[10], CalValues[11]);
                    }
                    pREDDRAGONCalObj->Set( RFFactorTypeS(REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM), pairedPort, port, msrPath2, msrPath1, MSBIndex, LSBIndex, 0, 0, centerFreq, CalValues); 
    
                }
            }
        }
    }
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void Two_Port_Common::DatalogErrorTerms(PinM msrPin, PinM msrPairedPin, int msrRange, bool isSwept, bool directCalPair, StringS derivInfo)
{
    if(ReddragonTrace) cout << "---------------------------DatalogErrorTerms( " << msrPin << ", " << msrPairedPin << ", msrRange=" << msrRange << ", " << msrFreqs << ")----------------------- " << endl;

    unsigned int    dlogTestID;
    unsigned int    minStepIndex;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    StringS         commentString;
    StringS         digInfoString;
    int             numDigits = 6;

    int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);
    int dlogPort2Num = (UniqueTestIDPerPort ? (int)msrPairedPin.GetSlotChannel()[SITE_1] : 0);
    int portIndex = (dlogPortNum << 5) | dlogPort2Num;
    int multiportIndex = directCalPair ? 0 : 4;
    
    if(MagE22DataArrayS1D[msrRange - 1] == -1000.0)
    {
        dlogTestID = GetDlogTestID(portIndex, msrRange, 0, 0, 0, 0, 0, 1, 0);
        IO.Print(commentString, "Invalid Digitizer Data: %s, %s, rng%i", digInfoString, msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE22DataArrayS1D[msrRange - 1][0], E22_Magnitude_expected, E22_Magnitude_expected + E22_Magnitude_loTol, E22_Magnitude_expected + E22_Magnitude_hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
        return;
    }

    bool dirMeas = GetDigitizerInfoString(msrPin, msrPairedPin, digInfoString);
    if (!dirMeas)
    {
        //Use the digInfoString to tell the derivation info
        digInfoString = derivInfo;
    }
    
    for( int m = 0; m < msrFreqs.GetSize(); m++ ) //msrFreqs.GetSize()
    {
        if(isSwept)
        {
            minStepIndex = static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / 1.0e4)); 
            if(minStepIndex > 850000) minStepIndex = 850001;
        }
        else
        {
            minStepIndex = static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / 1.0e6)); 
            if(minStepIndex > 8500) minStepIndex = 8501;
        }
        
        //E22 magnitude
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 1, 0, 0, 0, 0, 0, minStepIndex);
        IO.Print(commentString, "E22_Magnitude,        %s, rng%i, %s, %iMHz", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE22DataArrayS1D[msrRange - 1][m], E22_Magnitude_expected, E22_Magnitude_expected + E22_Magnitude_loTol, E22_Magnitude_expected + E22_Magnitude_hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);       
        // E22 phase
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 2, 0, 0, 0, 0, 0, minStepIndex);
        IO.Print(commentString, "E22_Phase radians,    %s, rng%i, %s, %iMHz ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        if (using_sim)
            PhaseE22DataArrayS1D[msrRange - 1][m] = E22_Phase_expected;
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, PhaseE22DataArrayS1D[msrRange - 1][m], E22_Phase_expected, E22_Phase_expected + E22_Phase_loTol, E22_Phase_expected + E22_Phase_hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
        // E10E32 magnitude
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 3, 0, 0, 0, 0, 0, minStepIndex);
        IO.Print(commentString, "E10E32_Magnitude,     %s, rng%i, %s, %iMHz ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE10E32DataArrayS1D[msrRange - 1][m], E10E32_Magnitude_expected, E10E32_Magnitude_expected + E10E32_Magnitude_loTol, E10E32_Magnitude_expected + E10E32_Magnitude_hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
        // E10E32 phase
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 4, 0, 0, 0, 0, 0, minStepIndex);
        IO.Print(commentString, "E10E32_Phase radians, %s, rng%i, %s, %iMHz ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        if (using_sim)
            PhaseE10E32DataArrayS1D[msrRange - 1][m] = E10E32_Phase_expected;
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, PhaseE10E32DataArrayS1D[msrRange - 1][m], E10E32_Phase_expected, E10E32_Phase_expected + E10E32_Phase_loTol, E10E32_Phase_expected + E10E32_Phase_hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
        // E11r magnitude
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 5, 0, 0, 0, 0, 0, minStepIndex);
        IO.Print(commentString, "E11r_Magnitude,       %s, rng%i, %s, %iMHz ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE11rDataArrayS1D[msrRange - 1][m], E11r_Magnitude_expected, E11r_Magnitude_expected + E11r_Magnitude_loTol, E11r_Magnitude_expected + E11r_Magnitude_hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
        // E11r phase
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 6, 0, 0, 0, 0, 0, minStepIndex);
        IO.Print(commentString, "E11r_Phase radians,   %s, rng%i, %s, %iMHz ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        if (using_sim)
            PhaseE11rDataArrayS1D[msrRange - 1][m] = E11r_Phase_expected;
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, PhaseE11rDataArrayS1D[msrRange - 1][m], E11r_Phase_expected, E11r_Phase_expected + E11r_Phase_loTol, E11r_Phase_expected + E11r_Phase_hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
        // E23E01 magnitude
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 7, 0, 0, 0, 0, 0, minStepIndex);
        IO.Print(commentString, "E23E01_Magnitude,     %s, rng%i, %s, %iMHz ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE23E01DataArrayS1D[msrRange - 1][m], E23E01_Magnitude_expected, E23E01_Magnitude_expected + E23E01_Magnitude_loTol, E23E01_Magnitude_expected + E23E01_Magnitude_hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
        // E23E01 phase
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 8, 0, 0, 0, 0, 0, minStepIndex);
        IO.Print(commentString, "E23E01_Phase radians, %s, rng%i, %s, %iMHz ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        if (using_sim)
            PhaseE23E01DataArrayS1D[msrRange - 1][m] = E23E01_Phase_expected;
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, PhaseE23E01DataArrayS1D[msrRange - 1][m], E23E01_Phase_expected, E23E01_Phase_expected + E23E01_Phase_loTol, E23E01_Phase_expected + E23E01_Phase_hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
    }
    
} // DatalogErrorTerms()

bool Two_Port_Common::GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString)
{
    bool rtnBool = true;
    UnsignedS       slot;
    UnsignedS       channel;
    BoolM1D         IsSysCoaxM1D;
    StringS         coaxS;
    StringS         digInfoString1;
    StringS         digInfoString2;

    if(RFDIAG.GetSetupResolved())
    {
        PinML mpins = msrPin.GetText() + "+" + msrPairedPin.GetText();  // pins for measuring with digitizer
        PinML digPins = RFDIAG.GetDIGPins(mpins);
        utl_IPinML      ipins = UTL_GetInternalPinML(digPins);
        for( utl_IPinMLIter  ipinsIter = ipins.Begin(); !ipinsIter.End(); ipinsIter++ )
        {
            // pin
            if(ipinsIter == ipins.Begin())
            {
                slot = (*ipinsIter).GetBoardSlot();
                channel = (*ipinsIter).GetBoardChannel();
                IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPin);
                coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
                IO.Print(digInfoString1, "DigSlot%iCh%i%s", slot, channel, coaxS);
            }
            else // paired pin
            {
                channel = (*ipinsIter).GetBoardChannel();
                IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPairedPin);
                coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
                if(slot == (*ipinsIter).GetBoardSlot()) IO.Print(digInfoString2, "Ch%i%s", channel, coaxS);
                else // digitizer channel not on same board
                    IO.Print(digInfoString2, "Slot%iCh%i%s", slot, channel, coaxS);
            }
        } // for (ipinsIter

        digInfoString = digInfoString1 + "-" + digInfoString2;
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    return( rtnBool );
} // GetDigitizerInfoString()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortPairInSet - checks that the port pair is in set, returns true if in set, otherwise returns false and adds the pair to the set of port pairs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS Two_Port_Common::PortPairInSet(PinM msrPin, PinM msrPairedPin)
{
    PortPair p1((const char *)msrPin.GetName(), (const char *)msrPairedPin.GetName());

    if(TestedPortPairSet.count(p1) > 0)
    {
        //cout << "(" << p1.first << ", " << p1.second << ") found\n" << endl;
        return true; // tested pair is found in set
    }
    else
    {
        TestedPortPairSet.insert(p1);   // insert pair to be tested
        TestedPortPairSet.insert(make_pair(p1.second, p1.first));    // insert reverse orientatio of pair to be tested
        return false;    // return false so that pair is tested
                         //cout << "(" << p1.first << ", " << p1.second << ") not found\n" << endl;
    }
} // PortPairInSet

void Two_Port_Common::PlotXYCompare2DArraysOfFloatS1D(
   ArrayOfFloatS1D& inArray,                // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
   ArrayOfFloatS1D& compareArray,         // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
   const StringS& plotFileName,               // plotFileName,
   const StringS& title,                      // plotTitle,
   const StringS& xLabel,                     // XLabel,
   const StringS& yLabel,                     // YLabel,
   const StringS& seriesDescription,          // Series 0 description
   const StringS& seriesInArrayPrefix,        // SeriesPrefix description of inArray data,
   const StringS& seriesCompareArrayPrefix,   // SeriesPrefix description of compareArray data,
   const StringS& seriesDim2Prefix,           // SeriesPrefix2,
   const BoolS1D& IsDim2Selected,             // Dimension2 Selection BoolS1D,
   const BoolS& savePngBool,                  // save png file
   const BoolS& showGridBool,                 // Show Grid
   const IntS& plotLinesPointsStyle,
   const bool isSwept 
   )
{
    StringS mode;
    if(isSwept)
        mode = "Swept";
    else
        mode = "Vector";
    
    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot - ySize = 1: Series 0 header description and xData
    IntS dim3Size = inArray[0].GetSize();

    for( UnsignedS dim2Option = 1; dim2Option <= inArray.GetSize(); ++dim2Option )
    {
        if(IsDim2Selected[dim2Option - 1] == false) continue;

        ySize += 2;    // add 2 to the size for the 2 arrays each time through the loop
    } // for( dim2Option
    

    FloatS2D    compareXYdata(ySize, dim3Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[xyDataIdx] = title; //seriesDescription;
    svRow2Column(xData, compareXYdata, xyDataIdx);
    
    

    for( UnsignedS dim2Option = 1; dim2Option <= inArray.GetSize(); ++dim2Option )
    {
        if(IsDim2Selected[dim2Option - 1] == false) continue;
        XYheader[++xyDataIdx] = seriesInArrayPrefix + " " + " " + seriesDim2Prefix + dim2Option.GetText();
        svRow2Column(inArray[dim2Option - 1], compareXYdata, xyDataIdx);
        XYheader[++xyDataIdx] = seriesCompareArrayPrefix + " " + " " + seriesDim2Prefix + dim2Option.GetText();
        svRow2Column(compareArray[dim2Option - 1], compareXYdata, xyDataIdx);
    } // for( dim2Option
     // for( UnsignedS dim1Option

    if(EnablePlot)
    {
        GNUPlotSV   plotSV(plotFileName, title);
        if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(compareXYdata, XYheader, "", "", false, false);
        if(savePngBool) plotSV.DoPlot("/tmp/Cal" + mode + "2Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/Cal" + mode + "2Port_") + plotFileName + ".txt");

} // PlotXYCompare2DArrayOfFloatS1D()

void Two_Port_Common::PlotXY2DArrayOfFloatS1D(
   ArrayOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim3Prefix,    // SeriesPrefix3,
   const BoolS1D& IsDim3Selected,      // Dimension3 Selection BoolS1D,
   const bool isSwept,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint   
   )
{

    StringS mode;
    if(isSwept)
        mode = "Swept";
    else
        mode = "Vector";
        
    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim4Size = inArray.GetSize();        

    for( UnsignedS dim3Option = 1; dim3Option <= inArray.GetSize(); ++dim3Option )
    {
        if(IsDim3Selected[dim3Option - 1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    } // for( dim3Option

    FloatS2D    currentXYdata(ySize, numFreqs);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[xyDataIdx] = seriesDescription;
    currentXYdata[xyDataIdx] = xData;   
        

    for( UnsignedS dim3Option = 1; dim3Option <= inArray.GetSize(); ++dim3Option )
    {
        if(IsDim3Selected[dim3Option - 1] == false) continue;
        XYheader[++xyDataIdx] = seriesPrefix + " " + " " + seriesDim3Prefix + dim3Option.GetText();
        currentXYdata[xyDataIdx] = inArray[dim3Option - 1];
    } // for( dim3Option

    if(EnablePlot)
    {
        GNUPlotSV   plotSV(plotFileName, title);
        if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata, XYheader, "", "", false, false);
        if(savePngBool) plotSV.DoPlot("/tmp/Vrf" + mode + "2Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/Vrf" + mode + "2Port_") + plotFileName + ".txt");

} // PlotXY2DArrayOfFloatS1D()
