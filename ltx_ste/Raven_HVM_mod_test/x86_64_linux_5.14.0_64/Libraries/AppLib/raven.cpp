//#define DIAG
#ifdef DIAG
#include <UnisonDiag.h>
#else
#include <Unison.h>
#endif 
#include <stdio.h>

void Open()
{
  RF.OpenAutoCalLoadBoard(false);
}

void SPR166192(PinM msr)
{
  RF.DefineSetup("msr", msr, RF_MEASURE);
  RF.ResolveSetup("msr");
  RF.SetMeasureUser(msr, RF_SCALAR, -10dBm, 12GHz, 10MHz, RF_FILTER_LOW_PASS, 10MHz);
  RF.SetDigitizer(msr, 200MHz, 200000);
  RF.Prepare();
  TIME.StartTimer();
  RF.StartMeasure(msr);
  std::cout << TIME.StopTimer()*1e3 << "ms" << std::endl;
}

void measure(PinM src, PinM msr, FloatS frequency, FloatS level, FloatS offset, BoolS autocal)
{
  printf("source...\n");
  RF.DefineSetup("src", src, RF_SOURCE_CW);
  RF.ResolveSetup("src");
  RF.SetSource(src, level, frequency);
  TIME.Wait(0.5);
  double lb = 0.0;
  if (autocal)
  {
    RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
    FloatM data;
    RF.MeasureAutoCalLoadBoardPower(src, level, frequency, data, UTL_VOID);
    printf("PM="); data.Print();
    RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);
    FloatM1D cal;
    RF.ReadAutoCalLoadBoardFactors(src, msr, RF_AUTOCAL_THRU, frequency, cal, UTL_VOID);
    lb = MATH.Log(FloatS(cal[SITE_1][2]*cal[SITE_1][2] + cal[SITE_1][3]*cal[SITE_1][3] + 1e-21)) * 10.0;
    printf("CF=%f\n", lb);
  }
  printf("measure...\n");
#ifdef DIAG  
  RF.DefineSetup("msr", msr, RF_MEASURE);//, RF_DEFAULT_MODE, 1);
#endif    
  RF.ResolveSetup("msr");
  RF.SetMeasureUser(msr, RF_SCALAR, level, frequency, offset, RF_FILTER_LOW_PASS, offset);
  RF.SetDigitizer(msr, 200MHz, 200000);
  RF.Prepare();
//#ifdef DIAG  
//  for (int i = 1 ; i <= 4 ; i++)
//    std::cout << RFDIAG.ReadPortMonitor(2,i,RF_PORT_DETECTOR_5) << std::endl;
//#endif    
  RF.StartMeasure(msr);
  if (RF.Wait(msr).AnyEqual(true))
    std::cout << "timeout" << std::endl;
  else
  {
    FloatM power;
    RF.ReadPower(msr, power, UTL_VOID);
    printf("RP="); power.Print();
    printf("RP-CF=%f\n", (double)power[SITE_1]-lb);
    FloatM1D data;
    RF.ReadTimeDomain(msr, RF_DATA_RAW, data, UTL_VOID);
    data.Print();
    BoolM clip;
    RF.ReadDigitizerOverrangeFlag(msr, clip);
    clip.Print();
    FloatM1D fft;
    RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fft, UTL_VOID);
    fft.Print();
    RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, fft, UTL_VOID);
    fft.Print();
  }
}

void Loopback(PinM src, PinM msr)
{
  RF.ConnectAutoCalLoadBoard(src, msr, RF_AUTOCAL_THRU);
}

void ReacCalFactor(PinM msr, FloatS frequency)
{
  FloatM1D data;
  RF.ReadAutoCalLoadBoardFactors(msr, RF_AUTOCAL_POWER_SENSOR, frequency, data, UTL_VOID);
  data.Print();
}

void FiftyOhm(PinM src)
{
  RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_50OHM);
}

void source(PinML src)
{
  RF.DefineSetup("src", src, RF_SOURCE_CW);
  RF.ResolveSetup("src");
  RF.SetSource(src, -10dBm, 11GHz);
}

void define(PinM msr)
{
  RF.DefineSetup("s", msr, RF_MEASURE);
  RF.ResolveSetup("s");
}

void RAVEN_TEST(PinM src, PinM msr)
{
  std::cout << src.Valid() << std::endl;
  std::cout << msr.Valid() << std::endl;
}

void Measure(PinM src, FloatS frequency, FloatS level)
{
  TIME.Wait(1s);
  RF.ConnectAutoCalLoadBoard(src, RF_AUTOCAL_POWER_SENSOR);
  FloatM data;
  TIME.Wait(1s);
  RF.MeasureAutoCalLoadBoardPower(src, level, frequency, data, UTL_VOID);
  data.Print();
}

void SourceCalibrated(PinM pin, FloatS level)
{
  printf("\n\n");
  RF.DefineSetup("src", pin, RF_SOURCE_CW);
  RF.ResolveSetup("src");
  RF.ConnectAutoCalLoadBoard(pin, RF_AUTOCAL_POWER_SENSOR);
  FloatM data;
  for (double frequency = 12.0e9 ; frequency <= 12.0e9 ; frequency+=25e6)
  {
    RF.SetSource(pin, level, frequency);
    TIME.Wait(0.1);
    RF.MeasureAutoCalLoadBoardPower(pin, level, frequency, data, UTL_VOID);
    printf("%6.3f %7.3f\n", frequency/1e9, (double)data[SITE_1]);
  }
}

void Close()
{
  RF.CloseAutoCalLoadBoard(false);
}

#ifdef DIAG
void diag()
{
  RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
}

void probe()
{
  RFDIAG.ProbeTestModule();
  std::cout << "done probing" << std::endl;
}

void WritePortRegister(UnsignedS addr, UnsignedS value)
{
  RFDIAG.WritePortRegister(2, 1, (int)addr, (int)value);
}

void ReadRegisters()
{
  //RFDIAG.WriteMuxRegister(2, 1, 0x00, 0x1122);
  RFDIAG.WritePortRegister(2, 1, 0x00, 0x3344);
  int mregs[] = {0x00, 0x05, 0x08, 0x10, 0x11};
  for (int i = 0 ; i < 5 ; i++)
    printf("M%02X=%04X\n", mregs[i], (int)RFDIAG.ReadMuxRegister(2, 1, mregs[i]));
  int pregs[] = {0x00, 0x05, 0x08, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17};
  for (int i = 0 ; i < 11 ; i++)
    printf("P%02X=%04X\n", pregs[i], (int)RFDIAG.ReadPortRegister(2, 1, pregs[i]));
}

void PortMonitor(RFBrickS brick)
{
  double value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_P2_75V);
  printf("2.75V=%f\n", value);
  value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_P5V);
  printf("5V=%f\n", value);
  value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_IF_AMP1_U88);
  printf("U88=%f\n", value);
  value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_LO_AMP2_U99);
  printf("U99=%f\n", value);
  value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_LO_AMP1_U91);
  printf("U91=%f\n", value);
  value = RFDIAG.ReadPortMonitor((int)brick, 1, RF_PORT_IF_AMP2_U89);
  printf("U89=%f\n", value);
}

void MuxType()
{
  RFDIAG.SetMuxType(RF_MUX_TYPE_SINGLE);
}

void CalibratePA()
{
  RFDIAG.CalibrateMuxPA(2,1);
}

void SetMuxDigPot(UnsignedS value)
{
  RFDIAG.SetMuxDigPot(4,1,RF_PORT_DIG_POT_1_CH_1,(int)value);
}

void MuxMonitor(RFBrickS brick)
{
  double value = RFDIAG.ReadMuxMonitor((int)brick, 1, RF_MUX_P5V_AMP_U37);
  printf("U37 5V=%f\n", value);
}

void MuxSrc()
{
  RFDIAG.SetMuxInput(2, 1, RF_MUX_INPUT_A, 0.0);
  RFDIAG.SetMuxOutput(2, 1, RF_PORT_1, 0.0, false);
}

void SetPortDigPot()
{
  RFDIAG.SetPortDigPot(2,1,RF_PORT_DIG_POT_2_CH_1,0xBE);
}

void PortSrc()
{
  RFDIAG.SetPortSrc(2, 1, RF_PORT_SRC_MODE_A, 0.0, false, 1, 0.0);
  //double value = RFDIAG.ReadPortMonitor(4, 1, RF_PORT_DETECTOR_1);
  //printf("U99 5V=%f\n", value);
  //RFDIAG.SetPortSrc(4, 1, RF_PORT_SRC_MODE_A, 0.0, false, 1, 0.0);
}

void SetSourceGenerator(FloatS frequency, FloatS level)
{
  FloatS1D data(2);
  data[0] = frequency;
  data[1] = level;
  RFDIAG.SendGeneratorCommand(RF_GENERATOR_2, RF_GENERATOR_FREQUENCY_AND_LEVEL, data);
}

void SetSource(PinM pin, FloatS frequency, FloatS level)
{
  RF.DefineSetup("src", pin, RF_SOURCE_CW);
  RF.ResolveSetup("src");
  //RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
  RF.SetSource(pin, level, frequency);
  TIME.Wait(0.5);
  //RFDIAG.SetMuxType(RF_MUX_TYPE_SINGLE);
  //std::cout << RFDIAG.ReadMuxMonitor(2, 1, RF_MUX_DETECTOR_1) << std::endl;
}

void Source(PinM pin)
{
  RF.DefineSetup("src", pin, RF_SOURCE_CW);
  RF.ResolveSetup("src");
  RF.ConnectAutoCalLoadBoard(pin, RF_AUTOCAL_POWER_SENSOR);
  RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
  FloatM data;
  FloatS1D level(82);
  int i = 0;
  for (double f = 10.7e9 ; f <= 14.75e9 ; f+=50e6)
  {
    RF.SetSource(pin, 0.0, f);
    TIME.Wait(0.1);
    //double ll = 0.0;
    //for (int j = 0 ; j < 5 ; j++)
    //{
      RF.MeasureAutoCalLoadBoardPower(pin, 0.0, f, data, UTL_VOID);
      //TIME.Wait(0.05);
      printf("%5.2f %7.3f\n", f/1e9, (double)data[SITE_1]);
      //ll += (double)data[SITE_1];
    //}
    //level[i++] = ll/5.0;
  }
  printf("done\n");
}

void PortMsr()
{
  RFDIAG.SetPortRcv(2, 1, 1, RF_PORT_RCV_MODE_SCALAR, 0.0, false, false, UTL_VOID, false, false, false, UTL_VOID, 0.0, RF_PORT_FILTER_BYPASS );
}
//#endif

void ReadPortRegisters(UnsignedS port, UnsignedS test)
{
  RFDIAG.WritePortRegister(2, port, 0x00, test);
  int pregs[] = {0x00, 0x05, 0x08, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17};
  for (int i = 0 ; i < 11 ; i++)
    printf("P%02X=%04X\n", pregs[i], (int)RFDIAG.ReadPortRegister(2, port, pregs[i]));
}

void ReadLOMuxRegisters()
{
  RFDIAG.SetMuxType(RF_MUX_TYPE_QUAD);
  RFDIAG.WriteMuxRegister(2, 1, 0x00, 0x1234);
  int lmregs[] = {0x00, 0x05, 0x08, 0x0C, 0x0D, 0x0E};
  for (int i = 0 ; i < 6 ; i++)
    printf("M%02X=%04X\n", lmregs[i], (int)RFDIAG.ReadMuxRegister(2, 1, lmregs[i]));
  //RFDIAG.SetMuxType(RF_MUX_TYPE_SINGLE);
  //RFDIAG.WriteMuxRegister(2, 1, 0x00, 0x4321);
  //int mregs[] = {0x00, 0x05, 0x08, 0x10, 0x11};
  //for (int i = 0 ; i < 5 ; i++)
  //  printf("M%02X=%04X\n", mregs[i], (int)RFDIAG.ReadMuxRegister(2, 1, mregs[i]));
}

void loop1(PinM src, PinM msr, FloatS offset)
{
  RF.DefineSetup("src", src, RF_SOURCE_CW);
  RF.ResolveSetup("src");
  RF.DefineSetup("msr", msr, RF_MEASURE);
  RF.ResolveSetup("msr");
  RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
  RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
  
  FloatM1D fft;
  for (double frequency = 10.7e9 ; frequency < 14.75e9 ; frequency+=50e6)
  {
    RF.SetSource(src, -20.0, frequency);
    RF.SetMeasureUser(msr, RF_SCALAR, -20.0, frequency, offset, RF_FILTER_LOW_PASS, 10MHz);
    RF.SetDigitizer(msr, 200MHz, 2000);
    RF.Prepare();
    RF.StartMeasure(msr);
    if (RF.Wait(msr).AnyEqual(true))
      std::cout << "timeout" << std::endl;
    else
    {
      RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, fft, UTL_VOID);
      printf("%5.2f %7.3f\n", frequency/1e9, fft[SITE_1][100]);
    }
  }
}
#endif
