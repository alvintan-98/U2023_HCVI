//---------------------------------------------------------------------------------------------------------------------
// DigHr.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2004-10-19 slm   SPR 93833      - added API for ReadMarker
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-09-12 jvf   SPR 77890      - change status display handling
// 2003-02-17 jvf   SPR LTXun25723 - fix generic code
//---------------------------------------------------------------------------------------------------------------------

#ifndef DigHR_H
#define DigHR_H



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "DspHr.h"
#include "DspHrBoard.h"



//---------------------------------------------------------------------------------------------------------------------
// DigHR Class
//---------------------------------------------------------------------------------------------------------------------
class StiTestHeadBoard;
class StiMessageList;

class IDRIVERS_API DigHR: public DspHR
{
  public:
  
  // driver calls
  #ifndef NO_STRAIGHT_IAPI
  STISTATUS     BoardInit       (UINT slot);
  static  STISTATUS     BoardInit       (UINT slot, BOOL memory /*= FALSE*/);
  static  STISTATUS     Connect         (UINT slot, UINT pin, DIGHR_CONNECTIONTYPE connection);
  static  STISTATUS     DisableMarker   (UINT slot, UINT pin, DSPHR_MARKERTYPE marker);
  static  STISTATUS     Disconnect      (UINT slot, UINT pin);
  static  STISTATUS     EnableMarker    (UINT slot, UINT pin, DSPHR_MARKERTYPE marker);
  static  STISTATUS     ReadData        (UINT slot, UINT pin, ULONG  points, SHORT *data,
                                          float timeout = DIGHR_DEFAULT_TIMEOUT);
  static  STISTATUS     ReadData        (UINT slot, UINT pin, ULONG startAddress, ULONG  points, SHORT *data,
                                          float timeout = DIGHR_DEFAULT_TIMEOUT);
  static  STISTATUS     ReadMarker      (UINT slot, UINT pin, ULONG  points, SHORT *data, 
                                          DSPHR_MARKERTYPE marker,
                                          float timeout = DIGHR_DEFAULT_TIMEOUT);
  static  STISTATUS     ReadWaveform    (UINT slot, UINT pin, ULONG points, float *data,
                                          float timeout = DIGHR_DEFAULT_TIMEOUT);
  static  STISTATUS     ReadWaveform    (UINT slot, UINT pin, ULONG points, double *data,
                                          float timeout = DIGHR_DEFAULT_TIMEOUT);
  static  STISTATUS     SelectClock     (UINT slot, UINT pin, DSPHR_CLOCKSELECT clock);
  static  STISTATUS     SetClock        (UINT slot, DSPHR_DDSTYPE dds, double frequency);
  static  STISTATUS     SetFilter       (UINT slot, UINT pin, DIGHR_FILTERTYPE filter);
  static  STISTATUS     SetOffset       (UINT slot, UINT pin, float offset);
  static  STISTATUS     SetPClock       (UINT slot, DSPHR_PCLOCKMODE mode, double frequency);
  static  STISTATUS     SetRange        (UINT slot, UINT pin, float range);
  static  STISTATUS     SetPoints       (UINT slot, UINT pin, ULONG points);
  static  STISTATUS     Start           (UINT slot, UINT pin, ULONG points,
                                          DSPHR_TRIGGERSRC trigger = DSPHR_TRIGGER_CPU, bool sync = false);
  static  STISTATUS     Stop            (UINT slot, UINT pin);
  static  STISTATUS     Trigger         (UINT slot, UINT pin);
  static  STISTATUS     Wait            (UINT slot, UINT pin, float timeout = DIGHR_DEFAULT_TIMEOUT);
  #endif

  #ifdef PINMAP_IAPI
          STISTATUS     Connect         (const char* name, DIGHR_CONNECTIONTYPE connection);
          STISTATUS     DisableMarker   (const char* name, DSPHR_MARKERTYPE marker);
          STISTATUS     Disconnect      (const char* name);
          STISTATUS     EnableMarker    (const char* name, DSPHR_MARKERTYPE marker);
          STISTATUS     ReadWaveform    (const char* name, ULONG points,  float *data,
                                          float timeout = DIGHR_DEFAULT_TIMEOUT);
          STISTATUS     ReadWaveform    (const char* name, ULONG  points, MultiSiteArray<float>& data,
                                          float timeout = DIGHR_DEFAULT_TIMEOUT);
          STISTATUS     SelectClock     (const char* name, DSPHR_CLOCKSELECT clock);
          STISTATUS     SetFilter       (const char* name, DIGHR_FILTERTYPE filter);
          STISTATUS     SetOffset       (const char* name, float offset);
          STISTATUS     SetRange        (const char* name, float range);
          STISTATUS     Start           (const char* name, ULONG points, DSPHR_TRIGGERSRC trigger = DSPHR_TRIGGER_CPU,
                                          bool sync = false);
          STISTATUS     Stop            (const char* name);
          STISTATUS     Trigger         (const char* name);
          STISTATUS     Wait            (const char* name, float timeout = DIGHR_DEFAULT_TIMEOUT);
  #endif

  // calibration calls
  static  STISTATUS     SetOffsetGain   (UINT slot, UINT pin, double gain);
  static  STISTATUS     SetMeasureOffset(UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double offset);
  static  STISTATUS     SetMeasureGain  (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double gain);

  // generic calls
  StiDigHRBoard*        GetBoard        (UINT slot);
  const char*           GetTraceModule  (void) {return "DigHR Driver API";}
  const char*           GetTraceId      (void) {return "DigHR Driver";}
  static BOOL           IsDigHR         (UINT slot);
  BOOL                  IsThis          (UINT slot);
};

#endif
