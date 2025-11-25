#pragma once
//--------------------------------------------------------------------------------
// derived from rf_lb_meter.h 2018-05-01 jfulco
// Rhode&Schwarz NRPZ powermeter interface.  Supports various models.
//--------------------------------------------------------------------------------
#include "rf_lb_main.h"

namespace RFS
{
    // nrp methods
    typedef signed int  (*rsnrpz_GetSensorCountT)(unsigned int iDummyHandle, signed int *piCount );
    typedef signed int  (*rsnrpz_GetSensorInfoT)(unsigned int iDummyHandle, signed int iChannel, char *pszSensorName, char *pszSensorType, char *pszSensorSerial);
    typedef signed int  (*rsnrpz_initT)(char* resourceName, unsigned short IDQuery, unsigned short resetDevice, unsigned int *instrumentHandle );
    typedef signed int  (*rsnrpz_closeT) (unsigned int instrumentHandle);
    typedef signed int  (*rsnrpz_setTimeoutT)(unsigned int ulNewTimo );
    typedef signed int  (*rsnrpz_chan_resetT)(unsigned int instrumentHandle, signed int channel);
    typedef signed int  (*rsnrpz_resetT)(unsigned int instrumentHandle);
    typedef signed int  (*rsnrpz_chan_modeT)(unsigned int instrumentHandle, signed int channel,signed int measurementMode);
    typedef signed int  (*rsnrpz_trigger_setCountT)(unsigned int instrumentHandle,signed int channel, signed int triggerCount);
    typedef signed int  (*rsnrpz_chan_initiateT)(unsigned int instrumentHandle,signed int channel);
    typedef signed int  (*rsnrpz_chan_isMeasurementCompleteT)(unsigned int instrumentHandle,signed int channel,unsigned short* measurementComplete);
    typedef signed int  (*rsnrpz_meass_fetchMeasurementT)(unsigned int instrumentHandle,signed int channel,double* measurement);
    typedef signed int  (*rsnrpz_chan_setCorrectionFrequencyT)(unsigned int instrumentHandle,                                                        signed int channel,                                                        double frequency);
    typedef signed int  (*rsnrpz_chan_setContAvApertureT)(unsigned int instrumentHandle,                                                   signed int channel, double contAvAperture);
    typedef signed int  (*rsnrpz_chan_setContAvSmoothingEnabledT) (unsigned int instrumentHandle,                                                           signed int channel, unsigned short contAvSmoothing);
    typedef signed int  (*rsnrpz_avg_setCountT)(unsigned int instrumentHandle, signed int channel,                                         signed int count);
    typedef signed int  (*rsnrpz_chans_zeroT)(unsigned int instrumentHandle);
    typedef signed int  (*rsnrpz_chans_isZeroingCompleteT)(unsigned int instrumentHandle, unsigned short* zeroingComplete);       
    typedef signed int  (*rsnrpz_revision_queryT)(unsigned int instrumentHandle, char* driverRev, char* firmwareRev);
    typedef signed int  (*rsnrpz_fw_version_checkT)(unsigned int instrumentHandle, int sizeFirmwareRev, char* firmwareRev, char* minFirmwareRev, int dummy);
    typedef signed int  (*rsnrpz_error_queryT)(unsigned int instrumentHandle, int *err, char *msg);
    typedef signed int  (*rsnrpz_avg_setAutoEnabledT) (unsigned int instrumentHandle, signed int channel,bool autoEnabled);
    typedef signed int  (*rsnrpz_avg_getAutoEnabledT) (unsigned int instrumentHandle, signed int channel,bool* autoEnabled);

    class RS_NrpzPowerMeter : public LB_METER {
        void _forceCompileErrorIfNotDefined() {}
    public:
        RS_NrpzPowerMeter(); 
        virtual ~RS_NrpzPowerMeter(); // Allow subclass specialization if needed.

        void Close();
        // A1 and A2 meter serial numbers are defined in the LB_INFO.txt file on the fixture flash.
        bool Open(const std::string &a1_serial1, const std::string &a2_serial = "");
        bool Read(double& result, int index = 0);
        bool Measure(double level, double frequency, int index = 0);
        bool Measure(double level, double frequency, int averages, double aperture, int index = 0);
        bool Zero();
        bool Initiated() { return _library; }

        RS_NrpzPowerMeter(const RS_NrpzPowerMeter&) = delete; // No copies
        RS_NrpzPowerMeter &operator=(const RS_NrpzPowerMeter&) = delete; // No assignment

    protected:      
        rsnrpz_GetSensorCountT rsnrpz_GetSensorCount;
        rsnrpz_GetSensorInfoT rsnrpz_GetSensorInfo;
        rsnrpz_initT rsnrpz_init;
        rsnrpz_closeT rsnrpz_close;
        rsnrpz_setTimeoutT rsnrpz_setTimeout;
        rsnrpz_chan_resetT rsnrpz_chan_reset;
        rsnrpz_resetT rsnrpz_reset;
        rsnrpz_chan_modeT rsnrpz_chan_mode;
        rsnrpz_trigger_setCountT rsnrpz_trigger_setCount;
        rsnrpz_chan_initiateT rsnrpz_chan_initiate;
        rsnrpz_chan_isMeasurementCompleteT rsnrpz_chan_isMeasurementComplete;
        rsnrpz_meass_fetchMeasurementT rsnrpz_meass_fetchMeasurement;
        rsnrpz_chan_setCorrectionFrequencyT rsnrpz_chan_setCorrectionFrequency;
        rsnrpz_chan_setContAvApertureT rsnrpz_chan_setContAvAperture;
        rsnrpz_chan_setContAvSmoothingEnabledT rsnrpz_chan_setContAvSmoothingEnabled;
        rsnrpz_avg_setCountT rsnrpz_avg_setCount;
        rsnrpz_chans_zeroT rsnrpz_chans_zero;
        rsnrpz_chans_isZeroingCompleteT rsnrpz_chans_isZeroingComplete;
        rsnrpz_revision_queryT rsnrpz_revision_query;
        rsnrpz_fw_version_checkT rsnrpz_fw_version_check;
        rsnrpz_error_queryT rsnrpz_error_query;
        rsnrpz_avg_setAutoEnabledT rsnrpz_avg_setAutoEnabled;
        rsnrpz_avg_getAutoEnabledT rsnrpz_avg_getAutoEnabled;

        void* _library;

        unsigned int _meter[2]; // Meter handles.
        std::string _serial[2]; // Meter SN values.
    };
}
