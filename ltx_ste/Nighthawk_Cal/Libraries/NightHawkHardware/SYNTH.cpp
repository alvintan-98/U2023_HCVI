#include "SYNTH.h"
#include "PlotWrapper.h"
//#include "ModDemod.h"
#include <stdio.h>
#include <math.h>

NhSynth NHSYNTH;

NhSynth::NhSynth()
{
    ResetCPLD();
    ProgramSystemRef();
    ProgramSrc( DEFAULT_RF_FREQ, POW_LVL_3, FILT_THRU ,  false);



}
NhSynth::~NhSynth()
{




}

void NhSynth::Initialize()
{
   // printf("SYNTH::Initialize()\n");
    ResetCPLD();
    ProgramSystemRef();
    ProgramSrc(DEFAULT_RF_FREQ, POW_LVL_0 , AUTO_SEL , true);
    ProgramMsr( DEFAULT_RF_FREQ, POW_LVL_3);
    ProgramLogSensor ( true , 0);
    ProgramDrc( 10MHz, 0.0 , true );
    ReadTemperature(); //Dummy to clear out ADC buffer


}
void NhSynth::ProgramSynth( SynthPLL pll  , unsigned rf_divide_value , unsigned n_val, double pfd_freq, SynthPllPower synth_pwr, unsigned cp_current, bool enabled)
{

    if((n_val>65536)||(n_val<75))
    {
        fprintf(stderr, "ProgramSynth ERROR. Invalid N\n");
        return;
    }

    if((rf_divide_value>64)||(rf_divide_value<1)||((rf_divide_value%2 !=0)&&(rf_divide_value !=1)))
    {
        fprintf(stderr, "ProgramSynth ERROR. Invalid RF Divider\n");
        return;
    }

    if(cp_current > 15)
    {
        fprintf(stderr, "ProgramSynth ERROR. Invalid CP Current\n");
        return;
    }

    unsigned long reg0, reg1, reg2, reg3, reg4, reg5;

    reg5 = 0x00580005;
    reg4 = 0x00850024;
    reg4 |= synth_pwr<<3;
    reg4 |= ((unsigned long)(log2(rf_divide_value)))<<20;
//printf("Divider Prog Value = %lu\n", (unsigned long)(log2(rf_divide_value)));

    reg3 = 0x0040025B;
    reg2 = 0x00000102;
    reg2 |= (cp_current&0xF)<<9;
    if(enabled)
        reg2 |=0x40;


    unsigned modulus = (unsigned)(pfd_freq/(pfd_freq/(double)rf_divide_value));
    reg1 = 0x00008001;
    reg1 |= modulus<<3;
    reg1 |= 1<<27; //8/9 prescaler

    reg0 = 0;
    reg0 |= n_val<<15;


    ProgramSynthReg(  pll, 5, reg5);
    ProgramSynthReg(  pll, 4, reg4);
    ProgramSynthReg(  pll, 3, reg3);
    ProgramSynthReg(  pll, 2, reg2);
    ProgramSynthReg(  pll, 1, reg1);
    ProgramSynthReg(  pll, 0, reg0); //WHOA..is this a bug?????
}
void NhSynth::ProgramSynthReg(SynthPLL pll, unsigned reg, unsigned long reg_val)
{

    unsigned    adf4351_csr;
    unsigned    adf4351_dat1;
    unsigned    adf4351_dat2;
    unsigned    adf4351_we;
    unsigned    adf4351_ce;
    unsigned    adf4351_ld;
    unsigned    adf4351_pd;
    unsigned    adf4351_busy;
    unsigned    adf4351_req;
    unsigned    adf4351_reg_1;
    unsigned    adf4351_reg_2;
    unsigned long   adf4351_reg_rb;
    bool            adf4351_busy_status;
    unsigned long readback_data;

    adf4351_csr             = SRC_MSR_ADF4351_csr;

    switch(pll)
    {
    case(SRC_PLL):
        adf4351_dat1        = SRC_ADF4351_dat1;
        adf4351_dat2        = SRC_ADF4351_dat2;
        adf4351_we          = 0x08;
        adf4351_req         = 0x0F;
        adf4351_ce          = 0x04;
        adf4351_ld          = 0x200;
        adf4351_pd          = 0x02;
        adf4351_busy        = 0x4000;


        WriteSynth ( adf4351_csr  , adf4351_we  );
        WriteSynth ( adf4351_csr  , 0x0E  );

        break;
    case(MSR_PLL):
        adf4351_dat1        = MSR_ADF4351_dat1;
        adf4351_dat2        = MSR_ADF4351_dat2;
        adf4351_we          = 0x80;
        adf4351_req         = 0xF0;
        adf4351_ce          = 0x40;
        adf4351_ld          = 0x400;
        adf4351_pd          = 0x20;
        adf4351_busy        = 0x8000;


        WriteSynth ( adf4351_csr  , adf4351_we  );
        WriteSynth ( adf4351_csr  , 0xE0  );

        break;
    default:
        break;

    }

 
    adf4351_reg_1           =   unsigned(( reg_val        ) >>16);
    adf4351_reg_2           =   unsigned(( reg_val & 0x0000FFFF ));
 
    readback_data         = ReadSynth(adf4351_csr );
    if ( ( readback_data & adf4351_busy ) == 0)
    {
        adf4351_busy_status = false;
    }
    else
    {
        adf4351_busy_status = true;
    }

    if (!adf4351_busy_status)
    {

 
        WriteSynth      ( adf4351_dat1 , adf4351_reg_1   );
        WriteSynth       ( adf4351_dat2 , adf4351_reg_2   );
        WriteSynth      ( adf4351_csr  , adf4351_req     );
        readback_data              = ReadSynth( adf4351_csr );
    }
     else
        fprintf (stderr, "ERROR: PLL not Ready\n");
//
//
//    readback_data                 = ReadSynth( adf4351_dat1 );
//    adf4351_reg_rb          = (  (readback_data) & 0xFFFF ) << 16;
//
//    readback_data              = ReadSynth( adf4351_dat2 );
//    adf4351_reg_rb          = (  (readback_data) | adf4351_reg_rb ) ;
//
//#endif
//
//
//    //TIME.Wait(0.5ms);


}
void NhSynth::ProgramMsr( FloatS freq, SynthPllPower power_val)
{
    if(freq < FREQ_MIN)
    {
        fprintf(stderr, "ERROR: Frequency requested is below minimum value of: %f\n", FREQ_MIN);
        return;
    }
    if(freq> FREQ_MAX)
    {
        fprintf(stderr, "ERROR: Frequency requested is above maximum value of: %f\n", FREQ_MAX);
        return;
    }
//-- -----------------------------------
//-- Figure out where to run the vco
//-- ------------------------------------
    double divider_ratio = 1.0;
    double vco_freq;
    SynthPath path;

    if(freq>SYNTH_MAX_CUTOFF_FREQ)    //--Above this freq we assume that the doubler is being used
    {
        vco_freq     = freq/2.0;
        path         = PATH_DOUBLE;
    }
    else
    {
        if(freq<SYNTH_MIN_FREQ) //    --Calculate the divider required and the vco freq
        {
            double divider_ratio_fl = SYNTH_MIN_FREQ/freq   ;
            divider_ratio           = pow(2.0, double(round((log(divider_ratio_fl)/log(2.0))+0.5  )));
            vco_freq                = freq*divider_ratio;

            path         = PATH_THRU;
        }
        else
            vco_freq = freq;
    }

    if(path!=PATH_DOUBLE)
    {
        // printf("                    !PATH DOUBLE!\n");
  
        WriteSynth(0x04,  0xF);
      
    } else
    {
   
        WriteSynth(0x04,  0xA);
      
    }



//-- --------------------------------
//-- Determine N divider value and pfd_freq
//-- --------------------------------

    double n_fl = vco_freq/TARGET_PFD;   //20MHz;   //--TARGET_PFD
    unsigned indx =  (unsigned)round(n_fl);
    double n_used = double(indx);
    double pfd_freq = vco_freq/n_used;

  //   printf(" PFD Freq = %f       N Divider = %f    Divider Ratio =  %f\n", pfd_freq, n_used, divider_ratio);
 

    ProgramDDSByte(MSR_DDS, 0x0000, 0x99);
//printf("DDSFREQ = %f\n", pfd_freq);
    SetDDSFreq(MSR_DDS, pfd_freq);
    
    ProgramSynth( MSR_PLL , (unsigned)divider_ratio , (unsigned)n_used ,pfd_freq,  power_val, 7, true);
  






}
void NhSynth::ProgramSrc( FloatS freq, SynthPllPower power_val , SynthSrcFilter filter , bool enable)
{
//-- ------------------------------------
//-- Initial Error Check
//-- ------------------------------------
    if(freq < FREQ_MIN)
    {
        fprintf(stderr, "ERROR: Frequency requested is below minimum value of: %f\n", FREQ_MIN);
        return;
    }
    if(freq> FREQ_MAX)
    {
        fprintf(stderr, "ERROR: Frequency requested is above maximum value of: %f\n", FREQ_MAX);
        return;
    }


    SynthPath path = PATH_THRU;

//-- -----------------------------------
//-- Figure out where to run the vco
//-- ------------------------------------
    double divider_ratio = 1.0;
    double vco_freq;


    if(freq>SYNTH_MAX_CUTOFF_FREQ)    //--Above this freq we assume that the doubler is being used
    {
        vco_freq     = freq/2.0;
        path         = PATH_DOUBLE;
    }
    else
    {
        if(freq<SYNTH_MIN_FREQ) //    --Calculate the divider required and the vco freq
        {
            double divider_ratio_fl        = SYNTH_MIN_FREQ/freq   ;
            divider_ratio           = pow(2.0, double(round((log(divider_ratio_fl)/log(2.0))+0.5  )));
            vco_freq                = freq*divider_ratio;

            path         = PATH_THRU;
        }
        else
            vco_freq = freq;
    }

    double actual_output_freq = vco_freq/divider_ratio; //output freq of ADI Synth
//-- --------------------------------
//-- Determine N divider value and pfd_freq
//-- --------------------------------

    double n_fl = vco_freq/TARGET_PFD;  //20MHz;   //--TARGET_PFD
    unsigned indx = (unsigned)round(n_fl);
    double n_used = double(indx);
    double pfd_freq = vco_freq/n_used;

//printf(" PFD Freq = %f       N Divider = %f    Divider Ratio =  %f\n", pfd_freq, n_used, divider_ratio);



FloatS timetodostuff;
TIME.StopTimer();
TIME.StartTimer();

    ProgramDDSByte(SRC_DDS, 0x0000, 0x99);
    SetDDSFreq(SRC_DDS, pfd_freq);
    //  SetDDSFreq(SRC_DDS, 10MHz);
    // ProgramSynth_LO     ( SRC_ADF4351  , SRC_LO_Frequncey   , synth_fres , synth_ref_freq , synth_ref_div    , F                 , F           , T         , synth_pwr , 7                   , synth_low_spur , src_output_on)
     ProgramSynth( SRC_PLL , (unsigned)divider_ratio , (unsigned)n_used ,pfd_freq,  power_val, 7, enable);
    //ProgramSynthFast( SRC_PLL , (unsigned)divider_ratio , (unsigned)n_used ,pfd_freq,  power_val, 7, enable);
timetodostuff = TIME.StopTimer();
//printf("Program Synth Time = %f\n", timetodostuff.GetScalarValue());

#if 0
    ProgramSynthReg( SRC_PLL , 5 , 0x580005  );//-- 0x0d80005
    TIME.Wait(10ms);
    ProgramSynthReg( SRC_PLL , 4 , 0x85002c  );//-- 0xa5002C
    TIME.Wait(10ms);
    ProgramSynthReg( SRC_PLL , 3 , 0x4b3     );//-- 0x00004B3
    TIME.Wait(10ms);
    ProgramSynthReg ( SRC_PLL , 2 , 0x4ec2    );//-- 0x2004EC2
    TIME.Wait(10ms);
    ProgramSynthReg( SRC_PLL , 1 , 0x8000051 );//-- 0x8000011
    TIME.Wait(10ms);
    ProgramSynthReg ( SRC_PLL , 0 , 0x7a8000  );//-- 0x03D0008
#endif

     //TIME.Wait(10ms);

    // printf("Actual Freq = %f\n", actual_output_freq);
    //Figure out which filter
    if(filter == AUTO_SEL)
    {
        filter = FILT_LOW;
        if  ( actual_output_freq >=  SYNTH_SRC_Filter1 )
            filter  = FILT_LOW_MID;
        if  ( actual_output_freq >= SYNTH_SRC_Filter2 )
            filter  = FILT_MID_HI;
        if  ( actual_output_freq >= SYNTH_SRC_Filter3 )
            filter  = FILT_HI;
        if  ( actual_output_freq >= SYNTH_SRC_Filter4 )
            filter  = FILT_THRU;


    }

    switch(filter)
    {

    case(FILT_THRU):
 //printf("Filter Thru\n");
        WriteSynth(0x03,  0xAAAF   );
        break;
    case(FILT_LOW):
 //printf("Filter Low\n");
        WriteSynth(0x03,  0xAABA   );
        break;
    case(FILT_LOW_MID):
 //printf("Filter Low Mid\n");
        WriteSynth(0x03,  0xAEFA   );
        break;
    case(FILT_MID_HI):
 //printf("Filter Mid Hi\n");
        WriteSynth(0x03,  0xAFEA   );
        break;
    case(FILT_HI):
 //printf("Filter Hi\n");
        WriteSynth(0x03,  0xABAA   );
        break;
    default:
        break;
    }
    switch(path)
    {
    case(PATH_THRU):
        WriteSynth(0x03,  0xF000   );
        break;
    case(PATH_DOUBLE):
        WriteSynth(0x03,  0xA000   );
        break;
    default:
        break;
    }





}

void NhSynth::ResetCPLD()
{

    WriteSynth(0x01, 0x8000);

}

void NhSynth::ProgramSystemRef()
{


    ProgramDDSByte(REF_DDS, 0x0000, 0x99);
    SetDDSFreq(REF_DDS, 10MHz);



}

void NhSynth::SetDDSFreq(SynthDDS dds, double freq)
{


    unsigned long long reg;
    double desiredDDSVAL = pow(2,48)*freq/SYSTEM_REFERENCE_FREQ;
    double ddsval=round(desiredDDSVAL );
    
 //  printf("DDSVAL = %f Desired Val = %f   Freq error = %f\n", ddsval, desiredDDSVAL, desiredDDSVAL-ddsval);
    reg=static_cast<unsigned long long>(ddsval);
//printf("DDSRegVAL = %llu\n", reg);
    ProgramDDSByte(dds, 0x01A6, (reg&0xff) );
    ProgramDDSByte(dds, 0x01A7, (reg&0xff00)>>8);
    ProgramDDSByte(dds, 0x01A8, (reg&0xff0000)>>16);
    ProgramDDSByte(dds, 0x01A9, (reg&0xff000000)>>24);
    reg=reg>>32;
    ProgramDDSByte(dds, 0x01AA,(reg&0xff) );
    ProgramDDSByte(dds, 0x01AB,(reg&0xff00)>>8 );

}

void NhSynth::ProgramDDSByte(SynthDDS dds, unsigned reg, unsigned reg_val)
{
    unsigned dds_csr, dds_dat;
    unsigned reg_1, reg_2;
    switch(dds)
    {
    case(REF_DDS):
        dds_csr = REF_AD9912_csr;
        dds_dat = REF_AD9912_dat;
        break;
    case(SRC_DDS):
        dds_csr = SRC_AD9912_csr;
        dds_dat = SRC_AD9912_dat;
        break;
    case(MSR_DDS):
        dds_csr = MSR_AD9912_csr;
        dds_dat = MSR_AD9912_dat;
        break;
    case(DRC_DDS):
        dds_csr = DRC_AD9912_csr;
        dds_dat = DRC_AD9912_dat;
        break;

    default:
        break;

    }
    reg_1 = reg>>8;
    reg_2 = reg &0xFF;

    WriteSynth(dds_dat, reg_1);
    WriteSynth(dds_csr, 0x04);

    WriteSynth(dds_dat, reg_2);
    WriteSynth(dds_csr, 0x04);

    WriteSynth(dds_dat, reg_val);
    WriteSynth(dds_csr, 0x06);

    WriteSynth(dds_csr, 0x30);
    WriteSynth(dds_csr, 0x20);



}
double NhSynth::ReadTemperature()
{
    WriteSynth(0x07, 0xFF); //Enable the sensors..all of em

    double voltage = ReadAdcVoltage(DET_TEMP_SRC, 10);

    double temp = voltage*500.0 - 275;

 //   printf("Temperature = %f\n", temp);

    return(temp);


}
void NhSynth::ProgramLogSensor ( bool enable , unsigned sen_num)
{
    unsigned        ad8318_addr;
    unsigned long   readback_data;

    if      ( sen_num =  0 )
        if  ( enable )
            ad8318_addr  = 0x03;
        else
            ad8318_addr  = 0x02;
    else if ( sen_num =  1 )
        if  ( enable )
            ad8318_addr  = 0x0C;
        else
            ad8318_addr  = 0x08;
    else if ( sen_num =  2 )
        if  ( enable)
            ad8318_addr  = 0x30;
        else
            ad8318_addr  = 0x20;
    else if ( sen_num =  3 )
        if  ( enable )
            ad8318_addr  = 0xC0;
        else
            ad8318_addr  = 0x80;
    else
    {
    }

    WriteSynth  (SYNTH_AD8318_CSR , ad8318_addr);
    if ( false )
    {
        readback_data         = ReadSynth(SYNTH_AD8318_CSR);
        printf(" Readback Data from AD8318 =  %f\n", readback_data);
    }
}



void NhSynth::WriteSynth(unsigned addr, unsigned data)
{


    unsigned syn_clk_wait =   32768;

#ifdef USING_CPIN
    unsigned syn_din = 0x0;
    syn_din = (addr&0x1F)<<16;
    syn_din |= (data&0xFFFF);
    
    
//TIME.StartTimer();
    writeReg(SYN_CLK_WAIT_VAL_ADDR, syn_clk_wait);
//printf("Synth writeReg = %f\n", TIME.StopTimer().GetScalarValue());
    writeReg(SYN_DIN_ADDR, syn_din);
#else
    unsigned syn_din_msb, syn_din_lsb;
    syn_din_msb = 0x00;
    syn_din_msb |= (addr&0x1F);

    syn_din_lsb = data&0xFFFF;

    writeReg(SYN_CLK_WAIT_VAL_ADDR, syn_clk_wait);
    writeReg(SYN_DIN_MSB_ADDR, syn_din_msb);
    writeReg(SYN_DIN_LSB_ADDR, syn_din_lsb);
#endif

}
unsigned long NhSynth::ReadSynth(unsigned addr)
{


    unsigned syn_clk_wait = 32768;

#ifdef USING_CPIN
    unsigned syn_din =0x200000;
    syn_din |= (addr&0x1F)<<16;

    writeReg(SYN_CLK_WAIT_VAL_ADDR, syn_clk_wait);
    writeReg(SYN_DIN_ADDR, syn_din);
    unsigned long data = readRegValue(SYN_DOUT_ADDR);

#else
    unsigned syn_din_msb, syn_din_lsb;

    syn_din_msb = 0x20;
    syn_din_msb |= (addr&0x1F);

    syn_din_lsb = 0;

    writeReg(SYN_CLK_WAIT_VAL_ADDR, syn_clk_wait);
    writeReg(SYN_DIN_MSB_ADDR, syn_din_msb);
    writeReg(SYN_DIN_LSB_ADDR, syn_din_lsb);
    unsigned long data = readRegValue(SYN_DOUT_ADDR);
#endif

    return(data);
}
double NhSynth::ReadAdcVoltage(SynthAdcMux muxconnection, unsigned averages)
{

    // DET_TEMP_SRC, DET_RF_VOUT_SRC, LCKDET_SOURCE, LCKDET_MEASURE, DET_TEMP_LJC, DET_RF_VOUT_LJC, MUX_GND, EXT_MUX};

    unsigned muxdata = (unsigned)muxconnection;


    unsigned long   data_bits;
    bool            use_ext_mux = false;
    bool            use_ld_src  = false;
    bool            use_ld_drc  = false;

    if      ( muxdata >= 8 )
    {
        // Used for External Mux Control
        data_bits   = 7;
        if      (( muxdata >= 16 ) &&  ( muxdata <= 23 ))
        {
            data_bits   |= ( (muxdata-16) << 4 );
            WriteSynth  ( 0x04 , 0xB0 );
            use_ext_mux = true;
        }
        else if ( muxdata <= 15 )
        {
            data_bits   |= ( (muxdata-8) << 4 );
            WriteSynth  ( 0x04 , 0xE0 );
            use_ext_mux = true;
        }
        else
        {
        }
    }
    else
    {
        data_bits   = muxdata;
        if      (( muxdata >= 4 ) &&  ( muxdata <= 5 ))
        {
            ProgramLogSensor       ( true , 1  );
            use_ld_src              = true;
        }
        else if (( muxdata >= 0 ) &&  ( muxdata <= 1 ))
        {
            ProgramLogSensor       ( true , 0  );
            use_ld_drc              = true;
        }
        else
        {
        }
    }





    WriteSynth( 0x09 , data_bits );       //mux  0x04



    // WriteSynth( 0x09 , muxdata );      //mux
    WriteSynth(0x0A, 0x0);        //Kick off conversion
    unsigned long readback, valid;
    double accumulate = 0.0;
    for(unsigned j = 0; j<averages; j++)
    {
        WriteSynth(0x0A, 0x0);        //Kick off conversion

        int i;

        TIME.Wait(10ms);
        //try up to 100 times then give up
        for( i =0; i<100; i++)
        {
            readback = ReadSynth(0x0A);
            if(readback&0xC000)
                break ;
            WriteSynth(0x0A, 0x0);        //Kick off conversion
            printf("Try %i\n", i);
        }
        accumulate+=  (readback&0x3FFF) *(4.096/16384);

    }
//printf("TRIES = %i\n", i);
    return(accumulate/(double)averages);

}

void NhSynth::ProgramDrcRaw( FloatS freq, double dsaAttenValue)
{
    //-- ------------------------------------
    //-- Initial Error Check
    //-- ------------------------------------
    if(freq < SYNTH_DRC_FREQ_MIN)
    {
        fprintf(stderr, "ERROR: Frequency requested is below minimum value of: %f\n", SYNTH_DRC_FREQ_MIN);
        return;
    }
    if(freq> SYNTH_DRC_FREQ_MAX)
    {
        fprintf(stderr, "ERROR: Frequency requested is above maximum value of: %f\n", SYNTH_DRC_FREQ_MAX);
        return;
    }



    ProgramDDSByte      (DRC_DDS, 0x0000, 0x99);
    SetDDSFreq          (DRC_DDS, freq );

    ProgramDDSByte      (DRC_DDS, 0x0000, 0x99);

    ProgramDDSByte      (DRC_DDS, 0x0000, 0x82);
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x99);
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x0F);
 
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x83);
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x99);
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x0F);

 
 
    SynthDSA dsa_num    = SYN_DRC_DSA;
    ProgramDsaSynth     ( dsa_num , dsaAttenValue );

}
void NhSynth::ProgramDrcCalibrated(FloatS freq, FloatS powerLevel, FloatS offsetCalfactor, FloatS gainCalfactor)
{

    double dsaValue           = powerLevel*gainCalfactor + offsetCalfactor;
//printf("Dsa Value = %f\n", dsaValue);

    ProgramDrcRaw(   freq, dsaValue);

 


}

void NhSynth::ProgramDrc( FloatS freq, FloatS power_lvl , bool drc_enable )
{
    //-- ------------------------------------
    //-- Initial Error Check
    //-- ------------------------------------
    if(freq < SYNTH_DRC_FREQ_MIN)
    {
        fprintf(stderr, "ERROR: Frequency requested is below minimum value of: %f\n", SYNTH_DRC_FREQ_MIN);
        return;
    }
    if(freq> SYNTH_DRC_FREQ_MAX)
    {
        fprintf(stderr, "ERROR: Frequency requested is above maximum value of: %f\n", SYNTH_DRC_FREQ_MAX);
        return;
    }



    ProgramDDSByte      (DRC_DDS, 0x0000, 0x99);
    SetDDSFreq          (DRC_DDS, freq );

    ProgramDDSByte      (DRC_DDS, 0x0000, 0x99);

    ProgramDDSByte      (DRC_DDS, 0x0000, 0x82);
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x99);
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x0F);

    ProgramDDSByte      (DRC_DDS, 0x0000, 0x83);
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x99);
    ProgramDDSByte      (DRC_DDS, 0x0000, 0x0F);

    if  ( power_lvl > SYNTH_DRC_MAXOUT )
    {
        power_lvl   = SYNTH_DRC_MAXOUT;
    }

    if ( !drc_enable)
    {
        power_lvl   = SYNTH_DRC_MINOUT;
    }

    // if (DisplayDetails)
    // {
    //     printf(" DRC Out = %f\n", (double)power_lvl);
    // }


    power_lvl           = -1.*( power_lvl - SYNTH_DRC_PWR_OFFSET );
    SynthDSA dsa_num    = SYN_DRC_DSA;
    ProgramDsaSynth     ( dsa_num , power_lvl );

}
void NhSynth::ProgramDsaSynth    ( SynthDSA dsa_number , FloatS atten_val )
{

    if ( atten_val < 0.0 )
    {
        atten_val = 0.0;
    }

    unsigned long   reg_write_data;
    unsigned long   reg_write_data1;
    unsigned long   reg_write_data2;

    if      ( atten_val <=SYNTH_DSA_31p75_ATTEN )
    {
        atten_val = atten_val / SYNTH_DSA_31p75_STEP;
    }
    else
    {
        //atten_val = (FloatS)( pow( 2.,  ^ (FloatS)(SYNTH_DSA_31p75_BITS) - 1.0);
        atten_val = (FloatS)( pow( 2., double(SYNTH_DSA_31p75_BITS)) - 1.0);
    }

    switch(dsa_number)
    {
    case(SYN_DRC_DSA):
        reg_write_data1         =  SYNTH_DSA_DRC_WE;
        break;
    case(SYN_DSA2):
        reg_write_data1         =  SYNTH_DSA2_WE;
        break;
    case(SYN_DSA3):
        reg_write_data1         =  SYNTH_DSA3_WE;
        break;
    default:
        reg_write_data          = 0; //  Won't write anything
        break;
    }

    reg_write_data1 = reg_write_data1;
    reg_write_data2 = (unsigned long)MATH.Round( atten_val );
    reg_write_data  = reg_write_data1 | reg_write_data2;
//printf("Atten value = %u\n", reg_write_data2);
    WriteSynth      (SYNTH_DSA_REG, reg_write_data);

}
