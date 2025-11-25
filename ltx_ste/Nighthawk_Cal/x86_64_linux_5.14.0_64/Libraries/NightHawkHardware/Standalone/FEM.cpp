#include "FEM.h"
#include "stdio.h"
//#include "PlotWrapper.h"
//#include "ModDemod.h"

NhMsr NHMSR;

NhMsr::NhMsr()
{

    EnableControl(true);
    Initialize();


}
NhMsr::~NhMsr()
{




}
void NhMsr::Initialize()
{

    printf("FEM::Initialize()\n");
    EnableControl(true);

    for(unsigned i = 0; i<4; i++)
    {
        SetFeMode(ZeroBasedIndexToPort(i), MSR_FE_ISOLATION);

        SetDsa(ZeroBasedIndexToPort(i), MSR_DSA_SRC, 31.75);
        SetDsa(ZeroBasedIndexToPort(i), MSR_DSA_RX,  31.75);
        SetDsa(ZeroBasedIndexToPort(i), MSR_DSA_IF,  31.75);

        SetPath(ZeroBasedIndexToPort(i), ISOLATION, MSR_FILTER_BYPASS, ISOLATION, MSR_IF_FILTER_65MHz);

    }
}

double NhMsr::ReadPowerDetector(NhPort port, unsigned averages)
{
    unsigned long muxdata = port - 0x11;
    WriteMsr( 0x09 , muxdata );      //mux

    WriteMsr(0x0A, 0x0);        //Kick off conversion
    WriteMsr(0x0A, 0x0);        //Kick off conversion
    WriteMsr(0x0A, 0x0);        //Kick off conversion

    unsigned long readback, valid;
    double accumulate = 0.0;
    for(unsigned j = 0; j<averages; j++)
    {
        WriteMsr(0x0A, 0x0);        //Kick off conversion

        int i;

        wait(0.01);
        //TIME.Wait(10ms);
        //try up to 1000 times then give up
        for( i =0; i<100; i++)
        {
            readback = ReadMsr(0x0A);
            if(readback&0xC000)
                break ;
            WriteMsr(0x0A, 0x0);        //Kick off conversion
        }
        accumulate+=  (readback&0x3FFF) *(4.096/16384);

    }
//printf("TRIES = %i\n", i);
    return(accumulate/(double)averages);

}
double NhMsr::ReadAdcVoltage(MsrAdcConnection connection, unsigned averages)
{
    unsigned long muxdata = connection;

    WriteMsr( 0x09 , muxdata );      //mux

    WriteMsr(0x0A, 0x0);        //Kick off conversion
    WriteMsr(0x0A, 0x0);        //Kick off conversion
    WriteMsr(0x0A, 0x0);        //Kick off conversion

    unsigned long readback, valid;
    double accumulate = 0.0;
    for(unsigned j = 0; j<averages; j++)
    {
        WriteMsr(0x0A, 0x0);        //Kick off conversion

        int i;
        
        wait(0.01);
       // TIME.Wait(10ms);
        //try up to 1000 times then give up
        for( i =0; i<100; i++)
        {
            readback = ReadMsr(0x0A);
            if(readback&0xC000)
                break ;
            WriteMsr(0x0A, 0x0);        //Kick off conversion
        }
        accumulate+=  (readback&0x3FFF) *(4.096/16384);

    }
//printf("TRIES = %i\n", i);
    return(accumulate/(double)averages);

}
double NhMsr::ReadTemperature(MsrTempSensor sensor)
{
    unsigned sensorvalue = sensor;
    double voltage = ReadAdcVoltage((MsrAdcConnection)sensor, 10);

    double temp = (voltage/0.005) - 245.0;

    return(temp);

}
void NhMsr::EnableControl(bool enable_lna)
{
    unsigned reg_write_data;
    reg_write_data = ( MSR_RF_LNA_PWR_BIT_FNL * enable_lna ) +  ( MSR_IF_LNA_PWR_BIT_FNL * enable_lna ) + ( MSR_LGDET_PWR_BIT_FNL* enable_lna );
    reg_write_data += MSR_LNA_PWR_WE_FNL;
    WriteMsr( MSR_LNA_POWER_REG_FNL , reg_write_data );
}

void  NhMsr::SetFeMode(NhPort port, MsrFeMode mode)
{
    WriteMsr((unsigned)port, (unsigned)mode);

}
void NhMsr::SetDsa(NhPort port, MsrDsa dsa, float value)
{
    unsigned regdata;
    unsigned dsa_val = (unsigned)round((value*4.0));

    switch(port)
    {
    case(NH_P1):
        switch(dsa)
        {
        case(MSR_DSA_SRC):
            regdata = MSR_SRC_DSA_1_WE_FNL;
            break;
        case(MSR_DSA_RX):
            regdata = MSR_DSA_1_WE_FNL;
            break;
        case(MSR_DSA_IF):
            regdata = MSR_IF_DSA_1_WE_FNL;
            break;
        }
        break;
    case(NH_P2):
        switch(dsa)
        {
        case(MSR_DSA_SRC):
            regdata = MSR_SRC_DSA_2_WE_FNL;
            break;
        case(MSR_DSA_RX):
            regdata = MSR_DSA_2_WE_FNL;
            break;
        case(MSR_DSA_IF):
            regdata = MSR_IF_DSA_2_WE_FNL;
            break;
        }
        break;
    case(NH_P3):
        switch(dsa)
        {
        case(MSR_DSA_SRC):
            regdata = MSR_SRC_DSA_3_WE_FNL;
            break;
        case(MSR_DSA_RX):
            regdata = MSR_DSA_3_WE_FNL;
            break;
        case(MSR_DSA_IF):
            regdata = MSR_IF_DSA_3_WE_FNL;
            break;
        }
        break;
    case(NH_P4):
        switch(dsa)
        {
        case(MSR_DSA_SRC):
            regdata = MSR_SRC_DSA_4_WE_FNL;
            break;
        case(MSR_DSA_RX):
            regdata = MSR_DSA_4_WE_FNL;
            break;
        case(MSR_DSA_IF):
            regdata = MSR_IF_DSA_4_WE_FNL;
            break;
        }

        break;
    default:
        break;

    }


    WriteMsr( MSR_DSA_REG_FNL, regdata);
    WriteMsr( MSR_DSA_DATREG_FNL, dsa_val);
}
void NhMsr::SetPath(NhPort port, MsrPath path1, MsrFilter filter_path, MsrPath path2, MsrIfFilter if_filter)
{
    unsigned regdata;
    // BYPASS, PATH_ON, ISOLATION
    switch(path1)
    {
    case(ISOLATION):
    case(BYPASS):
        regdata=MSR_LNA1_WE_FNL;
        break;
    case(PATH_ON):
        regdata=MSR_LNA1_WE_FNL+MSR_LNA1_BIT1_FNL;
        break;
    }
    // MSR_FILTER_1P6, MSR_FILTER_3P1, MSR_FILTER_BYPASS
    switch(filter_path)
    {
    case(MSR_FILTER_BYPASS):
        regdata += MSR_FLTR_WE_FNL;
        break;
    case(MSR_FILTER_1P6):
        regdata += MSR_FLTR_WE_FNL + MSR_FLTR_BIT1_FNL;
        break;
    case(MSR_FILTER_3P1):
        regdata+= MSR_FLTR_WE_FNL + MSR_FLTR_BIT1_FNL  + MSR_FLTR_BIT2_FNL;
        // printf("Regdata = %u\n", regdata);
        break;

    }
    // BYPASS, PATH_ON, ISOLATION
    switch(path2)
    {
    case(ISOLATION):
    case(BYPASS):
        regdata+=MSR_LNA2_WE_FNL;
        break;
    case(PATH_ON):
        regdata+=MSR_LNA2_WE_FNL+MSR_LNA2_BIT1_FNL;
        break;
    }

    //MSR_IF_FILTER_65MHz, MSR_IF_FILTER_200MHz
    switch(if_filter)
    {
    case(MSR_IF_FILTER_65MHz ):
        regdata+=MSR_IF_FLTR_WE_FNL;
        break;
    case(MSR_IF_FILTER_200MHz):
        regdata+= MSR_IF_FLTR_WE_FNL + MSR_IF_FLTR_BIT_FNL;
        break;
    }


    WriteMsr((unsigned)port, regdata);



}
void NhMsr::WriteMsr(unsigned addr, unsigned data)
{
    unsigned msr_clk_wait = 32768;


    unsigned msr_din = 0x0;
    msr_din = (addr&0x1F)<<16;
    msr_din |= data&0xFFFF;
    writeReg(MSR_CLK_WAIT_VAL_ADDR, msr_clk_wait);
    writeReg(MSR_DIN_ADDR, msr_din);




//
//    unsigned msr_din_msb, msr_din_lsb;
//    unsigned msr_clk_wait = 32768;
//    msr_din_msb = 0x00;
//    msr_din_msb |= (addr&0x1F);
//
//    msr_din_lsb = data&0xFFFF;
//
//    writeReg(MSR_CLK_WAIT_VAL_ADDR, msr_clk_wait);
//    writeReg(MSR_DIN_MSB_ADDR, msr_din_msb);
//    writeReg(MSR_DIN_LSB_ADDR, msr_din_lsb);

}
unsigned long NhMsr::ReadMsr(unsigned addr)
{

    unsigned msr_clk_wait = 32768;
 
    unsigned msr_din =0x200000;
    msr_din |= (addr&0x1F)<<16;

    writeReg(MSR_CLK_WAIT_VAL_ADDR, msr_clk_wait);
    writeReg(MSR_DIN_ADDR, msr_din);

    unsigned long data = readRegValue(MSR_DOUT_ADDR);
 

//
//
//    unsigned msr_din_msb, msr_din_lsb;
//    unsigned msr_clk_wait = 32768;
//    msr_din_msb = 0x20;
//    msr_din_msb |= (addr&0x1F);
//
//    msr_din_lsb = 0;
//
//    writeReg(MSR_CLK_WAIT_VAL_ADDR, msr_clk_wait);
//    writeReg(MSR_DIN_MSB_ADDR, msr_din_msb);
//    writeReg(MSR_DIN_LSB_ADDR, msr_din_lsb);
//    unsigned long data = readRegValue(MSR_DOUT_ADDR);
    return(data);
}
NhPort NhMsr::IndexToPort(unsigned portnumber)
{
    switch(portnumber)
    {

    case(0):
        fprintf(stderr, "Warning, Port 0 is not a valid port number\n");
        return(NH_P1);
    case(1):
        return(NH_P1);
    case(2):
        return(NH_P2);
    case(3):
        return(NH_P3);
    case(4):
        return(NH_P4);
    default:
        fprintf(stderr, "ERROR, invalid port\n");
        return(NH_P1);
        break;
    }

}
NhPort NhMsr::ZeroBasedIndexToPort(unsigned portnumber)
{
    switch(portnumber)
    {

    case(0):

        return(NH_P1);
    case(1):
        return(NH_P2);
    case(2):
        return(NH_P3);
    case(3):
        return(NH_P4);

    default:
        fprintf(stderr, "ERROR, invalid port\n");
        return(NH_P1);
        break;
    }



}
