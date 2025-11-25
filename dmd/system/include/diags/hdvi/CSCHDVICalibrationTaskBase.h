//Linux Style EOL
#ifndef __HDVI_CSCHDVICALIBRATIONTASKBASE__H__
#define __HDVI_CSCHDVICALIBRATIONTASKBASE__H__
/*******************************************************************************************  
 **	 _    _ _______      _______  __      __       _  __ _           _   _                 
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)                
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __      
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \     
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |    
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|    
 **                                                                                         
 **	FILE:		CSCHDVICalibrationTaskBase.h
 **	DESCRIPTION:	Declaration of HDVI Verification TaskBase.
 **	COPYRIGHTS:	(c)2012 www.salland.com                                               
 **
 *******************************************************************************************/
#include "CSCHDVICalUtilities.h"
#include "system/include/diags/hdvi/CSCHDVITaskBase.h"

class CSCHDVICalibrationTaskBase:
	public CSCHDVITaskBase,
	public CSCHDVICalUtilities
{
 public:
// Construction/destruction
	CSCHDVICalibrationTaskBase(); 
	~CSCHDVICalibrationTaskBase() {}

protected:
	vector<HDVICalDataset *> ActualHDVICalDataset;
	csc::UINT32 lDacBits[40][5]; // saves dac correction bits.
	
	void InitCalFactors(int iBoard, int iChannel);
	
	// Calibration support functions
	void WriteDacCal(int iBoard, DacBits iDacBit , signed int lCode );
	csc::UINT32 GetAdcCalFactor(int iBoard, int iChannelNumber,JupiterVRanges eVrange);
	void LoadAllAdcCalFactors();
	
	// Jupiter CalFactor support functions
	void WriteMvHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue);
	void WriteDacCalMvHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue);
	void WriteMvDiffHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue);
	void WriteMiHexCalFactor(int iChannel, JupiterIRanges eIRange, csc::UINT32 ulHexValueLo, csc::UINT32 ulHexValueHi);
	int WriteFvHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue, csc::UINT32 ulGapFactor);
	int WriteFiHexCalFactor(int iChannel, JupiterIRanges eIRange, csc::UINT32 ulHexValueLo, csc::UINT32 ulHexValueHi);
	void WriteCmrrHexCalFactor(int iChannel, JupiterIRanges eIRange, double dblCmrr, double dblMiOffset);
	void WriteAdcHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue);
	void WriteDiagHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue);
	
	// PAS CalFactor support functions
	void WriteJupiterPasHexCalFactor(int iChannel, int PasRange, csc::UINT32 ulHexValue);
	int WritePASHexCalFactor(int iBoard, int iPASChannel, PASVRanges eRange);
		
	// flash functions
	bool SaveCalsetInFlash(csc::UINT32 ulCalSetState);
	int EraseFlash(int block);
	int WriteFlash(int channel);
	int ReadFlashFactor(int iBlock, int iChannel, csc::UINT32 ulHexCalPos, csc::UINT32& ulHexCalVal);
	int FlashReadCalStatusValue(signed int& lStatusValue, time_t& rawtime);
	int FlashReadCalChannel(int iChannel);
	int DumpFlash(int iBlock);

	// flash factor support functions
	int FlashWriteCalStatusValue(signed int lStatusValue);
	int FlashWriteResistorValues(void);
	int FlashWritePasDirectValues(void);
	int FlashWriteDacCal(int iChannel);
	int FlashWriteMvHexCalFactor(int iChannel, JupiterVRanges eVRange);
	int FlashWriteAdcHexCalFactor(int iChannel, JupiterVRanges eVRange);
	int FlashWriteMiHexCalFactor(int iChannel, JupiterIRanges eIRange);
	int FlashWriteFvHexCalFactor(int iChannel, JupiterVRanges eVRange);
	int FlashWriteFiHexCalFactor(int iChannel, JupiterIRanges eIRange);
	int FlashWriteCmrrHexCalFactor(int iChannel, JupiterIRanges eIRange);
	int FlashWriteFiClampsHexCalFactor(int iChannel, JupiterIRanges eIRange);
	int FlashWriteFvClampsHexCalFactor(int iChannel, JupiterVRanges eVRange);
	int FlashWriteJupiterPASHexCalFactor(int iChannel, PASVRanges eRange);
	int WriteFlashFactor(int iBlock, int iChannel, csc::UINT32 ulHexCalPos, csc::UINT32 ulHexCalVal);

	// PAS EEPROM functions
	int EEPROMWritePASHexCalFactor(int iPASChannel, PASVRanges eRange);
	int EEPROMWritePASHexCalFactor(	int iPASChannel, 
									PASVRanges eRange,
									csc::UINT32 offset_course, 
									csc::UINT32 offset_fine,
									csc::UINT32 gain_course, 
									csc::UINT32 gain_fine);
									
	void startMeasure_Calbus(csc::SignalID sigid);
	void startMeasure_Calbus(csc::SignalID sigid, unsigned int uCpuTrigDelay);
};


#endif //      __HDVI_CSCHDVICALIBRATIONTASKBASE__H__
