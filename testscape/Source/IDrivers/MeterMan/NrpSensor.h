#include "../GIDrivers.h"

#ifndef WIN32
#include <dlfcn.h>
#endif

//#define NRP_LIBRARY_NAME "nrplib.so"
#define NRP_LIBRARY_NAME "librsnrpz.so"
#define CH1         1


typedef signed int  (*rsnrpz_GetSensorCountT)( unsigned int iDummyHandle, signed int *piCount );
typedef signed int  (*rsnrpz_GetSensorInfoT)( 
                      unsigned int      iDummyHandle,
                      signed int        iChannel,
                      char  *pszSensorName,
                      char  *pszSensorType,
                      char  *pszSensorSerial );

typedef signed int  (*rsnrpz_initT)(           char* resourceName,
                                         unsigned short IDQuery,
                                         unsigned short resetDevice,
                                         unsigned int *instrumentHandle );

typedef signed int  (*rsnrpz_revision_queryT) (unsigned int instrumentHandle,
                                         char  instrumentDriverRevision[],
                                         char  firmwareRevision[]);

typedef signed int  (*rsnrpz_closeT) (unsigned int instrumentHandle);

typedef signed int  (*rsnrpz_setTimeoutT)(    unsigned int  ulNewTimo );

typedef signed int  (*rsnrpz_chan_resetT) (unsigned int instrumentHandle, signed int channel);

typedef signed int  (*rsnrpz_chan_modeT) (unsigned int instrumentHandle, signed int channel,
                                    signed int measurementMode);

typedef signed int  (*rsnrpz_trigger_setCountT) (unsigned int instrumentHandle,
                                           signed int channel, signed int triggerCount);
typedef signed int  (*rsnrpz_avg_setEnabledT) (unsigned int instrumentHandle,
                                         signed int channel, unsigned short averaging);
typedef signed int  (*rsnrpz_chan_initiateT) (unsigned int instrumentHandle,
                                        signed int channel);
typedef signed int  (*rsnrpz_chan_isMeasurementCompleteT) (unsigned int instrumentHandle,
                                                     signed int channel,
                                                     unsigned short* measurementComplete);
typedef signed int  (*rsnrpz_meass_fetchMeasurementT) (unsigned int instrumentHandle,
                                                 signed int channel,
                                                 double* measurement);

typedef signed int  (*rsnrpz_meass_readMeasurementT) (unsigned int instrumentHandle,
                                                signed int channel, signed int timeout_ms,
                                                double* measurement);


typedef signed int  (*rsnrpz_chan_setCorrectionFrequencyT) (unsigned int instrumentHandle,
                                                      signed int channel,
                                                      double frequency);
typedef signed int  (*rsnrpz_range_setRangeT) (unsigned int instrumentHandle,
                                         signed int channel, signed int range);

typedef signed int  (*rsnrpz_range_setAutoEnabledT) (unsigned int instrumentHandle,
											 signed int channel, unsigned short autoRange);

typedef signed int  (*rsnrpz_chan_setContAvApertureT) (unsigned int instrumentHandle,
                                                 signed int channel, double contAvAperture);

typedef signed int  (*rsnrpz_chan_setContAvSmoothingEnabledT) (unsigned int instrumentHandle,
                                                         signed int channel, unsigned short contAvSmoothing);

typedef signed int  (*rsnrpz_avg_setCountT) (unsigned int instrumentHandle, signed int channel,
                                       signed int count);

typedef signed int  (*rsnrpz_error_messageT) (unsigned int instrumentHandle, signed int error,
                                       char *msg);

typedef signed int  (*rsnrpz_chans_zeroT) (unsigned int instrumentHandle);
typedef signed int  (*rsnrpz_chans_isZeroingCompleteT) (unsigned int instrumentHandle, unsigned short* zeroingComplete);       

class NrpSensor
{
public:
	NrpSensor();
	STISTATUS Open(int deviceNum = 0);
	//STISTATUS WriteCommand(char* command, int length);
	//STISTATUS ReadString(char* command, int length);
	//STISTATUS ReadFloat(float& data);
  STISTATUS ZeroPowerMeter(const char* sn);
	STISTATUS Reset();
	STISTATUS Measure(double freq, double level, double& result);
	STISTATUS Measure(double freq, double level, double& result, const char* serialNum);
	STISTATUS InitiateMeasure(double freq, double level, const char* mySn );
	STISTATUS ReadMeasure(double& result, const char* mySn );
	void Close();
	~NrpSensor();
protected:
	rsnrpz_GetSensorCountT rsnrpz_GetSensorCount;
	rsnrpz_GetSensorInfoT rsnrpz_GetSensorInfo;
	rsnrpz_initT rsnrpz_init;
	rsnrpz_revision_queryT rsnrpz_revision_query;
	rsnrpz_closeT rsnrpz_close;
	rsnrpz_setTimeoutT rsnrpz_setTimeout;
	rsnrpz_chan_resetT rsnrpz_chan_reset;
	rsnrpz_chan_modeT rsnrpz_chan_mode;
	rsnrpz_trigger_setCountT rsnrpz_trigger_setCount;
	rsnrpz_avg_setEnabledT rsnrpz_avg_setEnabled;
	rsnrpz_chan_initiateT rsnrpz_chan_initiate;
	rsnrpz_chan_isMeasurementCompleteT rsnrpz_chan_isMeasurementComplete;
	rsnrpz_meass_fetchMeasurementT rsnrpz_meass_fetchMeasurement;
	rsnrpz_meass_readMeasurementT rsnrpz_meass_readMeasurement;
	rsnrpz_chan_setCorrectionFrequencyT rsnrpz_chan_setCorrectionFrequency;
	rsnrpz_range_setRangeT rsnrpz_range_setRange;
	rsnrpz_range_setAutoEnabledT rsnrpz_range_setAutoEnabled;
	rsnrpz_chan_setContAvApertureT rsnrpz_chan_setContAvAperture;
	rsnrpz_chan_setContAvSmoothingEnabledT rsnrpz_chan_setContAvSmoothingEnabled;
	rsnrpz_avg_setCountT rsnrpz_avg_setCount;
	rsnrpz_error_messageT rsnrpz_error_message;
	rsnrpz_chans_zeroT rsnrpz_chans_zero;
	rsnrpz_chans_isZeroingCompleteT rsnrpz_chans_isZeroingComplete;
  
	unsigned int session;
	unsigned int session2;
	void * loadHandle;
	char sensorSN[2][256];

	STISTATUS OpenDriver(int deviceNum = 0);
};

