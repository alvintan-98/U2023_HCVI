#include "UT_VIS16DiagUtil.h"
#include <Util.h>
#include <DspWaveform.h>
#include <cmath>

using namespace std;
using namespace csc;
using namespace vis16;

const csc::UINT32 invalidSigID = (keInstrumentType_VIS16 << 24) | 0x01; // undefined signal


class VIS16EnvironmentTest : public VIS16Test
{
   public:
      VIS16EnvironmentTest()
        : VIS16Test(1010, "Environment Test") {};

      virtual bool test();
};

static VIS16EnvironmentTest environmentTest;



bool VIS16EnvironmentTest::test()
{
   // output channel value
   cout << "CHANNEL=" << channel() << endl;;
   vector<int>::iterator chIt;
   
   // output channels value
   cout << "CHANNELS=";
   if(channels().size()) {
      for(chIt = channels().begin();chIt != channels().end(); ++chIt)  {
         cout << (*chIt) << " ";
      }
   } else {
      cout << "all";
   }
   cout << endl;
   
   // output break value
   cout << "BREAK=" << BREAK << endl;
   
   // output display value
   cout << "DISPLAY=" << DISPLAY << endl;
   
   // output repeat value
   cout << "REPEAT=" << REPEAT << endl;
   
   // output gbl value
   cout << "Guard Band Low Value = " << gbl() << endl;
   
   // output gbh value
   cout << "Guard Band High Value = " << gbh() << endl;
   
   return result();
}

class VIS16SetGetTest : public VIS16Test
{
   public:
      VIS16SetGetTest()
        : VIS16Test(1001, "Set/Get Test") {};

      virtual bool test();
};

static VIS16SetGetTest setGetTest;



bool VIS16SetGetTest::test()
{
   bool result = true;

   double setVoltage = 1.0;
   double setRange = 6.0;
   inst()->setVForce( sig(), setRange, setVoltage );
   double getVoltage = 0;
   double getRange = 0;
   inst()->getVForce( sig(), getVoltage );
   inst()->getVRange( sig(), getRange );
   cout << "setVForce(" << setRange << ", " << setVoltage << ") \t\t\t";
   cout << "getVForce(" << getVoltage << ") \t";
   cout << "getVRange(" << getRange << ")" <<  endl;


   double setPosIClamp = 200e-6;
   double setNegIClamp = -200e-6;
   double setIClampRange = 300e-6;
   inst()->setIClamp( sig(), setIClampRange, setPosIClamp, setNegIClamp );
   double getPosIClamp;
   double getNegIClamp;
   double getIClampRange;
   inst()->getIPosClamp( sig(), getPosIClamp);
   inst()->getINegClamp( sig(), getNegIClamp);
   inst()->getIClampRange( sig(), getIClampRange);
   cout << "setIClamp(" << setIClampRange << ", " << setPosIClamp << ", " << setNegIClamp
        << ") \t\t\t";
   cout << "getPosIClamp(" << getPosIClamp << ") \t";
   cout << "getNegIClamp(" << getNegIClamp << ") \t";
   cout << "getIClampRange(" << getIClampRange << ")" <<  endl;


   CSCVIS16Timing settlingTime = VerySlow;
   CSCVIS16Timing getSettlingTime;
   inst()->setSettlingTime(sig(), settlingTime);
   inst()->getSettlingTime(sig(), getSettlingTime);
   cout << "setSettlingTime(" << dec << settlingTime << ") \t\t\t";
   cout << "getSettlingTime(" << getSettlingTime << ")" << endl;
   settlingTime = Slow;
   inst()->setSettlingTime(sig(), settlingTime);
   inst()->getSettlingTime(sig(), getSettlingTime);
   cout << "setSettlingTime(" << settlingTime << ") \t\t\t";
   cout << "getSettlingTime(" << getSettlingTime << ")" << endl;
   settlingTime = Fast;
   inst()->setSettlingTime(sig(), settlingTime);
   inst()->getSettlingTime(sig(), getSettlingTime);
   cout << "setSettlingTime(" << settlingTime << ") \t\t\t";
   cout << "getSettlingTime(" << getSettlingTime << ")" << endl;
   settlingTime = VeryFast;
   inst()->setSettlingTime(sig(), settlingTime);
   inst()->getSettlingTime(sig(), getSettlingTime);
   cout << "setSettlingTime(" << settlingTime << ") \t\t\t";
   cout << "getSettlingTime(" << getSettlingTime << ")" << endl;


   double setDelay = 0.1;
   double setDuration = 100e-6;
   double getDelay;
   double getDuration;
   vis16::CSCVIS16TriggerSource getExt;
   inst()->setVGateTimer(sig(), setDelay, setDuration, T_Soft);
   inst()->getVGateTimer(sig(), getDelay, getDuration, getExt);
   cout << "setVGateTimer(" << setDelay << ", " << setDuration << ") \t\t\t";
   cout << "getVGateTimer(" << getDelay << ". " << getDuration << ")" << endl;

   setDelay = 0.2;
   setDuration = 200e-6;
   inst()->setIGateTimer(sig(), setDelay, setDuration, T_Soft);
   inst()->getIGateTimer(sig(), getDelay, getDuration, getExt);
   cout << "setIGateTimer(" << setDelay << ", " << setDuration << ") \t\t\t";
   cout << "getIGateTimer(" << getDelay << ". " << getDuration << ")" << endl;

   setDelay = 0.3;
   setDuration = 300e-6;
   inst()->setOGateHighTimer(sig(), setDelay, setDuration, T_Soft);
   inst()->getOGateHighTimer(sig(), getDelay, getDuration, getExt);
   cout << "setOGateHighTimer(" << setDelay << ", " << setDuration << ") \t\t\t";
   cout << "getOGateHighTimer(" << getDelay << ". " << getDuration << ")" << endl;

   setDelay = 0.4;
   setDuration = 400e-6;
   inst()->setOGateLowTimer(sig(), setDelay, setDuration, T_Soft);
   inst()->getOGateLowTimer(sig(), getDelay, getDuration, getExt);
   cout << "setOGateLowTimer(" << setDelay << ", " << setDuration << ") \t\t\t";
   cout << "getOGateLowTimer(" << getDelay << ". " << getDuration << ")" << endl;


   double sampleFreq = 50000;
   double getSampleFrequ;

   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->getSampleFrequency(sig(), getSampleFrequ);
   cout << "setSampleFrequency(" << sampleFreq << ") \t\t\t";
   cout << "getSampleFrequency(" << getSampleFrequ << ")" << endl;

   sampleFreq = 100000;
   inst()->setSampleFrequency(sig(), sampleFreq);
   inst()->getSampleFrequency(sig(), getSampleFrequ);
   cout << "setSampleFrequency(" << sampleFreq << ") \t\t\t";
   cout << "getSampleFrequency(" << getSampleFrequ << ")" << endl;


   unsigned long periodCount = 10;
   unsigned long getPeriodCount;
   unsigned long getMultiple;
   double getFrequency;
   inst()->setPeriods(sig(), periodCount);
   inst()->getPeriods(sig(), getPeriodCount);
   inst()->getSampleFrequency(sig(), getFrequency);
   inst()->getMultiple(sig(), getMultiple);
   cout << "setPeriods(" << periodCount << ") \t\t\t";
   cout << "getPeriods(" << getPeriodCount << ") \t";
   cout << "getSampleFrequency(" << getFrequency << ") \t";
   cout << "getMultiple(" << getMultiple << ")" << endl;

   periodCount = 2;
   inst()->setPeriods(sig(), periodCount);
   inst()->getPeriods(sig(), getPeriodCount);
   inst()->getSampleFrequency(sig(), getFrequency);
   inst()->getMultiple(sig(), getMultiple);
   cout << "setPeriods(" << periodCount << ") \t\t\t";
   cout << "getPeriods(" << getPeriodCount << ") \t";
   cout << "getSampleFrequency(" << getFrequency << ") \t";
   cout << "getMultiple(" << getMultiple << ")" << endl;

   bool link = false;
   inst()->getLinkFS(sig(), link);
   cout << "getLinkFS(" <<  link << ")" <<  endl;
   inst()->linkFS(sig());
   cout << "linkFS() \t\t\t";
   inst()->getLinkFS(sig(), link);
   cout << "getLinkFS(" <<  link << ")" << endl;
   inst()->unlinkFS(sig());
   cout << "unlinkFS() \t\t\t";
   inst()->getLinkFS(sig(), link);
   cout << "getLinkFS(" <<  link << ")" <<  endl;
   
   csc::UINT32 temp;
   inst()->getTemperature(module(), slot(), 0, temp);
   cout << "getTemperature(" <<  0 << ", " << temp << ")" <<  endl;
   inst()->getTemperature(module(), slot(), 1, temp);
   cout << "getTemperature(" <<  1 << ", " << temp << ")" <<  endl;
   inst()->getTemperature(module(), slot(), 2, temp);
   cout << "getTemperature(" <<  2 << ", " << temp << ")" <<  endl;
   inst()->getTemperature(module(), slot(), 3, temp);
   cout << "getTemperature(" <<  3 << ", " << temp << ")" <<  endl;
   inst()->getTemperature(module(), slot(), 4, temp);
   cout << "getTemperature(" <<  4 << ", " << temp << ")" <<  endl;
   inst()->getTemperature(module(), slot(), 5, temp);
   cout << "getTemperature(" <<  5 << ", " << temp << ")" <<  endl;
   inst()->getTemperature(module(), slot(), 6, temp);
   cout << "getTemperature(" <<  6 << ", " << temp << ")" <<  endl;
   inst()->getTemperature(module(), slot(), 7, temp);
   cout << "getTemperature(" <<  7 << ", " << temp << ")" <<  endl;

   inst()->setTempDetector(module(), slot(), 0, 60, 80);
   cout << "setTempDetector(" <<  0 << ", " << 60 << ", " << 80 << ")" <<  endl;
   csc::UINT32 lowTemp, highTemp;
   inst()->getTempDetector(module(), slot(), 0, lowTemp, highTemp);
   cout << "getTempDetector(" <<  0 << ", " << lowTemp << ", " << highTemp << ")" <<  endl;
   
   csc::UINT32 faultStatus = 0;
   inst()->getTempFaultStatus(module(), slot(), faultStatus);
   cout << "getTempFaultStatus(" << faultStatus <<  ")" << endl;
   
   bool alarmEnable = true;
   inst()->setTempAlarmEnable(module(), slot(), alarmEnable);  // set all enabled
   cout << "setTempAlarmEnable(" << alarmEnable <<   ")" << endl;
   inst()->getTempAlarmEnable(module(), slot(), alarmEnable);
   cout << "getTempAlarmEnable(" << alarmEnable <<   ")" << endl;
   alarmEnable = false;
   inst()->setTempAlarmEnable(module(), slot(), alarmEnable);  // set all enabled
   cout << "setTempAlarmEnable(" << alarmEnable <<   ")" << endl;
   inst()->getTempAlarmEnable(module(), slot(), alarmEnable);
   cout << "getTempAlarmEnable(" << alarmEnable <<   ")" << endl;

  for (csc::UINT32 w = 0; w <= 9; ++w)
    for (csc::UINT32 m = 0; m <= 9; ++m)
      for (csc::UINT32 s = 0; s <= 9; ++s)
        for (csc::UINT32 t = 0; t <= 9; ++t) {
          if (w + t + s + m <= 8) {
            inst()->setMemoryConfiguration(sig(), w, m, s, t);
            csc::UINT32 ww, ss, mm, tt;
            inst()->getMemoryConfiguration(sig(), ww, mm, ss, tt);
            if (ww != w || tt != t || mm != m || ss != (8 - w - t - m)) {
              std::ostringstream msg;
              msg << "Fail MemoryConfiguration: set w=" << w << " m=" << m << " s=" << s << " t=" << t
                  << ", but get w=" << ww << " m=" << mm << " s=" << ss << " t=" << tt << std::endl;
              MSG->output(csc::Error_T, msg.str().c_str());
              LOGFILE << msg.str().c_str();
            }
            else
              std::cout << "Pass set/get MemoryConfiguration" << std::endl;
          }
          else if (w + t + s + m == 9)
            try {
              inst()->setMemoryConfiguration(sig(), w, m, s, t);
              std::cout << "Fail expecting exception for setMemoryConfiguration w=" << w << " m=" << m << " s=" << s << " t=" << t << std::endl;
            }
            catch (CSCException &exc) {
              std::string msg("Pass caught expected exception ");
              msg.append(exc.getMessage());
              MSG->output(csc::Error_T, msg.c_str());
              LOGFILE << msg.c_str();
            }
        }

   bool kLink = true;
   inst()->setKelvinLink(sig(), kLink);
   cout << "setKelvinLink(" << kLink <<   ")" << endl;
   inst()->getKelvinLink(sig(), kLink);
   cout << "getKelvinLink(" << kLink <<   ")" << endl;
   kLink = false;
   inst()->setKelvinLink(sig(), kLink);
   cout << "setKelvinLink(" << kLink <<   ")" << endl;
   inst()->getKelvinLink(sig(), kLink);
   cout << "getKelvinLink(" << kLink <<   ")" << endl;
   //inst()->getKelvin();
   
   
   
   return result;
}



class VIS16ExceptionTest : public VIS16Test
{
   public:
      VIS16ExceptionTest()
        : VIS16Test(1000, "Exception Test") {};

      virtual bool test();
};

static VIS16ExceptionTest exceptionTest;



bool VIS16ExceptionTest::test()
{
    cout << "< Exception Testing >" << endl;
    // boundary test
    try {
        cout << "setSupplyRanges  pos = 25, V neg = 65.0 " << endl;
        inst()->setSupplyRanges(sig(), 25.0, 65.0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setVForce = 25, V range = 65.0 " << endl;
        inst()->setVForce(sig(), 25.0, 65.0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setVForce = 25, V range = 20 " << endl;
        inst()->setVForce(sig(), 25.0, 20.0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setIClamp range = 2.0, pos clamp = 2.0, neg clamp = -2.0 " << endl;
        inst()->setIClamp(sig(), 2.0, 2.0, -2.0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setIClamp range = 2.0, pos clamp = 2.001, neg clamp = -2.001" << endl;
        inst()->setIClamp(sig(), 2.0, 2.001, 2.0001); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setIClamp range = 0.000366, pos clamp = 2.0, neg clamp = -2.0" << endl;
        inst()->setIClamp(sig(), 2.0, -2.0, 0.000366); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }

    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setSlewRate = VerySlow " << endl;
        inst()->setSlewRate(sig(), vis16::VerySlow); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setSlewRate = VeryFast " << endl;
        inst()->setSlewRate(sig(), vis16::VeryFast); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    //try {
    //    cout << "setSettlingTime = xxx " << endl;
    //    inst()->setSettlingTime(sig, CSCVIS16Type::xxx); // range, value
    //} catch (CSCException &e ){
    //    MSG->output(csc::Error_T, e.getMessage().c_str());
    //    LOGFILE << e.getMessage().c_str();
    //}
    //try {
    //    cout << "setSettlingTime = xxx " << endl;
    //    inst()->setSettlingTime(sig, CSCVIS16Type::xxx); // range, value
    //} catch (CSCException &e ){
    //    MSG->output(csc::Error_T, e.getMessage().c_str());
    //    LOGFILE << e.getMessage().c_str();
    //}
    //cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setMeasFilter = 0 " << endl;
        inst()->setMeasFilter(sig(), 0.0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setMeasFilter = 20ms " << endl;
        inst()->setMeasFilter(sig(), 20e-6); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setMeasFilter = 1s " << endl;
        inst()->setMeasFilter(sig(), 1.0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setMeasFilter = 80ms " << endl;
        inst()->setMeasFilter(sig(), 80e-6); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setMeasFilter = 40ms " << endl;
        inst()->setMeasFilter(sig(), 40e-6); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setDelay = -1s " << endl;
        inst()->setDelay(sig(), -1.0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setDelay = 80ms " << endl;
        inst()->setDelay(sig(), 80e-6); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setDelay = 100.1S " << endl;
        inst()->setDelay(sig(), 100.1); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setSampleFrequency = 0.099Hz " << endl;
        inst()->setSampleFrequency(sig(), 0.099); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setSampleFrequency = 2kHz " << endl;
        inst()->setSampleFrequency(sig(), 2000.0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setSampleFrequency = 100000.1Hz " << endl;
        inst()->setSampleFrequency(sig(), 100.1); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "setPeriods = 0 " << endl;
        inst()->setPeriods(sig(), 0); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setPeriods = 5 " << endl;
        inst()->setPeriods(sig(), 900); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    try {
        cout << "setPeriods = 101 " << endl;
        inst()->setPeriods(sig(), 10001); // range, value
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    try {
        cout << "getVForce with invalid signal ID " << endl;
        double value;
        inst()->getVForce(invalidSigID, value);
    } catch (CSCException &e ){
        MSG->output(csc::Error_T, e.getMessage().c_str());
        LOGFILE << e.getMessage().c_str();
    }
    cout << "---------------------------------------------------------------" << endl;
    return result();
}


class VIS16DataDisplayTest : public VIS16Test
{
   public:
      VIS16DataDisplayTest()
        : VIS16Test(1002, "Data Display Test") {};

      virtual bool test();
};

static VIS16DataDisplayTest dataDisplayTest;



bool VIS16DataDisplayTest::test()
{
   UTGraphData d;
   UTValues d2;
   for(double i = 0.0;i < 8.0;i+=0.01) {
      d.push_back(UTPoint(i, sin(i)));
   }
   for(double i = 0.0;i < 16.0;i+=0.05) {
      d2.push_back(sin(i));
   }
   PLOTTER->display(d);
   PLOTTER->save("testWave", d);
   PLOTTER->display(d2);
   PLOTTER->save("testWave2", d2);
   return result();
}



class VIS16DspWaveformTest : public VIS16Test
{
   public:
      VIS16DspWaveformTest()
        : VIS16Test(1003, "DSP Waveform Test") {};

      virtual bool test();
};

static VIS16DspWaveformTest dspWaveformTest;



bool VIS16DspWaveformTest::test()
{
   DspWaveform* w = new DspWaveform("testwave.awav");
   cout << "Name=" << w->getName() << "  Type=" << w->getType() << endl;
   cout << "Elements=" << w->getElementCount() << "  Points=" << w->getPointCount() << endl;
   if(w->getType() == DspWaveform::wftRRect) {
      double *data = w->getDoubleDataPtr();
      if(data != 0) {
         cout << "Wavform Data:" << endl;
         for(int i = 0;i< w->getPointCount(); i++) {
            cout << i << "  " << data[i] << "  " << endl;
         }
         cout << endl;
      } else {
         cout << "No Wavform data found!!!";
      }
   } else if(w->getType() == DspWaveform::wftRLong) {
      int *data = w->getIntDataPtr();
      if(data != 0) {
         cout << "Wavform Data:" << endl;
         for(int i = 0;i< w->getPointCount(); i++) {
            cout << i << "  " << data[i] << "  " << endl;
         }
         cout << endl;
      } else {
         cout << "No Wavform data found!!!";
      }
   } else {
      cout << "Polar and complex waves are not supported." << endl;
   }
   
   
   delete w;
   return result();
}


class VIS16IMeasTest : public VIS16Test
{
   public:
      VIS16IMeasTest()
        : VIS16Test(1004, "Slow current measurement") {};

      virtual bool test();
};

static VIS16IMeasTest iMeasTest;



bool VIS16IMeasTest::test()
{
   inst()->setVForce(sig(), 6.0, 3.0);
   inst()->setIClamp(sig(), 0.3, 20e-3, -1e-3);
   inst()->setVIGates(sig(), On, On);
   inst()->setMeasMode(sig(), Current);
   inst()->setDelay(sig(), 100e-9);
   inst()->setSampleFrequency(sig(), 120.0);
   inst()->setMultiple(sig(), 1);
   
   inst()->trigger(sig(), 0xff);
   double value = 0.0;
   inst()->getMeasuredValue(sig(), 0, value);
   
   cout << "Measured Value=" << value << endl;
   return result();
}

