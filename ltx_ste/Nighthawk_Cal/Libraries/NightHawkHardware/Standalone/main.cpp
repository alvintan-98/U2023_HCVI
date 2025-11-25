 

#include <vector>
#include <string>
#include "NightHawkControl.h"
 
 

#include <stdio.h>
#include <stdlib.h>




#include "rts_timer.h"

#include "FEM.h"
#include "SRC.h"
#include "SYNTH.h"


int main()
{

 

    unsigned val = readRegValue(0x500);
    printf("Fpga Revision     = %10X\n", val); 
    printf("FEM Temperature   = %10f\n", NHMSR.ReadTemperature(MSR_TSENSE2));
    printf("SRC Temperature   = %10f\n", NHSRC.ReadTemperature());
    printf("SYNTH Temperature = %10f\n", NHSYNTH.ReadTemperature());
    
    
    
    printf("SYNTH 1074 VTUNE = %10f\n" ,NHSYNTH.ReadAdcVoltage(VTUNE_1074, 10));
    
    printf("FEM Current 7V P1 = %10f\n" , NHMSR.ReadAdcVoltage(MSR_7V_1, 10 )/2.0);
    printf("FEM Current 5V P1 = %10f\n" , NHMSR.ReadAdcVoltage(MSR_5V_1, 10 )/2.0);
    printf("FEM Current 7V P2 = %10f\n" , NHMSR.ReadAdcVoltage(MSR_7V_2, 10 )/2.0);
    printf("FEM Current 5V P2 = %10f\n" , NHMSR.ReadAdcVoltage(MSR_5V_2, 10 )/2.0);
    printf("FEM Current 7V P3 = %10f\n" , NHMSR.ReadAdcVoltage(MSR_7V_3, 10 )/2.0);
    printf("FEM Current 5V P3 = %10f\n" , NHMSR.ReadAdcVoltage(MSR_5V_3, 10 )/2.0);
    printf("FEM Current 7V P4 = %10f\n" , NHMSR.ReadAdcVoltage(MSR_7V_4, 10 )/2.0);
    printf("FEM Current 5V P4 = %10f\n" , NHMSR.ReadAdcVoltage(MSR_5V_4, 10 )/2.0);
    
/*    NHSYNTH.Initialize();
    NHSYNTH.ProgramSystemRef();
    NHMSR.SetFeMode(NH_P1, MSR_FE_SOURCE);
    NHMSR.SetDsa(NH_P1, MSR_DSA_SRC, 0.0);
    NHSYNTH.ProgramSrc( 2.44e9, POW_LVL_3 , FILT_THRU ,  true);
    NHSRC.PathSelect(SRC_P1_AMP, SRC_P2_AMP_LF, SRC_PA2_HIGH);
    NHSRC.SetDSA(SRC_DSA1, 0.0);
    NHSRC.SetDSA(SRC_DSA2, 0.0);
    
    NHSYNTH.ProgramDrc         ( 100e6, 0.0  );
*/ 


    return(0);
}



