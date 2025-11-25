#include "StdAfx.h"
#include "NrpSensor.h"
#include "../StepBusIo.h"
#include <math.h>
#include <unistd.h>

NrpSensor::~NrpSensor()
{
//	Close();
}

namespace{
    signed int avgcount = 4;
    double avgtime = 0.04; //s

}
 
void NrpSensor::Close()
{

  if(getenv("DEBUG_NRPSENSOR_DRIVER")) printf("\n\n -------------- NrpSensor::Close --------------  \n\n");
	if (session) 
	{
		(*rsnrpz_close)( session );
		session = 0;
#ifndef    WIN32
		dlclose(loadHandle);
#endif /* !WIN32 */
		loadHandle = 0;
	}
}

NrpSensor::NrpSensor()
{
	session = 0;
	loadHandle = 0;
}


STISTATUS NrpSensor::Open(int deviceNum)
{
#ifdef WIN32
	return STISTATUS_ERROR;
#else
  if(getenv("DEBUG_NRPSENSOR_DRIVER")) printf("\n\n -------------- NrpSensor::Open --------------  \n\n");

	loadHandle = dlopen(NRP_LIBRARY_NAME, RTLD_NOW);
	if (!loadHandle) 
	{
		session = 0;
		return STISTATUS_ERROR;
	}

	rsnrpz_GetSensorCount=(rsnrpz_GetSensorCountT)dlsym(loadHandle,"rsnrpz_GetSensorCount");
	rsnrpz_GetSensorInfo=(rsnrpz_GetSensorInfoT)dlsym(loadHandle,"rsnrpz_GetSensorInfo");
	rsnrpz_init=(rsnrpz_initT)dlsym(loadHandle,"rsnrpz_init");
	rsnrpz_revision_query=(rsnrpz_revision_queryT)dlsym(loadHandle,"rsnrpz_revision_query");
	rsnrpz_close = (rsnrpz_closeT)dlsym(loadHandle,"rsnrpz_close");
	rsnrpz_setTimeout = (rsnrpz_setTimeoutT)dlsym(loadHandle,"rsnrpz_setTimeout");
	rsnrpz_chan_reset=(rsnrpz_chan_resetT)dlsym(loadHandle,"rsnrpz_chan_reset");
	rsnrpz_chan_mode=(rsnrpz_chan_modeT)dlsym(loadHandle,"rsnrpz_chan_mode");
	rsnrpz_trigger_setCount=(rsnrpz_trigger_setCountT)dlsym(loadHandle,"rsnrpz_trigger_setCount");
	rsnrpz_avg_setEnabled=(rsnrpz_avg_setEnabledT)dlsym(loadHandle,"rsnrpz_avg_setEnabled");
	rsnrpz_chan_initiate=(rsnrpz_chan_initiateT)dlsym(loadHandle,"rsnrpz_chan_initiate");
	rsnrpz_chan_isMeasurementComplete=(rsnrpz_chan_isMeasurementCompleteT)dlsym(loadHandle,"rsnrpz_chan_isMeasurementComplete");
	rsnrpz_meass_fetchMeasurement=(rsnrpz_meass_fetchMeasurementT)dlsym(loadHandle,"rsnrpz_meass_fetchMeasurement");
	rsnrpz_meass_readMeasurement = (rsnrpz_meass_readMeasurementT)dlsym(loadHandle,"rsnrpz_meass_readMeasurement");
	rsnrpz_chan_setCorrectionFrequency = (rsnrpz_chan_setCorrectionFrequencyT)dlsym(loadHandle,"rsnrpz_chan_setCorrectionFrequency");
	rsnrpz_range_setRange=(rsnrpz_range_setRangeT)dlsym(loadHandle,"rsnrpz_range_setRange");
	rsnrpz_range_setAutoEnabled = (rsnrpz_range_setAutoEnabledT)dlsym(loadHandle,"rsnrpz_range_setAutoEnabled");
	rsnrpz_chan_setContAvAperture = (rsnrpz_chan_setContAvApertureT)dlsym(loadHandle,"rsnrpz_chan_setContAvAperture");
	rsnrpz_chan_setContAvSmoothingEnabled = (rsnrpz_chan_setContAvSmoothingEnabledT)dlsym(loadHandle,"rsnrpz_chan_setContAvSmoothingEnabled");
	rsnrpz_avg_setCount = (rsnrpz_avg_setCountT)dlsym(loadHandle,"rsnrpz_avg_setCount");
	rsnrpz_error_message = (rsnrpz_error_messageT)dlsym(loadHandle,"rsnrpz_error_message");
	rsnrpz_chans_zero = (rsnrpz_chans_zeroT)dlsym(loadHandle,"rsnrpz_chans_zero");
	rsnrpz_chans_isZeroingComplete = (rsnrpz_chans_isZeroingCompleteT)dlsym(loadHandle,"rsnrpz_chans_isZeroingComplete");

	if (!
		rsnrpz_GetSensorCount || !
		rsnrpz_GetSensorInfo || !
		rsnrpz_init || !
		rsnrpz_revision_query || !
		rsnrpz_close || !
		rsnrpz_setTimeout || !
		rsnrpz_chan_reset || !
		rsnrpz_chan_mode || !
		rsnrpz_trigger_setCount || !
		rsnrpz_avg_setEnabled || !
		rsnrpz_chan_initiate || !
		rsnrpz_chan_isMeasurementComplete || !
		rsnrpz_meass_fetchMeasurement || !
		rsnrpz_meass_readMeasurement || !
		rsnrpz_chan_setCorrectionFrequency || !
		rsnrpz_range_setRange || !
		rsnrpz_range_setAutoEnabled || !
		rsnrpz_chan_setContAvAperture || !
		rsnrpz_chan_setContAvSmoothingEnabled || !
		rsnrpz_avg_setCount || !
    rsnrpz_error_message || !
		rsnrpz_chans_zero || !
		rsnrpz_chans_isZeroingComplete
		) 
	{
		dlclose(loadHandle);	
		loadHandle = 0;
		session = 0;
		return STISTATUS_ERROR;
	}

	return OpenDriver(deviceNum);
#endif
}


STISTATUS NrpSensor::OpenDriver(int deviceNum)
{
	if (!loadHandle)
		return STISTATUS_ERROR;

	bool debugFlag = getenv("DEBUG_NRPSENSOR_DRIVER");
	if(debugFlag) 
	    printf("\n\n -------------- NrpSensor::OpenDriver %d:%d --------------  \n\n", session, session2);
	if (session) 
	{
        (*rsnrpz_close)( session );
		session = 0;
	}
	if (session2) 
	{
        (*rsnrpz_close)( session2 );
		session2 = 0;
	}


	if (!session) 
	{
		signed int numSensors;
		if((*rsnrpz_GetSensorCount)( 0, &numSensors) ) 
		{
			session = 0;
			return STISTATUS_ERROR;
		}
		if (debugFlag)
		    printf("Sensor Count %d\n", numSensors);

		if (numSensors < 1)
		{ // no sensors found
			session = 0;
			return STISTATUS_ERROR;
		}
		if (numSensors > 1)
		{ // multiple sensors found lets initialize both

			char   szSensorName[  256 ];
			char   szSensorType[  256 ];
			char   szSensorSN[    256 ];
			(*rsnrpz_GetSensorInfo)( 0, 1, szSensorName, szSensorType, szSensorSN );
      if(getenv("DEBUG_NRPSENSOR_DRIVER")) printf("\n 1) szSensorName = %s szSensorType= %s  szSensorSN= %s \n", szSensorName,szSensorType, szSensorSN );
			if ((*rsnrpz_init)( szSensorName, 1, 1, &session ))
			{ 
				session = 0;
				return STISTATUS_ERROR;
			}
      strcpy(sensorSN[0], szSensorSN);  // store the serial number for the measure
      if(getenv("DEBUG_NRPSENSOR_DRIVER")) printf(" 1) session =  %d \n", session );


      //Sensor #2
			(*rsnrpz_GetSensorInfo)( 0, 2, szSensorName, szSensorType, szSensorSN );

      signed int lErr = (*rsnrpz_init)( szSensorName, 1, 1, &session2 );
      if(lErr !=0){
        char szMessage[256];
        (*rsnrpz_error_message)(session2, lErr, szMessage);
         printf(" Error occured initializing second meter : %s\n ",  szMessage);
      }
    strcpy(sensorSN[1] , szSensorSN);   // store the serial number for the measure
    if(getenv("DEBUG_NRPSENSOR_DRIVER")) printf(" 2) szSensorName = %s szSensorType= %s  szSensorSN= %s \n ", szSensorName,szSensorType, szSensorSN );
    if(getenv("DEBUG_NRPSENSOR_DRIVER")) printf(" 2) session2 =  %d \n \n", session2 );




		}else{

			char   szSensorName[  256 ];
			char   szSensorType[  256 ];
			char   szSensorSN[    256 ];

			(*rsnrpz_GetSensorInfo)( 0, 1, szSensorName, szSensorType, szSensorSN );

			if ((*rsnrpz_init)( szSensorName, 1, 1, &session ))
			{ 
				session = 0;
				return STISTATUS_ERROR;
			}
      strcpy(sensorSN[0], szSensorSN);   // store the serial number for the measure
      if(getenv("DEBUG_NRPSENSOR_DRIVER")) printf("\n 1) szSensorName = %s szSensorType= %s  szSensorSN= %s \n", szSensorName,szSensorType, szSensorSN );
      if(getenv("DEBUG_NRPSENSOR_DRIVER"))  printf(" 1) session =  %d \n", session );
		}
	}

	return STISTATUS_OK;
}

STISTATUS NrpSensor::ZeroPowerMeter(const char* mySn)
{
		signed int numSensors;
    unsigned int mySession;
    bool debugMode = false;
    if(getenv("DEBUG_NRPSENSOR_DRIVER")) 
    {
      debugMode = true;
      printf("\n\n -------------- NrpSensor::ZeroPowerMeter --------------  \n\n");
    }
		if((*rsnrpz_GetSensorCount)( 0, &numSensors) ) 
		{
			session = 0;
			return STISTATUS_ERROR;
		}

		if (numSensors < 1)
		{ // no sensors found
			session = 0;
			return STISTATUS_ERROR;
		}
    
  // ------------------------------------------------
  //  here we need to figure out which power meter to talk to.  We read this from the loadboard.
  //  for the RF32 autocal lb there will be 2 meters and certain ports will use one meter vs the other

  if(strcmp(mySn,"") != 0)
  {
    if(strcmp(sensorSN[1] , mySn) == 0){
      mySession = session2;
      if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
    }
    else {
      mySession = session;
      if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
    }
  }
  else {
    mySession = session;
    if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
  }
  
  // ------------------------------------------------

	if (!mySession)
		return STISTATUS_ERROR;
 
    signed int status;
		char message[256];    
				
    if (status = (*rsnrpz_chans_zero)(mySession))
		{
			(*rsnrpz_error_message)(mySession, status, message);
			printf(" Error during meter 1 zeroing : %s\n ",  message);
			return STISTATUS_ERROR;
		}

		bool done = false;
		short tries = 0;
		while (!done)
		{
			usleep(500000);
			unsigned short done1;
			if (status = (*rsnrpz_chans_isZeroingComplete)(mySession, &done1))
			{
				char szMessage[256];
				(*rsnrpz_error_message)(mySession, status, message);
				printf(" Error during meter 1 zeroing check : %s\n ", message);
				return STISTATUS_ERROR;
			}
 
			done = (done1) || (++tries) > 60;
		}
		if (tries > 60)
		{
			printf(" Timeout during meter zeroing\n");
			return STISTATUS_ERROR;
		}
    
    return STISTATUS_OK;
}

STISTATUS NrpSensor::Reset()
{
	if (!session)
		return STISTATUS_ERROR;
  if(getenv("DEBUG_NRPSENSOR_DRIVER"))  printf("\n\n -------------- NrpSensor::Reset --------------  \n\n");
  
  if ((*rsnrpz_chan_reset)( session, CH1 ))
		return STISTATUS_ERROR;
//	else
//		return STISTATUS_OK;
  if(session2)
  {
    if ((*rsnrpz_chan_reset)( session2, CH1 ))
		return STISTATUS_ERROR;
	else
		return STISTATUS_OK;
  }
    
    return STISTATUS_OK;
}


#define RSNRPZ_SENSOR_MODE_CONTAV                   0
#define RSNRPZ_SENSOR_MODE_BUF_CONTAV               1
#define RSNRPZ_SENSOR_MODE_TIMESLOT                 2
#define RSNRPZ_SENSOR_MODE_BURST                    3
#define RSNRPZ_SENSOR_MODE_SCOPE                    4
#define RSNRPZ_SENSOR_MODE_TIMEGATE                 5
#define RSNRPZ_SENSOR_MODE_CCDF                     6
#define RSNRPZ_SENSOR_MODE_PDF                      7



static double Watt2dBm( double dW )
{
	if ( dW < 1.0e-14 )
        return -110.0;
    
    return 10.0 * log10( dW ) + 30.0;
}


STISTATUS NrpSensor::Measure(double freq, double level, double& result)
{
  return Measure(freq, level, result, "");
}

STISTATUS NrpSensor::Measure(double freq, double level, double& result, const char* mySn )
{

	unsigned int mySession;
	bool debugMode = false;
	if(getenv("DEBUG_NRPSENSOR_DRIVER")) debugMode = true;
  // ------------------------------------------------
  //  here we need to figure out which power meter to talk to.  We read this from the loadboard.
  //  for the RF32 autocal lb there will be 2 meters and certain ports will use one meter vs the other

  if(debugMode)  printf("Inside NrpSensor::Measure" );
  if(strcmp(mySn,"") != 0)
  {
    if(strcmp(sensorSN[1] , mySn) == 0){
      mySession = session2;
      if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
    }
    else {
      mySession = session;
      if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
    }
  }
  else {
    mySession = session;
    if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
  }
  
  // ------------------------------------------------

	if (!mySession)
		return STISTATUS_ERROR;

    rsnrpz_setTimeout( 3000 );

	signed int status;
	status = (*rsnrpz_chan_mode)( mySession, CH1, RSNRPZ_SENSOR_MODE_CONTAV );

    /* Set the trigger count. One 'init:imm' command causes trigger:count results
       if we set the trigger count to the buffer size, an 'init:immediate' will
       fill the sensor buffer with results and causes the sensor to transmit the results
    */
    status = (*rsnrpz_trigger_setCount)( mySession, CH1, 1 );  

    /* disable averaging for fast measurements */
    //status = (*rsnrpz_avg_setEnabled)( mySession, CH1, 0 );

    // If manual ranging of the NRP-Z11/Z21 series Power sensors
    // shall be checked, the following code could be enabled:

    /* disable autoranging */
	//status = (*rsnrpz_range_setAutoEnabled)( mySession, CH1, 0 );
    //status = (*rsnrpz_range_setRange)( mySession, CH1, level ); 

	if((*rsnrpz_chan_setContAvSmoothingEnabled)( mySession, CH1, 1))
  {
     printf(" Error rsnrpz_chan_setContAvSmoothingEnabled mySession = %d \n", mySession);
    return STISTATUS_ERROR;
  }
  
	if((*rsnrpz_chan_setCorrectionFrequency)( mySession, CH1, freq))
  {
     printf(" Error rsnrpz_chan_setCorrectionFrequency mySession = %d \n", mySession);
    return STISTATUS_ERROR;
  }
  
	//signed int avgcount = 4;
	//double avgtime = 0.04; //s

	if ( level >= 0.0 ) // F5
	{
		avgcount = 1;
		avgtime = 0.004;
	}
	else if ( level >= -35.0 ) // F4
	{
		avgcount = 4;
		avgtime = 0.04;
	}
	else if ( level >= -40.0 ) // F3
	{
		avgcount = 8;
		avgtime = 0.04;
	}
	else if ( level >= -55.0 ) // F2
	{
		avgcount = 16;
		avgtime = 0.04;
	}
	else // F1
	{
		avgcount = 16;
		avgtime = 0.04;
	}


	if( (*rsnrpz_chan_setContAvAperture)( mySession, CH1, avgtime)) // 40ms averaging
  {
     printf(" Error rsnrpz_chan_setContAvAperture mySession = %d \n", mySession);
    return STISTATUS_ERROR;
  }
	if((*rsnrpz_avg_setCount)( mySession, CH1, avgcount)) // 40ms averaging
  {
     printf(" Error rsnrpz_avg_setCount mySession = %d \n", mySession);
    return STISTATUS_ERROR;
  }	

    /* start the measurement */
	status = (*rsnrpz_chan_initiate)( mySession, CH1 );
	if (status)
		return STISTATUS_ERROR;

	// 300 ms timeout
	//status = (*rsnrpz_meass_readMeasurement)( mySession, CH1, 5000, &result );

//    unsigned short usComplete = 0;
//    int tries = 20;
//    while ( usComplete == 0 && !status && tries--)
//    {
//      status =  (*rsnrpz_chan_isMeasurementComplete)( mySession, CH1, &usComplete );
//      if (usComplete == 0) usleep(200);
//    }
    
    unsigned short complete = false;
    int tries = avgcount+1;
    float sleeptime = avgtime*10e6;
    while (!complete && tries--) {
            if (status = (*rsnrpz_chan_isMeasurementComplete)(mySession, 1, &complete)) {
                std::cout << "RF Calibration Fixture: Failed to check power meter measurement completion (" << status << ")" << std::endl;
                return STISTATUS_ERROR;
            }
            if (!complete) 
                usleep(sleeptime);
        }
    

    /* fetch the result */
    if (!status)
        status = (*rsnrpz_meass_fetchMeasurement)( mySession, CH1, &result );

    // result is in Watts, use Watt2Dbm to convert
    result =  Watt2dBm(result);
    if (status) 
    {
        if(debugMode) 
        printf(" Error reading a power meter measurement mySession = %d \n", mySession);
        return STISTATUS_ERROR;
    }
    if(debugMode) printf(" Measurement initiated on mySession = %d \n", mySession);
    return STISTATUS_OK;
}

 

STISTATUS NrpSensor::InitiateMeasure(double freq, double level, const char* mySn )
{

	unsigned int mySession;
	bool debugMode = false;
	if(getenv("DEBUG_NRPSENSOR_DRIVER")) debugMode = true;
 
  // ------------------------------------------------
  //  here we need to figure out which power meter to talk to.  We read this from the loadboard.
  //  for the RF32 autocal lb there will be 2 meters and certain ports will use one meter vs the other
          
  if(debugMode)  printf("Inside NrpSensor::InitiateMeasure" );
  

  if(strcmp(mySn,"") != 0)
  {
    if(strcmp(sensorSN[1] , mySn) == 0){
      mySession = session2;
      if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
    }
    else {
      mySession = session;
      if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
    }
  }
  else {
    mySession = session;
    if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
  }
  
  // ------------------------------------------------

	if (!mySession)
		return STISTATUS_ERROR;

    rsnrpz_setTimeout( 3000 );

	signed int status;
	status = (*rsnrpz_chan_mode)( mySession, CH1, RSNRPZ_SENSOR_MODE_CONTAV );

    /* Set the trigger count. One 'init:imm' command causes trigger:count results
       if we set the trigger count to the buffer size, an 'init:immediate' will
       fill the sensor buffer with results and causes the sensor to transmit the results
    */
    status = (*rsnrpz_trigger_setCount)( mySession, CH1, 1 );  

    /* disable averaging for fast measurements */
    //status = (*rsnrpz_avg_setEnabled)( mySession, CH1, 0 );

    // If manual ranging of the NRP-Z11/Z21 series Power sensors
    // shall be checked, the following code could be enabled:

    /* disable autoranging */
	//status = (*rsnrpz_range_setAutoEnabled)( mySession, CH1, 0 );
    //status = (*rsnrpz_range_setRange)( mySession, CH1, level); 
    
	if((*rsnrpz_chan_setContAvSmoothingEnabled)( mySession, CH1, 1))
  {
     printf(" Error rsnrpz_chan_setContAvSmoothingEnabled mySession = %ld \n", mySession);
    return STISTATUS_ERROR;
  }    
	if((*rsnrpz_chan_setCorrectionFrequency)( mySession, CH1, freq))
  {
     printf(" Error rsnrpz_chan_setCorrectionFrequency mySession = %ld \n", mySession);
    return STISTATUS_ERROR;
  }     
      
    
    

	if ( level >= 0.0 ) // F5
	{
		avgcount = 1;
		avgtime = 0.004;
        

	}
    /*test range*/
    else if( level >= -16.0){
        avgcount = 2; 
        avgtime = 0.01;
    }
    else if( level >= -30.0){
        avgcount = 3;
        avgtime = 0.02;
    }
    /*^^test range ^^*/
	else if ( level >= -35.0 ) // F4
	{
        
		avgcount = 4;
		avgtime = 0.02;
	}
	else if ( level >= -40.0 ) // F3
	{
		avgcount = 8;
		avgtime = 0.04;
	}
	else if ( level >= -55.0 ) // F2
	{
		avgcount = 16;
		avgtime = 0.04;
	}
	else // F1
	{
		avgcount = 16;
		avgtime = 0.04;
	}


	if((*rsnrpz_chan_setContAvAperture)( mySession, CH1, avgtime)) // 40ms averaging
  {
     printf(" Error rsnrpz_chan_setContAvAperture mySession = %ld \n", mySession);
    return STISTATUS_ERROR;
  }   
  if((*rsnrpz_avg_setCount)( mySession, CH1, avgcount)) // 40ms averaging
  {
     printf(" Error rsnrpz_chan_setContAvAperture mySession = %ld \n", mySession);
    return STISTATUS_ERROR;
  } 	

    /* start the measurement */
	status = (*rsnrpz_chan_initiate)( mySession, CH1 );
	if (status)
	{
	   if(debugMode) printf(" Error initiating a power meter measurement mySession = %d \n", mySession);  //SPR 161389
		return STISTATUS_ERROR;
    }
    
    return STISTATUS_OK;
}

STISTATUS NrpSensor::ReadMeasure(double& result, const char* mySn )
{

	unsigned int mySession;
	bool debugMode = false;
  STISTATUS ststatus = STISTATUS_ERROR;
	if(getenv("DEBUG_NRPSENSOR_DRIVER")) debugMode = true;
  // ------------------------------------------------
  //  here we need to figure out which power meter to talk to.  We read this from the loadboard.
  //  for the RF32 autocal lb there will be 2 meters and certain ports will use one meter vs the other

  if(debugMode)  printf("Inside NrpSensor::ReadMeasure" );
  if(strcmp(mySn,"") != 0)
  {
    if(strcmp(sensorSN[1] , mySn) == 0){
      mySession = session2;
      if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
    }
    else {
      mySession = session;
      if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
    }
  }
  else {
    mySession = session;
    if(debugMode)  printf(" mySn = %s    : sensorSN[0] = %s  ; sensorSN[1] = %s  \n", mySn, sensorSN[0], sensorSN[1]);
  }
  
 
  // ------------------------------------------------
    unsigned short usComplete = 0;
    signed int status = 0;

//  int tries = 20;
//	while ( usComplete == 0 && !status && tries--)
//	{
//	  status =  (*rsnrpz_chan_isMeasurementComplete)( mySession, CH1, &usComplete );
//	  if (usComplete == 0) usleep(20000);
//	}
	/*
	  int tries = (avgcount>2)? avgcount: 2;
    float sleeptime = (avgtime>0.004)? avgtime*10e6: 5000;
    */
    unsigned short complete = false;
    float sleeptime = 1000;
    int tries = (avgcount+5) * (avgtime*10e6) / sleeptime + 10;
    
    while (!complete && tries--) {
        if (status = (*rsnrpz_chan_isMeasurementComplete)(mySession, 1, &complete)) {
            std::cout << "RF Calibration Fixture: Failed to check power meter measurement completion (" << status << ")" << std::endl;
            return STISTATUS_ERROR;
        }
            
        if (!complete) 
            usleep(sleeptime);
    }

    /* fetch the result */
    if (!status)
        status = (*rsnrpz_meass_fetchMeasurement)( mySession, CH1, &result );

    // result is in Watts, use Watt2Dbm to convert
    result =  Watt2dBm(result);
    if (status) 
    {
        if(debugMode) printf(" Error reading a power meter measurement mySession = %lu \n", mySession);
        ststatus = STISTATUS_ERROR;
    }
    else 
    {
        ststatus = STISTATUS_OK;
    }

    return ststatus;
}

 
/*
STISTATUS NrpSensor::Open(int deviceNum = 0)
{
	loadHandle = dlopen(NRP_LIBRARY_NAME,RTLD_NOW);
	if (!loadHandle) 
	{
		session = 0;
		return STISTATUS_ERROR;
	}

	NrpOpenDriver=(NrpOpenDriverType)dlsym(loadHandle,"NrpOpenDriver");
	NrpCloseDriver=(NrpCloseDriverType)dlsym(loadHandle,"NrpCloseDriver");
	NrpLockDeviceList=(NrpLockDeviceListType)dlsym(loadHandle,"NrpLockDeviceList");
	NrpGetDeviceListLength=(NrpGetDeviceListLengthType)dlsym(loadHandle,"NrpGetDeviceListLength");
	NrpGetDeviceInfo = (NrpGetDeviceInfoType)dlsym(loadHandle,"NrpGetDeviceInfo");
	NrpGetResourceName=(NrpGetResourceNameType)dlsym(loadHandle,"NrpGetResourceName");
	NrpOpenSensor=(NrpOpenSensorType)dlsym(loadHandle,"NrpOpenSensor");
	NrpCloseSensor=(NrpCloseSensorType)dlsym(loadHandle,"NrpCloseSensor");
	NrpSendCommand=(NrpSendCommandType)dlsym(loadHandle,"NrpSendCommand");
	NrpGetData=(NrpGetDataType)dlsym(loadHandle,"NrpGetData");
	NrpGetFloatResult=(NrpGetFloatResultType)dlsym(loadHandle,"NrpGetFloatResult");
	NrpGetStringResultLength=(NrpGetStringResultLengthType)dlsym(loadHandle,"NrpGetStringResultLength");
	NrpGetStringResult=(NrpGetStringResultType)dlsym(loadHandle,"NrpGetStringResult");
	NrpEmptyAllBuffers=(NrpEmptyAllBuffersType)dlsym(loadHandle,"NrpEmptyAllBuffers");
	NrpGetError=(NrpGetErrorType)dlsym(loadHandle,"NrpGetError");
	NrpEmptyErrorQueue=(NrpEmptyErrorQueueType)dlsym(loadHandle,"NrpEmptyErrorQueue");
	NrpGetErrorText=(NrpGetErrorTextType)dlsym(loadHandle,"NrpGetErrorText");
	NrpClearDevice=(NrpClearDeviceType)dlsym(loadHandle,"NrpClearDevice");

	if (!
		NrpOpenDriver || !
		NrpCloseDriver || !
		NrpLockDeviceList || !
		NrpGetDeviceListLength || !
		NrpGetDeviceInfo || !
		NrpGetResourceName || !
		NrpOpenSensor || !
		NrpCloseSensor || !
		NrpSendCommand || !
		NrpGetData || !
		NrpGetFloatResult || !
		NrpGetStringResultLength || !
		NrpGetStringResult || !
		NrpEmptyAllBuffers || !
		NrpGetError || !
		NrpEmptyErrorQueue || !
		NrpGetErrorText || !
		NrpClearDevice 
		) 
	{
		dlclose(loadHandle);
		loadHandle = NULL;
		session = 0;
		return STISTATUS_ERROR;
	}

	return OpenDriver(deviceNum);
}


STISTATUS NrpSensor::OpenDriver(int deviceNum = 0)
{
	if (!loadHandle)
		return STISTATUS_ERROR;

	if (session) 
	{
		(*NrpCloseDriver)();
		session = 0;
	}

	if (!session) 
	{
		(*NrpOpenDriver)();
		long    lListEntries;
		long    lIsConnected;
		char    szName[ 128 ];
		char    szType[ 128 ];
		char    szModel[ 128 ];
		char    szSerial[ 128 ];
		char    szDescriptor[ 256 ];
	
		memset( szDescriptor, 0, sizeof( szDescriptor ) );
	
		(*NrpLockDeviceList)();
		(*NrpGetDeviceListLength)( &lListEntries );
	
		for ( long l = 0; l < lListEntries; l++ )
		{
			(*NrpGetDeviceInfo)( l, szName, szType, szSerial, &lIsConnected );
			strcpy( szModel, szType );
	
			if ( lIsConnected != 0 )
				(*NrpGetResourceName)( l, szDescriptor, 256 );
		}
	
		long lError = (*NrpOpenSensor)( "*", &session );
	
		if ( lError != NRP_SUCCESS )
		{
			//printf ( "Cannot open an NRP Sensor...\n" );
			(*NrpCloseDriver)();
			session = 0;
			return STISTATUS_ERROR;
		}
	}

    // Discard all messages for the Sensor
    (*NrpEmptyAllBuffers)( session );
/
    // Now sending some reasonable settings to the Sensor
    NrpSendCommand( lSession, "*idn?",                    1000 );   // Identification
    NrpSendCommand( lSession, "sens:func \"power:avg\"",  1000 );   // Power-Average mode
    NrpSendCommand( lSession, "sens:aver:count 2048",     1000 );   // Setting depth of Avg Filter
    NrpSendCommand( lSession, "sens:aver:stat on",        1000 );   // Setting Avg Filter ON
    NrpSendCommand( lSession, "sens:pow:avg:aper 10e-6",  1000 );   // Aperture time 10 microsec
    NrpSendCommand( lSession, "sens:aux minmax",          1000 );   // We want Min/Max values also
    NrpSendCommand( lSession, "trig:sour imm",            1000 );   // Immediate trigger
/

    return STISTATUS_OK;
}

STISTATUS NrpSensor::WriteCommand(char* command, int length)
{
	if (!session) 
		return STISTATUS_ERROR;

	long result = (*NrpSendCommand)(session, command, length);
	if (result == NRP_SUCCESS)
		return STISTATUS_OK;
	else
		return STISTATUS_ERROR;
}

STISTATUS NrpSensor::ReadString(char* command, int length)
{
	if (!session) 
		return STISTATUS_ERROR;

    long            dataType = -1L;
    long            groupNo  = -1L;
    long            paramNo  = -1L;


	long result = NrpGetData( session, &dataType, &groupNo, &paramNo );
	if (result != NRP_SUCCESS) 
		return STISTATUS_ERROR;

	if (dataType != DATA_STRING) 
		return STISTATUS_ERROR;

	long count = (*NrpGetStringResult)( session, NULL, 0 );

	if (count >= length) 
		count = length - 1;

	result = (*NrpGetStringResult)( session, command, count );
	command[count] = 0;

	if (result != NRP_SUCCESS) 
		return STISTATUS_ERROR;

    return STISTATUS_OK;
}

STISTATUS NrpSensor::ReadFloat(float& data)
{
	if (!session) 
		return STISTATUS_ERROR;

    long            dataType = -1L;
    long            groupNo  = -1L;
    long            paramNo  = -1L;


	long result = NrpGetData( session, &dataType, &groupNo, &paramNo );
	if (result != NRP_SUCCESS) 
		return STISTATUS_ERROR;

	if (dataType != DATA_STRING) 
		return STISTATUS_ERROR;

	long count = (*NrpGetStringResult)( session, NULL, 0 );

	if (count >= length) 
		count = length - 1;

	result = (*NrpGetStringResult)( session, command, count );
	command[count] = 0;

	if (result != NRP_SUCCESS) 
		return STISTATUS_ERROR;

    return STISTATUS_OK;
}
*/

/*
typedef long (*NrpOpenDriverType)(void);
typedef long (*NrpCloseDriverType)(void);
typedef long (*NrpLockDeviceListType)(void);
typedef long (*NrpGetDeviceListLengthType)(long *pLength);
typedef long (*NrpGetDeviceInfoType)(long index,char name[],char type[],char serial[],long *pIsConnected);
typedef long (*NrpGetResourceNameType)(long index,char resource[],unsigned int maxLen);
typedef long (*NrpOpenSensorType)(const char *resourceDescriptor,long *pHandle);
typedef long (*NrpCloseSensorType)(long session);
typedef long (*NrpSendCommandType)(long session,const char *command,long timeout);
typedef long (*NrpGetDataType)(long session,long *pBlockType,long *pGroupNr,long *paramNr);
typedef long (*NrpGetFloatResultType)(long session,float *pFloatVal1,float *pFloatVal2,float *pFloatVal3);
//extern long NrpGetLongResult(long session,long *pLongVal1,long *pLongVal2,long *pLongVal3);
//extern long NrpGetBitfieldResult(long session,long *pBitVal1,long *pBitVal2,long *pBitVal3);
typedef long (*NrpGetStringResultLengthType)(long session,long *size);
typedef long (*NrpGetStringResultType)(long session,char *pBuffer,long size);
typedef long (*NrpEmptyAllBuffersType)(long session);
typedef long (*NrpGetErrorType)(long session,long *pError);
typedef long (*NrpEmptyErrorQueueType)(long session);
typedef long (*NrpGetErrorTextType)(long errorcode,char pBuffer[],long size);
typedef long (*NrpClearDeviceType)(long session);
*/
/*
	NrpOpenDriverType NrpOpenDriver;
	NrpCloseDriverType NrpCloseDriver;
	NrpLockDeviceListType NrpLockDeviceList;
	NrpGetDeviceListLengthType NrpGetDeviceListLength;
	NrpGetDeviceInfoType NrpGetDeviceInfo;
	NrpGetResourceNameType NrpGetResourceName;
	NrpOpenSensorType NrpOpenSensor;
	NrpCloseSensorType NrpCloseSensor;
	NrpSendCommandType NrpSendCommand;
	NrpGetDataType NrpGetData;
	NrpGetFloatResultType NrpGetFloatResult;
	NrpGetStringResultLengthType NrpGetStringResultLength;
	NrpGetStringResultType NrpGetStringResult;
	NrpEmptyAllBuffersType NrpEmptyAllBuffers;
	NrpGetErrorType NrpGetError;
	NrpEmptyErrorQueueType NrpEmptyErrorQueue;
	NrpGetErrorTextType NrpGetErrorText;
	NrpClearDeviceType NrpClearDevice;
*/


