//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmBoard.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// 2007-04-03 jvf   SPR 113322 - created
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <values.h>

#include "DctmBoard.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define DCTM_CAL_VERSION 2


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmCalibration
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmCalibration
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DctmCalibration::DctmCalibration ()
{
  // dc
  for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
  {
    // dc source
    for (short diff = 0 ; diff < DCTM_DSRC_DIFF_MODE_NUM ; diff++)
    {
      for (short range = 0 ; range < DCTM_DSRC_RANGE_NUM ; range++)
      {
        SetDCSrcGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, DCTM_CAL_DSRC_GAIN_NOM);
        SetDCSrcGainUser(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, DCTM_CAL_DSRC_GAIN_NOM);
        SetDCSrcOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, DCTM_CAL_DSRC_OFFSET_NOM);
        SetDCSrcOffsetUser(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, DCTM_CAL_DSRC_OFFSET_NOM);
        SetDCSrcMatchGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, DCTM_CAL_DSRC_MATCH_GAIN_NOM);
        for (short step = 0 ; step < DCTM_CAL_DSRC_LINEARITY_STEPS ; step++)
          SetDCSrcLinearity(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, step, DCTM_CAL_DSRC_LINEARITY_NOM);
      }
      SetDCSrcOffsetGain(pin, (DCTM_DSRC_DIFF_MODE)diff, DCTM_CAL_DSRC_OFFSET_GAIN_NOM);
      SetDCSrcOffsetOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, DCTM_CAL_DSRC_OFFSET_OFFSET_NOM);
      SetDCSrcCMRRCode(pin, (DCTM_DSRC_DIFF_MODE)diff, DCTM_CAL_DSRC_CMRR_CODE_NOM);
    }

    // dc measure
    for (short side = 0 ; side < DCTM_DMSR_SIDE_NUM ; side++)
      for (short range = 0 ; range < DCTM_DMSR_RANGE_NUM ; range++)
      {
        SetDCMsrGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, DCTM_CAL_DMSR_GAIN_NOM);
        SetDCMsrOffset(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, DCTM_CAL_DMSR_OFFSET_NOM);
        SetDCMsrCommonModeGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, DCTM_CAL_DMSR_CM_GAIN_NOM);
      }
  }

  // dc temperature
  SetDCTemperatureSetPoint(DCTM_CAL_DC_TEMP_SET_POINT_NOM);


  // ac
  for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
    SetACSrcFrequency(frequency, frequency * DCTM_ASRC_FREQUENCY_MAX / DCTM_ASRC_FREQ_NUM);
  for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_DIRECT_NUM ; frequency++)
    SetACMsrFrequencyDirect(frequency, frequency * DCTM_ASRC_FREQUENCY_MAX / DCTM_AMSR_FREQ_DIRECT_NUM);
  for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_NULL_NUM ; frequency++)
    SetACMsrFrequencyNull(frequency, frequency * DCTM_ASRC_FREQUENCY_MAX / DCTM_AMSR_FREQ_NULL_NUM);
  for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
  {
    // ac source
    for (short filter = 0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; filter++)
      for (short direction = 0 ; direction < DCTM_ASRC_DIRECTION_NUM ; direction++)
        for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
        {
          SetACSrcNotchGain(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic, DCTM_CAL_ASRC_NOTCH_GAIN_NOM);
          SetACSrcNotchPhase(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic, DCTM_CAL_ASRC_NOTCH_PHASE_NOM);
        }
    for (short range = 0 ; range < DCTM_ASRC_RANGE_NUM ; range++)
      for (short connection = 0 ; connection < DCTM_ASRC_CONN_NUM ; connection++)
      {
        SetACSrcOffsetGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, DCTM_CAL_ASRC_OFFSET_GAIN_NOM);
        SetACSrcOffsetOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, DCTM_CAL_ASRC_OFFSET_OFFSET_NOM);
        SetACSrcCMRRCode(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, DCTM_CAL_ASRC_CMRR_CODE_NOM);
        for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
        {
          SetACSrcGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, DCTM_CAL_ASRC_GAIN_NOM);
          SetACSrcOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, DCTM_CAL_ASRC_OFFSET_NOM);
          SetACSrcPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, DCTM_CAL_ASRC_PHASE_NOM);
          for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
          {
            SetACSrcHarmonicGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic, DCTM_CAL_ASRC_HARMONIC_GAIN_NOM);
            SetACSrcHarmonicPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic, DCTM_CAL_ASRC_HARMONIC_PHASE_NOM);
          }
        }
        for (short notch = 0 ; notch < DCTM_ASRC_NOTCH_CAL_NUM ; notch++)
          for (short amplitude = 0 ; amplitude < DCTM_ASRC_AMPLITUDE_NUM ; amplitude++)
            for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
            {
              SetACSrcHarmonicCorrectionGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic, DCTM_CAL_ASRC_HARMONIC_CORRECTION_GAIN_NOM);
              SetACSrcHarmonicCorrectionPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic, DCTM_CAL_ASRC_HARMONIC_CORRECTION_PHASE_NOM);
            }
      }

    // ac measure
    for (short range = 0 ; range < DCTM_AMSR_RANGE_NUM ; range++)
      for (short filter = 0 ; filter < DCTM_AMSR_FILTER_NUM ; filter++)
      {
        for (short conn = 0 ; conn < DCTM_AMSR_CONN_DIRECT_NUM ; conn++)
          for (short freq = 0 ; freq < DCTM_AMSR_FREQ_DIRECT_NUM ; freq++)
          {
            SetACMsrDirectGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, DCTM_CAL_AMSR_DIRECT_GAIN_NOM);
            SetACMsrDirectOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, DCTM_CAL_AMSR_DIRECT_OFFSET_NOM);
            SetACMsrDirectPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, DCTM_CAL_AMSR_DIRECT_PHASE_NOM);
          }
        for (short conn = 0 ; conn < DCTM_AMSR_CONN_NULL_NUM ; conn++)
          for (short freq = 0 ; freq < DCTM_AMSR_FREQ_NULL_NUM ; freq++)
          {
            SetACMsrNullGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, DCTM_CAL_AMSR_NULL_GAIN_NOM);
            SetACMsrNullOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, DCTM_CAL_AMSR_NULL_OFFSET_NOM);
            SetACMsrNullPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, DCTM_CAL_AMSR_NULL_PHASE_NOM);
          }
      }
  }

  // ac notch
  for (short filter = 0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; filter++)
    for (short direction = 0 ; direction < DCTM_ASRC_DIRECTION_NUM ; direction++)
      SetACSrcNotchFrequency((DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, filter == DCTM_ASRC_NOTCH_1KHZ ? DCTM_CAL_ASRC_NOTCH_1KHZ_NOM : DCTM_CAL_ASRC_NOTCH_10KHZ_NOM);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Serialize
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//IMPLEMENT_SERIAL (DctmCalibration, CObject, 0x0001)
void DctmCalibration::Serialize(CArchive& ar)
{
    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "DctmCalibration::Serialize:  ENTERING\n");
        fflush(fp);
    }

  // out
  if (ar.IsStoring())
  { 
    // version
    ar << OEMTESTER_VERSION + DCTM_CAL_VERSION;

    // dc
    for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
    {
      // dc source
      for (short diff = 0 ; diff < DCTM_DSRC_DIFF_MODE_NUM ; diff++)
      {
        for (short range = 0 ; range < DCTM_DSRC_RANGE_NUM ; range++)
        {
          ar << GetDCSrcGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range);
          ar << GetDCSrcOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range);
          ar << GetDCSrcMatchGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range);
          for (short step = 0 ; step < DCTM_CAL_DSRC_LINEARITY_STEPS ; step++)
            ar << GetDCSrcLinearity(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, step);
        }
        ar << GetDCSrcOffsetGain(pin, (DCTM_DSRC_DIFF_MODE)diff);
        ar << GetDCSrcOffsetOffset(pin, (DCTM_DSRC_DIFF_MODE)diff);
        ar << GetDCSrcCMRRCode(pin, (DCTM_DSRC_DIFF_MODE)diff);
      }

      // dc measure
      for (short side = 0 ; side < DCTM_DMSR_SIDE_NUM ; side++)
        for (short range = 0 ; range < DCTM_DMSR_RANGE_NUM ; range++)
        {
          ar << GetDCMsrGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range);
          ar << GetDCMsrOffset(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range);
          ar << GetDCMsrCommonModeGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range);
        }
    }

    // temperature
    double setpoint = GetDCTemperatureSetPoint();
    if( pwrUpDebug ) fprintf(fp, "DctmCalibration::Serialize:  Save to calfile setpoint=%f\n",setpoint);
    if( pwrUpDebug ) fflush(fp);

    ar << setpoint;

    // ac
    for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
      ar << GetACSrcFrequency(frequency);
    for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_DIRECT_NUM ; frequency++)
      ar << GetACMsrFrequencyDirect(frequency);
    for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_NULL_NUM ; frequency++)
      ar << GetACMsrFrequencyNull(frequency);
    for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
    {
      // source
      for (short filter = 0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; filter++)
        for (short direction = 0 ; direction < DCTM_ASRC_DIRECTION_NUM ; direction++)
          for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
          {
            ar << GetACSrcNotchGain(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic);
            ar << GetACSrcNotchPhase(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic);
          }
      for (short range = 0 ; range < DCTM_ASRC_RANGE_NUM ; range++)
        for (short connection = 0 ; connection < DCTM_ASRC_CONN_NUM ; connection++)
        {
          ar << GetACSrcOffsetGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection);
          ar << GetACSrcOffsetOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection);
          ar << GetACSrcCMRRCode(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection);
          for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
          {
            ar << GetACSrcGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency);
            ar << GetACSrcOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency);
            ar << GetACSrcPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency);
            for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
            {
              ar << GetACSrcHarmonicGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic);
              ar << GetACSrcHarmonicPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic);
            }
          }
          for (short notch = 0 ; notch < DCTM_ASRC_NOTCH_CAL_NUM ; notch++)
            for (short amplitude = 0 ; amplitude < DCTM_ASRC_AMPLITUDE_NUM ; amplitude++)
              for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
              {
                ar << GetACSrcHarmonicCorrectionGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic);
                ar << GetACSrcHarmonicCorrectionPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic);
              }
        }

      // measure
      for (short range = 0 ; range < DCTM_AMSR_RANGE_NUM ; range++)
        for (short filter = 0 ; filter < DCTM_AMSR_FILTER_NUM ; filter++)
        {
          for (short conn = 0 ; conn < DCTM_AMSR_CONN_DIRECT_NUM ; conn++)
            for (short freq = 0 ; freq < DCTM_AMSR_FREQ_DIRECT_NUM ; freq++)
            {
              ar << GetACMsrDirectGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq);
              ar << GetACMsrDirectOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq);
              ar << GetACMsrDirectPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq);
            }
          for (short conn = 0 ; conn < DCTM_AMSR_CONN_NULL_NUM ; conn++)
            for (short freq = 0 ; freq < DCTM_AMSR_FREQ_NULL_NUM ; freq++)
            {
              ar << GetACMsrNullGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq);
              ar << GetACMsrNullOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq);
              ar << GetACMsrNullPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq);
            }
        }
    }

    // ac notch
    for (short filter = 0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; filter++)
      for (short direction = 0 ; direction < DCTM_ASRC_DIRECTION_NUM ; direction++)
        ar << GetACSrcNotchFrequency((DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction);
  }

  // in
  else
  {
    // version
    double dbl_factor;
    unsigned short int_factor;
    int version;
    ar >> version;
    if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DCTM_CAL_VERSION)
      MakeFileError ("Dctm Board Calibration", OEMTESTER_VERSION + DCTM_CAL_VERSION, version);

    // dc
    for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
    {
      // dc source
      for (short diff = 0 ; diff < DCTM_DSRC_DIFF_MODE_NUM ; diff++)
      {
        for (short range = 0 ; range < DCTM_DSRC_RANGE_NUM ; range++)
        {
          ar >> dbl_factor; SetDCSrcGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, dbl_factor);
          ar >> dbl_factor; SetDCSrcOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, dbl_factor);
          ar >> dbl_factor; SetDCSrcMatchGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, dbl_factor);
          for (short step = 0 ; step < DCTM_CAL_DSRC_LINEARITY_STEPS ; step++)
          {
            ar >> dbl_factor; SetDCSrcLinearity(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, step, dbl_factor);
          }
        }
        ar >> dbl_factor; SetDCSrcOffsetGain(pin, (DCTM_DSRC_DIFF_MODE)diff, dbl_factor);
        ar >> dbl_factor; SetDCSrcOffsetOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, dbl_factor);
        ar >> int_factor; SetDCSrcCMRRCode(pin, (DCTM_DSRC_DIFF_MODE)diff, int_factor);
      }

      // dc measure
      for (short side = 0 ; side < DCTM_DMSR_SIDE_NUM ; side++)
        for (short range = 0 ; range < DCTM_DMSR_RANGE_NUM ; range++)
        {
          ar >> dbl_factor; SetDCMsrGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, dbl_factor);
          ar >> dbl_factor; SetDCMsrOffset(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, dbl_factor);
          ar >> dbl_factor; SetDCMsrCommonModeGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, dbl_factor);
        }
    }

    // temperature
    ar >> dbl_factor; 
    if( pwrUpDebug ) fprintf(fp, "DctmCalibration::Serialize:  Retrieve from calfile setpoint=%f\n",dbl_factor);
    if( pwrUpDebug ) fflush(fp);

    SetDCTemperatureSetPoint(dbl_factor);

    // ac
    if ((version & 0x000000FF) >= DCTM_CAL_VERSION)
    {
      for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
      {
        ar >> dbl_factor; SetACSrcFrequency(frequency, dbl_factor);
      }
      for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_DIRECT_NUM ; frequency++)
      {
        ar >> dbl_factor; SetACMsrFrequencyDirect(frequency, dbl_factor);
      }
      for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_NULL_NUM ; frequency++)
      {
        ar >> dbl_factor; SetACMsrFrequencyNull(frequency, dbl_factor);
      }
      for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
      {
        // ac source
        for (short filter = 0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; filter++)
          for (short direction = 0 ; direction < DCTM_ASRC_DIRECTION_NUM ; direction++)
            for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
            {
              ar >> dbl_factor; SetACSrcNotchGain(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic, dbl_factor);
              ar >> dbl_factor; SetACSrcNotchPhase(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic, dbl_factor);
            }
        for (short range = 0 ; range < DCTM_ASRC_RANGE_NUM ; range++)
          for (short connection = 0 ; connection < DCTM_ASRC_CONN_NUM ; connection++)
          {
            ar >> dbl_factor; SetACSrcOffsetGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, dbl_factor);
            ar >> dbl_factor; SetACSrcOffsetOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, dbl_factor);
            ar >> int_factor; SetACSrcCMRRCode(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, int_factor);
            for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
            {
              ar >> dbl_factor; SetACSrcGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, dbl_factor);
              ar >> dbl_factor; SetACSrcOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, dbl_factor);
              ar >> dbl_factor; SetACSrcPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, dbl_factor);
              for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
              {
                ar >> dbl_factor; SetACSrcHarmonicGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic, dbl_factor);
                ar >> dbl_factor; SetACSrcHarmonicPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic, dbl_factor);
              }
            }
            for (short notch = 0 ; notch < DCTM_ASRC_NOTCH_CAL_NUM ; notch++)
              for (short amplitude = 0 ; amplitude < DCTM_ASRC_AMPLITUDE_NUM ; amplitude++)
                for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
                {
                  ar >> dbl_factor; SetACSrcHarmonicCorrectionGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic, dbl_factor);
                  ar >> dbl_factor; SetACSrcHarmonicCorrectionPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic, dbl_factor);
                }
          }

        // acmeasure
        for (short range = 0 ; range < DCTM_AMSR_RANGE_NUM ; range++)
          for (short filter = 0 ; filter < DCTM_AMSR_FILTER_NUM ; filter++)
          {
            for (short conn = 0 ; conn < DCTM_AMSR_CONN_DIRECT_NUM ; conn++)
              for (short freq = 0 ; freq < DCTM_AMSR_FREQ_DIRECT_NUM ; freq++)
              {
                ar >> dbl_factor; SetACMsrDirectGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, dbl_factor);
                ar >> dbl_factor; SetACMsrDirectOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, dbl_factor);
                ar >> dbl_factor; SetACMsrDirectPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, dbl_factor);
              }
            for (short conn = 0 ; conn < DCTM_AMSR_CONN_NULL_NUM ; conn++)
              for (short freq = 0 ; freq < DCTM_AMSR_FREQ_NULL_NUM ; freq++)
              {
                ar >> dbl_factor; SetACMsrNullGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, dbl_factor);
                ar >> dbl_factor; SetACMsrNullOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, dbl_factor);
                ar >> dbl_factor; SetACMsrNullPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, dbl_factor);
              }
          }
      }

      // ac notch
      for (short filter = 0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; filter++)
        for (short direction = 0 ; direction < DCTM_ASRC_DIRECTION_NUM ; direction++)
        {
          ar >> dbl_factor; SetACSrcNotchFrequency((DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, filter == DCTM_ASRC_NOTCH_1KHZ ? DCTM_CAL_ASRC_NOTCH_1KHZ_NOM : DCTM_CAL_ASRC_NOTCH_10KHZ_NOM);
        }
    }
  }

    if( pwrUpDebug )
    {
        fprintf(fp, "DctmCalibration::Serialize:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DctmCalibration& DctmCalibration::operator = (const DctmCalibration& source)
{
  // dc
  for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
  {
    // dc source
    for (short diff = 0 ; diff < DCTM_DSRC_DIFF_MODE_NUM ; diff++)
    {
      for (short range = 0 ; range < DCTM_DSRC_RANGE_NUM ; range++)
      {
        SetDCSrcGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, source.GetDCSrcGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range));
        SetDCSrcGainUser(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, source.GetDCSrcGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range));
        SetDCSrcOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, source.GetDCSrcOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range));
        SetDCSrcOffsetUser(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, source.GetDCSrcOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range));
        SetDCSrcMatchGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, source.GetDCSrcMatchGain(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range));
        for (short step = 0 ; step < DCTM_CAL_DSRC_LINEARITY_STEPS ; step++)
          SetDCSrcLinearity(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, step, source.GetDCSrcLinearity(pin, (DCTM_DSRC_DIFF_MODE)diff, (DCTM_DSRC_RANGE)range, step));
      }
      SetDCSrcOffsetGain(pin, (DCTM_DSRC_DIFF_MODE)diff, source.GetDCSrcOffsetGain(pin, (DCTM_DSRC_DIFF_MODE)diff));
      SetDCSrcOffsetOffset(pin, (DCTM_DSRC_DIFF_MODE)diff, source.GetDCSrcOffsetOffset(pin, (DCTM_DSRC_DIFF_MODE)diff));
      SetDCSrcCMRRCode(pin, (DCTM_DSRC_DIFF_MODE)diff, source.GetDCSrcCMRRCode(pin, (DCTM_DSRC_DIFF_MODE)diff));
    }

    // dc measure
    for (short side = 0 ; side < DCTM_DMSR_SIDE_NUM ; side++)
      for (short range = 0 ; range < DCTM_DMSR_RANGE_NUM ; range++)
      {
        SetDCMsrGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, source.GetDCMsrGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range));
        SetDCMsrOffset(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, source.GetDCMsrOffset(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range));
        SetDCMsrCommonModeGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range, source.GetDCMsrCommonModeGain(pin, (DCTM_DMSR_SIDE)side, (DCTM_DMSR_RANGE)range));
      }
  }

  // temperature
  SetDCTemperatureSetPoint(source.GetDCTemperatureSetPoint());

  // ac
  for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
    SetACSrcFrequency(frequency, source.GetACSrcFrequency(frequency));
  for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_DIRECT_NUM ; frequency++)
    SetACMsrFrequencyDirect(frequency, source.GetACMsrFrequencyDirect(frequency));
  for (short frequency = 0 ; frequency < DCTM_AMSR_FREQ_NULL_NUM ; frequency++)
    SetACMsrFrequencyNull(frequency, source.GetACMsrFrequencyNull(frequency));
  for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
  {
    // ac source
    for (short filter = 0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; filter++)
      for (short direction = 0 ; direction < DCTM_ASRC_DIRECTION_NUM ; direction++)
        for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
        {
          SetACSrcNotchGain(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic, source.GetACSrcNotchGain(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic));
          SetACSrcNotchPhase(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic, source.GetACSrcNotchPhase(pin, (DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, harmonic));
        }
    for (short range = 0 ; range < DCTM_ASRC_RANGE_NUM ; range++)
      for (short connection = 0 ; connection < DCTM_ASRC_CONN_NUM ; connection++)
      {
        SetACSrcOffsetGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, source.GetACSrcOffsetGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection));
        SetACSrcOffsetOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, source.GetACSrcOffsetOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection));
        SetACSrcCMRRCode(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, source.GetACSrcCMRRCode(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection));
        for (short frequency = 0 ; frequency < DCTM_ASRC_FREQ_NUM ; frequency++)
        {
          SetACSrcGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, source.GetACSrcGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency));
          SetACSrcOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, source.GetACSrcOffset(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency));
          SetACSrcPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, source.GetACSrcPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency));
          for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
          {
            SetACSrcHarmonicGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic, source.GetACSrcHarmonicGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic));
            SetACSrcHarmonicPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic, source.GetACSrcHarmonicPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, frequency, harmonic));
          }
        }
        for (short notch = 0 ; notch < DCTM_ASRC_NOTCH_CAL_NUM ; notch++)
          for (short amplitude = 0 ; amplitude < DCTM_ASRC_AMPLITUDE_NUM ; amplitude++)
            for (short harmonic = 0 ; harmonic < DCTM_ASRC_HARMONICS ; harmonic++)
            {
              SetACSrcHarmonicCorrectionGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic, source.GetACSrcHarmonicCorrectionGain(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic));
              SetACSrcHarmonicCorrectionPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic, source.GetACSrcHarmonicCorrectionPhase(pin, (DCTM_ASRC_RANGE)range, (DCTM_ASRC_CAL_CONN)connection, (DCTM_ASRC_NOTCH)notch, (DCTM_ASRC_AMPLITUDE)amplitude, harmonic));
            }
      }

    // ac measure
    for (short range = 0 ; range < DCTM_AMSR_RANGE_NUM ; range++)
      for (short filter = 0 ; filter < DCTM_AMSR_FILTER_NUM ; filter++)
      {
        for (short conn = 0 ; conn < DCTM_AMSR_CONN_DIRECT_NUM ; conn++)
          for (short freq = 0 ; freq < DCTM_AMSR_FREQ_DIRECT_NUM ; freq++)
          {
            SetACMsrDirectGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, source.GetACMsrDirectGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq));
            SetACMsrDirectOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, source.GetACMsrDirectOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq));
            SetACMsrDirectPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq, source.GetACMsrDirectPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_DIRECT)conn, (DCTM_AMSR_FREQ_DIRECT)freq));
          }
        for (short conn = 0 ; conn < DCTM_AMSR_CONN_NULL_NUM ; conn++)
          for (short freq = 0 ; freq < DCTM_AMSR_FREQ_NULL_NUM ; freq++)
          {
            SetACMsrNullGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, source.GetACMsrNullGain(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq));
            SetACMsrNullOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, source.GetACMsrNullOffset(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq));
            SetACMsrNullPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq, source.GetACMsrNullPhase(pin, (DCTM_AMSR_RANGE)range, (DCTM_AMSR_FILTER)filter, (DCTM_AMSR_CONN_NULL)conn, (DCTM_AMSR_FREQ_NULL)freq));
          }
      }
  }

  // ac notch
  for (short filter = 0 ; filter < DCTM_ASRC_NOTCH_CAL_NUM ; filter++)
    for (short direction = 0 ; direction < DCTM_ASRC_DIRECTION_NUM ; direction++)
      SetACSrcNotchFrequency((DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction, source.GetACSrcNotchFrequency((DCTM_ASRC_NOTCH)filter, (DCTM_ASRC_DIRECTION)direction));

  return *this;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SerializeTextOut
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmCalibration::SerializeTextOut (CStdioFile& outFile)
{
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SerializeTextIn
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int DctmCalibration::SerializeTextIn (CStdioFile& inFile)
{
  return 0;
}




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmShadow
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmShadow
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DctmShadow::DctmShadow ()
{
  // setup
  m_hs = NULL;
  memset(&m_altHs, 0, sizeof(m_altHs));
  m_altHs.m_key = DCTM_HS_KEY;

  // reset shadow
  ResetHs();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ResetHs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmShadow::ResetHs ()
{
  // board level status
  m_altHs.selected_channel                                = 0;
  m_altHs.dc_relays                                       = 0;
  m_altHs.dc_relays_forced                                = 0;
  m_altHs.ac_relays                                       = 0;
  m_altHs.ac_relays_forced                                = 0;
  m_altHs.test_point[DCTM_TEST_POINT_1]                   = DCTM_TEST_POINT_SELECTION_UNKNOWN;
  m_altHs.test_point[DCTM_TEST_POINT_2]                   = DCTM_TEST_POINT_SELECTION_UNKNOWN;
  m_altHs.baseline                                        = 0;
  m_altHs.fpga_revision[DCTM_STAGE_DC]                    = 0;
  m_altHs.fpga_revision[DCTM_STAGE_AC]                    = 0;
  m_altHs.ac_present                                      = false;
  m_altHs.amsr_sample_rate                                = MAXDOUBLE;
  m_altHs.cal_status[DCTM_CAL_MODE_STANDARD]              = false;
  m_altHs.cal_status[DCTM_CAL_MODE_ENHANCED]              = false;
  m_altHs.cal_interval[DCTM_CAL_MODE_STANDARD]            = 30 * 24;
  m_altHs.cal_interval[DCTM_CAL_MODE_ENHANCED]            = 1 * 24;
  m_altHs.cal_age                                         = MAXFLOAT;
 
  // channel level status
  for (UINT pin = 1 ; pin <= DCTM_CHANNELS_PER_SLOT ; pin++)
  {
    // dc stage
    m_altHs.channel[pin-1].dc_relays                      = 0LL;
    m_altHs.channel[pin-1].dc_relays_forced               = 0LL;
                                                          
    // dc source                                          
    m_altHs.channel[pin-1].dsrc_coarse_dac                = DCTM_DSRC_COARSE_DAC_UNKNOWN;
    m_altHs.channel[pin-1].dsrc_connection                = DCTM_DSRC_CONN_UNKNOWN;
    m_altHs.channel[pin-1].dsrc_diff_mode                 = DCTM_DSRC_DIFF_MODE_UNKNOWN;
    m_altHs.channel[pin-1].dsrc_fine_buck                 = DCTM_DSRC_FINE_BUCK_UNKNOWN;
    m_altHs.channel[pin-1].dsrc_offset                    = MAXDOUBLE;
    m_altHs.channel[pin-1].dsrc_offset_mode               = DCTM_DSRC_OFFSET_MODE_UNKNOWN;
    m_altHs.channel[pin-1].dsrc_range                     = DCTM_DSRC_RANGE_UNKNOWN;
    m_altHs.channel[pin-1].dsrc_self_test_period          = MAXDOUBLE;
    m_altHs.channel[pin-1].dsrc_self_test_triggers        = MAXINT;
    m_altHs.channel[pin-1].dsrc_start                     = MAXDOUBLE;
    m_altHs.channel[pin-1].dsrc_step                      = MAXDOUBLE;
    m_altHs.channel[pin-1].dsrc_steps                     = MAXINT;
    m_altHs.channel[pin-1].dsrc_trigger                   = DCTM_DSRC_TRIGGER_UNKNOWN;
    m_altHs.channel[pin-1].dsrc_waveform                  = DCTM_DSRC_WAVEFORM_UNKNOWN;
                                                          
    // dc measure                                         
    m_altHs.channel[pin-1].dmsr_capture_mode              = DCTM_DMSR_CAPTURE_MODE_UNKNOWN;
    m_altHs.channel[pin-1].dmsr_connection                = DCTM_DMSR_CONN_UNKNOWN;
    m_altHs.channel[pin-1].dmsr_delay                     = MAXDOUBLE;
    m_altHs.channel[pin-1].dmsr_filter                    = DCTM_DMSR_FILTER_UNKNOWN;
    m_altHs.channel[pin-1].dmsr_mode                      = DCTM_DMSR_MODE_UNKNOWN;
    m_altHs.channel[pin-1].dmsr_points                    = MAXINT;
    m_altHs.channel[pin-1].dmsr_range                     = DCTM_DMSR_RANGE_UNKNOWN;
    m_altHs.channel[pin-1].dmsr_samples                   = MAXINT;
    m_altHs.channel[pin-1].dmsr_self_test_period          = MAXDOUBLE;
    m_altHs.channel[pin-1].dmsr_self_test_triggers        = MAXINT;
    m_altHs.channel[pin-1].dmsr_trigger                   = DCTM_DMSR_TRIGGER_UNKNOWN;
                                                          
    // ac stage                                           
    m_altHs.channel[pin-1].ac_relays                      = 0LL;
    m_altHs.channel[pin-1].ac_relays_forced               = 0LL;
                                                          
    // ac source                                          
    for (short i = 0 ; i < DCTM_ASRC_WAVES_NUM ; i++)
      m_altHs.channel[pin-1].asrc_amplitude[i]            = MAXDOUBLE;
    m_altHs.channel[pin-1].asrc_config                    = DCTM_ASRC_CONFIG_UNKNOWN;
    m_altHs.channel[pin-1].asrc_connection                = DCTM_ASRC_CONN_UNKNOWN;
    m_altHs.channel[pin-1].asrc_differential_offset       = MAXDOUBLE;
    m_altHs.channel[pin-1].asrc_differential_offset_dac   = DCTM_ASRC_DAC_UNKNOWN;
    for (short i = 0 ; i < DCTM_ASRC_WAVES_NUM ; i++)
      m_altHs.channel[pin-1].asrc_frequency[i]            = MAXDOUBLE;
    m_altHs.channel[pin-1].asrc_interval                  = 0;
    for (short i = 0 ; i < DCTM_ASRC_DAC_NUM ; i++)
      m_altHs.channel[pin-1].asrc_mute[i]                 = false;
    m_altHs.channel[pin-1].asrc_offset                    = MAXDOUBLE;
    for (short i = 0 ; i < DCTM_ASRC_WAVES_NUM ; i++)
      m_altHs.channel[pin-1].asrc_phase[i]                = MAXDOUBLE;
    m_altHs.channel[pin-1].asrc_range                     = DCTM_ASRC_RANGE_UNKNOWN;
    m_altHs.channel[pin-1].asrc_running                   = false;
    m_altHs.channel[pin-1].asrc_trigger                   = DCTM_ASRC_TRIGGER_UNKNOWN;
    m_altHs.channel[pin-1].asrc_waveform                  = DCTM_ASRC_WAVEFORM_UNKNOWN;
    for (short i = 0 ; i < DCTM_ASRC_WAVES_NUM ; i++)
      m_altHs.channel[pin-1].asrc_waveform_dac[i]         = DCTM_ASRC_DAC_UNKNOWN;
                                                          
    // ac measure                                         
    m_altHs.channel[pin-1].amsr_clock                     = DCTM_AMSR_CLOCK_UNKNOWN;
    m_altHs.channel[pin-1].amsr_config                    = DCTM_AMSR_CONFIG_UNKNOWN;
    m_altHs.channel[pin-1].amsr_connection                = DCTM_AMSR_CONN_UNKNOWN;
    m_altHs.channel[pin-1].amsr_delay                     = MAXDOUBLE;
    m_altHs.channel[pin-1].amsr_filter                    = DCTM_AMSR_FILTER_UNKNOWN;
    m_altHs.channel[pin-1].amsr_frequency                 = MAXDOUBLE;
    m_altHs.channel[pin-1].amsr_mode                      = DCTM_AMSR_MODE_UNKNOWN;
    m_altHs.channel[pin-1].amsr_points                    = MAXINT;
    m_altHs.channel[pin-1].amsr_points_saved              = 0;
    m_altHs.channel[pin-1].amsr_range                     = DCTM_AMSR_RANGE_UNKNOWN;
    m_altHs.channel[pin-1].amsr_trigger                   = DCTM_AMSR_TRIGGER_UNKNOWN;
    m_altHs.channel[pin-1].amsr_utp_average               = 1;
    m_altHs.channel[pin-1].amsr_utp_average_saved         = 1;
    m_altHs.channel[pin-1].amsr_wait_marker               = true;
  }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DctmShadow& DctmShadow::operator = (const DctmShadow& source)
{
  memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
  return *this;
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DctmBoard
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DctmBoard& DctmBoard::operator = (const DctmBoard& source)
{
  m_calibration = source.m_calibration;
  return *this;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CopyCalFactors
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmBoard::CopyCalFactors (StiTestHeadBoard* source)
{
  StiTestHeadBoard::CopyCalFactors(source);
  m_calibration = ((DctmBoard*) source)->m_calibration;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Serialize
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//IMPLEMENT_SERIAL (DctmBoard, CObject, 0x0001)
void DctmBoard::Serialize(CArchive& ar)
{
    bool SerializeDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( SerializeDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "DctmBoard::Serialize:  ENTERING\n");
        fflush(fp);
    }
/*
    int trap = 1;
    while( trap && SerializeDebug)
    {
        int pid = getpid();
        fprintf(fp, "DctmBoard::Serialize:  TRAPPED AT DctmBoard.cpp LINE 728, PID=%i\n", pid);
        fflush(fp);  
        sleep(5);
    }
*/  
  StiTestHeadBoard::Serialize(ar);
  if (ar.IsStoring())
  {
    if( SerializeDebug ) fprintf(fp, "DctmBoard::Serialize:  ar.IsStoring\n");
    ar << OEMTESTER_VERSION + DCTM_CAL_VERSION;
  }
  else
  {
    if( SerializeDebug ) fprintf(fp, "DctmBoard::Serialize:  !ar.IsStoring\n");
    int version;
    ar >> version;
    if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DCTM_CAL_VERSION)
      MakeFileError ("Dctm Board", OEMTESTER_VERSION + DCTM_CAL_VERSION, version); 
  }

  if( SerializeDebug ) fprintf(fp, "DctmBoard::Serialize:  calling m_calibration.Serialize \n");
  m_calibration.Serialize (ar);

      if( SerializeDebug )
    {
        fprintf(fp, "DctmBoard::Serialize:  EXITING\n");
        fclose(fp);
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SerializeCalTextIn
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int DctmBoard::SerializeCalTextIn(CStdioFile& inFile)
{
  StiTestHeadBoard::SerializeCalTextIn(inFile);
  return m_calibration.SerializeTextIn(inFile);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SerializeCalTextOut
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void DctmBoard::SerializeCalTextOut(CStdioFile& outFile)
{
  StiTestHeadBoard::SerializeCalTextOut(outFile);
  m_calibration.SerializeTextOut(outFile);
}

