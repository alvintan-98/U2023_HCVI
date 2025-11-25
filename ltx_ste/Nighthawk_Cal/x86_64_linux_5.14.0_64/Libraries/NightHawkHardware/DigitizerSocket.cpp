#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include "UnisonDiag.h"
#include "ModDemod.h"


void error(const char *msg)
{
    perror(msg);
    exit(0);
}
int VsaTalk()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;


    portno = 5025;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");
    server = gethostbyname("159.75.112.34");
    if (server == NULL) {
        fprintf(stderr,"ERROR, no such host\n");
        return(-1);
    }
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr,
          (char *)&serv_addr.sin_addr.s_addr,
          server->h_length);
    serv_addr.sin_port = htons(portno);
    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0)
        error("ERROR connecting");


    n = write(sockfd,"*IDN?",1);
    if (n < 0)
        error("ERROR writing to socket");
        
        TIME.Wait(500ms);

    char buffer[256];
    n=0;

    n = read(sockfd,buffer,255);    //HANG and wait to read back somethign to indicate the tester is done

    buffer[n] = '\0';

printf("%s\n", buffer);
    close(sockfd);
    return 0;
}

int StartRemoteDigitizer()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;


    portno = 65431;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");
    server = gethostbyname("qfvi-eng-1");
    if (server == NULL) {
        fprintf(stderr,"ERROR, no such host\n");
        return(-1);
    }
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr,
          (char *)&serv_addr.sin_addr.s_addr,
          server->h_length);
    serv_addr.sin_port = htons(portno);
    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0)
        error("ERROR connecting");


    n = write(sockfd,"1",1);
    if (n < 0)
        error("ERROR writing to socket");

    char buffer[256];
    n=0;

    n = read(sockfd,buffer,255);    //HANG and wait to read back somethign to indicate the tester is done

    close(sockfd);
    return 0;
}
 
void ComplexNhDigCap(const FloatS fs, const UnsignedS N, const FloatS dig_if, const FloatS carrier_freq, const UnsignedS utp_averages, FloatS1D &cplx_cap )
{
#define MIN_DIG_FREQ 50MHz
    FloatS ConverterRate;
    UnsignedS CapN;
// printf("Sample Rate = %f\n", fs.GetScalarValue());
    ConverterRate = fs;
    if (ConverterRate<MIN_DIG_FREQ)
    {
        FloatS Rat = MATH.Log(FloatS(MIN_DIG_FREQ)/fs)/MATH.Log(FloatS(2.0));
        ConverterRate = MATH.Pow(2, MATH.Round(Rat+0.5))*fs;
    }

    ConverterRate = fs;
//printf("ConverterReate = %f\n", ConverterRate.GetScalarValue());
    UnsignedS decimationRatio = UnsignedS((unsigned)(ConverterRate/fs));
    UnsignedS Ncapture = N*decimationRatio;

//printf("Ncapture = %u\n", Ncapture.GetScalarValue());


    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 1);
    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 2);
    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 3);
    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 4);


    RFDIAG.SetNighthawkDigPath( CONN_IF, 1);
    RFDIAG.SetNighthawkDigPath( CONN_IF, 2);
    RFDIAG.SetNighthawkDigPath( CONN_IF, 3);
    RFDIAG.SetNighthawkDigPath( CONN_IF, 4);
//

//      RFDIAG.SetNighthawkDigPath(CONN_BB_GAIN_1_55_LOZ, 1);
//      RFDIAG.SetNighthawkDigPath(CONN_BB_GAIN_1_55_LOZ, 2);
//      RFDIAG.SetNighthawkDigPath(CONN_BB_GAIN_1_55_LOZ, 3);
//      RFDIAG.SetNighthawkDigPath(CONN_BB_GAIN_1_55_LOZ, 4);
//
// DSP.SetSampleRate("CplxCap", ConverterRate);
    //DSP.Select("CplxCap", "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4");
    //  DSP.Prepare();

    /*check LB to IF digitizer path */
#if 0
    DSP.DefineWaveform("CplxCap", "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4");
    DSP.SetTimeout(200ms);
    DSP.SetPoints("CplxCap", Ncapture);
    DSP.SetSampleRate("CplxCap", ConverterRate);
    DSP.SetLoopCount("CplxCap", 1);
    DSP.Select("CplxCap", "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4");
    DSP.Prepare();




    DSP.SetTimeout(200ms);
    //DSP.Start("Slot216_DIG_1");
    TIME.Wait(20ms);
    DSP.Start("Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4");
    TIME.Wait(1000ms);

#ifdef TIMEDOOT
    BoolM1D timedoot = DSP.Wait("Slot216_DIG_1");
    timedoot.Print();
    if(timedoot.AnyEqual(true))
        printf("TIMEDOOT!\n");
    else
#endif

        FloatM1D DigData(Ncapture);
    FloatM1D DigSimData(Ncapture);

    DSP.ReadWaveform("CplxCap", "Slot216_DIG_1", DigData,DigSimData);
#endif

#if 1
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x104, 0x1);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x400, 0x0);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x404, N.GetScalarValue());
    // non UTP
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x408, 1);
    RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x104, 0x80);

    // UTP
//  RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x408, 8);
//  RFDIAG.WriteNighthawkRegister(RF_BRICK_1, 0x104, 0x200);


    FloatS timeout = 1s;
    FloatS timelapsed = 0;
    while(!(RFDIAG.ReadNighthawkRegister(RF_BRICK_1, 0x508)&0x10000)&&timelapsed<timeout)
    {

        TIME.Wait(100us);
        timelapsed+=100us;

    }

    if(timelapsed>=timeout)
    {
        printf("********ERROR: Read timed out!\n");

    }

#endif
    //   cplx_cap.Resize(Ncapture);
    // cplx_cap = DigData[SITE_1];






//printf("fgot down here\n");

}

void RealCapture(const FloatS fs, const UnsignedS N, const FloatS dig_if, const UnsignedS utp_averages, const FloatS filter, FloatS1D &cap)
{


#ifndef USING_REMOTE_DIG


    SetDigParameters( fs,   N,  dig_if,   0.0,  utp_averages,   filter);
    StartRemoteDigitizer();
    cap.Resize(N);
    while(!IO.Exist("../DATA/digdata.bin"))
    {

        TIME.Wait(100us);
    }
    VSA.GetFloatArray("../DATA/digdata.bin", BigEndianSingle,  cap);

    system("rm ../DATA/digdata.bin");

#else

    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 1);
    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 2);
    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 3);
    RFDIAG.SetNighthawkDigPath( CONN_OFFSET_INTERNAL_GND, 4);
    TIME.Wait(10ms);

    RFDIAG.SetNighthawkDigPath( CONN_IF, 1);
    RFDIAG.SetNighthawkDigPath( CONN_IF, 2);
    RFDIAG.SetNighthawkDigPath( CONN_IF, 3);
    RFDIAG.SetNighthawkDigPath( CONN_IF, 4);
    TIME.Wait(10ms);

    /*check LB to IF digitizer path */
    DSP.DefineWaveform("Check_LB", "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4");
    DSP.SetTimeout(200ms);
    DSP.SetPoints("Check_LB", NumPoints);
    DSP.SetSampleRate("Check_LB", Fs);
    DSP.Select("Check_LB", "Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4");
    DSP.Prepare();

    DSP.SetTimeout(200ms);
    //DSP.Start("Slot216_DIG_1");
    DSP.Start("Slot216_DIG_1+Slot216_DIG_2+Slot216_DIG_3+Slot216_DIG_4");
    TIME.Wait(100ms);

#ifdef TIMEDOOT
    BoolM1D timedoot = DSP.Wait("Slot216_DIG_1");
    timedoot.Print();
    if(timedoot.AnyEqual(true))
        printf("TIMEDOOT!\n");
    else
#endif

        DSP.ReadWaveform("Check_LB", "Slot216_DIG_1", DigData,DigSimData);
    std::cout<<"Capturing DAC ouput.."<<std::endl;
    std::cout<<" "<<std::endl;

    DigData/=MATH.Pow(FloatM(2.0), FloatM(14.0));
    DigData*=2.048;//FSR of ADC

    //DigData    *= MATH.RosenfeldWindow(NumPoints);
    MeasDigPFFT = MATH.PowerFFT(DigData*MATH.RosenfeldWindow(NumPoints))+(1.0*10e-15);
    MeasDigSpectrum = MATH.Log(MeasDigPFFT)*10.0;
    MeasDigPow = MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3));   //Summed power Vpk^2
//  MeasDigPow = MATH.Log(MeasDigPow/(FloatS(2.0))/50.0/0.001)*10.0;
//  MeasDigPow = MATH.Log(MATH.Sqrt(MeasDigPow/(FloatS(2.0)))/(1.0/MATH.Sqrt(FloatS(20.0))))*20.0;
//  MeasDigPow = MATH.Log(MeasDigPow*10.0)*10.0;
    MeasDigPow  = CONV.VoltsTodBm(MATH.Sqrt(MATH.Sum(MeasDigPFFT.Slice(CarrierBin-3, CarrierBin+3))/2.0), 50.0);
    std::cout<<"Power "<<dec<<MeasDigPow<<std::endl;

    MeasDigFreq = MATH.MeasureFrequency(DigData,Fs,0Hz,FreqArray);
    std::cout<<"Freq  "<<dec<<MeasDigFreq[0]<<std::endl;

    MeasureFrequencyResultsM MeasDigResults;
    MeasDigResults = MATH.MeasureFrequency(DigData,Fs,0Hz);
    MeasDigPow     = CONV.VoltsTodBm(MeasDigResults.InterpolatedCarrierMagnitudeRMS+(1.0*10e-15), 50.0);
//    MeasDigPow.Print();
//    std::cout<<"RMS    "<<dec<<MeasDigResults.InterpolatedCarrierMagnitudeRMS<<std::endl;
    std::cout<<"Power  "<<dec<<MeasDigPow[SITE_1]<<std::endl;
    std::cout<<"Freq   "<<dec<<MeasDigResults.InterpolatedFrequencyOfTheCarrier[SITE_1]<<std::endl;
    DLOG.Value(MeasDigResults.InterpolatedFrequencyOfTheCarrier, 19.9MHz , 20.1MHz,  "MHz", "LB IF ");

//    DSP.GetTimeout();
//    DSP.Stop("Slot216_DIG_1");

    PLOT.TimeArray("MyPlot","MyGrid","MyTrace",DigData);
    PLOT.TimeArray("MyPlot","MyGrid2","MyTrace",MeasDigSpectrum);

// Calculating Power the good'ol way with Cadence
//       ifSpectrum[si] = power_fft(measArray[si,1:samples_used])
//       ifSignal[si]   = ifSpectrum[si,bin+1]+1.0e-12
//       pout1[si]      = 10.0 * log (ifSignal[si]*10.0)
//       pout1[si]      = volts_to_dbm (sqr(ifSignal[si]/2.0), 50.0)
//       pout1[si]      = 20.0 * log(sqr(ifSignal[si]/2.0)/(1.0/sqr(20.0)))





#endif



}
