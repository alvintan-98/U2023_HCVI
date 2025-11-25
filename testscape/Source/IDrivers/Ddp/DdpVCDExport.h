/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

//-----------------------------------------------------------------------------
// Support for export of DDP HRAM contents as waveform.
// 
//-----------------------------------------------------------------------------

#ifndef DDP_VCDEXPORT_H
#define DDP_VCDEXPORT_H

#include <iostream>
using std::ostream;

#include "../GIDrivers.h"
#include "GOemTester.h"
#include "Source/IDrivers/Inventory/InventoryEntry.h"
#ifndef WIN32
#include "MSVSDefs.h"
#include "include/memory.h"
#endif




#ifdef __cplusplus

class VCDEventData;
class VCDPinData;
class VCDChanMapData;
class VCDPatternData;

class VCDExportSession {
private:
	unsigned int		m_currentTickNo;

	VCDPatternData*		m_patternData[OEM_CAGES];
	int					m_count; // ddp subsystem = VCDPatternData count
	

	char* m_fileName;
	char* m_layoutFile;
	BOOL m_createLayout;

	int m_pinCounter;

	short				m_timeScaleNumber;
	char				m_timeScaleUnit[5];
	double				m_maxT0Period;
	ULONG m_siteMask;

    
	void AddEvents(double endTime);
	void SetInitialValues();

	BOOL InvalidBurstStatus();

public:
	int m_waveLength;
	double m_timeScale;

	VCDExportSession(int waveLength = 1024, ULONG siteMask = 1, 
		const char *fileName = NULL, 
		BOOL createLayout = TRUE, const char *layoutFile = NULL);


	void GetNextPinVarCode(char* code);

	~VCDExportSession();
	const char* ErrorMessage() {return m_errorMessage;}
	unsigned int ErrorCode() {return m_errorCode;}
	bool IsSelectedForExport(int site) {return (m_siteMask & (1 << (site-1))) ? true : false;}
private:
	char m_errorMessage[2048];
	unsigned int m_errorCode;
	
	BOOL m_cagePerSiteMapping;
	int m_cageToSite[OEM_CAGES];
};
#endif // __cplusplus

#endif //DDP_VCDEXPORT_H
