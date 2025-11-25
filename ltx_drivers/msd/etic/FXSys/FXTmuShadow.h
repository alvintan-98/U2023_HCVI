#ifndef FXTMUSHADOW_H
#define FXTMUSHADOW_H
#include "MsdPinLevels.h"
#include "MsdPinControl.h"

struct FXTmuCxtData
{
	MSD_TMU_FILTER filter;
	MSD_TMU_PATH connectPath;
	double maxVolt;
	double minVolt;
	double voh;
	double vol;
	double vohHyst;
	double volHyst;
	double vtrig;
	double vtrigHyst;
	double measResult;
    double min; 
    double max; 
    double stddev;
    double avg;     
};

struct FXTmuIndData {
    EVm_MsdPinLevels pinLevels;
    MsdPinControlDataInd pinControlData;
};

class FXTmuShadow {
public:
    FXTmuShadow(FXTmuCxtData* cxtData, FXTmuIndData* indData);
    ~FXTmuShadow();

    void Init();

    void SetFilter(MSD_TMU_FILTER filter) {m_cxtData->filter = filter; }
    MSD_TMU_FILTER  GetFilter() const {return m_cxtData->filter; }

    void SetConnectedPath(MSD_TMU_PATH path ) {m_cxtData->connectPath = path; }
    MSD_TMU_PATH GetConnectedPath() const {return m_cxtData->connectPath; }

    void 	SetMaxVolt(double maxVolt) {m_cxtData->maxVolt = maxVolt; }
    double  GetMaxVolt() const {return  m_cxtData->maxVolt; }
    void 	SetMinVolt(double minVolt) {m_cxtData->minVolt = minVolt; }
    double  GetMinVolt() const {return  m_cxtData->minVolt; }

    void 	SetVoh(double voh) 			{m_cxtData->voh = voh; }
    double  GetVoh() const 		 {return m_cxtData->voh; }
    void 	SetVol(double vol) 			{m_cxtData->vol = vol; }
    double  GetVol() const 	     {return m_cxtData->vol; }
    void 	SetVohHyst(double vohHyst) 	{m_cxtData->vohHyst = vohHyst; }
    double  GetVohHyst() const 	 {return m_cxtData->vohHyst; }
    void 	SetVolHyst(double volHyst) 	{m_cxtData->volHyst = volHyst; }
    double  GetVolHyst() const 	 {return m_cxtData->volHyst; }
    void 	SetVTrig(double vtrig) 		{m_cxtData->vtrig = vtrig; }
    double  GetVTrig() const 	 {return m_cxtData->vtrig; }
    void 	SetVTrigHyst(double vtrigHyst){m_cxtData->vtrigHyst = vtrigHyst; }
    double  GetVTrigHyst() const {return m_cxtData->vtrigHyst; }

    void 	SetMeasurementResult(double measResult){m_cxtData->measResult = measResult; }
    double  GetMeasurementResult() const {return m_cxtData->measResult; }
    void 	SetMeasurementResultData(double min, double max,  double stddev, double avg)
    { 
            m_cxtData->min = min; 
            m_cxtData->max = max; 
            m_cxtData->stddev = stddev;
            m_cxtData->avg = avg;             
    }
    void  GetMeasurementResultData(double *min, double *max,  double *stddev, double *avg) const 
    {
            *min = m_cxtData->min;
            *max = m_cxtData->max;
            *stddev = m_cxtData->stddev;
            *avg = m_cxtData->avg;             
    }


private:
    FXTmuCxtData* m_cxtData;
	FXTmuIndData* m_indData;
};


#endif

