#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h> //for communication via USB with Relay control board
#include <string.h>
#include "FemFactory.h"
#include "UnisonDiag.h"
#include "ModDemodMath.h"
#include "FactoryCal.h"

#include "UTLRFUserCal.h"

NightHawkCalTable newCaltable;


static bool  				  rfCableS2ParamFilesLoaded = false;
static RFUserCal*			  rfCableCalObj = NULL;
static RFUserCal*	  		  ljcCableCalObj = NULL;


//Update the calibration stop time. 
//-Read the start time
//-Check that the difference between start time and current time is less than
// 6months
//-Fail if greater than 6months
//-If less than 6 months, update the stop date with current time
TMResultM UpdateCalStopDate(BoolS writeCalDate)
{
 
        const int maxSeconds = 15552000;
        time_t startTime = newCaltable.GetStartTime();
        
         
        time_t currentTime;
        time(&currentTime);
        
        std::string startdt = newCaltable.GetStartDateTime();
        std::string stopdt = newCaltable.GetStopDateTime();
        std::string curdt = asctime(localtime(&currentTime));
        
        std::cout<<"Calibration was started at:  "<<startdt<<std::endl;
        std::cout<<"Calibration was finished at: "<<stopdt<<std::endl;
        std::cout<<"Current date is:             "<<curdt<<std::endl;
        
        double duration =  difftime(currentTime, startTime);
        
        std::cout<<"Difference between calibration start and current time is: "<<duration<<" seconds"<<std::endl;
        if(duration>maxSeconds)
        {
             std::cout<<"Difference time is greater than 180days, will not be able to update cal date"<<std::endl;
        
        } 
        
        if(writeCalDate)
        {
        if(duration<=maxSeconds)  //Note this is 180days in seconds
        {
            newCaltable.SetStopTime();
            WriteCalFile();    
        }
        else
        {
        
            printf("UpdateCalDate()::ERROR:: More than 180days has passed since unit was calibrated!\n");
            printf("    Unable to update the calibration date.");
            return(TM_FAIL);
        
        }
    
        }
        return(TM_PASS);

}


TMResultM LoadCaltable(BoolS loadIt)
{
    RF.DriverCommand("IO_DELAY_ON");
    DSP.DriverCommand("IO_DELAY_ON");
 
    if(loadIt)
    {
        StringS PartNumber, SerialNumber, Revision;
        //RFDIAG.GetNighthawkBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
        RFDIAG.GetNighthawkUnitInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);   //21 Oct 2013
    
       // newCaltable.ReadFromFile((std::string)(SYS.GetProgramPath() + "/CalData/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"));
        newCaltable.ReadFromFile((std::string)("/opt/ltx_nic/calfiles/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"));
    }
    
    return(TM_PASS);
    
}

TMResultM EraseCalDataFlash()
{
        StringS PartNumber, SerialNumber, Revision;
        RFDIAG.GetNighthawkUnitInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);  //21 Oct 2013
       
        RFDIAG.ClearNighthawkCalFromFlash(RF_BRICK_1); 

        return(TM_PASS);
}

TMResultM WriteCalDataToFlash()
{
     
        StringS PartNumber, SerialNumber, Revision;
        //RFDIAG.GetNighthawkBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
        RFDIAG.GetNighthawkUnitInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);  //21 Oct 2013
    
       
        RFDIAG.ClearNighthawkCalFromFlash(RF_BRICK_1); 
        //StringS fileName = (SYS.GetProgramPath() + "/CalData/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"); 
        StringS fileName = ("/opt/ltx_nic/calfiles/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"); 
        RFDIAG.WriteNighthawkCalToFlash(RF_BRICK_1, fileName );

        return(TM_PASS);
}
TMResultM WriteCalFile()
{
 
    StringS PartNumber, SerialNumber, Revision;
    //RFDIAG.GetNighthawkBoardInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);
    RFDIAG.GetNighthawkUnitInfo(RF_BRICK_1,PartNumber,SerialNumber,Revision);   //21 Oct 2013
    //newCaltable.WriteToFile((std::string)(SYS.GetProgramPath() + "/CalData/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"));
    newCaltable.WriteToFile((std::string)("/opt/ltx_nic/calfiles/NightHawk_Calfactors_Factory_SN"+SerialNumber+".cal"));

    return(TM_PASS);

}
    
    
bool CheckForOverrange(DigChannel digChannel)
{
    double FS = 102.4MHz;  
    unsigned N = 1024;
    FloatS1D cap(N);
    
    RFNH.DIG.StartDigitizer(FS, N, 1);
    RFNH.DIG.ReadWaveform(digChannel,N, cap);
    
    cap=MATH.Abs(cap);
    if(MATH.Max(cap) > 0.98)
        return(true);
    return(false);




}
bool CheckForOverrange(DigChannel digChannel, double &maxv)
{
    double FS = 102.4MHz;  
    unsigned N = 1024;
    FloatS1D cap(N);
    
    RFNH.DIG.StartDigitizer(FS, N, 1);
    RFNH.DIG.ReadWaveform(digChannel,N, cap);
    
    cap=MATH.Abs(cap);
    maxv = MATH.Max(cap);
    if(MATH.Max(cap) > 0.98)
        return(true);
    return(false);




}
double MeasurePowerReal(DigChannel  digChannel,   unsigned UtpAverages, unsigned PowerAverages, double ifFreq)
{
    
    double FS = 102.4MHz;  
    unsigned deciRatio = 1;
    double FsEff = FS/deciRatio;
    unsigned N = 4096*2/deciRatio;
    
    
    FloatS FF = FS/(FloatS((double)N));
    FloatS1D fd(N/2+1);
    FloatS1D cap(N);
  
    FloatS IF_FREQ = ifFreq;  
    unsigned AVGS = 1;
    FloatS powerAccum;
    FloatS sig_power_msr;
    FloatS capTime;
    UnsignedS bin = MD_MATH.BinNumberReal(ifFreq, FS, N);
     
    powerAccum = 0.0;
    for(unsigned i = 0;i<PowerAverages;i++)
    {

        //RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, 41MHz, DIG_FREQ_IF, 0.0);       
        RFNH.DIG.StartDigitizer(FS, N, UtpAverages);      
        capTime = (N/FsEff) *UtpAverages;
        TIME.Wait(capTime*4.0);
        RFNH.DIG.ReadWaveform( digChannel, N, cap);
       
        fd = MATH.PowerFFT(cap)+1e-18;
        powerAccum += fd[bin];            
     }   
     powerAccum/=(double)PowerAverages;
     sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(powerAccum/2.0), 50.0);
     return(  sig_power_msr);

}

double MeasureRxCalfactor(DigChannel  digChannel, double sig_power_in, unsigned UtpAverages, unsigned PowerAverages, double ifFreq)
{
    
    double FS = 102.4MHz;  
    unsigned deciRatio =   256;
    double FsEff = FS/deciRatio;
    //unsigned N = 4096*8/deciRatio;
    unsigned N = 4096*2/deciRatio;
    
    unsigned N_CPLX = N*2;
    FloatS FF = FsEff/(FloatS((double)N));
    FloatS1D fdCplx(N);
    FloatS1D capCplx(N_CPLX);
  
    FloatS IF_FREQ = fabs(ifFreq);  
    unsigned AVGS = 1;
    FloatS powerAccum;
    FloatS sig_power_msr;
    FloatS capTime;
    FloatS noisePower;
    FloatS snr;
     
    powerAccum = 0.0;
    noisePower = 0.0;
    for(unsigned i = 0;i<PowerAverages;i++)
    {

      //  RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, 41MHz, DIG_FREQ_IF, 0.0);       
        RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, IF_FREQ, DIG_FREQ_IF, 0.0);       
        capTime = (N/FsEff) *UtpAverages;
        TIME.Wait(capTime*4.0);
        RFNH.DIG.ReadWaveform( digChannel, N_CPLX, capCplx);
        capCplx*=2.0; //DDC is used    
        fdCplx = MATH.ComplexPowerFFT(capCplx)+1e-18;
        powerAccum += fdCplx[0]; 
        noisePower+= (MATH.Sum(fdCplx) - fdCplx[0]); 
        
        //Debug
        fdCplx = MATH.Log(fdCplx)*10.0;
        
     }   
     powerAccum/=(double)PowerAverages;
     noisePower/=(double)PowerAverages;
     snr = MATH.Log((powerAccum/FF)/(noisePower/(FF*N-1)))*10.0;
     if(snr<60.0)
        TIME.Wait(1us);
     //printf("^^^^^^^^Capture SNR = %fdB\n", snr.GetScalarValue());
     sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(powerAccum/2.0), 50.0);
//printf("Sig Power Measure = %f\n", sig_power_msr.GetScalarValue());
     return( sig_power_in - sig_power_msr);

}

double MeasurePower(DigChannel  digChannel, unsigned UtpAverages, unsigned PowerAverages, double ifFreq)
{
    
    double FS = 81.92MHz;  
    unsigned deciRatio = 256;
    double FsEff = FS/deciRatio;
    unsigned N = 4096*2/deciRatio;
    
    unsigned N_CPLX = N*2;
    FloatS FF = FS/(FloatS((double)N));
    FloatS1D fdCplx(N);
    FloatS1D capCplx(N_CPLX);
  
    FloatS IF_FREQ = fabs(ifFreq);  
    unsigned AVGS = 1;
    FloatS powerAccum;
    FloatS sig_power_msr;
    FloatS capTime;
     
    powerAccum = 0.0;
    for(unsigned i = 0;i<PowerAverages;i++)
    {

      //  RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, 41MHz, DIG_FREQ_IF, 0.0);       
        RFNH.DIG.StartDigitizer(FS, deciRatio, N, UtpAverages, IF_FREQ, DIG_FREQ_IF, 0.0);       
        capTime = (N/FsEff) *UtpAverages;
        TIME.Wait(capTime*4.0);
        RFNH.DIG.ReadWaveform( digChannel, N_CPLX, capCplx);
        capCplx*=2.0; //DDC is used    
        fdCplx = MATH.ComplexPowerFFT(capCplx)+1e-18;
        powerAccum += fdCplx[0];            
     }   
     powerAccum/=(double)PowerAverages;
     sig_power_msr = CONV.VoltsTodBm(MATH.Sqrt(powerAccum/2.0), 50.0);
     return(   sig_power_msr);

}

StringS SetupReceiverPath(unsigned thePort, double frequency, GainPath path, double rxdsa, double ifdsa)
{
    MsrFilter filter = MSR_FILTER_BYPASS;
    if(frequency>1.6GHz)
        filter = MSR_FILTER_1P6;
    if(frequency>=3.1GHz)
        filter = MSR_FILTER_3P1;

    StringS basename;
     switch(path)
    {
        case(NH_THRU_THRU):
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(thePort), BYPASS, filter, BYPASS, MSR_IF_FILTER_65MHz);
//            DEBUGGIN printf("***THRU_THRU***\n");
            basename+="Calf TT; DSA";
            break;
        case(NH_THRU_GAIN):
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(thePort), BYPASS, filter, PATH_ON, MSR_IF_FILTER_65MHz);
//            DEBUGGIN printf("***THRU_GAIN***\n");
            basename+="Calf TG; DSA";
            break;
        case(NH_GAIN_THRU):
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(thePort), PATH_ON, filter, BYPASS, MSR_IF_FILTER_65MHz);
//            DEBUGGIN printf("***GAIN_THRU***\n");
            basename+="Calf GT; DSA";
            break;
        case(NH_GAIN_GAIN):
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(thePort), PATH_ON, filter, PATH_ON, MSR_IF_FILTER_65MHz);
//            DEBUGGIN printf("***GAIN_GAIN***\n");
            basename+="Calf GG; DSA";
            break;
    
         default:
            RFNH.FEM.SetPath(RFNH.FEM.IndexToPort(thePort), BYPASS, filter, BYPASS, MSR_IF_FILTER_65MHz);
//            DEBUGGIN printf("***THRU_THRU***\n");
            basename+="Calf TT; DSA";
            break;
    }
    RFNH.FEM.SetDsa(RFNH.FEM.IndexToPort(thePort), MSR_DSA_IF, ifdsa);

    return(basename);

}

void SetAwgCalfactors()
{
  double dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i;
    double dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q;

    newCaltable.Awg.GetCalFactors((unsigned)DAC_I, dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
    newCaltable.Awg.GetCalFactors((unsigned)DAC_Q, dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);

//    DEBUGGIN {
//        printf("    AWG Calfactors I =  %f    %f  %f  %f  %f  %f\n", dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
//        printf("    AWG Calfactors Q =  %f    %f  %f  %f  %f  %f\n", dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);
//    }

    RFNH.AWG.SetCalFactors(DAC_I, dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
    RFNH.AWG.SetCalFactors(DAC_Q, dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);


    newCaltable.Awg.GetCalFactors((unsigned)DAC_I_CORR, dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
    newCaltable.Awg.GetCalFactors((unsigned)DAC_Q_CORR, dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);

    RFNH.AWG.SetCalFactors(DAC_I_CORR, dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
    RFNH.AWG.SetCalFactors(DAC_Q_CORR, dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);

    std::vector<double> coef;
    newCaltable.Awg.GetCurrentDacCoefficients((unsigned)DAC_I,coef );
    RFNH.AWG.SetPolyCalFactors(DAC_I, coef);
    
    newCaltable.Awg.GetCurrentDacCoefficients((unsigned)DAC_Q,coef );
    RFNH.AWG.SetPolyCalFactors(DAC_Q, coef);

    newCaltable.Awg.GetCurrentDacCoefficients((unsigned)DAC_I_CORR,coef );
    RFNH.AWG.SetPolyCalFactors(DAC_I_CORR, coef);
    
    newCaltable.Awg.GetCurrentDacCoefficients((unsigned)DAC_Q_CORR,coef );
    RFNH.AWG.SetPolyCalFactors(DAC_Q_CORR, coef);

}

void PromptUserForOk(std::string message)
{

    OpVar opEmail = OpVar::Find("EmailUpdates");
    Expression expr = opEmail.GetContent();
    if(expr.GetBoolValue()==true)
    {
    
        OpVar opEmailAddress = OpVar::Find("EmailAddress");
        expr = opEmailAddress.GetContent();
        StringM addy = expr.GetStringValue();
        StringS add = addy[SITE_1];
        
       
        std::string     mailMessage = "echo \"\" | mail -s \""+message+"\" " +(std::string)add;
        
        //printf("String = %s\n", mailMessage.c_str());
        system(mailMessage.c_str() );
    }

    // Ops didn't like the errortool popup, prefer xmessage
    // message = "\n***********************************\n\n" + message + "\n\n********************************************\n";
    //    StringS mymessage(message.c_str());
    //    ErrDialogAnswerS answer = ERR.ReportError(ERR_GENERIC_OK_DIALOG, mymessage, UTL_VOID, NO_SITES, UTL_VOID);  //return when user hits Acknowledge

    std::string xmessage = "xmessage -buttons OK "+ message;
    system( xmessage.c_str());

}

DigBBLimits GetDigBBLimits(const DIG_CAL_PATH &path, const DIG_TERM &termination)
{
    DigBBLimits limitz;
    if(path == PATH_16)
    {
        limitz.bbOffsetGainHlim = 17.5+1.0;
        limitz.bbOffsetGainLlim = 17.5-1.0;
        limitz.bbOffsetOffsetHlim =  0.01;
        limitz.bbOffsetOffsetLlim = -0.01;
        limitz.bbOffsetCheckHlim = 3mV;
        limitz.bbOffsetCheckLlim = -3mV;
        limitz.bbPathGainHlim = (termination == DIG_TERM::TERM_50OHM)? (14.0 + 1.5) : (15.3 + 1.5);
        limitz.bbPathGainLlim = (termination == DIG_TERM::TERM_50OHM)? (14.0 - 1.5) : (15.3 - 1.5);
    
        return(limitz);
    }
    if(path == PATH_4)
    {
        limitz.bbOffsetGainHlim = 3.5+1.0;
        limitz.bbOffsetGainLlim = 3.5-1.0;
        limitz.bbOffsetOffsetHlim =  0.03;
        limitz.bbOffsetOffsetLlim = -0.03;
        limitz.bbOffsetCheckHlim = 1mV;
        limitz.bbOffsetCheckLlim = -1mV;
        limitz.bbPathGainHlim = (termination == DIG_TERM::TERM_50OHM)? (3.5 + 0.5) : (3.8 + 0.5);
        limitz.bbPathGainLlim = (termination == DIG_TERM::TERM_50OHM)? (3.5 - 0.5) : (3.8 - 0.5);
        return(limitz);
    }
    
    limitz.bbOffsetGainHlim = 0.65+0.1;
    limitz.bbOffsetGainLlim = 0.65-0.1;
    limitz.bbOffsetOffsetHlim =  0.1;
    limitz.bbOffsetOffsetLlim = -0.1;
    limitz.bbOffsetCheckHlim = 1mV;
    limitz.bbOffsetCheckLlim = -1mV;
    limitz.bbPathGainHlim = (termination == DIG_TERM::TERM_50OHM)? (1.4 + 0.1) : (1.46 + 0.1);
    limitz.bbPathGainLlim = (termination == DIG_TERM::TERM_50OHM)? (1.4 - 0.1) : (1.46 - 0.1);


    return(limitz);
}
 RFNHDigBBGainS PathToGain(const DIG_CAL_PATH &path)
 {  
    if(path == PATH_16)
        return(NH_BB_GAIN_16);
    if(path == PATH_4)
        return(NH_BB_GAIN_4);
       
    return(NH_BB_GAIN_1P55);
 }
 StringS PathToString(const DIG_CAL_PATH &path)
 {
    if(path == PATH_16)
        return("x16 ");
    if(path == PATH_4)
        return("x4 ");
    return("x1.55 ");
 
 }
 RFNHDigBBImpedanceS TermToImpedance(const DIG_TERM &termination)
 {
    if(termination == TERM_HIZ)
        return(NH_BB_HIZ);
        
    return(NH_BB_LOZ);
 
 
}
StringS TermToString(const DIG_TERM &termination)
{
    if(termination == TERM_HIZ)
        return("HI-Z ");
    return("50 Ohm ");

}
FloatS MeasureDcWithDig(const unsigned &nonZeroBasedChannel)
{
    FloatS      Fs          = 102.4MHz;
    UnsignedS   numPoints   = 1024*64;
		FloatS      ResBW       = Fs/numPoints;
  
    FloatS1D dataArray(numPoints);
    double *dataStart, *dataEnd;
    dataArray.GetPointers(dataStart, dataEnd);
    RFDIAG.SetNighthawkDigSampleRate(RF_BRICK_1, Fs);
    RFDIAG.StartNighthawkDig(RF_BRICK_1,0, (unsigned)numPoints, 1);
    TIME.Wait(1/ResBW);
    TIME.Wait(1/ResBW);
    RFDIAG.ReadNighthawkWaveform(nonZeroBasedChannel,0, dataStart, numPoints, 1);

    return(MATH.Average(dataArray));
}

////////////////////////////////////////////////////////////////////////////////////
// Functions to handle the cable loss for the interconnect cable from
// the nighthawk to the loadboard

float diamondX_cable_loss_start_freq = 10e6;
float diamondX_cable_loss_step_freq = 4.99375e6;
float diamondX_cable_loss[1601] = {
-0.130081591,
-0.139195906,
-0.145679899,
-0.164119634,
-0.1541367,
-0.164097188,
-0.171239591,
-0.196933384,
-0.192745761,
-0.191938877,
-0.190632889,
-0.200175811,
-0.214292762,
-0.207032749,
-0.221302876,
-0.216557176,
-0.227159891,
-0.217655796,
-0.22986781,
-0.227669699,
-0.221572648,
-0.251758092,
-0.250099787,
-0.25012963,
-0.273116768,
-0.280898259,
-0.264788028,
-0.262221611,
-0.271807272,
-0.290806689,
-0.277572072,
-0.294848983,
-0.276376955,
-0.284803105,
-0.293661157,
-0.293536241,
-0.301809906,
-0.309492812,
-0.310744019,
-0.303518768,
-0.314560302,
-0.315671464,
-0.329083036,
-0.321055189,
-0.325486957,
-0.323526269,
-0.324956723,
-0.309199755,
-0.336619085,
-0.339962307,
-0.338967556,
-0.344764507,
-0.348301616,
-0.355684915,
-0.362255111,
-0.355814482,
-0.363204828,
-0.372984828,
-0.362347007,
-0.363171853,
-0.374970111,
-0.381323887,
-0.380064567,
-0.385723867,
-0.387118519,
-0.391511463,
-0.401674918,
-0.398504463,
-0.397545146,
-0.383946446,
-0.393259313,
-0.396511078,
-0.405099017,
-0.41398623,
-0.412398972,
-0.425783817,
-0.415650758,
-0.412931478,
-0.422857436,
-0.423563295,
-0.433634614,
-0.426078695,
-0.42948768,
-0.430085568,
-0.432186919,
-0.437327205,
-0.437878052,
-0.44828747,
-0.454018517,
-0.446111061,
-0.447716889,
-0.455310442,
-0.449531263,
-0.449135219,
-0.462913532,
-0.463660947,
-0.456477965,
-0.468090124,
-0.468673767,
-0.466115354,
-0.467080326,
-0.481586375,
-0.476841528,
-0.481279828,
-0.476726006,
-0.479537803,
-0.484881115,
-0.4930828,
-0.481934834,
-0.488094684,
-0.495300167,
-0.498494365,
-0.492590966,
-0.496678258,
-0.502002178,
-0.509916213,
-0.509404588,
-0.509439137,
-0.513712632,
-0.515380563,
-0.511752476,
-0.520959618,
-0.515671939,
-0.526714641,
-0.535650973,
-0.535004838,
-0.534613959,
-0.542093669,
-0.543193663,
-0.537292998,
-0.537087238,
-0.541890711,
-0.552439264,
-0.546806885,
-0.544199792,
-0.541541154,
-0.543514122,
-0.547676235,
-0.560110141,
-0.554842738,
-0.555523595,
-0.55563989,
-0.546631121,
-0.55705116,
-0.56557694,
-0.569439986,
-0.56724555,
-0.566208703,
-0.564402159,
-0.568292459,
-0.57476076,
-0.585221078,
-0.571169595,
-0.5845725,
-0.585130138,
-0.578926814,
-0.584943358,
-0.579179457,
-0.593105071,
-0.589137021,
-0.598603039,
-0.598922056,
-0.588757893,
-0.5929675,
-0.603282347,
-0.601114714,
-0.605688909,
-0.610218481,
-0.602766006,
-0.601859931,
-0.605646608,
-0.604577404,
-0.603695851,
-0.619992191,
-0.631813469,
-0.635651626,
-0.641182889,
-0.639528285,
-0.635988098,
-0.638807198,
-0.620101944,
-0.614104736,
-0.61779522,
-0.622990772,
-0.632166617,
-0.628552521,
-0.631786957,
-0.641406714,
-0.646479916,
-0.638700057,
-0.62941524,
-0.634777689,
-0.63312846,
-0.647216366,
-0.646100424,
-0.647595716,
-0.646300666,
-0.639217238,
-0.652208325,
-0.651376722,
-0.661818942,
-0.673941198,
-0.667351879,
-0.683357065,
-0.667465866,
-0.669047745,
-0.657020745,
-0.658449032,
-0.657821764,
-0.667503466,
-0.661951295,
-0.666685507,
-0.680010893,
-0.674867619,
-0.684194067,
-0.685369444,
-0.691153205,
-0.707915933,
-0.713286056,
-0.704336569,
-0.704495846,
-0.684672988,
-0.684672827,
-0.682928131,
-0.679351603,
-0.69464956,
-0.710203045,
-0.717586885,
-0.726233755,
-0.71635798,
-0.716578671,
-0.710911929,
-0.69812374,
-0.692341768,
-0.697900827,
-0.698236757,
-0.700007685,
-0.706247569,
-0.70704094,
-0.709867239,
-0.714478485,
-0.713901287,
-0.722839619,
-0.718191506,
-0.723300891,
-0.723724751,
-0.725632728,
-0.731542434,
-0.73543401,
-0.733187937,
-0.731193711,
-0.735497997,
-0.740456239,
-0.735208309,
-0.739696708,
-0.73112872,
-0.731893385,
-0.733606144,
-0.74042292,
-0.731618975,
-0.742944064,
-0.741745938,
-0.739732667,
-0.748014492,
-0.751458957,
-0.753341277,
-0.765046162,
-0.768532906,
-0.777026818,
-0.779083225,
-0.77665296,
-0.767750319,
-0.7662602,
-0.753027106,
-0.744035888,
-0.747494194,
-0.751718977,
-0.763395518,
-0.769322656,
-0.768202893,
-0.778624125,
-0.777161919,
-0.783945092,
-0.786810921,
-0.778394503,
-0.777106864,
-0.775139703,
-0.777984165,
-0.791343281,
-0.786545059,
-0.786251004,
-0.79013685,
-0.786953402,
-0.785634361,
-0.780282268,
-0.783793695,
-0.793895172,
-0.795077006,
-0.794179405,
-0.8047087,
-0.801761645,
-0.797129611,
-0.797267792,
-0.790329317,
-0.789755003,
-0.799082488,
-0.804823702,
-0.810442806,
-0.813491802,
-0.811673083,
-0.814658609,
-0.810529004,
-0.811988482,
-0.821673707,
-0.827389428,
-0.829106035,
-0.825914482,
-0.821690619,
-0.814540192,
-0.813284936,
-0.817716619,
-0.82379284,
-0.828545162,
-0.833359462,
-0.830081655,
-0.834653921,
-0.833479379,
-0.835295829,
-0.828462259,
-0.828401536,
-0.833078534,
-0.837011041,
-0.8456685,
-0.843839091,
-0.840095827,
-0.845809998,
-0.852783802,
-0.851925919,
-0.860741463,
-0.866910122,
-0.852932881,
-0.851048494,
-0.838857856,
-0.839267779,
-0.826888107,
-0.832776495,
-0.843945686,
-0.856018581,
-0.865082933,
-0.879262878,
-0.876520079,
-0.873919223,
-0.879264207,
-0.864174869,
-0.872194493,
-0.867412071,
-0.869313215,
-0.870234637,
-0.873930048,
-0.873350249,
-0.875560372,
-0.877481709,
-0.890403603,
-0.886968953,
-0.891528783,
-0.885804275,
-0.873146823,
-0.872705446,
-0.866574713,
-0.865857472,
-0.875796971,
-0.888240378,
-0.896998004,
-0.905370684,
-0.903285847,
-0.898300693,
-0.900178595,
-0.896530983,
-0.894093112,
-0.907998864,
-0.900296548,
-0.898007219,
-0.89694228,
-0.887966213,
-0.894355059,
-0.888601639,
-0.898334417,
-0.915112283,
-0.924907243,
-0.928553983,
-0.927143231,
-0.916768144,
-0.908038218,
-0.893683438,
-0.896746813,
-0.90716083,
-0.914287248,
-0.916305705,
-0.934767637,
-0.93845732,
-0.942758972,
-0.940711305,
-0.927590987,
-0.933199744,
-0.936354843,
-0.932807716,
-0.936358496,
-0.938070135,
-0.931610754,
-0.932555452,
-0.934951874,
-0.944684172,
-0.949516305,
-0.937315797,
-0.942686001,
-0.932392601,
-0.929965954,
-0.928106947,
-0.932026884,
-0.931126349,
-0.942802622,
-0.955635199,
-0.949301908,
-0.961074371,
-0.959884577,
-0.95592241,
-0.95842459,
-0.958259189,
-0.964564689,
-0.959226902,
-0.956738279,
-0.952474528,
-0.945406907,
-0.955493905,
-0.949909368,
-0.961305777,
-0.969999614,
-0.981639963,
-0.975332955,
-0.987610086,
-0.9741858,
-0.978648471,
-0.965924096,
-0.969977286,
-0.978914746,
-0.986946332,
-0.991749478,
-0.997871845,
-1.001549733,
-0.994545366,
-0.989519355,
-0.995177859,
-0.996531293,
-0.994013404,
-0.995106536,
-0.984292118,
-0.991826691,
-0.986167472,
-0.995258368,
-0.989456866,
-1.002180831,
-0.993945935,
-0.988723618,
-0.996022362,
-0.995622847,
-0.997803042,
-0.997306694,
-1.002618792,
-1.008372714,
-1.013667193,
-1.013844601,
-1.013541082,
-1.001035915,
-1.013953532,
-1.013638787,
-1.016358724,
-1.032418747,
-1.034713577,
-1.022119863,
-1.02053531,
-1.00413221,
-0.989723825,
-0.992896017,
-0.999517907,
-1.014620527,
-1.027474902,
-1.0417381,
-1.050427561,
-1.064146745,
-1.053935031,
-1.049775276,
-1.037395688,
-1.031457502,
-1.033034578,
-1.038757979,
-1.041968472,
-1.05077879,
-1.05405445,
-1.054327565,
-1.051882013,
-1.044082837,
-1.048222528,
-1.039695569,
-1.046737888,
-1.039857782,
-1.033126859,
-1.048796423,
-1.047106445,
-1.04885265,
-1.04968214,
-1.050574801,
-1.055304266,
-1.052360764,
-1.055157441,
-1.051260467,
-1.057867028,
-1.060882813,
-1.062689292,
-1.0646529,
-1.054324858,
-1.056461968,
-1.063011098,
-1.073075732,
-1.070199556,
-1.074129459,
-1.07628678,
-1.068855357,
-1.071624077,
-1.070770349,
-1.064967583,
-1.062750504,
-1.074363778,
-1.077055888,
-1.08439252,
-1.088430819,
-1.10057998,
-1.098674035,
-1.094838101,
-1.099637947,
-1.09064899,
-1.093020133,
-1.091875303,
-1.094284732,
-1.095313112,
-1.098844374,
-1.102680071,
-1.09578704,
-1.088072911,
-1.099952529,
-1.091730873,
-1.088814105,
-1.106185175,
-1.106176505,
-1.107262547,
-1.106217109,
-1.107829425,
-1.110146367,
-1.098665662,
-1.111318226,
-1.103453752,
-1.088945898,
-1.095980133,
-1.10626365,
-1.114747864,
-1.11746103,
-1.115662082,
-1.119181291,
-1.117487682,
-1.121199886,
-1.100238108,
-1.107780535,
-1.12183981,
-1.11866377,
-1.124036238,
-1.127780234,
-1.129907602,
-1.134792806,
-1.135702419,
-1.124657422,
-1.121921335,
-1.128758687,
-1.126313017,
-1.140442086,
-1.148716903,
-1.158644388,
-1.157691745,
-1.142752459,
-1.138643938,
-1.131726884,
-1.128851838,
-1.130143357,
-1.132167989,
-1.144940881,
-1.154569127,
-1.160019412,
-1.159998062,
-1.160611091,
-1.148840729,
-1.14100933,
-1.13425169,
-1.148243792,
-1.146394739,
-1.159319152,
-1.170062322,
-1.170778118,
-1.165176737,
-1.153942756,
-1.142578672,
-1.128823475,
-1.137255777,
-1.136160184,
-1.152451025,
-1.164620735,
-1.168055795,
-1.173923939,
-1.173439352,
-1.166987482,
-1.159826909,
-1.154797085,
-1.15381276,
-1.160521148,
-1.172093451,
-1.18151577,
-1.182885795,
-1.186217088,
-1.185235909,
-1.186056706,
-1.181099927,
-1.17886898,
-1.170364691,
-1.169586299,
-1.181565569,
-1.178968965,
-1.183945974,
-1.188268369,
-1.189519756,
-1.188172287,
-1.173305373,
-1.166514118,
-1.170271721,
-1.186308391,
-1.197141644,
-1.210632798,
-1.228721504,
-1.22569739,
-1.222101323,
-1.206298955,
-1.190187586,
-1.169222735,
-1.158022412,
-1.165381462,
-1.178306162,
-1.194677514,
-1.204701237,
-1.209362006,
-1.22125401,
-1.213445295,
-1.210043044,
-1.198559863,
-1.20281396,
-1.207899807,
-1.208041323,
-1.208667293,
-1.211145445,
-1.218585447,
-1.218930223,
-1.219729139,
-1.217785201,
-1.218036123,
-1.218797604,
-1.222143794,
-1.219310176,
-1.223992772,
-1.224606565,
-1.218595658,
-1.228674887,
-1.226690127,
-1.226925434,
-1.229739757,
-1.22678387,
-1.237366466,
-1.235410483,
-1.227051166,
-1.233287401,
-1.23635003,
-1.236268577,
-1.230349614,
-1.242421623,
-1.238118893,
-1.24718999,
-1.252518791,
-1.256150386,
-1.256439743,
-1.254025217,
-1.240873094,
-1.22205853,
-1.222610784,
-1.224009794,
-1.227043293,
-1.233907905,
-1.239561491,
-1.246344986,
-1.269210602,
-1.258630256,
-1.253435587,
-1.261112385,
-1.267751098,
-1.258956039,
-1.257594536,
-1.253485822,
-1.259175389,
-1.25423791,
-1.25760257,
-1.270316645,
-1.259366958,
-1.25039131,
-1.26317664,
-1.256841173,
-1.25715086,
-1.261830261,
-1.26561236,
-1.266740799,
-1.267535523,
-1.25826331,
-1.269565529,
-1.263211764,
-1.266614146,
-1.271360781,
-1.295158843,
-1.301147837,
-1.299263211,
-1.306615689,
-1.292786132,
-1.272457818,
-1.253949214,
-1.245279449,
-1.243333412,
-1.256104038,
-1.272322885,
-1.283211444,
-1.296687581,
-1.293982581,
-1.293952924,
-1.285133907,
-1.276557325,
-1.275234607,
-1.275615842,
-1.278775226,
-1.281584725,
-1.288194469,
-1.281768341,
-1.3038814,
-1.299256072,
-1.297222506,
-1.298819518,
-1.292429316,
-1.298320409,
-1.29891453,
-1.299414898,
-1.298069531,
-1.302703656,
-1.305662009,
-1.306478956,
-1.308998894,
-1.298556877,
-1.293549705,
-1.29846661,
-1.308324872,
-1.319864702,
-1.326251614,
-1.334308261,
-1.331984718,
-1.315183489,
-1.30600685,
-1.295276097,
-1.286601018,
-1.295279817,
-1.311612609,
-1.342932027,
-1.346640657,
-1.358569212,
-1.342329743,
-1.331318419,
-1.309169838,
-1.29021562,
-1.282868836,
-1.291135853,
-1.302596373,
-1.310786783,
-1.324575826,
-1.335615489,
-1.341880434,
-1.334855758,
-1.332548029,
-1.337137889,
-1.33874504,
-1.344024273,
-1.3447223,
-1.34469884,
-1.338884412,
-1.337551996,
-1.34977696,
-1.346248814,
-1.345448986,
-1.334513115,
-1.32922147,
-1.320682796,
-1.320040494,
-1.32370578,
-1.338593264,
-1.348470311,
-1.359337856,
-1.366472946,
-1.359995544,
-1.36250567,
-1.350172345,
-1.355905938,
-1.353594277,
-1.371300798,
-1.376155834,
-1.378488521,
-1.373183514,
-1.36625872,
-1.346017759,
-1.341488057,
-1.340038622,
-1.351413107,
-1.362366798,
-1.364424053,
-1.364540023,
-1.37085775,
-1.347722929,
-1.340102593,
-1.336703223,
-1.341770208,
-1.346721648,
-1.357941358,
-1.373872592,
-1.396871829,
-1.396002926,
-1.39705434,
-1.392164999,
-1.391447508,
-1.393456032,
-1.393302547,
-1.381886976,
-1.381716716,
-1.383187643,
-1.378714567,
-1.389708229,
-1.378535467,
-1.369615879,
-1.363419575,
-1.360823879,
-1.348285591,
-1.361117915,
-1.368844322,
-1.394208472,
-1.42787649,
-1.440614224,
-1.445992146,
-1.435257903,
-1.428486889,
-1.402591993,
-1.388869539,
-1.386176829,
-1.38888527,
-1.392658233,
-1.413159325,
-1.411219718,
-1.415689365,
-1.396130419,
-1.382647445,
-1.37491609,
-1.378128557,
-1.386473159,
-1.380292693,
-1.390919313,
-1.393276734,
-1.411653782,
-1.416841396,
-1.423902471,
-1.425593501,
-1.419424636,
-1.432811636,
-1.435194665,
-1.431962109,
-1.433682813,
-1.425247203,
-1.427513735,
-1.420503076,
-1.418435465,
-1.41889403,
-1.409807074,
-1.41132026,
-1.414488947,
-1.422303369,
-1.431666932,
-1.428410633,
-1.434107426,
-1.42175561,
-1.424016075,
-1.416427126,
-1.416663893,
-1.432795256,
-1.44259003,
-1.462551719,
-1.486660572,
-1.493608127,
-1.489077976,
-1.467848479,
-1.451318502,
-1.43657825,
-1.427647902,
-1.421213693,
-1.439774278,
-1.437658437,
-1.438100287,
-1.433479411,
-1.426670145,
-1.422340999,
-1.423883758,
-1.424498526,
-1.438718593,
-1.445957767,
-1.449629734,
-1.448333348,
-1.449132724,
-1.453671328,
-1.456312582,
-1.460783271,
-1.470922313,
-1.475932123,
-1.475571371,
-1.468176435,
-1.467431225,
-1.456512286,
-1.453722101,
-1.450581723,
-1.451898093,
-1.452294822,
-1.445346048,
-1.429527206,
-1.4177042,
-1.429334445,
-1.448189359,
-1.459141008,
-1.501593311,
-1.517006661,
-1.531916579,
-1.537392601,
-1.525077012,
-1.5057752,
-1.489407899,
-1.473668203,
-1.46782484,
-1.469428952,
-1.475597956,
-1.480505382,
-1.480330638,
-1.470609917,
-1.477832391,
-1.471209243,
-1.467883334,
-1.465177769,
-1.467219146,
-1.466201425,
-1.464059164,
-1.467304342,
-1.479057618,
-1.4912485,
-1.511427929,
-1.513783106,
-1.517855651,
-1.511354733,
-1.492483519,
-1.48400122,
-1.47536242,
-1.474755819,
-1.485768518,
-1.489088909,
-1.502352726,
-1.505452336,
-1.500932979,
-1.503048613,
-1.505889772,
-1.512955296,
-1.518614969,
-1.507659247,
-1.510918551,
-1.501436679,
-1.490921164,
-1.478777637,
-1.485053936,
-1.503737096,
-1.522665967,
-1.553108639,
-1.569641367,
-1.579780097,
-1.577542158,
-1.55661678,
-1.529669127,
-1.509162869,
-1.504723178,
-1.50382971,
-1.50204804,
-1.506784271,
-1.507254769,
-1.511550575,
-1.50911863,
-1.507015955,
-1.503738364,
-1.508186479,
-1.512384225,
-1.516272532,
-1.521683825,
-1.523293509,
-1.537040756,
-1.537877145,
-1.546558373,
-1.542852244,
-1.547116453,
-1.544295016,
-1.543709002,
-1.529509153,
-1.515805946,
-1.509430563,
-1.512115834,
-1.51356826,
-1.51460518,
-1.520892295,
-1.523827406,
-1.527661326,
-1.534113932,
-1.535070563,
-1.54646008,
-1.550972053,
-1.551210634,
-1.564156826,
-1.56235133,
-1.564812651,
-1.562095587,
-1.558444537,
-1.561506642,
-1.562342859,
-1.567088696,
-1.559124081,
-1.559382245,
-1.553531603,
-1.549310953,
-1.546691937,
-1.545790083,
-1.546810119,
-1.539978073,
-1.535174059,
-1.539442816,
-1.542879882,
-1.54374188,
-1.546631662,
-1.550103305,
-1.55825525,
-1.559614009,
-1.563962707,
-1.566881229,
-1.566463917,
-1.561086546,
-1.556728569,
-1.547990735,
-1.55833069,
-1.564034229,
-1.561216668,
-1.557925199,
-1.567044698,
-1.56039353,
-1.559684464,
-1.553303364,
-1.55337881,
-1.553758683,
-1.55400306,
-1.559143923,
-1.564997575,
-1.567168571,
-1.569644862,
-1.5777767,
-1.576613583,
-1.583764459,
-1.584881186,
-1.586870265,
-1.583762643,
-1.590854161,
-1.587783994,
-1.585417326,
-1.585887019,
-1.58505294,
-1.587471142,
-1.577696153,
-1.578563012,
-1.576544242,
-1.575183046,
-1.57031463,
-1.573196434,
-1.569966535,
-1.575093053,
-1.572008955,
-1.577251557,
-1.580545519,
-1.588334522,
-1.587627341,
-1.59321309,
-1.600073411,
-1.602607925,
-1.601896525,
-1.594456616,
-1.592358355,
-1.591796737,
-1.587467968,
-1.584939922,
-1.589240274,
-1.591733564,
-1.594685853,
-1.592794477,
-1.593475572,
-1.584523596,
-1.589076509,
-1.582315476,
-1.593468905,
-1.594627342,
-1.59350709,
-1.605865818,
-1.605987332,
-1.607996489,
-1.60103325,
-1.601752313,
-1.603538579,
-1.596858698,
-1.603190016,
-1.599293707,
-1.601057819,
-1.599391817,
-1.606726482,
-1.592838925,
-1.604031756,
-1.591934361,
-1.597531931,
-1.589046664,
-1.602339142,
-1.60261226,
-1.609208094,
-1.611665192,
-1.602380645,
-1.605486405,
-1.607316964,
-1.618320045,
-1.619346698,
-1.624494327,
-1.628157037,
-1.629114104,
-1.625072407,
-1.619074785,
-1.620412205,
-1.619468791,
-1.614122431,
-1.614845739,
-1.620581307,
-1.623138874,
-1.621435837,
-1.627977508,
-1.621231559,
-1.622742344,
-1.617518614,
-1.605512284,
-1.603823874,
-1.608135128,
-1.613413189,
-1.632277868,
-1.631874521,
-1.629136602,
-1.636956544,
-1.639752301,
-1.625841609,
-1.609950832,
-1.619741766,
-1.606785672,
-1.605595367,
-1.60633439,
-1.633892611,
-1.636841554,
-1.637502066,
-1.639442959,
-1.642323257,
-1.63213405,
-1.619404006,
-1.626909219,
-1.615463715,
-1.631107823,
-1.656636727,
-1.653840909,
-1.668153895,
-1.653327125,
-1.654311252,
-1.64809675,
-1.636384309,
-1.640899696,
-1.648322709,
-1.654744969,
-1.657824859,
-1.673238608,
-1.671921872,
-1.658688324,
-1.647406182,
-1.6445811,
-1.623055403,
-1.629425454,
-1.62706034,
-1.63055634,
-1.629688741,
-1.633804689,
-1.651006182,
-1.654899615,
-1.632589644,
-1.635727684,
-1.63406217,
-1.634834111,
-1.637113157,
-1.632791808,
-1.655762448,
-1.646613981,
-1.653139285,
-1.645232543,
-1.655889973,
-1.656753168,
-1.650143734,
-1.634721544,
-1.638204383,
-1.643929387,
-1.650855809,
-1.654154094,
-1.675444176,
-1.68101984,
-1.680966918,
-1.682922083,
-1.665668406,
-1.67085117,
-1.686821013,
-1.693531416,
-1.693396118,
-1.692229713,
-1.70158204,
-1.697047061,
-1.694375376,
-1.690372858,
-1.685053764,
-1.677001271,
-1.669123151,
-1.675121606,
-1.674817856,
-1.673519821,
-1.654594695,
-1.650052748,
-1.657450708,
-1.668552297,
-1.672835777,
-1.675159352,
-1.689171249,
-1.683011542,
-1.676864035,
-1.675555178,
-1.666087539,
-1.666152628,
-1.675454208,
-1.6635105,
-1.687444587,
-1.676445121,
-1.684782759,
-1.68681858,
-1.692213362,
-1.694183078,
-1.688236655,
-1.68785757,
-1.697743348,
-1.69563472,
-1.692165274,
-1.69100465,
-1.717038353,
-1.69852163,
-1.709612887,
-1.721007083,
-1.726858587,
-1.722955557,
-1.719421784,
-1.72817896,
-1.742307322,
-1.749659431,
-1.742215276,
-1.73630333,
-1.717198255,
-1.690485068,
-1.676765885,
-1.663201959,
-1.675350994,
-1.690595853,
-1.710800268,
-1.723699955,
-1.743954391,
-1.719938898,
-1.698160729,
-1.654653123,
-1.649906373,
-1.641091796,
-1.652518131,
-1.691432881,
-1.715069643,
-1.729128611,
-1.728610762,
-1.734472097,
-1.718949506,
-1.716908528,
-1.707938526,
-1.71035463,
-1.709359199,
-1.709630059,
-1.715734126,
-1.708520532,
-1.708111803,
-1.704950101,
-1.7324515,
-1.744768841,
-1.743964984,
-1.750707267,
-1.739443492,
-1.743706262,
-1.742220764,
-1.757417221,
-1.777392518,
-1.778045116,
-1.780690242,
-1.76526793,
-1.731963749,
-1.716549885,
-1.681245974,
-1.691136407,
-1.728383026,
-1.770199845,
-1.79587518,
-1.792848831,
-1.743984896,
-1.697279256,
-1.644108291,
-1.608525351,
-1.613598392,
-1.659092725,
-1.704303875,
-1.764814146,
-1.795115781,
-1.811760264,
-1.77779557,
-1.746923637,
-1.707517549,
-1.698541213,
-1.710514528,
-1.726478857,
-1.734761148,
-1.752859283,
-1.767837085,
-1.749248022,
-1.74950077,
-1.740505737,
-1.738495934,
-1.751257159,
-1.755381655,
-1.75833862,
-1.746779154,
-1.759744153,
-1.748839055,
-1.740115514,
-1.758871507,
-1.780719528,
-1.774286712,
-1.768532029,
-1.791930103,
-1.79530003,
-1.812299493,
-1.802153508,
-1.79292428,
-1.766361131,
-1.724281982,
-1.679003865,
-1.635739431,
-1.632128013,
-1.676254455,
-1.721395026,
-1.765833609,
-1.810266286,
-1.818280392,
-1.80400907,
-1.753365212,
-1.687593312,
-1.646212413,
-1.626147996,
-1.667985246,
-1.69812654,
-1.740956243,
-1.768001701,
-1.804844857,
-1.802793375,
-1.796431779,
-1.798077316,
-1.79183912,
-1.792211076,
-1.785168876,
-1.790473315,
-1.781889652,
-1.768295723,
-1.772995286,
-1.762399229,
-1.767103066,
-1.769153995,
-1.784070361,
-1.796602302,
-1.78858748,
-1.777549287,
-1.778080844,
-1.767175779,
-1.779635474,
-1.785347996,
-1.777318572,
-1.778686213,
-1.786054922,
-1.779127826,
-1.766646224,
-1.767450833,
-1.737055257,
-1.715086999,
-1.662083708,
-1.665597773,
-1.658628969,
-1.683451566,
-1.731422811,
-1.758782065,
-1.805737635,
-1.79417489,
-1.755657853,
-1.731922987,
-1.679906083,
-1.659245167,
-1.645608431,
-1.701535474,
-1.740042051,
-1.801650742,
-1.825731034,
-1.858330177,
-1.849312595,
-1.842434144,
-1.84636065,
-1.831902037,
-1.829532377,
-1.81063819,
-1.80212319,
-1.799493385,
-1.767090686,
-1.735983987,
-1.72862926,
-1.75387428,
-1.779752988,
-1.803179696,
-1.802136342,
-1.821780762,
-1.812976541,
-1.799407733,
-1.808919879,
-1.809033315,
-1.823425484,
-1.802132419,
-1.764684527,
-1.738199426,
-1.694923606,
-1.646742561,
-1.631097662,
-1.672020213,
-1.736686154,
-1.767244847,
-1.795947335,
-1.807829569,
-1.775472476,
-1.694587094,
-1.675082572,
-1.664435684,
-1.693792705,
-1.734669812,
-1.767484919,
-1.790810362,
-1.807450426,
-1.79516937,
-1.78444703,
-1.76397492,
-1.790911791,
-1.838660941,
-1.82997227,
-1.873368835,
-1.872633581,
-1.880427088,
-1.867904813,
-1.839870578,
-1.845671222,
-1.855440161,
-1.862255114,
-1.853639014,
-1.833965341,
-1.807403929,
-1.770149196,
-1.752231217,
-1.770110998,
-1.758577458,
-1.767954716,
-1.774631747,
-1.780601506,
-1.812727568,
-1.832034347,
-1.851741709,
-1.859147341,
-1.862961554,
-1.829475603,
-1.724498069,
-1.660406983,
-1.568017065,
-1.543017819,
-1.578368253,
-1.653754645,
-1.765561881,
-1.878929337,
-1.94530498,
-1.947706423,
-1.888821593,
-1.807885316,
-1.725536306,
-1.688033472,
-1.68102024,
-1.727467076,
-1.796600883,
-1.865110023,
-1.906662125,
-1.932452407,
-1.948257474,
-1.93993772,
-1.91438082,
-1.92263694,
-1.90903919,
-1.906501638,
-1.884615497,
-1.86128317,
-1.850939881,
-1.85508637,
-1.849606255,
-1.835993418,
-1.859815166,
-1.864635378,
-1.870961648,
-1.840082869,
-1.825951485,
-1.797215589,
-1.795553151,
-1.805439657,
-1.808203974,
-1.803102451,
-1.80050171,
-1.79421788,
-1.789246261,
-1.77536707,
-1.775952994,
-1.764660827,
-1.751289719,
-1.762432072,
-1.758531692,
-1.781297001,
-1.824885196,
-1.872057469,
-1.904219558,
-1.919584369,
-1.892900974,
-1.859130162,
-1.817241078,
-1.769729566,
-1.745810518,
-1.790744509,
-1.853960525,
-1.941307901,
-2.003603465,
-2.070325049,
-2.090195664,
-2.065777207,
-2.041869619,
-2.010344932,
-1.978593819,
-1.944572225,
-1.949975849,
-1.929189787,
-1.920603678,
-1.895719612,
-1.849289254,
-1.875674541,
-1.861249414,
};

double GetDiamondXCableLoss(const double &frequency)
{
    double step = diamondX_cable_loss_step_freq;
    double start = diamondX_cable_loss_start_freq;
    
    if(frequency<start)
        return(diamondX_cable_loss[0]);
    
    int idxBefore = (int) floor((frequency-start)/step);
    int idxAfter =  (int) ceil((frequency-start)/step);    
    int elements =  sizeof(diamondX_cable_loss)/sizeof(diamondX_cable_loss[0]);

    if(idxBefore>=elements || idxAfter >=elements)
        return(diamondX_cable_loss[elements-1]);
    
    if(idxBefore==idxAfter)
        return(diamondX_cable_loss[idxAfter]);

    double s = (diamondX_cable_loss[idxAfter]-diamondX_cable_loss[idxBefore])/(((double)idxAfter*step + start)-((double)idxBefore*step + start));
    return(((frequency-((double)idxBefore*step + start))*s)+diamondX_cable_loss[idxBefore]);
}

// ReadCableS2PFile attempts to load all .s2p files for the RF cables from the /opt/ltx_nic/calfiles/Nighthawk_Cables/RF_CABLES/ directory
// and all all .s2p files for the LJC cables from the /opt/ltx_nic/calfiles/Nighthawk_Cables/LJC_CABLES/ directory
// cable s2p files are expected to be named rf_1.s2p, rf_2.s2p, ...
void ReadCableS2PFiles()
{
	if (NULL != rfCableCalObj)
	{
		//printf("Reading rfCableCal files\n");
		rfCableCalObj->Load("/opt/ltx_nic/calfiles/Nighthawk_Cables/RF_CABLES/");
	}

	if(NULL != ljcCableCalObj)
	{
		//printf("Reading ljcCableCal files\n");
		ljcCableCalObj->Load("/opt/ltx_nic/calfiles/Nighthawk_Cables/LJC_CABLES/");
	}
}

double GetCableS2PFactor(RFUserCal* cableCalObj, bool real, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, bool interpolate = true )
{
	// The RFUserCal class does not provide interpolation for the requested frequency.
	// If the requested frequency does not exactly match a freqency in the RFUserCal object
	// it will throw errors and, then return 0. We want to avoid the errors being thown.

	if (NULL == cableCalObj)
	{
		return 0;
	}

	// Request a list of frequencies from the RFUserCal Object

	FloatS1D frequencyList = cableCalObj->GetFrequencyList(SITE_1, pin_index);
	int freqListSize = frequencyList.GetSize();
	//printf("GetCableS2PFactor: Pin_Index: %d, cal file number of freqs : %d \n", pin_index.GetScalarValue(), freqListSize);

	double s2p1, s2p2, freq1, freq2;
	double interpS2P = 0;

	// If the requested frequency is outside of the frequencies in the RFUserCal Obj then return 0
	if (test_freq < frequencyList[0] || test_freq > frequencyList[freqListSize-1])
	{
		//printf("GetCableS2PFactor: test freq is outside of freq list range. Returning 0\n");
		return 0;
	}

	// try to find the test_freq in the freq_list
	for (int freqIndex = 0; freqIndex < freqListSize; ++freqIndex)
	{
		if (test_freq == frequencyList[freqIndex])
		{
			//We have an exact match. Return the s2p value
			//printf("GetCableS2PFactor found exact match for freq %0.2f\n", (double)test_freq);
			if (real)
			{
				return cableCalObj->GetReal(SITE_1, pin_index, test_freq, parameter);
			}
			else
			{
				return cableCalObj->GetImaginary(SITE_1, pin_index, test_freq, parameter);
			}
		}

		if (test_freq < frequencyList[freqIndex])
		{
			// We went beyond the freq we are looking for.
			// If we are not interpolating, then return 0
			if (!interpolate)
			{
				//printf("GetCableS2PFactor: no exact match found for freq %0.2f, and interpolation disabled. Returning 0\n", (double)test_freq);
				return 0;
			}
			else
			{
				//Get values for this freq and prior
				freq1 = frequencyList[freqIndex-1];
				freq2 = frequencyList[freqIndex];
				if (real)
				{
					s2p1 = cableCalObj->GetReal(SITE_1, pin_index, freq1, parameter);
					s2p2 = cableCalObj->GetReal(SITE_1, pin_index, freq2, parameter);
				}
				else
				{
					s2p1 = cableCalObj->GetImaginary(SITE_1, pin_index, freq1, parameter);
					s2p2 = cableCalObj->GetImaginary(SITE_1, pin_index, freq2, parameter);
				}
			}

			interpS2P = s2p1 + ((test_freq - freq1) * (s2p2 - s2p1)/(freq2 - freq1));

			//printf("GetCableS2PFactor: no exact match found for test_freq %0.2f. Interpolation enabled\n", (double)test_freq);
			//printf("GetCableS2PFactor: freq1: %0.2f, freq2: %0.2f, s2p1: %0.2f, s2p2: %0.2f; interp s2p; %0.2f\n", freq1, freq2, s2p1, s2p2, interpS2P);

			return interpS2P;
		}
	} // end for

	// We should never get here, but if we do, return 0
	printf("GetCableS2PFactor: Error: Unexpectedly cycled through all frequencies. Returning 0\n");

	return 0;
}

double GetCableLoss(const unsigned &port, const double &freq)
{
	double sparm; 
	FloatS fileS2PReal = 0.0;
	FloatS fileS2PImag = 0.0;
	double loss = 0.0;

	//printf("GetCableLoss: port = %d, freq = %0.2f\n", port, freq);

	// If the cable cal files haven't been loaded, then do that now
	if (false == rfCableS2ParamFilesLoaded)
	{
		if (NULL == rfCableCalObj)
		{
			//printf("Creating rfCableCalObj\n");
			rfCableCalObj = new RFUserCal("Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4");
		}
		if (NULL == ljcCableCalObj)
		{
			//printf("Creating ljcCableCalObj\n");
			ljcCableCalObj = new RFUserCal("Slot216_CLK_1");
		}

		ReadCableS2PFiles();
		rfCableS2ParamFilesLoaded = true;
	}

	// For the autocal interconnect cables, we only care about the S21 parameters
	// request the data from the cable cal objects
	if (port == 5 || port ==9)
	{
		//LJC port
		fileS2PReal = GetCableS2PFactor(ljcCableCalObj, true, port==5?0:1, freq, RF_S21 );
		fileS2PImag = GetCableS2PFactor(ljcCableCalObj, false, port==5?0:1, freq, RF_S21 );
	}
	else
	{
		// RF Port
		fileS2PReal = GetCableS2PFactor(rfCableCalObj, true, port<5?port-1:port-6, freq, RF_S21 );
		fileS2PImag = GetCableS2PFactor(rfCableCalObj, false, port<5?port-1:port-6, freq, RF_S21 );
	}

	if (0 == fileS2PReal) // a return value of 0 from the file indicates an error
	{
		// return nominal loss from driver
		printf("GetCableLoss for port: %d, freq: %0.2f. read invalid real s2P value of 0.0. Returning DMDx nominal cable loss of %0.2f\n", port, freq, GetDiamondXCableLoss(freq));
		return GetDiamondXCableLoss(freq);

	}
	else
	{
		double result = MATH.Log(FloatS(fileS2PReal*fileS2PReal + fileS2PImag*fileS2PImag + 1e-21)) * 10.0;
		//printf("GetCableLoss for port: %d, freq: %0.2f. Dmdx loss: %0.2f, S2P calculated loss %0.2f\n", port, freq, GetDiamondXCableLoss(freq), result);

	    return result;
	}
}

