//---------------------------------------------------------------------------------------
#include "rfAutoCal_RsPowerMeter.h" // First include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "rf_library.h" // For debug control
#include <dlfcn.h> // For dlopen control
#include <unistd.h>

using RFS::RS_NrpzPowerMeter;

namespace {
    // local private CONSTANTS
    const int RSNRPZ_SENSOR_MODE_CONTAV = 0;

    class Helper : public RFS::LIBRARY {
        Helper(): LIBRARY("RF_DEBUG_LB_METER") { }
        ~Helper() { }
    public:
        static Helper &get() {
            static Helper *self(new Helper); // Compiler assures one-time thread safe startup.
            return *self;
        }
    };
};

//---------------------------------------------------------------------------------------
// LB_METER methods
//---------------------------------------------------------------------------------------
RS_NrpzPowerMeter::RS_NrpzPowerMeter() :
    _library(0)
{
    _meter[0] = _meter[1] = 0;
}

RS_NrpzPowerMeter::~RS_NrpzPowerMeter()
{
}

bool RS_NrpzPowerMeter::Open(const std::string &a1_serial, const std::string &a2_serial)
{
    // close nrp library if already open
    Helper &hlpr(Helper::get());
    if (hlpr.debug()) hlpr.debug("LB_METER::Open(%s, %s)\n", a1_serial.c_str(), a2_serial.c_str());
    if (_library) {
        if (hlpr.debug()) hlpr.debug("LB_METER::Open(): START Calling Close()\n");
        Close();
        if (hlpr.debug()) hlpr.debug("LB_METER::Open(): END Calling Close()\n");
    }

    // open nrp library and retrieve symbols
    if (!_library) _library = dlopen("librsnrpz.so", RTLD_NOW);
    if (!_library) 
        std::cout << "RF Calibration Fixture: ERROR: Unable to open power meter library." << std::endl;
    else {
        rsnrpz_GetSensorCount=(rsnrpz_GetSensorCountT)dlsym(_library,"rsnrpz_GetSensorCount");
        rsnrpz_GetSensorInfo=(rsnrpz_GetSensorInfoT)dlsym(_library,"rsnrpz_GetSensorInfo");
        rsnrpz_init=(rsnrpz_initT)dlsym(_library,"rsnrpz_init");
        rsnrpz_close = (rsnrpz_closeT)dlsym(_library,"rsnrpz_close");
        rsnrpz_setTimeout = (rsnrpz_setTimeoutT)dlsym(_library,"rsnrpz_setTimeout");
        rsnrpz_chan_reset=(rsnrpz_chan_resetT)dlsym(_library,"rsnrpz_chan_reset");
        rsnrpz_reset=(rsnrpz_resetT)dlsym(_library,"rsnrpz_reset");
        rsnrpz_chan_mode=(rsnrpz_chan_modeT)dlsym(_library,"rsnrpz_chan_mode");
        rsnrpz_trigger_setCount=(rsnrpz_trigger_setCountT)dlsym(_library,"rsnrpz_trigger_setCount");
        rsnrpz_chan_initiate=(rsnrpz_chan_initiateT)dlsym(_library,"rsnrpz_chan_initiate");
        rsnrpz_chan_isMeasurementComplete=(rsnrpz_chan_isMeasurementCompleteT)dlsym(_library,"rsnrpz_chan_isMeasurementComplete");
        rsnrpz_meass_fetchMeasurement=(rsnrpz_meass_fetchMeasurementT)dlsym(_library,"rsnrpz_meass_fetchMeasurement");
        rsnrpz_chan_setCorrectionFrequency = (rsnrpz_chan_setCorrectionFrequencyT)dlsym(_library,"rsnrpz_chan_setCorrectionFrequency");
        rsnrpz_chan_setContAvAperture = (rsnrpz_chan_setContAvApertureT)dlsym(_library,"rsnrpz_chan_setContAvAperture");
        rsnrpz_chan_setContAvSmoothingEnabled = (rsnrpz_chan_setContAvSmoothingEnabledT)dlsym(_library,"rsnrpz_chan_setContAvSmoothingEnabled");
        rsnrpz_avg_setCount = (rsnrpz_avg_setCountT)dlsym(_library,"rsnrpz_avg_setCount");
        rsnrpz_chans_zero = (rsnrpz_chans_zeroT)dlsym(_library,"rsnrpz_chans_zero");
        rsnrpz_chans_isZeroingComplete = (rsnrpz_chans_isZeroingCompleteT)dlsym(_library,"rsnrpz_chans_isZeroingComplete");
        rsnrpz_revision_query = (rsnrpz_revision_queryT)dlsym(_library,"rsnrpz_revision_query");
        rsnrpz_fw_version_check = (rsnrpz_fw_version_checkT)dlsym(_library,"rsnrpz_fw_version_check");
        rsnrpz_error_query = (rsnrpz_error_queryT)dlsym(_library,"rsnrpz_error_query");
        rsnrpz_avg_setAutoEnabled = (rsnrpz_avg_setAutoEnabledT) dlsym(_library, "rsnrpz_avg_setAutoEnabled");
        rsnrpz_avg_getAutoEnabled = (rsnrpz_avg_getAutoEnabledT) dlsym(_library, "rsnrpz_avg_getAutoEnabled");

        if (hlpr.debug()) hlpr.debug("LB_METER::Open(): checking funcptrs\n");
        if (!rsnrpz_GetSensorCount || 
            !rsnrpz_GetSensorInfo || 
            !rsnrpz_init || 
            !rsnrpz_close || 
            !rsnrpz_setTimeout || 
            !rsnrpz_chan_reset || 
            !rsnrpz_reset || 
            !rsnrpz_chan_mode || 
            !rsnrpz_trigger_setCount || 
            !rsnrpz_chan_initiate || 
            !rsnrpz_chan_isMeasurementComplete || 
            !rsnrpz_meass_fetchMeasurement || 
            !rsnrpz_chan_setCorrectionFrequency || 
            !rsnrpz_chan_setContAvAperture || 
            !rsnrpz_chan_setContAvSmoothingEnabled || 
            !rsnrpz_avg_setCount || 
            !rsnrpz_chans_zero || 
            !rsnrpz_chans_isZeroingComplete||
            !rsnrpz_revision_query ||
            !rsnrpz_error_query ||
            !rsnrpz_fw_version_check)
            {
                std::cout << "RF Calibration Fixture: ERROR: Unable to retrive all power meter library symbols." << std::endl;
                dlclose(_library);
                _library = NULL;
            }
    }
    if (_library) {
        int num_meters;
        int status;
        if (hlpr.debug()) hlpr.debug("LB_METER::Open(): About to call GetSensorCount(0, &num_meters)\n");
        if (status = (*rsnrpz_GetSensorCount)(0, &num_meters))
            std::cout << "RF Calibration Fixture: ERROR: Failed to probe power meters (" << status << ")." << std::endl;
        else if (num_meters == 0)
            std::cout << "RF Calibration Fixture: ERROR: No power meters found." << std::endl;
        else {
            for (int i = 1 ; i <= num_meters ; i++) {
                if (hlpr.debug()) hlpr.debug("LB_METER::Open(): About to enumerate Sensor %d\n", i);
                char name[256], type[256], serial[256];
                if (status = (*rsnrpz_GetSensorInfo)( 0, i, name, type, serial))
                    std::cout << "RF Calibration Fixture: ERROR: Unable to retrieve power meter #" << i << " info (" << status << ")." << std::endl;
                else {
                    // Match the meter to the serial number in the LB_INFO file 
                    // to determine if it's A1 or A2:
                    int  meter_index = 0;
                    if (!a2_serial.empty() && a2_serial == serial)
                        meter_index = 1;
                    else if (a1_serial != serial) {
                        std::cout << "RF Calibration Fixture: WARNING: Unknown power meter detected (S/N " << serial << ")."  << std::endl;
                        continue;
                    }  
                        
                    if (status = (*rsnrpz_init)(name, 1/*IDQuery*/, 1/*resetDevice*/, &_meter[meter_index]))
                        std::cout << "RF Calibration Fixture: ERROR: Failed to initialize power meter #" 
                                  << meter_index + 1 << " (" << status << ")." << std::endl;
                    else {
                        _serial[meter_index] = serial;
                        char buff[256]; buff[0]= 0;
                        int instr_err = 0;
                        int max_err = 10;
                        char fw_rev[256] = {""}, fw_min_rev[256] = {"0.0"};
                        if (status = (*rsnrpz_fw_version_check)(_meter[meter_index], 256, fw_rev, fw_min_rev, 0))
                            std::cout << "RF Calibration Fixture: ERROR: Failed to get firmware version from power meter #"
                                      << meter_index + 1 << " (" << status << ")." << std::endl;
                        else do {
                                if (status = (*rsnrpz_error_query)(_meter[meter_index], &instr_err, buff))
                                    std::cout << "RF Calibration Fixture: ERROR: Failed to check error messages from power meter #"
                                              << meter_index + 1 << " (" << status << ")." << std::endl;
                                if (instr_err)
                                    std::cout << "RF Calibration Fixture: power meter #" 
                                              << meter_index + 1 << ": Err " << instr_err << " \"" << buff << "\"" << std::endl;
                                --max_err;
                            } while (instr_err && max_err);
                        std::cout << "RF Calibration Fixture: Power meter " << type << " #" << meter_index + 1 
                                  << " S/N " << serial << " initialized (" << fw_rev << ")." << std::endl;
                    }
                }
            }
            if (!a1_serial.empty() && _meter[0] == 0) { 
                std::cout << "RF Calibration Fixture: ERROR: Power meter #1 not found (S/N " << a1_serial << ")."  << std::endl;
                return false;
            }
            if (!a2_serial.empty() && _meter[1] == 0) { 
                std::cout << "RF Calibration Fixture: ERROR: Power meter #2 not found (S/N " << a2_serial << ")."  << std::endl;
                return false;
            }
            if (hlpr.debug()) hlpr.debug("LB_METER::Open(): END Passing\n");
            return true;
        }
    }
    if (hlpr.debug()) hlpr.debug("LB_METER::Open(): END FAILING\n");
    return false;
}

void RS_NrpzPowerMeter::Close()
{
    Helper &hlpr(Helper::get());
    if (hlpr.debug()) hlpr.debug("LB_METER::Close(): START\n");
    if (_library) {
        // If meter has an error, may not be able to close/re-open it later
        int status;
        for (int i = 0 ; i < 2 ; i++)
            if (_meter[i])
                if (status = (*rsnrpz_reset)(_meter[i]))
                    std::cout << "RF Calibration Fixture: ERROR: Unable to reset power meter #" << i+1 << ". (" << status << ")." << std::endl;
        usleep(1000);
        
        for (int i = 0 ; i < 2 ; i++)
            if (_meter[i]) {
                if (status = (*rsnrpz_close)(_meter[i]))
                    std::cout << "RF Calibration Fixture: ERROR: Unable to close power meter #" << i+1 << ". (" << status << ")." << std::endl;
                else
                    std::cout << "RF Calibration Fixture: Power meter #" << i+1 << " closed." << std::endl;
                _meter[i] = 0;
                _serial[i] = "";
            }
        
#if 0
        // Calling rsnrpz_close(0) is recommended by Juergen Geltinger of R&S:
        //
        //      It is not an absolute MUST to utilize an
        //      rsnrpz_close(0). If everything is called in the correct
        //      sequence, the final rsnrpz_close() for every session would
        //      be sufficient. In a more complex application however, that
        //      can become complex. Therefore rsnrpz_close(0) exist, which
        //      discards all internal structures and cleans up properly.
        //
        // Therefore rsnrpz_close(0) may be able to clean up if something got messed
        // up in a previous run.  However, people sometimes use other power sensors
        // with the sensor and this call could clobber them, even if they were
        // running from an independent application.  In the interest of avoiding
        // that SPR, I have #if 0'd out this code in case we really need to
        // enable it later.
        if (status = (*rsnrpz_close)(0))
            std::cout << "RF Calibration Fixture: ERROR: Unable to close power meter library(0) (" << status << ")." << std::endl;
#endif
        dlclose(_library);
        _library = NULL;
        if (hlpr.debug()) hlpr.debug("LB_METER::Close(): Closed and nulled _library\n");
    }
    if (hlpr.debug()) hlpr.debug("LB_METER::Close(): END\n");
}

//------------------------------------------------------------------------------------------
bool RS_NrpzPowerMeter::Measure(double level, double frequency, int index)
{
    Helper &hlpr(Helper::get());
    if (hlpr.debug()) hlpr.debug("LB_METER::Measure(%.2f dBm, %.3fMHz, index %d): BEGIN\n", level, frequency*1e-6, index);
    unsigned int meter = _meter[index-1];
    if (meter) {
        int status;
        rsnrpz_setTimeout(3000);
        if (status = rsnrpz_chan_mode(meter, 1, RSNRPZ_SENSOR_MODE_CONTAV))
            std::cout << "RF Calibration Fixture: Unable to set power meter channel mode (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_trigger_setCount)(meter, 1, 1))
            std::cout << "RF Calibration Fixture: Unable to set power meter trigger count (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_chan_setContAvSmoothingEnabled)(meter, 1, 1))
            std::cout << "RF Calibration Fixture: Unable to enable power meter smoothing (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_chan_setCorrectionFrequency)(meter, 1, frequency))
            std::cout << "RF Calibration Fixture: Unable to set power meter correction frequency (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_chan_setContAvAperture)(meter, 1, level >= 0.0 ? 0.004 : 0.04))
            std::cout << "RF Calibration Fixture: Unable to set power meter aperture (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_avg_setCount)(meter, 1, (level >= 0 ? 1 : (level >= -35.0 ? 4 : (level >= -40.0 ? 8 : 16)))))
            std::cout << "RF Calibration Fixture: Unable to set power meter average count( " << status << ")" << std::endl;
        else if (status = (*rsnrpz_chan_initiate)(meter, 1))
            std::cout << "RF Calibration Fixture: Unable to initiate power meter measurement (" << status << ")" << std::endl;
        else {
            if (hlpr.debug()) hlpr.debug("LB_METER::Measure(): END Passing\n");
            return true;  
        }
    }
    else
        std::cout << "RF Calibration Fixture: Invalid power meter S/N" << std::endl;

    if (hlpr.debug()) hlpr.debug("LB_METER::Measure(): END FAIL\n");
    return false;
}

bool RS_NrpzPowerMeter::Measure(double level, double frequency, int averages, double aperture, int index)
{
    Helper &hlpr(Helper::get());
    if (hlpr.debug()) hlpr.debug("LB_METER::Measure(%.2f dBm, %.3fMHz, index %d): BEGIN\n", level, frequency*1e-6, index);
    unsigned int meter = _meter[index-1];
    if (meter) {
        int status;
        rsnrpz_setTimeout(3000);
        if (status = rsnrpz_chan_mode(meter, 1, RSNRPZ_SENSOR_MODE_CONTAV))
            std::cout << "RF Calibration Fixture: Unable to set power meter channel mode (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_trigger_setCount)(meter, 1, 1))
            std::cout << "RF Calibration Fixture: Unable to set power meter trigger count (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_chan_setContAvSmoothingEnabled)(meter, 1, 0))
            std::cout << "RF Calibration Fixture: Unable to enable power meter smoothing (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_chan_setCorrectionFrequency)(meter, 1, frequency))
            std::cout << "RF Calibration Fixture: Unable to set power meter correction frequency (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_chan_setContAvAperture)(meter, 1, aperture))
            std::cout << "RF Calibration Fixture: Unable to set power meter aperture (" << status << ")" << std::endl;
        else if (status = (*rsnrpz_avg_setCount)(meter, 1, averages))
            std::cout << "RF Calibration Fixture: Unable to set power meter average count( " << status << ")" << std::endl;
        else if (status = (*rsnrpz_chan_initiate)(meter, 1))
            std::cout << "RF Calibration Fixture: Unable to initiate power meter measurement (" << status << ")" << std::endl;
        else {
            if (hlpr.debug()) hlpr.debug("LB_METER::Measure(): END Passing\n");
            return true;  
        }
    }
    else
        std::cout << "RF Calibration Fixture: Invalid power meter S/N" << std::endl;

    if (hlpr.debug()) hlpr.debug("LB_METER::Measure(): END FAIL\n");
    return false;
}

bool RS_NrpzPowerMeter::Read(double& result, int index)
{
    Helper &hlpr(Helper::get());
    if (hlpr.debug()) hlpr.debug("LB_METER::Read(???dBm, index = %d): BEGIN\n", index);
    result = -110.0;
    int meter = _meter[index-1];
    if (meter) {
        int status;
        unsigned short complete = 0;
        int tries = 1500;
        while (!complete && tries--) {
            if (status = (*rsnrpz_chan_isMeasurementComplete)(meter, 1, &complete)) {
                std::cout << "RF Calibration Fixture: Failed to check power meter measurement completion (" << status << ")" << std::endl;
                return false;
            }
            if (!complete) 
                usleep(2000);
        }
        if (!complete)
            std::cout << "RF Calibration Fixture: Power meter measurement timeout" << std::endl;
        else if (status = (*rsnrpz_meass_fetchMeasurement)(meter, 1, &result)) {
            result = -110.0;
            std::cout << "RF Calibration Fixture: Unable to retrieve power meter measurement (" << status << ")" << std::endl;
        }
        else {
            result = (result < 1e-14 ? -110.0 : 10.0*log10(result)+30.0);
            if (hlpr.debug()) hlpr.debug("LB_METER::Read(%.2fdBm, index = %d): END Passing\n", result, index);
            return true;
        }
    }
    else
        std::cout << "RF Calibration Fixture: Invalid power meter S/N" << std::endl;
    if (hlpr.debug()) hlpr.debug("LB_METER::Read(): END FAIL\n");
    return false;
}

bool RS_NrpzPowerMeter::Zero()
{
    Helper &hlpr(Helper::get());
    if (hlpr.debug()) hlpr.debug("LB_METER::Zero(): BEGIN\n");
    int status;
    for (int i = 0 ; i < 2 ; i++)
        if (_meter[i])
            if (status = (*rsnrpz_chans_zero)(_meter[i])) {
                std::cout << "RF Calibration Fixture: ERROR: Failed to perform power meter (" << i << ") zeroing (" << status << ")" << std::endl;
                return false;
            }
    unsigned short done[2] = {!_meter[0], !_meter[1]};
    int tries = 60;
    while (!(done[0] && done[1]) && tries--) {
        usleep(500000);
        for (int i = 0 ; i < 2 ; i++)
      if (_meter[i] && !done[i])
          if (status = (*rsnrpz_chans_isZeroingComplete)(_meter[i], &done[i])) {
              std::cout << "RF Calibration Fixture: ERROR: Unable to verify power meter (" << i << ") zeroing completion (" << status << ")" << std::endl;
              return false;
          }
    }
    bool timeout = false;
    for (int i = 0 ; i < 2 ; i++)
        if (_meter[i] && !done[i]) {
            std::cout << "RF Calibration Fixture: ERROR: Meter (" << i << ") zeroing timed out" << std::endl;
            timeout = true;
        }
    if (hlpr.debug()) hlpr.debug("LB_METER::Zero(timeout = %d): END\n", timeout);
    return !timeout;
}
