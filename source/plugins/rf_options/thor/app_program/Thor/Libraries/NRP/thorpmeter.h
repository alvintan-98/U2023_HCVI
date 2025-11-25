#ifndef _NH_POWER_METER_H_
#define _NH_POWER_METER_H_

#include "nrplib.h"
#include <string>
#include <vector>

#define METER_OK 0
#define METER_ERROR -1
#define METER_INIT_ERROR -2

double MeasurePowerMeter(double freq);

class NhPowerMeter
{
    public:
        NhPowerMeter();
        ~NhPowerMeter();

        int OpenPowerMeter();
        int ClosePowerMeter();
        int Init();
        
        //double MeasurePowerDbm(double frequency, double level);
        //double MeasurePowerDbm(double frequency);
        double MeasurePowerDbm();

        bool isConnected()
        {
            return(meterOpened);
        };

        std::string GetMeterIdString();
        std::string GetMeterManufacturer()
        {
            return(Manufacturer);
        };
        std::string GetMeterModel()
        {
            return(Model);
        };
        std::string GetMeterSerial()
        {
            return(Serial);
        };
        std::string GetMeterFirmware()
        {
            return(FwVersion);
        };

    private:
        long    Session;
        bool    meterOpened;
        std::string  IdString;
        std::string  Manufacturer, Model,Serial, FwVersion;

        long OpenFirstSensor(long *plSession);
        void ReportError(long iErr);
        double ReadDbmResult(long lSession);
        std::string ReadStringResult(long lSession);
        std::vector<std::string> split_csv_string(const std::string &st);

};
typedef NhPowerMeter ThorRFPowerMeter;

#endif
