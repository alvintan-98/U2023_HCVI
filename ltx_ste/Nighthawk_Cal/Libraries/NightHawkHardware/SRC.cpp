#include "SRC.h"
#include "PlotWrapper.h"
//#include "ModDemod.h"
#include <math.h>

NhSrc NHSRC;

NhSrc::NhSrc()
{

    EnableControl(true,true, true, true, true);
    Initialize();

}
NhSrc::~NhSrc()
{




}
void NhSrc::Initialize()
{
  //  printf("SRC::Initialize()\n");
    //ResetCPLD();
    EnableControl(true,true, true, true, true);
    PathSelect(SRC_P1_ISOLATION, SRC_P2_ISOLATION, SRC_PA2_HIGH);
    SetDSA(SRC_DSA1, 31.75);
    SetDSA(SRC_DSA2, 31.75);
    SetBBFilter(true);  //Set 50MHz filter
    ReadTemperature(); //Dummy to clear out ADC buffer
    FilterSelect(SRC_FILT_6GHZ);

}

double NhSrc::ReadTemperature()
{


    double voltage = ReadAdcVoltage(LOG_DET_TEMP, 10);

    double temp = voltage*500.0 - 275;

   // printf("Temperature Source = %f\n", temp);

    return(temp);


}
double NhSrc::ReadAdcVoltage(SrcMux muxconnection, unsigned averages)
{


    unsigned muxdata = (unsigned)muxconnection;

    WriteSrc( 0x09 , muxdata );      //mux
    WriteSrc(0x0A, 0x0);        //Kick off conversion
    unsigned long readback, valid;
    double accumulate = 0.0;
    for(unsigned j = 0; j<averages; j++)
    {
        WriteSrc(0x0A, 0x0);        //Kick off conversion

        int i;

        TIME.Wait(10ms);
        //try up to 100 times then give up
        for( i =0; i<100; i++)
        {
            readback = ReadSrc(0x0A);
            if(readback&0xC000)
                break ;
            WriteSrc(0x0A, 0x0);        //Kick off conversion
        }
        accumulate+=  (readback&0x3FFF) *(4.096/16384);

    }
//printf("TRIES = %i\n", i);
    return(accumulate/(double)averages);

}

void NhSrc::SetBBFilter(bool enable)
{
    if(enable)          //Use the 50MHz Filter
        WriteSrc(SRC_BB_REG_FNL,0x303);
    else    //Use the bypass filter
        WriteSrc(SRC_BB_REG_FNL,0x202);

}
void NhSrc::SetDSA(SrcDSA which_dsa, double db_atten)
{
    WriteSrc(SRC_DSA_REG_FNL,(unsigned)which_dsa);
    unsigned reg_val = (unsigned)round((db_atten*4.0));
    WriteSrc(SRC_DSA_REG_DATA_FNL, reg_val);

}
void NhSrc::PathSelect ( SrcPathStage1 path1 , SrcPathStage2 path2, SrcPathPa2Mode pamode)
{
    unsigned reg_data=0;

    reg_data|=path1;
    reg_data|=path2;
    reg_data|=pamode;
//printf("Path mode data %u\n", reg_data);

    WriteSrc(SRC_LNA_PATH_REG_FNL,reg_data);


}
void NhSrc::FilterSelect(SrcFilterPath filt)
{
//printf("Writing Filter = %u\n", (unsigned)filt);
     WriteSrc(SRC_BB_REG_FNL,(unsigned)filt);


}
void NhSrc::EnableControl(bool iq_mod, bool lna1, bool lna2, bool pa2, bool log_detector)
{
    unsigned reg_data = 0;
    unsigned value = 0;
    
    value = ((unsigned)iq_mod) << 10;
    reg_data|=  0x800 | value;           
 
    value = ((unsigned)lna1) << 8;
    reg_data|=  0x200 | value;  
    
    value = ((unsigned)lna2) << 6;
    reg_data|=  0x80  | value;  
    
    value = ((unsigned)pa2) << 4;
    reg_data|=  0x20  | value   ;          
    
    value = ((unsigned)log_detector) << 2;
    reg_data|=  0x8  | value;          //& ((unsigned)log_detector * 0x4);
 
//printf("Reg Data = %x\n", reg_data);
 
    WriteSrc(SRC_ENABLE_REG, reg_data);



}
void NhSrc::WriteSrc(unsigned addr, unsigned data)
{

    unsigned src_clk_wait = 32768;

#ifdef USING_CPIN
    unsigned src_din = 0x0;
    src_din = (addr&0x1F)<<16;
    src_din |= data&0xFFFF;
    writeReg(SRC_CLK_WAIT_VAL_ADDR, src_clk_wait);
    writeReg(SRC_DIN_ADDR, src_din);
#else
    unsigned src_din_msb, src_din_lsb;
    src_din_msb = 0x00;
    src_din_msb |= (addr&0x1F);

    src_din_lsb = data&0xFFFF;

    writeReg(SRC_CLK_WAIT_VAL_ADDR, src_clk_wait);
    writeReg(SRC_DIN_MSB_ADDR, src_din_msb);
    writeReg(SRC_DIN_LSB_ADDR, src_din_lsb);
#endif



//
//    unsigned src_din_msb, src_din_lsb;
//    unsigned src_clk_wait = 32768;
//    src_din_msb = 0x00;
//    src_din_msb |= (addr&0x1F);
//
//    src_din_lsb = data&0xFFFF;
//
//    writeReg(SRC_CLK_WAIT_VAL_ADDR, src_clk_wait);
//    writeReg(SRC_DIN_MSB_ADDR, src_din_msb);
//    writeReg(SRC_DIN_LSB_ADDR, src_din_lsb);

}
unsigned long NhSrc::ReadSrc(unsigned addr)
{

    unsigned src_clk_wait = 32768;

#ifdef USING_CPIN
    unsigned src_din =0x200000;
    src_din |= (addr&0x1F)<<16;

    writeReg(SRC_CLK_WAIT_VAL_ADDR, src_clk_wait);
    writeReg(SRC_DIN_ADDR, src_din);

    unsigned long data = readRegValue(SRC_DOUT_ADDR);

#else
    unsigned src_din_msb, src_din_lsb;

    src_din_msb = 0x20;
    src_din_msb |= (addr&0x1F);

    src_din_lsb = 0;

    writeReg(SRC_CLK_WAIT_VAL_ADDR, src_clk_wait);
    writeReg(SRC_DIN_MSB_ADDR, src_din_msb);
    writeReg(SRC_DIN_LSB_ADDR, src_din_lsb);
    unsigned long data = readRegValue(SRC_DOUT_ADDR);
#endif

    return(data);



//    unsigned src_din_msb, src_din_lsb;
//    unsigned src_clk_wait = 32768;
//    src_din_msb = 0x20;
//    src_din_msb |= (addr&0x1F);
//
//    src_din_lsb = 0;
//
//    writeReg(SRC_CLK_WAIT_VAL_ADDR, src_clk_wait);
//    writeReg(SRC_DIN_MSB_ADDR, src_din_msb);
//    writeReg(SRC_DIN_LSB_ADDR, src_din_lsb);
//    unsigned long data = readRegValue(SRC_DOUT_ADDR);
//    return(data);
}
