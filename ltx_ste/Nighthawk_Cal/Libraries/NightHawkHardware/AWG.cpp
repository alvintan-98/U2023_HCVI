#include "AWG.h"
//#include "Unison.h"
#include "DAC_REGISTERS.h"
#include "PlotWrapper.h"
//#include "ModDemod.h"
#include "ModDemodMath.h"
#include <math.h>

#include <string>
#include <string.h>

#include "Agilent34401A.h"

NhAwg NHAWG;

NhAwg::NhAwg()
{
    IntFr = 4;
    SampleRate  = 155MHz;
    DacRate     = SampleRate*IntFr;
    nBits       = 16;

    MinimumFS = 100MHz;

    R8Code   = 0;
    R7Code   = 0;
    R6Code   = 0;
    R5Code   = 0;
    R4Code   = 0;
    OpenDriver();

    //init the one single waveform we are going to use
    theWave.name.assign("SimpleWave");
    theWave.startAddr=0;
    theWave.Ipattern.assign("file");
    theWave.Qpattern.assign("file");
    theWave.len = 0;
    theWave.memptr=NULL;
 

    OutputGain      = 5502.96;
    OutputIntercept = -314.910;


    modeCache = DAC_NORMAL;


    //Calibration Stuff

    actualCalfactors = false;
    //CHANNEL I
    mDacOffsetFactorSlope[DAC_I]        =  0.0000006327143; // 0.0000006586507;
    mDacOffsetFactorIntercept[DAC_I]    =   0.0356247757583; //0.03564;

    mDacAmplitudeFactorSlope[DAC_I]     =  2762.71499;  // 2764.09584;
    mDacAmplitudeFactorIntercept[DAC_I] =  -323.44375;  // -323.36;

    oDacSlope[DAC_I]                    = -3418.99900;  //-3417.46;
    oDacIntercept[DAC_I]                =  637.00396;  // 637.29;



    AmpCodeCache[DAC_I]                 = 768;
    OffsetCodeCache[DAC_I]              = 633;
    OffsetVoltageCache[DAC_I]           = 0.0;


    //CHANNEL Q
    mDacOffsetFactorSlope[DAC_Q]        =   0.0000009614073;
    mDacOffsetFactorIntercept[DAC_Q]    =   0.0297710977044;

    mDacAmplitudeFactorSlope[DAC_Q]     =   2754.4458495512600;
    mDacAmplitudeFactorIntercept[DAC_Q] =   -321.3341178846250;

    oDacSlope[DAC_Q]                    =   -3510.13;
    oDacIntercept[DAC_Q]                =   620.38;



    AmpCodeCache[DAC_Q]                 = 768;
    OffsetCodeCache[DAC_Q]              = 633;
    OffsetVoltageCache[DAC_Q]           = 0.0;


    Initialize();
}
NhAwg::~NhAwg()
{
    //Do we need to close the phx driver?v

    if(theWave.memptr)
        delete [] theWave.memptr;


}
void NhAwg::SetCalFactors(DacChannel chan, const double &mDacOffsetSlope, const double &mDacOffsetIntercept, 
                                        const double &mDacAmpSlope   , const double &mDacAmpIntercept, 
                                        const double &oDacSlopez,        const double &oDacInterceptz)
{
    if(chan == DAC_CHAN_END)
    {
        fprintf(stderr, "ERROR::Invalid DAC Channel\n");
        return;
    }

    mDacOffsetFactorSlope[chan] = mDacOffsetSlope;
    mDacOffsetFactorIntercept[chan] = mDacOffsetIntercept;
    
    mDacAmplitudeFactorSlope[chan] = mDacAmpSlope;
    mDacAmplitudeFactorIntercept[chan] = mDacAmpIntercept;
    
    oDacSlope[chan] = oDacSlopez;
    oDacIntercept[chan] = oDacInterceptz;
    
    actualCalfactors = true;

}
void NhAwg::SetPolyCalFactors(DacChannel chan, std::vector<double> coeffs)
{
    if(chan == DAC_CHAN_END)
    {
        fprintf(stderr, "ERROR::Invalid DAC Channel\n");
        return;
    }

    mDacAmplitudePoly[chan] = coeffs;


}


void NhAwg::OpenDriver()
{
    writeReg(0x70,1000);
    writeReg(0x80,1000);
    writeReg(0x90,1000);
}
void NhAwg::SetDDSFreq(double freq)
{
    if((freq < 100000000) || (freq > 200000000)) {
        printf("ERROR: Frequency must be  100mhz-200mhz\n");
        return;
    }

    unsigned long long reg;
    double dds=round(pow(2,48)*freq/ 1073741824);
    reg=static_cast<unsigned long long>(dds);
#ifdef USING_CPIN
    writeReg(0x710,((reg&0xff))| (0x1a6<<8)  );
    writeReg(0x710,(reg&0xff00)>>8|  (0x1a7<<8)  );
    writeReg(0x710,((reg&0xff0000)>>16 ) |  (0x1a8<<8) );
    writeReg(0x710,((reg&0xff000000)>>24)  |  (0x1a9<<8) );
    reg=reg>>32;
    writeReg(0x710,((reg&0xff) )  |  (0x1aa<<8)  );
    writeReg(0x710,(reg&0xff00) >> 8 |  (0x1ab<<8)  );
    writeReg(0x710,0x01 | (5<<8) );
#else
    writeReg(0x44,0x1a6);
    writeReg(0x45,(reg&0xff)<<8);
    writeReg(0x44,0x1a7);
    writeReg(0x45,(reg&0xff00));
    writeReg(0x44,0x1a8);
    writeReg(0x45,(reg&0xff0000)>>8);
    writeReg(0x44,0x1a9);
    writeReg(0x45,(reg&0xff000000)>>16);
    writeReg(0x44,0x1aa);
    reg=reg>>32;
    writeReg(0x45,(reg&0xff)<<8);
    writeReg(0x44,0x1ab);
    writeReg(0x45,(reg&0xff00));
    writeReg(0x44,5);//pulse update pin
    writeReg(0x45,0x0100);
#endif


    SampleRate = freq;
    DacRate = freq*IntFr;
}
void NhAwg::SetOffsetCode(DacChannel channel, unsigned code)
{

    OffsetCodeCache[channel]              = code;
    switch(channel)
    {

    case(DAC_I):
        DacWrite(PAGE_DATA_H00, DAC_A_AUX_LSB_ADD, 0x80|(code&0x03));   //aux a power on
        DacWrite(PAGE_DATA_H00, DAC_A_AUX_MSB_ADD, (code>>2)&0xFF);

        break;
    case(DAC_Q):

        DacWrite(PAGE_DATA_H00, DAC_B_AUX_LSB_ADD, 0x80|(code&0x03));   //aux a power on
        DacWrite(PAGE_DATA_H00, DAC_B_AUX_MSB_ADD, (code>>2)&0xFF);

        break;
        
    case(DAC_I_CORR):
        DacWrite(PAGE_DATA_H00, DAC_A_AUX_LSB_ADD, 0x80|(code&0x03));   //aux a power on
        DacWrite(PAGE_DATA_H00, DAC_A_AUX_MSB_ADD, (code>>2)&0xFF);

        break;
    case(DAC_Q_CORR):

        DacWrite(PAGE_DATA_H00, DAC_B_AUX_LSB_ADD, 0x80|(code&0x03));   //aux a power on
        DacWrite(PAGE_DATA_H00, DAC_B_AUX_MSB_ADD, (code>>2)&0xFF);

        break;
    default:

        fprintf(stderr, "ERROR: Unknown Channel!\n");
    }



}
void NhAwg::SetFullscaleCode( DacChannel channel, unsigned code)
{

    unsigned mDacValueUnsigned;


    mDacValueUnsigned = code;

    if(mDacValueUnsigned > 1023)
    {
        fprintf(stderr, "ERROR: mDac Value too high. Limiting to max current\n");
        mDacValueUnsigned = 1023;
    }

    mDacValueUnsigned = mDacValueUnsigned&0x3FF;

//printf("mDacValueUnsigned = %u\n", mDacValueUnsigned);
    AmpCodeCache[channel]                 = mDacValueUnsigned;
    switch(channel)
    {

    case(DAC_I):
        DacWrite(PAGE_DATA_H00, DAC_A_GAIN1_ADD, mDacValueUnsigned&0xFF);
        DacWrite(PAGE_DATA_H00, DAC_A_GAIN2_ADD, (mDacValueUnsigned&0x300)>>2);

        break;
    case(DAC_Q):

        DacWrite(PAGE_DATA_H00, DAC_B_GAIN1_ADD, mDacValueUnsigned&0xFF);
        DacWrite(PAGE_DATA_H00, DAC_B_GAIN2_ADD, (mDacValueUnsigned&0x300)>>2);

        break;
    case(DAC_I_CORR):
        DacWriteCorr(PAGE_DATA_H00, DAC_A_GAIN1_ADD, mDacValueUnsigned&0xFF);
        DacWriteCorr(PAGE_DATA_H00, DAC_A_GAIN2_ADD, (mDacValueUnsigned&0x300)>>2);

        break;
    case(DAC_Q_CORR):

        DacWriteCorr(PAGE_DATA_H00, DAC_B_GAIN1_ADD, mDacValueUnsigned&0xFF);
        DacWriteCorr(PAGE_DATA_H00, DAC_B_GAIN2_ADD, (mDacValueUnsigned&0x300)>>2);

        break;
    default:

        fprintf(stderr, "ERROR: Unknown Channel!\n");
    }





}
void NhAwg::Connect(DacConnection conn)
{
    unsigned regValue = readRegValue(0x600);
    regValue &= 0xFFFFFFF8;
    switch(conn)
    {

    case(DAC_SRC):
        regValue |= 2;
        //writeReg(0x600,2);      //Connect output relays

        break;
    case(DAC_DUT):
        regValue |= 1;
       // writeReg(0x600,1);      //Connect output relays

        break;
    case(DAC_CAL):
        regValue |= 4;
        //writeReg(0x600,4);      //Connect output relays

        break;
    default:
      //  writeReg(0x600,2);      //Connect output relays
        regValue |= 2;
        break;

    }
    
     writeReg(0x600,regValue);      //Connect output relays

}
//TODO: MODIFY to handle the case of passing in a DAC_I_CORR, DAC_Q_CORR
void NhAwg::SetOffsetVoltage(DacChannel channel, FloatS Voffset)
{
    double voltout = Voffset.GetScalarValue();
    double offsetAtMaxFullscale = MAX_FULLSCALE_AMP_CODE * mDacOffsetFactorSlope[channel] + mDacOffsetFactorIntercept[channel];
    unsigned amplitudeCode = AmpCodeCache[channel];
    double offsetAtCurrentFullscale = amplitudeCode * mDacOffsetFactorSlope[channel] + mDacOffsetFactorIntercept[channel];
    double offsetDelta = offsetAtMaxFullscale - offsetAtCurrentFullscale;
    double offsetCodeFl = (voltout + offsetDelta)*oDacSlope[channel] +oDacIntercept[channel];


    unsigned offsetCode = (unsigned)floor(offsetCodeFl);


    SetOffsetCode(channel, offsetCode);
    OffsetVoltageCache[channel] = voltout;

//printf("                *******SET OFFSET VOLTAGE CODE = %u\n", offsetCode);


}
void NhAwg::SetPeakOutputVoltagePoly(DacChannel channel, FloatS Vpeak)
{
    double voltout = Vpeak.GetScalarValue();
    double codefloat;
    
    if(mDacAmplitudePoly[channel].size() == 0)
    {
       // fprintf(stderr, "Warning::SetPeakOutputVoltagePoly->No calfactors available, setting to midscale.\n");
        codefloat = 511;
    
    
    }else
        codefloat = MD_MATH.PolyValue(mDacAmplitudePoly[channel], voltout);
    
    //  codefloat = (voltout*OutputGain) + OutputIntercept;
   // codefloat = (voltout*mDacAmplitudeFactorSlope[channel]) + mDacAmplitudeFactorIntercept[channel];

   // printf("Codefloat = %f\n", codefloat);


    if(codefloat > 1023)
    {
        fprintf(stderr, "Max output voltage exceeded! Setting to max.\n");
        codefloat = 1023;
    }

    if(codefloat<0)
    {
        fprintf(stderr, "Min output voltage exceeded! Setting to min\n");
        codefloat = 0;
    }

    unsigned code = ((unsigned)(codefloat+0.5))&0x3FF;
//printf("                *******SET PEAK OUTPUT CODE = %u\n", code);
    AmpCodeCache[channel]                 = code;

    SetFullscaleCode( channel,  code);
//    switch(channel)
//    {
//
//        case(DAC_I):
//                DacWrite(PAGE_DATA_H00, DAC_A_GAIN1_ADD, code&0xFF);
//                DacWrite(PAGE_DATA_H00, DAC_A_GAIN2_ADD, (code&0x300)>>2);
//
//            break;
//        case(DAC_Q):
//
//                DacWrite(PAGE_DATA_H00, DAC_B_GAIN1_ADD, code&0xFF);
//                DacWrite(PAGE_DATA_H00, DAC_B_GAIN2_ADD, (code&0x300)>>2);
//
//            break;
//        default:
//
//            fprintf(stderr, "ERROR: Unknown Channel!\n");
//    }
//
//
//

    //If the amplitude changes we need to re-calculate the DC offset
    SetOffsetVoltage(channel, OffsetVoltageCache[channel]);//TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTt





}
void NhAwg::SetAwgMode(DacMode mode)
{
    switch(mode)
    {

    case(DAC_NORMAL):
        DacWrite(PAGE_DATA_H00, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
        DacWrite(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x01);  //CDI Mode 1, normal operation,

        modeCache = DAC_NORMAL;
        break;
    case(DAC_UPCONVERSION):
        DacWrite(PAGE_DATA_H00, TXCFG_ADD,          0x86);
        DacWrite(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x01);

        modeCache = DAC_UPCONVERSION;
        break;
    case(DAC_DC):
        DacWrite(PAGE_DATA_H00, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
        DacWrite(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x3D);  //CDI Mode 1, normal operation,


        modeCache = DAC_DC;
        break;
    default:

        break;
    }


    //Do the same to correction
    switch(mode)
    {

    case(DAC_NORMAL):
        DacWriteCorr(PAGE_DATA_H00, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
        DacWriteCorr(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x01);  //CDI Mode 1, normal operation,


        break;
    case(DAC_UPCONVERSION):
        DacWriteCorr(PAGE_DATA_H00, TXCFG_ADD,          0x86);
        DacWriteCorr(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x01);

        break;
    case(DAC_DC):
        DacWriteCorr(PAGE_DATA_H00, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
        DacWriteCorr(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x3D);  //CDI Mode 1, normal operation,


        break;
    default:

        break;
    }


}
//Programs a static lvel only, but doesnt chang the mode. 
void NhAwg::ProgramStaticDCRegisters(DacChannel channel, FloatS value)
{

    double staticlevel = value.GetScalarValue();
    unsigned unsignedlevel;
    


    staticlevel = (-1.0*staticlevel+1.0)/2.0;
    staticlevel*=65535;
    unsignedlevel = (unsigned short) ceil(staticlevel);

    FlipBit(&unsignedlevel, 1, 15);
// printf("            **STATIC DC LEVEL = %u\n", unsignedlevel);
    switch(channel)
    {

    case(DAC_I):

        DacWrite(PAGE_DATA_H0A ,I_DC_LVL_LSB_ADD, unsignedlevel&0xFF);
        DacWrite(PAGE_DATA_H0A ,I_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);

        break;
    case(DAC_Q):


        DacWrite(PAGE_DATA_H0A ,Q_DC_LVL_LSB_ADD, unsignedlevel&0xFF);
        DacWrite(PAGE_DATA_H0A ,Q_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);

        break;
    case(DAC_I_CORR):

        DacWriteCorr(PAGE_DATA_H0A ,I_DC_LVL_LSB_ADD, unsignedlevel&0xFF);
        DacWriteCorr(PAGE_DATA_H0A ,I_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);

        break;
    case(DAC_Q_CORR):


        DacWriteCorr(PAGE_DATA_H0A ,Q_DC_LVL_LSB_ADD, unsignedlevel&0xFF);
        DacWriteCorr(PAGE_DATA_H0A ,Q_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);

        break;

    default:
        fprintf(stderr, "Confusion....\n");
        break;
    }



}

void NhAwg::SetStaticOutput(DacChannel channel, FloatS value)
{

    double staticlevel = value.GetScalarValue();
    unsigned unsignedlevel;
    SetAwgMode(DAC_DC);


    staticlevel = (-1.0*staticlevel+1.0)/2.0;
    staticlevel*=65535;
    unsignedlevel = (unsigned short) ceil(staticlevel);

    FlipBit(&unsignedlevel, 1, 15);
// printf("            **STATIC DC LEVEL = %u\n", unsignedlevel);
    switch(channel)
    {

    case(DAC_I):

        DacWrite(PAGE_DATA_H0A ,I_DC_LVL_LSB_ADD, unsignedlevel&0xFF);
        DacWrite(PAGE_DATA_H0A ,I_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);

        break;
    case(DAC_Q):


        DacWrite(PAGE_DATA_H0A ,Q_DC_LVL_LSB_ADD, unsignedlevel&0xFF);
        DacWrite(PAGE_DATA_H0A ,Q_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);

        break;
    case(DAC_I_CORR):

        DacWriteCorr(PAGE_DATA_H0A ,I_DC_LVL_LSB_ADD, unsignedlevel&0xFF);
        DacWriteCorr(PAGE_DATA_H0A ,I_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);

        break;
    case(DAC_Q_CORR):


        DacWriteCorr(PAGE_DATA_H0A ,Q_DC_LVL_LSB_ADD, unsignedlevel&0xFF);
        DacWriteCorr(PAGE_DATA_H0A ,Q_DC_LVL_MSB_ADD, (unsignedlevel>>8)&0xFF);

        break;

    default:
        fprintf(stderr, "Confusion....\n");
        break;
    }



}



void NhAwg::DacWrite(unsigned bank, unsigned reg, unsigned data)
{
#ifdef USING_CPIN
    writeReg(0x700,0x1f00+bank);
    writeReg(0x700,(reg<<8)+data) ;
#else
    writeReg(0x40,0x1f00+bank);
    writeReg(0x40,(reg<<8)+data) ;
#endif

}
void NhAwg::DacWriteCorr(unsigned bank, unsigned reg, unsigned data)
{
#ifdef USING_CPIN
    writeReg(0x708,0x1f00+bank);
    writeReg(0x708,(reg<<8)+data) ;
#else
    writeReg(0x42,0x1f00+bank);
    writeReg(0x42,(reg<<8)+data) ;
#endif

}

//Format is [iDac0][iDac1][qDac0][qDac1] ???
//*data is just for Dac0, format is iqiqiqiqiqiq
void NhAwg::LoadWaveform(unsigned *data,unsigned numelements)
{   //numelements is the size of data
    unsigned index = 0;
    unsigned i =0;

    theWave.name.assign("SimpleWave");
    theWave.startAddr=0;
    theWave.Ipattern.assign("file");
    theWave.Qpattern.assign("file");

    theWave.len=numelements/2;  //waveform length (number of Iq pairs)
    if(theWave.memptr)
        delete [] theWave.memptr;
    theWave.memptr=new unsigned[theWave.len*4];
    if(theWave.memptr ==NULL) {
        printf("ERROR: new returned NULL\n");
        return;
    }
    memset(theWave.memptr,0,theWave.len*4*sizeof(unsigned));
    for(i=0, index=0; i<numelements; i++, index+=2)
    {
        //if(data[i] ==0x8001)
        //    data[i] = 0x800D;

        theWave.memptr[index] = data[i];
        //  printf("Data = [%u]  %x\n", i, data[i]);

    }


    unsigned addr = theWave.startAddr;
    unsigned len = theWave.len;

#if 1           //using cpin
//      writeReg(0x104,1);//reset dma engine
//      writeReg(0x200, (addr&0x7ffffff));
//     writeReg(0x204,((len*4)&0x7ffffff) );
//      writeReg(0x104,0x4);
//      _PHX_IOCTL_PARMS dmaParms;
//        dmaParms.buf=theWave.memptr; //ptr;
//        dmaParms.count=theWave.len*4*4;   //len*4*4;
//        dmaParms.offset=0x1000+(0x30*4);
//        TIME.StartTimer();
//        writeDMA(&dmaParms);
//        FloatS DMATime = TIME.StopTimer();
//        printf("DMA LOAD TIME = %f (ms)\n", DMATime.GetScalarValue()*1000.0);
    RFDIAG.WriteNighthawkAwgMemory(RF_BRICK_1, 0,theWave.memptr, theWave.len*4);

#else
    writeReg(0x4,1);//reset dma engine
    writeReg(0x0, (addr&0x7ff0000)>>16);
    writeReg(0x1, addr& 0xffff);
    writeReg(0x2,((len*4)&0x7ff0000)>>16);
    writeReg(0x3,(len*4) & 0xffff);
    writeReg(0x4,0x4);
    _PHX_IOCTL_PARMS dmaParms;
    dmaParms.buf=theWave.memptr; //ptr;
    dmaParms.count=theWave.len*4*4;   //len*4*4;
    dmaParms.offset=0x1000+(0x30*4);
    TIME.StartTimer();
    writeDMA(&dmaParms);
    FloatS DMATime = TIME.StopTimer();
    printf("DMA LOAD TIME = %f (ms)\n", DMATime.GetScalarValue()*1000.0);
#endif

}

void NhAwg::StartWaveform(unsigned loops)
{

#if 0
    writeReg(0x4, 1);//reset dma state machines
    writeReg(0x10,(theWave.startAddr & 0x7ff0000)>>16);
    writeReg(0x11,theWave.startAddr & 0xffff);
    writeReg(0x12,((theWave.len*4) & 0x7ff0000)>>16);
    writeReg(0x13,(theWave.len*4) & 0xffff);
    if(loops ==0)   //zero is loop forever
        writeReg(0x4,0x40);//Cycle mode
    else
    {
        if(loops == 1)
            writeReg(0x4,0x20);//Single shot mode
        else
        {

            printf("Loops = %u\n", loops&0xFFFF);
            writeReg(0x14, loops&0xFFFF);
            writeReg(0x4, 0x800); //Loop x times. X is register 0x14


        }


    }


//RFDIAG.StartNighthawkAwg(RF_BRICK_1,0, theWave.len*4, 0xffff);

#else

   
    writeReg(0x104, 1);//reset dma state machines
    writeReg(0x300,(theWave.startAddr & 0x7ffffff) );

    writeReg(0x304,((theWave.len*4) & 0x7ffffff));

    if(loops ==0)   //zero is loop forever
        writeReg(0x104,0x40);//Cycle mode
    else
    {
        if(loops == 1)
            writeReg(0x104,0x20);//Single shot mode
        else
        {

            printf("Loops = %u\n", loops&0xFFFF);
            writeReg(0x308, loops&0xFFFF);
            writeReg(0x104, 0x800); //Loop x times. X is register 0x14


        }


    }

    writeReg(0x634, 1);

#endif


}
void NhAwg::StopWaveform()
{
    writeReg(0x104, 0);//reset dma state machines
}
void NhAwg::SetInterpolationRatio(unsigned ratio)
{

    if(ratio > 16)
        fprintf(stderr, "ERROR: Interpolation Ratio is greater than 16\n");

    unsigned regValue = readRegValue(0x600);
    regValue&=0x1FF; 
    
    switch(ratio)
    {
        case(1):
            regValue|=0x1000;
            break;
         case(2):
            regValue|=0x2200;
            break;   
         case(4):
            regValue|=0x4400;
            break;     
         case(8):
            regValue|=0x8600;
            break;       
         case(16):
            regValue|=0x10800;
            break;     
        default:
             regValue|=0x1000;
            break;
    
    }
    writeReg(0x600, regValue);


}
void NhAwg::PlayWaveform(FloatS1D iWaveform, FloatS1D qWaveform, FloatS WaveFS, unsigned loops)
{

 
    if(WaveFS<MinimumFS)
    {   //Interpolate the waveforms to a supported sample rate
        FloatS FsRatio = MinimumFS/WaveFS;
        FloatS interp  = MATH.Log(FsRatio)/MATH.Log(FloatS(2.0));
        double interpolation_ratio = pow(2.0, ceil(interp.GetScalarValue()));
       // printf("Fs Ration - %f\n", FsRatio.GetScalarValue());
       // printf(" interpo = %f\n", interpolation_ratio);
        FloatS NewFs = WaveFS*interpolation_ratio;
      // printf("NEW FS = %f\n", NewFs.GetScalarValue());
        FloatS1D iUp;  
        FloatS1D qUp;
 #if 0
        if(interpolation_ratio > 16)
        {
        
            //Set the max hardware interpolation
            SetInterpolationRatio(16);
            interpolation_ratio/=16;
            
            iUp = MATH.UpSample(iWaveform, UnsignedS((unsigned)interpolation_ratio),  UP_SAMPLE_IDEAL);
            qUp = MATH.UpSample(qWaveform, UnsignedS((unsigned)interpolation_ratio),  UP_SAMPLE_IDEAL);

        
        
        }
        else
        {
            SetInterpolationRatio((unsigned)interpolation_ratio);
            iUp = iWaveform;
            qUp = qWaveform;
        
        }
#else
        SetInterpolationRatio(1); 
        iUp = MATH.UpSample(iWaveform, UnsignedS((unsigned)interpolation_ratio),  UP_SAMPLE_IDEAL);
        qUp = MATH.UpSample(qWaveform, UnsignedS((unsigned)interpolation_ratio),  UP_SAMPLE_IDEAL);

        

#endif


        SetSampleRate(NewFs);
        //VSA.SkewIQ(iUp, qUp, NewFs, (1./NewFs)*2.0);   //REMOVE ME WHEN THE 2 sample skew is fixed
        PlayWaveform(iUp, qUp, loops);

    }
    else
    {
    
        SetInterpolationRatio(1);    
        SetSampleRate(WaveFS);
        // VSA.SkewIQ(iWaveform, qWaveform, WaveFS, (1./WaveFS)*2.0);   //REMOVE ME WHEN THE 2 sample skew is fixed
        PlayWaveform(iWaveform, qWaveform, loops);
    }

}

//NOTE: Num_loops = 0 is infinite
void NhAwg::PlayWaveform(FloatS1D iWaveform, FloatS1D qWaveform,   unsigned loops)
{
    UnsignedS isize = iWaveform.GetSize();
    UnsignedS qsize = iWaveform.GetSize();
    if(isize!=qsize)
    {
        fprintf(stderr, "ERROR:: I and Q waveforms must have the same size\n");
        return;
    }
    FloatS maxi, maxq, scale;
    maxi = MATH.Max(MATH.Abs(iWaveform));
    maxq = MATH.Max(MATH.Abs(qWaveform));

    scale = maxi;
    if(maxq>scale)
        scale = maxq;
    if(scale > 1.0)
    {
       // printf("Warning: Waveform Amplitude greater than 1.0. Scaling by %f\n", scale.GetScalarValue());
        iWaveform/=scale;
        qWaveform/=scale;
    }

    FloatS1D interleaved(isize+qsize);
    VP.Pick(iWaveform, 0, 1, interleaved, 0, 2, isize);
    VP.Pick(qWaveform, 0, 1, interleaved, 1, 2, qsize);

    // interleaved*=-1.0;  //invert waveform due to output configuration

    // UnsignedS1D datz = CONV.FloatToFractionalUnsigned(interleaved, nBits);
    UnsignedS1D datz(interleaved.GetSize());
    double *data_ptr;
    double *not_required;
    unsigned *u_not_required;
    unsigned *quant_ptr;
    interleaved.GetPointers(data_ptr, not_required);
    datz.GetPointers(quant_ptr, u_not_required);

    Quantize16(data_ptr,  (unsigned)interleaved.GetSize(), 16,  quant_ptr);
    FlipBit(quant_ptr, interleaved.GetSize(), 15);

    if(false)
    {
        unsigned i;
        FILE *datafile = NULL;
        datafile = fopen("/tmp/waveform", "w");
        if(datafile)
        {

            for(i=0; i<isize+qsize; i++)
            {
                fprintf(datafile, "0x%04x\n", datz[i]);
            }
            fclose(datafile);
        } else
            fprintf(stderr, "ERROR WRITING FILE!\n");
    }


    FloatS1D complexSpectrum = MATH.Log(MATH.ComplexPowerFFT(interleaved)+ 0.0001nV)*10.0;
    FloatS1D complexSpectrumShift;
   // PLOT.TimeArray("PlayWaveform", "IQData", "i", iWaveform);
   // PLOT.TimeArray("PlayWaveform", "IQData", "q", qWaveform);
   // PLOT.TimeArray("PlayWaveform", "ConvertedData", "datz", datz);
    //VSA.Math.FftShift(complexSpectrum, complexSpectrumShift);
   // PLOT.TimeArray("PlayWaveform", "SpectrumData", "spec", complexSpectrumShift);

    unsigned *data = NULL;
    unsigned *dummy = NULL;
    datz.GetPointers(data, dummy);


    StopWaveform();
    LoadWaveform(data,isize+qsize);
    StartWaveform(loops);
}

void NhAwg::SetSampleRate(FloatS FS)
{
    if(FS<100MHz || FS > 200MHz)
    {
        fprintf(stderr, "Error: Sample rate must be between 100Mhz and 200MHz\n");
        return;
    }


    SetDDSFreq(FS.GetScalarValue());
    SampleRate = FS;
    DacRate = SampleRate * IntFr;

}
void NhAwg::SetClockDelay(UnsignedS dataDelay, UnsignedS clockDelay)
{
    if((dataDelay>31)||(clockDelay>31))
    {
        fprintf(stderr, "ERROR: Delay value too high!\n");
        return;
    }
    writeReg(0x608, dataDelay);
    writeReg(0x604,  clockDelay ); //WAS 27



}
void NhAwg::SetCorrectionClockDelay(UnsignedS dataDelay, UnsignedS clockDelay)
{
    if((dataDelay>31)||(clockDelay>31))
    {
        fprintf(stderr, "ERROR: Delay value too high!\n");
        return;
    }
    writeReg(0x610, dataDelay);
    writeReg(0x60C,  clockDelay  ); //WAS 27



}
void NhAwg::ResetAll()
{

    //writeReg(0x32, 0x10);
    //TIME.Wait(1ms);
    //writeReg(0x32, 0x00);

    writeReg(0x600, 0x10);
    TIME.Wait(1ms);
    writeReg(0x600, 0x00);

}

void NhAwg::Quantize16(double *interleaved_wave,  unsigned long nelm, unsigned short bits,  unsigned   *quantized_wave)
{
    unsigned long i, j;
    float value;
    float scale = pow(2, bits) -1.0;
  //  printf("	Quantization Scale = %f\n", scale);
    for(i=0,j=0; i<nelm/2; i++, j+=2)
    {
        value = (-1.0*interleaved_wave[j]+1.0)/2.0;
        value*=scale;
        quantized_wave[j] = (unsigned short) ceil(value);

        value = (-1.0*interleaved_wave[j+1]+1.0)/2.0;
        value*=scale;
        quantized_wave[j+1] = (unsigned short) ceil(value);

    }
}

void NhAwg::FlipBit(unsigned   *quantized_wave, unsigned long nelm, unsigned short bit_to_flip)
{

    unsigned short flipper = 1<< bit_to_flip;
    unsigned long i;
    for(i = 0; i<nelm; i++)
    {
        quantized_wave[i]^=flipper;
    }



}
void NhAwg::SetupDac(DacMode mode)
{
    DacWrite(PAGE_DATA_H00, COMMON_ADD,         0x43);  //GAP_ON, IC_ON, 2's complement coding, spi-reset, 4-wire spi
    switch(mode)
    {

    case(DAC_NORMAL):
        DacWrite(PAGE_DATA_H00, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
        DacWrite(PAGE_DATA_H00, PLLCFG_ADD,         0xA0);  //PLL Bypassed, PLL test buffer off, CKGEN enabled, PLL osc power-down
        DacWrite(PAGE_DATA_H00, FREQNCO_B0,         0x00);  //Default NCO to 0    //0x5a);
        DacWrite(PAGE_DATA_H00, FREQNCO_B1,         0x00);                     //0x55);
        DacWrite(PAGE_DATA_H00, FREQNCO_B2,         0x00);                     //0x55);
        DacWrite(PAGE_DATA_H00, FREQNCO_B3,         0x00);                     //0xd5);
        DacWrite(PAGE_DATA_H00, FREQNCO_B4,         0x00);                     //0x14);
        DacWrite(PAGE_DATA_H00, DAC_OUT_CTRL_ADD,   0x00);   //DAC A/B digital gain control disable, Unity gain, output clipping disabled
        DacWrite(PAGE_DATA_H0A, LD_CNTRL_ADD,       0x33);  //Interleaved IQ format, Rising edge of LD clock, no AB swap, LVDS data enable
        DacWrite(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x01);  //CDI Mode 1, normal operation,

        modeCache = DAC_NORMAL;
        break;
    case(DAC_UPCONVERSION):
        DacWrite(PAGE_DATA_H00, TXCFG_ADD,          0x86);
        DacWrite(PAGE_DATA_H00, PLLCFG_ADD,         0xA0);
        DacWrite(PAGE_DATA_H00, FREQNCO_B0,         0x00);      //Default NCO to 0
        DacWrite(PAGE_DATA_H00, FREQNCO_B1,         0x00);
        DacWrite(PAGE_DATA_H00, FREQNCO_B2,         0x00);
        DacWrite(PAGE_DATA_H00, FREQNCO_B3,         0x00);
        DacWrite(PAGE_DATA_H00, FREQNCO_B4,         0x00);
        DacWrite(PAGE_DATA_H00, DAC_OUT_CTRL_ADD,   0x02);     //-3dB Gain enabled, digital gain dis
        DacWrite(PAGE_DATA_H0A, LD_CNTRL_ADD,       0x33); //Interleaved IQ format, Rising edge of LD clock, no AB swap
        DacWrite(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x01);


        modeCache = DAC_UPCONVERSION;
        break;
    case(DAC_DC):
        DacWrite(PAGE_DATA_H00, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
        DacWrite(PAGE_DATA_H00, PLLCFG_ADD,         0xA0);  //PLL Bypassed, PLL test buffer off, CKGEN enabled, PLL osc power-down
        DacWrite(PAGE_DATA_H00, FREQNCO_B0,         0x00);  //Default NCO to 0    //0x5a);
        DacWrite(PAGE_DATA_H00, FREQNCO_B1,         0x00);                     //0x55);
        DacWrite(PAGE_DATA_H00, FREQNCO_B2,         0x00);                     //0x55);
        DacWrite(PAGE_DATA_H00, FREQNCO_B3,         0x00);                     //0xd5);
        DacWrite(PAGE_DATA_H00, FREQNCO_B4,         0x00);                     //0x14);
        DacWrite(PAGE_DATA_H00, DAC_OUT_CTRL_ADD,   0x00);   //DAC A/B digital gain control disable, Unity gain, output clipping disabled
        DacWrite(PAGE_DATA_H0A, LD_CNTRL_ADD,       0x33);  //Interleaved IQ format, Rising edge of LD clock, no AB swap, LVDS data enable
        DacWrite(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x3D);  //CDI Mode 1, normal operation,

        DacWrite(PAGE_DATA_H0A ,I_DC_LVL_LSB_ADD, 0x00);       //DCOUT
        DacWrite(PAGE_DATA_H0A ,I_DC_LVL_MSB_ADD, 0x80);       //DCOUT
        DacWrite(PAGE_DATA_H0A ,Q_DC_LVL_LSB_ADD, 0xFF);       //DCOUT
        DacWrite(PAGE_DATA_H0A ,Q_DC_LVL_MSB_ADD, 0x7F);       //DCOUT

        modeCache = DAC_DC;
        break;
    default:

        break;
    }

    //Set default digital gain values


    //  DacWrite(PAGE_DATA_H0A, MAIN_CNTRL_ADD, 0x01);
    //  DacWrite(PAGE_DATA_H0A, MAIN_CNTRL_ADD, 0x00);

    DacWrite(PAGE_DATA_H0A, DCMSU_PREDIV_ADD,       0xFF);
    DacWrite(PAGE_DATA_H0A, MAN_LDCLKDEL_ADD,       0x00);
    //   DacWrite(PAGE_DATA_H0A, RST_EXT_LDCLK_ADD,       0x0F);
    //  DacWrite(PAGE_DATA_H0A, RST_EXT_DCLK_ADD,       0x0F);

    DacWrite(PAGE_DATA_H0A, MAIN_CNTRL_ADD, 0x03);
    DacWrite(PAGE_DATA_H0A, MAIN_CNTRL_ADD, 0x04);




    ////////DO THE SAME FOR CORRECTION
    DacWriteCorr(PAGE_DATA_H00, COMMON_ADD,         0x43);  //GAP_ON, IC_ON, 2's complement coding, spi-reset, 4-wire spi
    switch(mode)
    {

    case(DAC_NORMAL):
        DacWriteCorr(PAGE_DATA_H00, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
        DacWriteCorr(PAGE_DATA_H00, PLLCFG_ADD,         0xA0);  //PLL Bypassed, PLL test buffer off, CKGEN enabled, PLL osc power-down
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B0,         0x00);  //Default NCO to 0    //0x5a);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B1,         0x00);                     //0x55);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B2,         0x00);                     //0x55);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B3,         0x00);                     //0xd5);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B4,         0x00);                     //0x14);
        DacWriteCorr(PAGE_DATA_H00, DAC_OUT_CTRL_ADD,   0x00);   //DAC A/B digital gain control disable, Unity gain, output clipping disabled
        DacWriteCorr(PAGE_DATA_H0A, LD_CNTRL_ADD,       0x33);  //Interleaved IQ format, Rising edge of LD clock, no AB swap, LVDS data enable
        DacWriteCorr(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x01);  //CDI Mode 1, normal operation,

        //  modeCache = DAC_NORMAL;
        break;
    case(DAC_UPCONVERSION):
        DacWriteCorr(PAGE_DATA_H00, TXCFG_ADD,          0x86);
        DacWriteCorr(PAGE_DATA_H00, PLLCFG_ADD,         0xA0);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B0,         0x00);      //Default NCO to 0
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B1,         0x00);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B2,         0x00);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B3,         0x00);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B4,         0x00);
        DacWriteCorr(PAGE_DATA_H00, DAC_OUT_CTRL_ADD,   0x02);     //-3dB Gain enabled, digital gain dis
        DacWriteCorr(PAGE_DATA_H0A, LD_CNTRL_ADD,       0x33); //Interleaved IQ format, Rising edge of LD clock, no AB swap
        DacWriteCorr(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x01);


        //modeCache = DAC_UPCONVERSION;
        break;
    case(DAC_DC):
        DacWriteCorr(PAGE_DATA_H00, TXCFG_ADD,          0x02);  //NCO Disabled, Low power NCO disabled, inv sinx/x disabled, no modulation, x4 interpolation
        DacWriteCorr(PAGE_DATA_H00, PLLCFG_ADD,         0xA0);  //PLL Bypassed, PLL test buffer off, CKGEN enabled, PLL osc power-down
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B0,         0x00);  //Default NCO to 0    //0x5a);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B1,         0x00);                     //0x55);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B2,         0x00);                     //0x55);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B3,         0x00);                     //0xd5);
        DacWriteCorr(PAGE_DATA_H00, FREQNCO_B4,         0x00);                     //0x14);
        DacWriteCorr(PAGE_DATA_H00, DAC_OUT_CTRL_ADD,   0x00);   //DAC A/B digital gain control disable, Unity gain, output clipping disabled
        DacWriteCorr(PAGE_DATA_H0A, LD_CNTRL_ADD,       0x33);  //Interleaved IQ format, Rising edge of LD clock, no AB swap, LVDS data enable
        DacWriteCorr(PAGE_DATA_H0A ,MISC_CNTRL_ADD,     0x3D);  //CDI Mode 1, normal operation,

        DacWriteCorr(PAGE_DATA_H0A ,I_DC_LVL_LSB_ADD, 0x00);       //DCOUT
        DacWriteCorr(PAGE_DATA_H0A ,I_DC_LVL_MSB_ADD, 0x80);       //DCOUT
        DacWriteCorr(PAGE_DATA_H0A ,Q_DC_LVL_LSB_ADD, 0xFF);       //DCOUT
        DacWriteCorr(PAGE_DATA_H0A ,Q_DC_LVL_MSB_ADD, 0x7F);       //DCOUT

        //modeCache = DAC_DC;
        break;
    default:

        break;
    }

    //Set default digital gain values


    //  DacWrite(PAGE_DATA_H0A, MAIN_CNTRL_ADD, 0x01);
    //  DacWrite(PAGE_DATA_H0A, MAIN_CNTRL_ADD, 0x00);

    DacWriteCorr(PAGE_DATA_H0A, DCMSU_PREDIV_ADD,       0xFF);
    DacWriteCorr(PAGE_DATA_H0A, MAN_LDCLKDEL_ADD,       0x00);
    //   DacWrite(PAGE_DATA_H0A, RST_EXT_LDCLK_ADD,       0x0F);
    //  DacWrite(PAGE_DATA_H0A, RST_EXT_DCLK_ADD,       0x0F);

    DacWriteCorr(PAGE_DATA_H0A, MAIN_CNTRL_ADD, 0x03);
    DacWriteCorr(PAGE_DATA_H0A, MAIN_CNTRL_ADD, 0x04);


}

 
void NhAwg::SetUpconverter(FloatS freq, UpconverterMode mode)
{


 //   SetAwgMode(DAC_UPCONVERSION);
    
    unsigned txconfig_value = (unsigned)mode;
    txconfig_value<<=2;
    
     SetNCOFreq(freq);
    
  
    txconfig_value|=0x82;
    DacWrite(PAGE_DATA_H00, TXCFG_ADD, txconfig_value&0x7F);      //Reset the phase of the NCO by shutting it off
    DacWrite(PAGE_DATA_H00, TXCFG_ADD,          txconfig_value);

  //  SetNCOFreq(freq);

}
void NhAwg::Initialize()
{
   // printf("AWG::Initialize()\n");
    ResetAll();             //Hard Reset of the DAC1627
    SetSampleRate(160MHz);  //Default to 160MHz Sample rate....probably the most common to be used
    SetupDac(DAC_NORMAL);   //Put the DAC in normal AWG mode
    SetNCOFreq(0.0);        //Zero out the NCO frequency
    //SetClockDelay(25);
    //SetClockDelay(0, 27);
    SetClockDelay(0, 0);
   // SetCorrectionClockDelay(27, 0);
    SetCorrectionClockDelay(0, 0);
    
    
    SetClockDelay(18, 0);  
    SetCorrectionClockDelay(18, 0);
    
    
    
    SetStaticOutput(DAC_I, 0.0);
    SetStaticOutput(DAC_Q, 0.0);
    SetStaticOutput(DAC_I_CORR, 0.0);
    SetStaticOutput(DAC_Q_CORR, 0.0);

    SetPeakOutputVoltagePoly(DAC_I, 200mV);
    SetPeakOutputVoltagePoly(DAC_Q, 200mV);
    SetFullscaleCode(DAC_I_CORR, 0);
    SetFullscaleCode(DAC_Q_CORR, 0);


    SetOffsetVoltage(DAC_I, 0.0mV);
    SetOffsetVoltage(DAC_Q, 0.0mV);

    QuadraturePhaseCorrection(0.0);
    GainImbalanceCorrection(1.0);
    DacWriteCorr(0x00, 0x0A, 0x80); //Shutoff quad phase for correction dac

    //writeReg(0x600,2);      //Connect output relays
    Connect(DAC_SRC);
//writeReg(0x32, 1);      //Connect output relays

}

FloatS NhAwg::SetNCOFreq(FloatS freq)
{

    double TargetCode   =   0.0;
    unsigned long long BigCode;
    unsigned long long Mask;
    double ActualFreq;


    TargetCode=(pow(2, 40)*freq.GetScalarValue())/DacRate   ;
    BigCode = (unsigned long long)TargetCode;
    ActualFreq = (DacRate/pow(2,40))*(double)BigCode;

//    printf("TargetCode = %f\n", TargetCode);
//    printf("BigCode = %llu\n", BigCode);
//    printf("Desired Frequency = %f\n", freq.GetScalarValue());
//    printf("Actual Frequency = %f\n", ActualFreq);

    Mask = BigCode&0x00000000FF;
    R4Code = (unsigned char)Mask;

    Mask = (BigCode&0x000000FF00)>>8;
    R5Code = (unsigned char)Mask;

    Mask = (BigCode&0x0000FF0000)>>16;
    R6Code = (unsigned char)Mask;

    Mask = (BigCode&0x00FF000000)>>24;
    R7Code = (unsigned char)Mask;

    Mask = (BigCode>>32)&0xFF;
    R8Code = (unsigned char)Mask;


//    printf("R8C %u\n", R8Code);
//    printf("R7C %u\n", R7Code);
//    printf("R6C %u\n", R6Code);
//    printf("R5C %u\n", R5Code);
//    printf("R4C %u\n", R4Code);


    DacWrite(0x0 ,  FREQNCO_B0 ,  R4Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll
    DacWrite(0x0 ,  FREQNCO_B1 ,  R5Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll
    DacWrite(0x0 ,  FREQNCO_B2 ,  R6Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll
    DacWrite(0x0 ,  FREQNCO_B3 ,  R7Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll
    DacWrite(0x0 ,  FREQNCO_B4 ,  R8Code);//     -- W 00 02 A0 -- bypass_sel,pon_pll(ckdet,ckgen),pll_(div[1:0],phase[1:0]),pdw_pll




    return(FloatS(ActualFreq));

}
double NhAwg::ReadADCVoltage(DacAdcConnection connection)
{

    unsigned code = ReadADC(connection);

    double volts = (2.048/16384)*code;
    double voltout = volts;
    if(connection == DAC_CH1 || connection == DAC_CH2)
    {
        voltout = (2.0499*volts -2.148);

    }
    if(connection == DAC03p3 || connection == DAC13p3)
        voltout*=2;

    return(voltout);


}
double   NhAwg::ReadADCVoltageCalibrated(DacAdcConnection connection, const double &slope, const double &intercept)
{
    unsigned code = ReadADC(connection);
    double volts = ((double)code)*slope + intercept;

    if(connection == DAC03p3 || connection == DAC13p3)
        volts*=2;
        
    return(volts);

}

unsigned NhAwg::ReadADC(DacAdcConnection connection)
{
    unsigned conv_result;
    unsigned cfg_register = 0x3C18;
    unsigned readbackdata = 0;

    //  printf("CHANNEL = %u\n", (unsigned)connection);
 
    unsigned conn = connection<<7;
    cfg_register|=conn;
    //  printf("Write  value = %x\n", cfg_register);
    //NOTE: Data is delayed 2 conversion cycles
    //so need to hit the cfg_register a few times to get the most current data
#ifdef USING_CPIN
    cfg_register = cfg_register;  //>>1;
    writeReg(0x718, cfg_register);
   TIME.Wait(1us);
 
    writeReg(0x718, cfg_register);
    TIME.Wait(1us);
 
    writeReg(0x718, cfg_register);
   TIME.Wait(1us);
    conv_result =  readRegValue(0x71C );
 


#else



    writeReg(0x4A, cfg_register);
    writeReg(0x4A, cfg_register);
    writeReg(0x4A, cfg_register);
    conv_result =  readRegValue(0x4B );
    //  printf("Conv result 3 = %u\n", conv_result);
#endif

    return(conv_result);

}
void NhAwg::QuadraturePhaseCorrection(float phaseDegrees)
{

    double staticphase =  -phaseDegrees;
    unsigned unsignedphase;

//    if(phaseDegrees == 0)
//    {
//        unsignedphase = 0x80;               //Disable phase control
//        DacWrite(0x00, 0x0A, unsignedphase);
//
//    }
//    else
//    {
    
        //TODO: This doesn't quite look correct, was based on measured phases. Need to revisit, datasheet is lacking here....
        unsignedphase = (unsigned short) ( 153.121495325*staticphase) +4096;
 
        FlipBit(&unsignedphase, 1, 12);
//unsignedphase = 415;
       // printf("Unsigned phase = %f     %u\n",phaseDegrees, unsignedphase);
        unsigned backup = unsignedphase;
        DacWrite(0x00, 0x09, backup&0xFF);
        unsignedphase >>=8;
        unsignedphase|=0x80;
        DacWrite(0x00, 0x0A, unsignedphase&0x9F);

 //printf("   Unsigned Phase = %u\n", unsignedphase);
}
void NhAwg::GainImbalanceCorrection(float imbalance)
{
    float linearImbalance;
    float iGain = 1.0;
    float qGain = 1.0;
    unsigned unsignedgain;
  
    if(imbalance> 1.0)
    {
  
        linearImbalance =  (1.0/imbalance);   
        linearImbalance*=4095;

        unsignedgain = (unsigned)(linearImbalance + 0.5);  //0xFFF;
        DacWrite(0x00, 0x0B, unsignedgain&0xFF); //I gain
        unsignedgain>>=8;
        DacWrite(0x00, 0x0C, unsignedgain&0x0F);

        unsignedgain = 0xFFF;
        DacWrite(0x00, 0x0D, unsignedgain&0xFF); //Q gain
        unsignedgain>>=8;
        DacWrite(0x00, 0x0E, unsignedgain&0x0F);

        DacWrite(0x00, 0x0F, 0x0C);


    } else
    {
    
            
        linearImbalance =  imbalance;
        linearImbalance*=4095;
        
        unsignedgain = 0xFFF;   
        DacWrite(0x00, 0x0B, unsignedgain&0xFF); //I gain
        unsignedgain>>=8;
        DacWrite(0x00, 0x0C, unsignedgain&0x0F);

        unsignedgain =  (unsigned)(linearImbalance + 0.5);  //0xFFF;
        DacWrite(0x00, 0x0D, unsignedgain&0xFF); //I gain
        unsignedgain>>=8;
        DacWrite(0x00, 0x0E, unsignedgain&0x0F);

        DacWrite(0x00, 0x0F, 0x0C);
    
    


    }
 //printf("       Unsigned Gain = %u\n" , unsignedgain);    

}

//Calibrate using internal ADC
void NhAwg::Calibrate()
{

    Initialize();

    //Verify Supplies
    double volt_3p3_0 = ReadADCVoltage(DAC03p3);
    double volt_3p3_1 = ReadADCVoltage(DAC13p3);
    double volt_1p8_0_analog = ReadADCVoltage(DAC01p8a);
    double volt_1p8_0_digital = ReadADCVoltage(DAC01p8d);
    double volt_1p8_1_digital = ReadADCVoltage(DAC11p8d);
    double volt_1p8_1_analog = ReadADCVoltage(DAC11p8a);

//
//    fprintf(stdout, "\n");
//    fprintf(stdout, "DAC 0 3.3V Supply = %f\n", volt_3p3_0);
//    fprintf(stdout, "DAC 1 3.3V Supply = %f\n", volt_3p3_1);
//    fprintf(stdout, "DAC 0 1.8V Analog Supply = %f\n", volt_1p8_0_analog);
//    fprintf(stdout, "DAC 0 1.8V Digital Supply = %f\n", volt_1p8_0_digital);
//    fprintf(stdout, "DAC 1 1.8V Analog Supply = %f\n", volt_1p8_1_analog);
//    fprintf(stdout, "DAC 1 1.8V Digital Supply = %f\n", volt_1p8_1_digital);
//    fprintf(stdout, "\n");



    fprintf(stdout, "AWG::Calibration()\n");
    //Calibrate main DACs

    SetStaticOutput (DAC_I, 1.0);
    SetOffsetVoltage(DAC_I, 0.0);
    UnsignedS hour, minute, second, total;
    TIME.GetTime (hour, minute, second );
    StringS testername = SYS.GetTesterName();

    Connect(DAC_CAL);

    SetStaticOutput(DAC_I_CORR, 0.0);
    SetStaticOutput(DAC_Q_CORR, 0.0);

    SetFullscaleCode(DAC_I_CORR,  0);
    SetFullscaleCode(DAC_Q_CORR,  0);

    StringS filename =SYS.GetProgramPath()+"/DATA/AWG_I_SELFCAL_"+testername+".dat";
    std::string fname = (std::string)filename.GetText();
    FILE *datfile = NULL;
    datfile = fopen(fname.c_str(), "w");
    if(!datfile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }


    SetOffsetCode(DAC_I, 512);

    TIME.Wait(100ms);

    unsigned code;
    double measured_voltage1, measured_voltage2;
    std::vector<double> vpos;
    std::vector<double> vneg;
    std::vector<double> vdc;
    std::vector<double> flcode;
    std::vector<double> vpos_dcremoved, vneg_dcremoved;
    for(code = 0; code<1024; code++)
    {

        SetFullscaleCode(DAC_I,  code);

        SetStaticOutput (DAC_I, 1.0);
        TIME.Wait(1ms);
        measured_voltage1 =  ReadADCVoltage(DAC_CH1);  //  measure_v_with_meter(22, 1);

        SetStaticOutput (DAC_I, -1.0);
        TIME.Wait(1ms);
        measured_voltage2 = ReadADCVoltage(DAC_CH1);   //measure_v_with_meter(22, 1);


        vpos.push_back(measured_voltage1);
        vneg.push_back(measured_voltage2);
        vdc.push_back((measured_voltage1+measured_voltage2)/2.0);
        flcode.push_back((double)code);
        vpos_dcremoved.push_back(measured_voltage1-((measured_voltage1+measured_voltage2)/2.0));
        vneg_dcremoved.push_back(measured_voltage2-((measured_voltage1+measured_voltage2)/2.0));

        if(datfile)
        {
            fprintf(datfile, "%u %f %f %f %f %f\n", code, measured_voltage1, measured_voltage2, (measured_voltage1 + measured_voltage2)/2.0, vpos_dcremoved[code], vneg_dcremoved[code]);
            fflush(datfile);
        }
        // fprintf(stdout, "%u %f %f %f %f %f\n", code, measured_voltage1, measured_voltage2, (measured_voltage1 + measured_voltage2)/2.0, vpos_dcremoved[code], vneg_dcremoved[code]);


    }
    if(datfile)
        fclose(datfile);

    double fs_slope, fs_intercept;
    double dc_slope, dc_intercept;

    LeastSquaresFit(flcode, vpos_dcremoved, fs_slope, fs_intercept);
      fprintf(stderr, "I Fullscale Adjust Slope = %f\n", fs_slope);
     fprintf(stderr, "I Fullscale Adjust Intercept = %f\n", fs_intercept);

    LeastSquaresFit( vdc,flcode, dc_slope, dc_intercept);
      fprintf(stderr, "I DC Vs Fullscale Adjust Slope = %e\n", dc_slope);
     fprintf(stderr, "I DC Vs Fullscale Adjust Intercept = %e\n", dc_intercept);


    vpos.clear();
    vneg.clear();
    vdc.clear();
    flcode.clear();
    vpos_dcremoved.clear();
    vneg_dcremoved.clear();



////////////////////////////////////////
//Do Q
////////////////////////////////////////

    fprintf(stdout, "\n");
    SetStaticOutput (DAC_I, 0.0);
    SetOffsetVoltage(DAC_I, 0.0);
    SetStaticOutput(DAC_Q, 1.0);
    SetOffsetVoltage(DAC_Q, 0.0);

    filename =SYS.GetProgramPath()+"/DATA/AWG_Q_SELFCAL_"+testername+".dat";
    fname = (std::string)filename.GetText();
    datfile = NULL;
    datfile = fopen(fname.c_str(), "w");
    if(!datfile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }


    SetOffsetCode(DAC_Q, 512);
    TIME.Wait(100ms);

    for(code = 0; code<1024; code++)
    {

        SetFullscaleCode(DAC_Q,  code);

        SetStaticOutput (DAC_Q, 1.0);
        TIME.Wait(1ms);
        measured_voltage1 =  ReadADCVoltage(DAC_CH2);  //  measure_v_with_meter(22, 1);

        SetStaticOutput (DAC_Q, -1.0);
        TIME.Wait(1ms);
        measured_voltage2 = ReadADCVoltage(DAC_CH2);   //measure_v_with_meter(22, 1);

        vpos.push_back(measured_voltage1);
        vneg.push_back(measured_voltage2);
        vdc.push_back((measured_voltage1+measured_voltage2)/2.0);
        flcode.push_back((double)code);
        vpos_dcremoved.push_back(measured_voltage1-((measured_voltage1+measured_voltage2)/2.0));
        vneg_dcremoved.push_back(measured_voltage2-((measured_voltage1+measured_voltage2)/2.0));

        if(datfile)
        {
            fprintf(datfile, "%u %f %f %f %f %f\n", code, measured_voltage1, measured_voltage2, (measured_voltage1 + measured_voltage2)/2.0, vpos_dcremoved[code], vneg_dcremoved[code]);
            fflush(datfile);
        }
        //  fprintf(stdout, "%u %f %f %f %f %f\n", code, measured_voltage1, measured_voltage2, (measured_voltage1 + measured_voltage2)/2.0, vpos_dcremoved[code], vneg_dcremoved[code]);





    }
    if(datfile)
        fclose(datfile);


    double fs_slope_q, fs_intercept_q;
    double dc_slope_q, dc_intercept_q;

    LeastSquaresFit(flcode, vpos_dcremoved, fs_slope_q, fs_intercept_q);
      fprintf(stderr, "Q Fullscale Adjust Slope = %f\n", fs_slope_q);
      fprintf(stderr, "Q Fullscale Adjust Intercept = %f\n", fs_intercept_q);

    LeastSquaresFit( vdc,flcode, dc_slope_q, dc_intercept_q);
       fprintf(stderr, "Q DC Vs Fullscale Adjust Slope = %e\n", dc_slope_q);
     fprintf(stderr, "Q DC Vs Fullscale Adjust Intercept = %e\n", dc_intercept_q);



    vpos.clear();
    vneg.clear();
    vdc.clear();
    flcode.clear();
    vpos_dcremoved.clear();
    vneg_dcremoved.clear();

///////////////////////////////////
// Offset DACs
///////////////////////////////////

  filename =SYS.GetProgramPath()+"/DATA/AWG_I_SELFCAL_OFFSET_"+testername+".dat";
     fname = (std::string)filename.GetText();
    FILE *datfileoffset = NULL;
    datfileoffset = fopen(fname.c_str(), "w");
    if(!datfileoffset)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }
    
    SetFullscaleCode(DAC_I, 1023);
    SetStaticOutput(DAC_I,  0.0);
    SetFullscaleCode(DAC_Q, 1023);
    SetStaticOutput(DAC_Q, 0.0);

    SetFullscaleCode(DAC_I_CORR, 0);
    SetFullscaleCode(DAC_Q_CORR, 0);
    SetStaticOutput(DAC_I_CORR, 0.0);
    SetStaticOutput(DAC_Q_CORR, 0.0);
//
    for(code = 0; code<1024; code++)
    {

        SetOffsetCode(DAC_I, code);
        TIME.Wait(10ms);
        measured_voltage1 = ReadADCVoltage(DAC_CH1);

         fprintf(stdout, "%u %f\n", code, measured_voltage1);
        flcode.push_back((double)code);
        vdc.push_back(measured_voltage1);
    }
    SetOffsetCode(DAC_I, 0);

    double offset_slope_i, offset_intercept_i;
    LeastSquaresFit( flcode, vdc, offset_slope_i, offset_intercept_i);
      fprintf(stderr, "I Offset Adjust Slope = %e\n", offset_slope_i);
      fprintf(stderr, "I Offset Adjust Intercept = %e\n", offset_intercept_i);
      
      
      for(code = 0;code<1024;code++)
      {
        if(datfileoffset)
            fprintf(datfileoffset, "%u  %f  %f  %f\n", code, vdc[code],(code-offset_intercept_i)/offset_slope_i, vdc[code]-((code-offset_intercept_i)/offset_slope_i));
      
      }
      if(datfileoffset)
    fclose(datfileoffset);
    flcode.clear();
    vdc.clear();
    for(code = 0; code<1024; code++)
    {

        SetOffsetCode(DAC_Q, code);
        TIME.Wait(10ms);

        measured_voltage1 = ReadADCVoltage(DAC_CH2);

         fprintf(stdout, "%u %f\n", code, measured_voltage1);
        flcode.push_back((double)code);
        vdc.push_back(measured_voltage1);
    }
    SetOffsetCode(DAC_Q, 0);

    double offset_slope_q, offset_intercept_q;
    LeastSquaresFit( flcode, vdc, offset_slope_q, offset_intercept_q);
    fprintf(stdout, "Q Offset Adjust Slope = %e\n", offset_slope_q);
      fprintf(stdout, "Q Offset Adjust Intercept = %e\n", offset_intercept_q);
      
      filename =SYS.GetProgramPath()+"/DATA/AWG_Q_SELFCAL_OFFSET_"+testername+".dat";
     fname = (std::string)filename.GetText();
    datfileoffset = NULL;
    datfileoffset = fopen(fname.c_str(), "w");
    if(!datfileoffset)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }
     for(code = 0;code<1024;code++)
      { if(datfileoffset)
            fprintf(datfileoffset, "%u  %f  %f  %f\n", code, vdc[code],(code-offset_intercept_q)/offset_slope_q, vdc[code]-((code-offset_intercept_q)/offset_slope_q));
      
      }
       if(datfileoffset)
    fclose(datfileoffset);

    //Calibration Stuff
    //CHANNEL I
    mDacOffsetFactorSlope[DAC_I]        =  dc_slope;  //0.0000006327143; // 0.0000006586507;
    mDacOffsetFactorIntercept[DAC_I]    =  dc_intercept;  // 0.0356247757583; //0.03564;

    mDacAmplitudeFactorSlope[DAC_I]     =  fs_slope;  //2762.71499;  // 2764.09584;
    mDacAmplitudeFactorIntercept[DAC_I] =  fs_intercept;  //-323.44375;  // -323.36;

    oDacSlope[DAC_I]                    =  offset_slope_i; //-3418.99900;  //-3417.46;
    oDacIntercept[DAC_I]                =  offset_intercept_i; //637.00396;  // 637.29;


    //CHANNEL Q
    mDacOffsetFactorSlope[DAC_Q]        =  dc_slope_q;  // 0.0000009614073;
    mDacOffsetFactorIntercept[DAC_Q]    =  dc_intercept_q;  // 0.0297710977044;

    mDacAmplitudeFactorSlope[DAC_Q]     =   fs_slope_q;  //2754.4458495512600;
    mDacAmplitudeFactorIntercept[DAC_Q] =   fs_intercept_q; //-321.3341178846250;

    oDacSlope[DAC_Q]                    =   offset_slope_q;  //-3510.13;
    oDacIntercept[DAC_Q]                =   offset_intercept_q; //620.38;


    actualCalfactors = true;



}
bool NhAwg::IsCalibrated()
{

    return(actualCalfactors);



}
void NhAwg::LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept )
{

    unsigned long i, nelm;
    double  sum_x=0;
    double  sum_x_squared=0;
    double  sum_xy=0;
    double  sum_y=0;

    double  D;
    nelm = y_values.size();
    for(i=0; i<nelm; i++)
    {
        sum_x += (double)x_values[i];
        sum_y  += (double)y_values[i];
        sum_xy += (double)(x_values[i]*y_values[i]);
        sum_x_squared += (double)(x_values[i]*x_values[i]);
    }


    D   =  (double)(nelm)*sum_x_squared - sum_x * sum_x;

    slope  = ((double)(nelm)*sum_xy - sum_x * sum_y ) /D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) /D;

}
// void NhAwg::QuadraturePhaseCorrection(float phaseDegrees)
// {
//
//    double staticphase = phaseDegrees;   //*0.00341796875;
//    unsigned unsignedphase;
//
//    if(phaseDegrees == 0)
//    {
//        unsignedphase = 0x80;               //Disable phase control
//        DacWrite(0x00, 0x0A, unsignedphase);
//
//    }
//    else
//    {
//   printf("                                   Static Phase = %f\n", staticphase);
//
//       // staticphase = (  1.0*staticphase+1.0)/2.0;
//      //  staticphase*=16383;
//        unsignedphase = (unsigned short)  (staticphase);
//  //unsignedphase = 8191;
//  //unsignedphase = 5;
//      //  FlipBit(&unsignedphase, 1, 12);
//   printf("                                   Unsigned Phase = %u\n", unsignedphase&0x9F);
//    unsigned backup = unsignedphase;
//
//         DacWrite(0x00, 0x09, backup&0xFF);
//
//         unsignedphase >>=8;
//        unsignedphase|=0x80;
//        DacWrite(0x00, 0x0A, unsignedphase&0xFF);
//
//
//
//    // printf("                                   Unsigned Phase = %u\n", unsignedphase&0x9F);
//
//    }
//
//
//
//
// }
//

