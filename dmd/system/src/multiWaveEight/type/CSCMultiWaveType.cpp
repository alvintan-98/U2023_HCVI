#include "CSCMultiWaveType.h"

#include "CSCMultiWaveTypeDDS.h"
#include "CSCMultiWaveTypeClock.h"
#include "CSCMultiWaveTypeEEPROM.h"
#include "CSCMultiWaveTypeMemory.h"    
#include "CSCMultiWaveTypePmu.h"
#include "CSCMultiWaveTypeMux.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveTypeAlarm.h"

/**
******************************************************************************

@brief CSCMultiWaveType

@param CSCRM_ResMapInterface *rsMap

@return

*****************************************************************************/

CSCMultiWaveType::CSCMultiWaveType( CSCRM_ResMapInterface *rsMap ) : CSCMultiWaveTypeGenerator(rsMap) 
{   
	MW_LOG << "CSCMultiWaveType::CSCMultiWaveType" << (void*)rsMap  << MW_LOG_END;

	m_dds	 = new CSCMultiWaveTypeDDS(this);
	m_clock	 = new CSCMultiWaveTypeClock(this);
	m_eeprom = new CSCMultiWaveTypeEEPROM(this);
	m_mem    = new CSCMultiWaveTypeMemory(this);
	m_pmu	 = new CSCMultiWaveTypePmu(this);
	m_mux	 = new CSCMultiWaveTypeMux(this);
        m_alarm   = new CSCMultiWaveTypeAlarm(this);
}

/**
******************************************************************************

@brief ~CSCMultiWaveType

@param 

@return

*****************************************************************************/

CSCMultiWaveType::~CSCMultiWaveType()
{
	MW_LOG << "CSCMultiWaveType::~CSCMultiWaveType" << MW_LOG_END;
	
	delete m_dds;
	delete m_clock;
	delete m_eeprom;
	delete m_mem;
	delete m_pmu;
	delete m_mux;
         delete m_alarm;
}
