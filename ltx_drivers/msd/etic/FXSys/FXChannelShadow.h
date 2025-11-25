#ifndef FXCHANNELSHADOW_H
#define FXCHANNELSHADOW_H
#include "MsdPinLevels.h"
#include "MsdPinControl.h"
#include "MsdPinTS.h"
#include "FXConst.h"

struct TMUMeasurementResults{
    double result, min, max, stddev, avg;
    
};

struct FX1ChannelCxtData {
    EVm_MsdPinTS pinTS[Num_MSD_TimeSets];
    MsdPinControlDataCxt pinControlData;
    MSD_TSET_CLK clock;
    MSD_SYNC_CLK_MODE sync_clock_mode;
    bool maskFails;
    MSD_DRIVE_OFF_MODE drive_off_mode;   // Driver off marker at drive cycles flag
    MSD_UPDATE_STATUS  drive_off_status; // Indicates if the drive off mode needs 
                                         // to be reprogrammed
    MSD_DSP_SEND_MODE dspSendMode;
    bool dspSendModeNeedsUpdate;
    TMUMeasurementResults TMUResults;
};

struct FX1ChannelIndData {
    EVm_MsdPinLevels pinLevels;
    MsdPinControlDataInd pinControlData;
};

class FX1ChannelShadow {
public:
    FX1ChannelShadow(FX1ChannelCxtData* cxtData, FX1ChannelIndData* indData);
    ~FX1ChannelShadow();

    void Init();
    void InitTiming ();

    EVm_MsdPinLevels& MsdPinLevels() {return m_indData->pinLevels;}
    EVm_MsdPinTS& MsdPinTimeSets(const int timingSet) {return m_cxtData->pinTS[timingSet];}
    EVm_MsdPinControl& MsdPinControl() {return *m_pinControl;}

    void SetClock(const MSD_TSET_CLK clock, const MSD_SYNC_CLK_MODE sync_mode)
        {m_cxtData->clock = clock; m_cxtData->sync_clock_mode = sync_mode;}
    void GetClock(MSD_TSET_CLK& clock, MSD_SYNC_CLK_MODE& sync_mode)
        {clock = m_cxtData->clock; sync_mode = m_cxtData->sync_clock_mode;}

    // Drive Off mode:
    void SetDriveOffMode(const MSD_DRIVE_OFF_MODE mode)
        {m_cxtData->drive_off_mode = mode;}
    MSD_DRIVE_OFF_MODE GetDriveOffMode()
        {return m_cxtData->drive_off_mode;}

    void SetDriveOffModeStatus(const MSD_UPDATE_STATUS sts)
    	{m_cxtData->drive_off_status = sts;}
    bool IsDriveOffModeDirty()
    	{return m_cxtData->drive_off_status == MSD_UPDATE_NEEDED;}
    bool IsDriveOffModeValid()
    	{return m_cxtData->drive_off_status != (MSD_UPDATE_STATUS)TR_NO_INT;}

    MSD_DSP_SEND_MODE GetDSPSendMode() const {return m_cxtData->dspSendMode;}
    void SetDSPSendModeUpdated() {m_cxtData->dspSendModeNeedsUpdate = false;}

    void SetTMUMeasurement(const double result) 
    {
         m_cxtData->TMUResults.result = result;
    }
    double GetTMUMeasurement() {return m_cxtData->TMUResults.result; }
    void 	SetMeasurementResultData(double min, double max, double stddev, double avg)
    { 
            m_cxtData->TMUResults.min = min; 
            m_cxtData->TMUResults.max = max; 
            m_cxtData->TMUResults.stddev = stddev; 
            m_cxtData->TMUResults.avg = avg;
    }
    void  GetMeasurementResultData(double *min, double *max,  double *stddev, double *avg) const 
    {
            *min    = m_cxtData->TMUResults.min;
            *max    = m_cxtData->TMUResults.max;
            *stddev = m_cxtData->TMUResults.stddev; 
            *avg    = m_cxtData->TMUResults.avg;             
    }

private:
    FX1ChannelCxtData* m_cxtData;
    FX1ChannelIndData* m_indData;

    EVm_MsdPinControl* m_pinControl;
};


#endif
