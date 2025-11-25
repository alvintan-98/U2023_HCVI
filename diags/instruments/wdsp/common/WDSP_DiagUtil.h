#pragma once

/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_DiagUtil.h
//
// Purpose: Utility functions for use by WDSP diags.
//
// History:
//          02/01/2019 Eric Lau Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "genericDlog.h"            // for class GenericDlog
#include "dev/PinSupport.h"         // for UTL::PinML
#include "include/dev/UnisonDriver.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "DCVDatalog.h"
#include "rssgs.h"

#define MAX_RESOURCES_PER_SEGMENT 4

class utl_IPinML;			// forward
namespace LTXC {
    namespace Core {
        class HWContext;  // forward
        class Resource;
    }
}
namespace UTL {
class PinML;        // forward
class FloatM1D;     // forward
}

namespace DCV {
  enum checkerMode {
    // Values correspond to integers used in the XML files, for task parameter
    // DcvMode.
    checker = 1,
    calibrate = 2,
    verify = 3,
  };
}

const int kayakChan = 0;
const int settleTime = 1000; // uSec

static const std::string statusSailboatAnyBusy ("DIG_PRBS23_BUSY,DIG_CAPTURE_BUSY,DIG_DDR_BIST_BUSY,DIG_CLK_FREQ_BUSY,UTP_READ_BUSY,DIG_SPI_BUSY");
const int usTimeoutMaxBusy(100000); // large timeout, never should occur unless FW is broken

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
typedef signed int  (*rsnrpz_chan_setCorrectionFrequencyT)(unsigned int instrumentHandle,signed int channel,double frequency);
typedef signed int  (*rsnrpz_chan_setContAvApertureT)(unsigned int instrumentHandle,signed int channel, double contAvAperture);
typedef signed int  (*rsnrpz_chan_setContAvSmoothingEnabledT) (unsigned int instrumentHandle,signed int channel, unsigned short contAvSmoothing);
typedef signed int  (*rsnrpz_avg_setCountT)(unsigned int instrumentHandle, signed int channel,signed int count);
typedef signed int  (*rsnrpz_chans_zeroT)(unsigned int instrumentHandle);
typedef signed int  (*rsnrpz_chans_isZeroingCompleteT)(unsigned int instrumentHandle, unsigned short* zeroingComplete);       
typedef signed int  (*rsnrpz_revision_queryT)(unsigned int instrumentHandle, char* driverRev, char* firmwareRev);
typedef signed int  (*rsnrpz_fw_version_checkT)(unsigned int instrumentHandle, int sizeFirmwareRev, char* firmwareRev, char* minFirmwareRev, int dummy);
typedef signed int  (*rsnrpz_error_queryT)(unsigned int instrumentHandle, int *err, char *msg);

class WDSPDcvUtil {
    public:
        static bool sailStatusPoller(LTXC::Core::HWContext &hwc, LTXC::Core::Resource rsrc);
        static bool sailPoller(LTXC::Core::HWContext &hwc, LTXC::Core::Resource rsrc, std::string busyFlag);
        static bool kayakStatusPoller(LTXC::Core::HWContext &hwc, LTXC::Core::Resource rsrc);
        // Returns an equivalent PinML and IPinML for Dig pins from the input pin list iPins.
        static void getDigAPins(const utl_IPinML &iPins, UTL::PinML &digAPins, utl_IPinML &digAiPins);
        // Returns an equivalent PinML and IPinML for Dig pins from the input pin list iPins.
        static void getDigASegPins(const utl_IPinML &iPins, UTL::PinML &digASeg1Pins, UTL::PinML &digASeg2Pins, utl_IPinML &digASeg1iPins, utl_IPinML &digASeg2iPins);
        // Returns an equivalent PinML and IPinML for Even Dig pins from the input pin list iPins.
        static void getDigEvenAPins(const utl_IPinML &iPins, UTL::PinML &digAPins, utl_IPinML &digAiPins);

        // Used for Sysref Alignment checker
        static void SysrefSineCapture(const utl_IPinML &iPins, int samples, FloatS2D& data);

        // The following data collection methods are used in the performance verifies
        static void SquareWaveCapture(const utl_IPinML &iPins, FloatS2D &capAryNoisy, FloatS2D &capAryClean, bool plotData);
        // 100 MHz sinewave is only available on chans 2 and 4 of the WDSP board only
        static void SinewaveDirectCapture(const utl_IPinML &iPins, FloatS2D &capAry, FloatS2D &spectrumAry, bool plotData, bool disableSignal);
        static void SinewaveDecimatedIQCapture(const utl_IPinML &iPins, double adcClkRate, FloatS2D &capAry, bool plotData);
        
        static void DoCapture(const utl_IPinML &iPins, double adcClkRate, unsigned decimation, unsigned samples, FloatS2D &capAry, bool plotData, bool isComplex, double ftw=0);        
        static void DoCapture(const utl_PinSRec &srec, double adcClkRate, unsigned decimation, unsigned samples, FloatS2D &capAry, bool plotData, bool isComplex, double ftw=0);        

        static int FindNegZeroCrossing(FloatS1D inAry); // Returns negative zero crossing of waveform
        static int FindPosZeroCrossing(FloatS1D inAry); // Returns positive zero crossing of waveform

        static void GetVohVolLevels(FloatS1D inputData, unsigned binCount, unsigned len, double &voh, double &vol);
        static void Get20and80PerRiseTimeIdxs(FloatS1D inputData, double voh, double vol, int &vohIdx, int &volIdx);
        static void Get20and80PerFallTimeIdxs(FloatS1D inputData, double voh, double vol, int &vohIdx, int &volIdx);

        static void ScalarComplexMultiply(FloatS1D inAry1, FloatS1D inAry2, UnsignedS offset2, UnsignedS increment2, 
                                               FloatS1D outAry, UnsignedS offset3, UnsignedS increment3, UnsignedS length );

        static void DumpCaptureS1D(const FloatS1D &fresult1D, const char* fileName);

        static void Connect100MHzSineWave(const utl_IPinML &iPins, bool connect);
        static void Connect100MHzSquareWave(const utl_IPinML &iPins, bool connect);
        static void ConnectSMA(const utl_IPinML &iPins, bool connect);

        static ViStatus rssgsInit(int genSlot, ViSession &handle, std::string &genSerialnum);

        static bool ApplySourceCal(double freq, std::string genSerialNum, double &calFactor, bool verbose);

        static void Init(const utl_IPinML &iPins);

        // This DLog() method provides PinML support for use with a pin list
        // (multiple pins).
        // Usage Notes:
        // -> This differs from the UnisonDlog::Dlog method because it uses
        //    getInstrRelativeId() to get the channel (resource) number.
        // -> The size of the SV 'value' array should match the size of the PinML,
        //    but DLog() will datalog gracefully if they do not match.  It is not
        //    treated as an error condition.
        // -> Auto-increment of testID will increment once, not once per pin.
        // -> IntS1D and UnsignedS1D are also allowed for 'value', and will be
        //    datalogged as either integer or double, according to the DLOG_UNIT_ENUM.
        // -> This is intended for use only with driver functions that return
        //    Unison structured variable results as data arrays.  When using this
        //    version of DLog, be sure that you do not alter the test setups as you
        //    iterate from one pin to the next.  You must not defeat the purpose of
        //    DCV breakpoints.  This is the responsibility of the diag developer,
        //    not the datalogger.
        // For further comments, see GenericDlog::DLog().

        static bool DLog( int                   testINumber,
                          const utl_IPinML      &pins,
                          UTL::FloatS1D         value,
                          double                expected,
                          double                loLimit,
                          double                hiLimit,
                          DCV::DLOG_SCALE_ENUM  displayScaling,
                          DCV::DLOG_UNIT_ENUM   baseUnit,
                          const char*           comment,
                          int                   numDigits = DCV::DlogDefaultPrecision,
                          DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
                     );
        // Similar to above, but will use different limits for -1817 and -1801
        // WDSP boards
        static bool DLog( int                   testINumber,
            const utl_IPinML      &pins,
            UTL::FloatS1D         value,
            double                expected1801,
            double                loLimit1801,
            double                hiLimit1801,
            double                expected1817,
            double                loLimit1817,
            double                hiLimit1817,
            DCV::DLOG_SCALE_ENUM  displayScaling,
            DCV::DLOG_UNIT_ENUM   baseUnit,
            const char*           comment,
            int                   numDigits = DCV::DlogDefaultPrecision,
            DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
            );

        // Write plot data array to a text file, in preparation for executing gnuplot.
        // Args:
        //     xyArray[cols][chans] - col 0 is X axis data, cols 1 - N are Y data.
        //              InArray[0][...] are the x-axis points.
        //              InArray[1][...] are the y-axis points for channel 1
        //              InArray[2][...] are the y-axis points for channel 2
        //              etc.
        //     Headers - labels for each series in the plot, which will appear in the 
        //               legend.  Headers[0] is for X data (not in legend)
        //     outFileName - Linux file where text data will be stored (suggest
        //                   absolute path with /tmp prefix).
        //     delimiter - delimiter between data columns in text file (suggest "\t")
        static void WriteSVArray(UTL::FloatS2D xyArray, UTL::StringS1D headers,
            std::string outFileName, UTL::StringS delimiter);

        // Compose a gnuplot command string , in preparation for calling gnuplot.
        // Args:
        //     xyArray - as described in WriteSVArray
        //     style   - whether to use lines, points, or a hybrid plot style
        //     outFileName - Linux file where text data will be stored 
        //     useY2Axis - two individually scaled y-axis (default to false)
        //     numOfY2Axis - num of Y2-Axis data (default to 1, must be the
        //     last n data points)
        static std::string composePlotCmd(UTL::FloatS2D xyArray,
            std::string outFileName, int style,
            StringS1D headers, bool useY2Axis=false,
            int numOfY2Axis=1);

        // A convenience function that will plot data in a new window (and a
        // separate process) using GNUplot.  Pre-requisites:  must call
        // WriteSVArray or equivalent, and composePlotCmd or equivalent.
        // Args:
        //     cmd      - plot command string (see composePlotCmd)
        //     fileName - text file where plot data are stored.
        //     xLabel   - label (sub-title) for x-axis
        //     yLabel   - label (sub-title) for y-axis
        //     title    - chart title, appears at top
        //     logX     - if true, use logarthmic scaling on x-axis
        //     logY     - if true, use logarthmic scaling on y-axis
        //     xMin    - min value to display on x-axis
        //     xMax    - max value to display on x-axis
        //     y1Min    - min value to display on y1-axis
        //     y1Max    - max value to display on y1-axis
        //     y2Label  - if not empty string, use 2 y-axis
        //     nopersist  - if true, plot will only show for a split
        //                sec(useful for saving data, without multiple plots needing to
        //                be closed)
        //     y2Min    - min value to display on y2-axis
        //     y2Max    - max value to display on y2-axis
        //     autoscaleX
        static void xyPlot(const char * cmd, const char * fileName,
            const char * xLabel, const char * yLabel,
            const char * title,
            bool logX, bool logY,
            double xMin, double xMax,
            double y1Min, double y1Max,
            const char * y2Label="",
            bool nopersist=false,
            double y2Min=0, 
            double y2Max=0,
            bool autoScaleX=false,
            bool autoscaleY1=false,
            bool autoscaleY2=false,
            bool logY2=false);

    private:
        static int Rotate(int shift, FloatS1D &inAry); // Rotate the waveform by shift amount

};

class PowerMeter
{
  public:
      PowerMeter();
      ~PowerMeter();
      bool Open();
      void Close();
      bool Read(double& result);
      bool Measure(const double level, const double frequency);
      bool Zero();
      bool Initiated() { return _library; }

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

  private:
      void* _library;
      unsigned int _meter;
      std::string _serial;
};
