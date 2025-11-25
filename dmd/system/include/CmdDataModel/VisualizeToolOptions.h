#ifndef _VISUALIZETOOL_OPTIONS_H_

#include <bitset>
#include <map>
#include <vector>
#include "CmdResult.h"
#include "CmdColor.h"
#include "JobVisualizeSetting.h"

class CSCVisualizeToolOptions : public CSCCmdResult
{
 public:
	CSCVisualizeToolOptions()
	  : m_frameX(0),
		m_frameY(0),
		m_frameWidth(0),
		m_frameHeight(0),
		m_readOnlyTxtColor(0, 0, 0),           // black	  
		m_readOnlyBgdColor(192, 192, 192),     // gray
		m_editableTxtColor(0, 0, 0),           // black	  
		m_editableBgdColor(255, 255, 255),     // white
		m_modifiedNotSetTxtColor(0, 0, 0),     // black	  
		m_modifiedNotSetBgdColor(255, 204, 0), // orange
		m_modifiedSetTxtColor(0, 0, 0),        // black	  
		m_modifiedSetBgdColor(0, 255, 0),      // green
		m_failTxtColor(0, 0, 0),            // black	  
		m_failBgdColor(255, 0, 0)           // red
	{
		m_options[DispSigID] = false;
		m_options[DispModule] = false;
		m_options[DispSlot] = false;
		m_options[DispChannel] = false;
		m_options[DispType] = true;
		m_options[ViewTBstandard] = true;
		m_options[ViewTBshow] = true;
		m_options[ViewWorkExp] = false;
		m_options[ViewLogWin] = false;
	}
	~CSCVisualizeToolOptions(){}
	CSCVisualizeToolOptions(const CSCVisualizeToolOptions& source) {
		copyData(source);
	}
	CSCVisualizeToolOptions& operator=(const CSCVisualizeToolOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::VisualizeToolOptions;
	}

	typedef enum {
		DispSigID = 0,
		DispModule,
		DispSlot,
		DispChannel,
		DispType,
		ViewTBstandard,
		ViewTBshow,
		ViewWorkExp,
		ViewLogWin,
		NumOptions
	} Options;

	void setOption(Options opt, bool value) { m_options[opt] = value; }
	bool getOption(Options opt) const { return m_options[opt]; }

	void setFrameRect(unsigned int x, unsigned int y, unsigned int width,
	  unsigned int height) {
		m_frameX = x;
		m_frameY = y;
		m_frameWidth = width;
		m_frameHeight = height;
	}
	void getFrameRect(unsigned int& x, unsigned int& y, unsigned int& width,
	  unsigned int& height) {
		x = m_frameX;
		y = m_frameY;
		width = m_frameWidth;
		height = m_frameHeight;
	}

	const CSCCmdColor& getReadOnlyTxtColor() const {
		return m_readOnlyTxtColor;
	}
	void setReadOnlyTxtColor(const CSCCmdColor& color) {
		m_readOnlyTxtColor = color;
	}
	const CSCCmdColor& getReadOnlyBgdColor() const {
		return m_readOnlyBgdColor;
	}
	void setReadOnlyBgdColor(const CSCCmdColor& color) {
		m_readOnlyBgdColor = color;
	}

	const CSCCmdColor& getEditableTxtColor() const {
		return m_editableTxtColor;
	}
	void setEditableTxtColor(const CSCCmdColor& color) {
		m_editableTxtColor = color;
	}
	const CSCCmdColor& getEditableBgdColor() const {
		return m_editableBgdColor;
	}
	void setEditableBgdColor(const CSCCmdColor& color) {
		m_editableBgdColor = color;
	}

	const CSCCmdColor& getModifiedNotSetTxtColor() const {
		return m_modifiedNotSetTxtColor;
	}
	void setModifiedNotSetTxtColor(const CSCCmdColor& color) {
		m_modifiedNotSetTxtColor = color;
	}
	const CSCCmdColor& getModifiedNotSetBgdColor() const {
		return m_modifiedNotSetBgdColor;
	}
	void setModifiedNotSetBgdColor(const CSCCmdColor& color) {
		m_modifiedNotSetBgdColor = color;
	}

	const CSCCmdColor& getModifiedSetTxtColor() const {
		return m_modifiedSetTxtColor;
	}
	void setModifiedSetTxtColor(const CSCCmdColor& color) {
		m_modifiedSetTxtColor = color;
	}
	const CSCCmdColor& getModifiedSetBgdColor() const {
		return m_modifiedSetBgdColor;
	}
	void setModifiedSetBgdColor(const CSCCmdColor& color) {
		m_modifiedSetBgdColor = color;
	}

	const CSCCmdColor& getFailTxtColor() const {
		return m_failTxtColor;
	}
	void setFailTxtColor(const CSCCmdColor& color) {
	  m_failTxtColor = color;
	}
	const CSCCmdColor& getFailBgdColor() const {
		return m_failBgdColor;
	}
	void setFailBgdColor(const CSCCmdColor& color) {
		m_failBgdColor = color;
	}


private:
	void copyData(const CSCVisualizeToolOptions& source) {
		m_options = source.m_options;
		m_frameX = source.m_frameX;
		m_frameY = source.m_frameY;
		m_frameWidth = source.m_frameWidth;
		m_frameHeight = source.m_frameHeight;

		m_readOnlyTxtColor = source.m_readOnlyTxtColor;
		m_readOnlyBgdColor = source.m_readOnlyBgdColor;
		m_editableTxtColor = source.m_editableTxtColor;
		m_editableBgdColor = source.m_editableBgdColor;
		m_modifiedNotSetTxtColor = source.m_modifiedNotSetTxtColor;
		m_modifiedNotSetBgdColor = source.m_modifiedNotSetBgdColor;
		m_modifiedSetTxtColor = source.m_modifiedSetTxtColor;
		m_modifiedSetBgdColor = source.m_modifiedSetBgdColor;
		m_failTxtColor = source.m_failTxtColor;
		m_failBgdColor = source.m_failBgdColor;

	}

	std::bitset<NumOptions>m_options;
	unsigned int m_frameX;
	unsigned int m_frameY;
	unsigned int m_frameWidth;
	unsigned int m_frameHeight;

	CSCCmdColor m_readOnlyTxtColor;
	CSCCmdColor m_readOnlyBgdColor;
	CSCCmdColor m_editableTxtColor;
	CSCCmdColor m_editableBgdColor;
	CSCCmdColor m_modifiedNotSetTxtColor;
	CSCCmdColor m_modifiedNotSetBgdColor;
	CSCCmdColor m_modifiedSetTxtColor;
	CSCCmdColor m_modifiedSetBgdColor;
	CSCCmdColor m_failTxtColor;
	CSCCmdColor m_failBgdColor;

};

// Visualize Job Specific Options
class CSCVisualizeJobOptions : public CSCCmdResult
{
 public:
	CSCVisualizeJobOptions()
	  : m_globalSignalIdWidth(65),
	    m_globalModWidth(50),
	    m_globalSlotWidth(30),
	    m_globalChanWidth(55),
	    m_globalTypeWidth(40),

	    m_pinstateSignalWidth(90),
	    m_pinstateVihWidth(60),
	    m_pinstateVilWidth(60),
	    m_pinstateVihhWidth(60),
	    m_pinstateDRangeWidth(50),
	    m_pinstateDEnableWidth(60),
	    m_pinstateStateWidth(60),
	    m_pinstateModeWidth(60),
	    m_pinstateVohWidth(60),
	    m_pinstateVolWidth(60),
	    m_pinstateCRangeWidth(50),
	    m_pinstateCEnableWidth(60),

	    m_pinpmuSignalWidth(90),
	    m_pinpmuModeWidth(60),
	    m_pinpmuConnectWidth(60),
	    m_pinpmuTurnOnWidth(50),
	    m_pinpmuVForceWidth(50),
	    m_pinpmuVLimitHiWidth(60),
	    m_pinpmuVLimitLoWidth(60),
	    m_pinpmuVRangeWidth(60),
	    m_pinpmuIForceWidth(50),
	    m_pinpmuILimitHiWidth(60),
	    m_pinpmuILimitLoWidth(60),
	    m_pinpmuIRangeWidth(60),
	    m_pinpmuClampHiWidth(65),
	    m_pinpmuClampLoWidth(65),
	    m_pinpmuClampRangeWidth(55),
	    m_pinpmuClampEnableWidth(55),
	    m_pinpmuADCCmpPFResultWidth(40),
	    m_pinpmuADCConnectWidth(50),
	    m_pinpmuADCDelayWidth(60),
	    m_pinpmuADCMeasureWidth(70),

	    m_timingTimingWidth(100),
	    m_timingWftWidth(100),
	    m_timingPeriodWidth(50),
	    m_timingSignalWidth(100),
	    m_timingWfcWidth(50),
	    m_timingEvt0Width(50),
	    m_timingEvt0ValWidth(50),
	    m_timingEvt1Width(50),
	    m_timingEvt1ValWidth(50),
	    m_timingEvt2Width(50),
	    m_timingEvt2ValWidth(50),
	    m_timingEvt3Width(50),
	    m_timingEvt3ValWidth(50),

	    m_dpsSignalWidth(90),
	    m_dpsIndexWidth(40),
	    m_dpsConnectWidth(60),
	    m_dpsVForceWidth(60),
	    m_dpsVForceRangeWidth(60),
	    m_dpsModeWidth(60),
	    m_dpsFilterWidth(60),
	    m_dpsLimitHiWidth(60),
	    m_dpsLimitLoWidth(60),
	    m_dpsIRangeWidth(60),
	    m_dpsVRangeWidth(60),
	    m_dpsSampleWidth(60),
	    m_dpsIntervalWidth(60),
	    m_dpsDelayWidth(60),
	    m_dpsClampWidth(60),
	    m_dpsClampRangeWidth(60),
	    m_dpsResultWidth(60),
	    m_dpsPFResultWidth(40),

	    m_visSignalWidth(90),
	    m_visVGateStateWidth(60),
	    m_visIGateStateWidth(60),
	    m_visOGateHiWidth(60),
	    m_visOGateLoWidth(60),
	    m_visKelvinLinkWidth(50),
	    m_visKelvinClampWidth(45),
	    m_visPwrAmpWidth(60),
	    m_visVForceWidth(60),
	    m_visVForceRangeWidth(60),
	    m_visClampPlusWidth(60),
	    m_visClampMinusWidth(60),
	    m_visClampRangeWidth(60),
	    m_visIRangeWidth(60),
	    m_visMeasModeWidth(80),
	    m_visDiffVRangeWidth(80),
	    m_visFilterWidth(80),
	    m_visSampleModeWidth(85),
	    m_visSampleNumberWidth(60),
	    m_visFreqWidth(70),
	    m_visPeriodicWidth(60),
	    m_visSlewRateWidth(60),
	    m_visCompWidth(85),
	    m_visDelayWidth(60),
	    m_visLimitHiWidth(60),
	    m_visLimitLoWidth(60),
	    m_visResultWidth(60),
	    m_visPFResultWidth(40),

	    m_dibuSignalWidth(90),
	    m_dibuChanTypeWidth(100),
	    m_dibuStatusWidth(100),
	    m_dibuConnectWidth(100),
	    m_dibuSupplyStatWidth(100),
	    m_dibuSupplyModeWidth(100),
	    m_dibuCBitsValWidth(100),
	    m_dibuCBitsReadValWidth(100),

		m_hdviSignalWidth(90),
		m_hdviModeWidth(100),
		m_hdviOnOffStatusWidth(100),
		m_hdviConForceLoopWidth(100),
		m_hdviConSenseWidth(100),
		m_hdviForceModeWidth(100),
		m_hdviVForceWidth(100),
		m_hdviVForceRangeWidth(100),
		m_hdviIForceWidth(100),
		m_hdviIForceRangeWidth(100),
		m_hdviVClampStatusWidth(100),
		m_hdviVClampHiWidth(100),
		m_hdviVClampHiRangeWidth(100),
		m_hdviVClampLoWidth(100),
		m_hdviVClampLoRangeWidth(100),
		m_hdviIClampStatusWidth(100),
		m_hdviIClampSrcWidth(100),
		m_hdviIClampSrcRangeWidth(100),
		m_hdviIClampSinkWidth(100),
		m_hdviIClampSinkRangeWidth(100),
		m_hdviVLimitHiWidth(100),
		m_hdviVLimitHiRangeWidth(100),
		m_hdviVLimitLoWidth(100),
		m_hdviVLimitLoRangeWidth(100),
		m_hdviILimitHiWidth(100),
		m_hdviILimitHiRangeWidth(100),
		m_hdviILimitLoWidth(100),
		m_hdviILimitLoRangeWidth(100),
		m_hdviSlewRateSettingWidth(100),
		m_hdviCaptureSampleCountWidth(100),
		m_hdviLoopModeWidth(100),
		m_hdviStartAddrWidth(100),
		m_hdviStopAddrWidth(100),
		m_hdviRunModeWidth(100),
		m_hdviClockFrequenceyWidth(100),
		m_hdviIsBusyWidth(100),
		m_hdviHasAlarmWidth(100),
		m_hdviAlarmLimitWidth(100),
		m_hdviAlarmCondWidth(100),
		m_hdviRealtimeAlarmWidth(100),
		m_hdviLatchedAlarmWidth(100),
		m_hdviWaveformNumWidth(100),
		m_hdviWaveformNameWidth(100),
		m_hdviWaveformAddrWidth(100),
		m_hdviWaveformSizeWidth(100),
        m_hdviMeasResultWidth(100)
	{
	}
	~CSCVisualizeJobOptions(){
	}
	CSCVisualizeJobOptions(const CSCVisualizeJobOptions& source) {
		copyData(source);
	}
	CSCVisualizeJobOptions& operator=(const CSCVisualizeJobOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}


	// Global column widths
	void setGlobalSignalIdWidth (unsigned int width) { m_globalSignalIdWidth = width; };
	unsigned int getGlobalSignalIdWidth() const { return m_globalSignalIdWidth; };
	void setGlobalModWidth (unsigned int width) { m_globalModWidth = width; };
	unsigned int getGlobalModWidth() const { return m_globalModWidth; };
	void setGlobalSlotWidth (unsigned int width) { m_globalSlotWidth = width; };
	unsigned int getGlobalSlotWidth() const { return m_globalSlotWidth; };
	void setGlobalChanWidth (unsigned int width) { m_globalChanWidth = width; };
	unsigned int getGlobalChanWidth() const { return m_globalChanWidth; };
	void setGlobalTypeWidth (unsigned int width) { m_globalTypeWidth = width; };
	unsigned int getGlobalTypeWidth() const { return m_globalTypeWidth; };

	// Pinstate column widths
	void setPinstateSignalWidth (unsigned int width) { m_pinstateSignalWidth = width; };
	unsigned int getPinstateSignalWidth() const { return m_pinstateSignalWidth; };
	void setPinstateVihWidth (unsigned int width) { m_pinstateVihWidth = width; };
	unsigned int getPinstateVihWidth() const { return m_pinstateVihWidth; };
	void setPinstateVilWidth (unsigned int width) { m_pinstateVilWidth = width; };
	unsigned int getPinstateVilWidth() const { return m_pinstateVilWidth; };
	void setPinstateVihhWidth (unsigned int width) { m_pinstateVihhWidth = width; };
	unsigned int getPinstateVihhWidth() const { return m_pinstateVihhWidth; };
	void setPinstateDRangeWidth (unsigned int width) { m_pinstateDRangeWidth = width; };
	unsigned int getPinstateDRangeWidth() const { return m_pinstateDRangeWidth; };

	void setPinstateDEnableWidth (unsigned int width) { m_pinstateDEnableWidth = width; };
	unsigned int getPinstateDEnableWidth() const { return m_pinstateDEnableWidth; };

	void setPinstateStateWidth (unsigned int width) { m_pinstateStateWidth = width; };
	unsigned int getPinstateStateWidth() const { return m_pinstateStateWidth; };

	void setPinstateModeWidth (unsigned int width) { m_pinstateModeWidth = width; };
	unsigned int getPinstateModeWidth() const { return m_pinstateModeWidth; };

	void setPinstateVohWidth (unsigned int width) { m_pinstateVohWidth = width; };
	unsigned int getPinstateVohWidth() const { return m_pinstateVohWidth; };
	void setPinstateVolWidth (unsigned int width) { m_pinstateVolWidth = width; };
	unsigned int getPinstateVolWidth() const { return m_pinstateVolWidth; };
	void setPinstateCRangeWidth (unsigned int width) { m_pinstateCRangeWidth = width; };
	unsigned int getPinstateCRangeWidth() const { return m_pinstateCRangeWidth; };
	void setPinstateCEnableWidth (unsigned int width) { m_pinstateCEnableWidth = width; };
	unsigned int getPinstateCEnableWidth() const { return m_pinstateCEnableWidth; };

	// Pinpmu column widths
	void setPinpmuSignalWidth (unsigned int width) { m_pinpmuSignalWidth = width; };
	unsigned int getPinpmuSignalWidth() const { return m_pinpmuSignalWidth; };
	void setPinpmuModeWidth (unsigned int width) { m_pinpmuModeWidth = width; };
	unsigned int getPinpmuModeWidth() const { return m_pinpmuModeWidth; };
	void setPinpmuConnectWidth (unsigned int width) { m_pinpmuConnectWidth = width; };
	unsigned int getPinpmuConnectWidth() const { return m_pinpmuConnectWidth; };
	void setPinpmuTurnOnWidth (unsigned int width) { m_pinpmuTurnOnWidth = width; };
	unsigned int getPinpmuTurnOnWidth() const { return m_pinpmuTurnOnWidth; };
	void setPinpmuVForceWidth (unsigned int width) { m_pinpmuVForceWidth = width; };
	unsigned int getPinpmuVForceWidth() const { return m_pinpmuVForceWidth; };
	void setPinpmuVLimitHiWidth (unsigned int width) { m_pinpmuVLimitHiWidth = width; };
	unsigned int getPinpmuVLimitHiWidth() const { return m_pinpmuVLimitHiWidth; };
	void setPinpmuVLimitLoWidth (unsigned int width) { m_pinpmuVLimitLoWidth = width; };
	unsigned int getPinpmuVLimitLoWidth() const { return m_pinpmuVLimitLoWidth; };
	void setPinpmuVRangeWidth (unsigned int width) { m_pinpmuVRangeWidth = width; };
	unsigned int getPinpmuVRangeWidth() const { return m_pinpmuVRangeWidth; };
	void setPinpmuIForceWidth (unsigned int width) { m_pinpmuIForceWidth = width; };
	unsigned int getPinpmuIForceWidth() const { return m_pinpmuIForceWidth; };
	void setPinpmuILimitHiWidth (unsigned int width) { m_pinpmuILimitHiWidth = width; };
	unsigned int getPinpmuILimitHiWidth() const { return m_pinpmuILimitHiWidth; };
	void setPinpmuILimitLoWidth (unsigned int width) { m_pinpmuILimitLoWidth = width; };
	unsigned int getPinpmuILimitLoWidth() const { return m_pinpmuILimitLoWidth; };
	void setPinpmuIRangeWidth (unsigned int width) { m_pinpmuIRangeWidth = width; };
	unsigned int getPinpmuIRangeWidth() const { return m_pinpmuIRangeWidth; };
	void setPinpmuClampHiWidth (unsigned int width) { m_pinpmuClampHiWidth = width; };
	unsigned int getPinpmuClampHiWidth() const { return m_pinpmuClampHiWidth; };
	void setPinpmuClampLoWidth (unsigned int width) { m_pinpmuClampLoWidth = width; };
	unsigned int getPinpmuClampLoWidth() const { return m_pinpmuClampLoWidth; };
	void setPinpmuClampRangeWidth (unsigned int width) { m_pinpmuClampRangeWidth = width; };
	unsigned int getPinpmuClampRangeWidth() const { return m_pinpmuClampRangeWidth; };
	void setPinpmuClampEnableWidth (unsigned int width) { m_pinpmuClampEnableWidth = width; };
	unsigned int getPinpmuClampEnableWidth() const { return m_pinpmuClampEnableWidth; };
	void setPinpmuADCCmpPFResultWidth (unsigned int width) { m_pinpmuADCCmpPFResultWidth = width; };
	unsigned int getPinpmuADCCmpPFResultWidth() const { return m_pinpmuADCCmpPFResultWidth; };
	void setPinpmuADCConnectWidth (unsigned int width) { m_pinpmuADCConnectWidth = width; };
	unsigned int getPinpmuADCConnectWidth() const { return m_pinpmuADCConnectWidth; };
	void setPinpmuADCDelayWidth (unsigned int width) { m_pinpmuADCDelayWidth = width; };
	unsigned int getPinpmuADCDelayWidth() const { return m_pinpmuADCDelayWidth; };
	void setPinpmuADCMeasureWidth (unsigned int width) { m_pinpmuADCMeasureWidth = width; };
	unsigned int getPinpmuADCMeasureWidth() const { return m_pinpmuADCMeasureWidth; };

	// Timing column widths
	void setTimingTimingWidth (unsigned int width) { m_timingTimingWidth = width; };
	unsigned int getTimingTimingWidth() const { return m_timingTimingWidth; };
	void setTimingWftWidth (unsigned int width) { m_timingWftWidth = width; };
	unsigned int getTimingWftWidth() const { return m_timingWftWidth; };
	void setTimingPeriodWidth (unsigned int width) { m_timingPeriodWidth = width; };
	unsigned int getTimingPeriodWidth() const { return m_timingPeriodWidth; };
	void setTimingSignalWidth (unsigned int width) { m_timingSignalWidth = width; };
	unsigned int getTimingSignalWidth() const { return m_timingSignalWidth; };
	void setTimingWfcWidth (unsigned int width) { m_timingWfcWidth = width; };
	unsigned int getTimingWfcWidth() const { return m_timingWfcWidth; };
	void setTimingEvt0Width (unsigned int width) { m_timingEvt0Width = width; };
	unsigned int getTimingEvt0Width() const { return m_timingEvt0Width; };
	void setTimingEvt0ValWidth (unsigned int width) { m_timingEvt0ValWidth = width; };
	unsigned int getTimingEvt0ValWidth() const { return m_timingEvt0ValWidth; };
	void setTimingEvt1Width (unsigned int width) { m_timingEvt1Width = width; };
	unsigned int getTimingEvt1Width() const { return m_timingEvt1Width; };
	void setTimingEvt1ValWidth (unsigned int width) { m_timingEvt1ValWidth = width; };
	unsigned int getTimingEvt1ValWidth() const { return m_timingEvt1ValWidth; };
	void setTimingEvt2Width (unsigned int width) { m_timingEvt2Width = width; };
	unsigned int getTimingEvt2Width() const { return m_timingEvt2Width; };
	void setTimingEvt2ValWidth (unsigned int width) { m_timingEvt2ValWidth = width; };
	unsigned int getTimingEvt2ValWidth() const { return m_timingEvt2ValWidth; };
	void setTimingEvt3Width (unsigned int width) { m_timingEvt3Width = width; };
	unsigned int getTimingEvt3Width() const { return m_timingEvt3Width; };
	void setTimingEvt3ValWidth (unsigned int width) { m_timingEvt3ValWidth = width; };
	unsigned int getTimingEvt3ValWidth() const { return m_timingEvt3ValWidth; };

	// DPS column widths
	void setDpsSignalWidth (unsigned int width) { m_dpsSignalWidth = width; };
	unsigned int getDpsSignalWidth() const { return m_dpsSignalWidth; };
	void setDpsIndexWidth (unsigned int width) { m_dpsIndexWidth = width; };
	unsigned int getDpsIndexWidth() const { return m_dpsIndexWidth; };
	void setDpsConnectWidth (unsigned int width) { m_dpsConnectWidth = width; };
	unsigned int getDpsConnectWidth() const { return m_dpsConnectWidth; };
	void setDpsVForceWidth (unsigned int width) { m_dpsVForceWidth = width; };
	unsigned int getDpsVForceWidth() const { return m_dpsVForceWidth; };
	void setDpsVForceRangeWidth (unsigned int width) { m_dpsVForceRangeWidth = width; };
	unsigned int getDpsVForceRangeWidth() const { return m_dpsVForceRangeWidth; };
	void setDpsModeWidth (unsigned int width) { m_dpsModeWidth = width; };
	unsigned int getDpsModeWidth() const { return m_dpsModeWidth; };
	void setDpsFilterWidth (unsigned int width) { m_dpsFilterWidth = width; };
	unsigned int getDpsFilterWidth() const { return m_dpsFilterWidth; };
	void setDpsLimitHiWidth (unsigned int width) { m_dpsLimitHiWidth = width; };
	unsigned int getDpsLimitHiWidth() const { return m_dpsLimitHiWidth; };
	void setDpsLimitLoWidth (unsigned int width) { m_dpsLimitLoWidth = width; };
	unsigned int getDpsLimitLoWidth() const { return m_dpsLimitLoWidth; };
	void setDpsIRangeWidth (unsigned int width) { m_dpsIRangeWidth = width; };
	unsigned int getDpsIRangeWidth() const { return m_dpsIRangeWidth; };
	void setDpsVRangeWidth (unsigned int width) { m_dpsVRangeWidth = width; };
	unsigned int getDpsVRangeWidth() const { return m_dpsVRangeWidth; };
	void setDpsSampleWidth (unsigned int width) { m_dpsSampleWidth = width; };
	unsigned int getDpsSampleWidth() const { return m_dpsSampleWidth; };
	void setDpsIntervalWidth (unsigned int width) { m_dpsIntervalWidth = width; };
	unsigned int getDpsIntervalWidth() const { return m_dpsIntervalWidth; };
	void setDpsDelayWidth (unsigned int width) { m_dpsDelayWidth = width; };
	unsigned int getDpsDelayWidth() const { return m_dpsDelayWidth; };
	void setDpsClampWidth (unsigned int width) { m_dpsClampWidth = width; };
	unsigned int getDpsClampWidth() const { return m_dpsClampWidth; };
	void setDpsClampRangeWidth (unsigned int width) { m_dpsClampRangeWidth = width; };
	unsigned int getDpsClampRangeWidth() const { return m_dpsClampRangeWidth; };
	void setDpsResultWidth (unsigned int width) { m_dpsResultWidth = width; };
	unsigned int getDpsResultWidth() const { return m_dpsResultWidth; };
	void setDpsPFResultWidth (unsigned int width) { m_dpsPFResultWidth = width; };
	unsigned int getDpsPFResultWidth() const { return m_dpsPFResultWidth; };

	// VIS column widths
	void setVisSignalWidth (unsigned int width) { m_visSignalWidth = width; };
	unsigned int getVisSignalWidth() const { return m_visSignalWidth; };
	void setVisVGateStateWidth (unsigned int width) { m_visVGateStateWidth = width; };
	unsigned int getVisVGateStateWidth() const { return m_visVGateStateWidth; };
	void setVisIGateStateWidth (unsigned int width) { m_visIGateStateWidth = width; };
	unsigned int getVisIGateStateWidth() const { return m_visIGateStateWidth; };
	void setVisOGateHiWidth (unsigned int width) { m_visOGateHiWidth = width; };
	unsigned int getVisOGateHiWidth() const { return m_visOGateHiWidth; };
	void setVisOGateLoWidth (unsigned int width) { m_visOGateLoWidth = width; };
	unsigned int getVisOGateLoWidth() const { return m_visOGateLoWidth; };
	void setVisKelvinLinkWidth (unsigned int width) { m_visKelvinLinkWidth = width; };
	unsigned int getVisKelvinLinkWidth() const { return m_visKelvinLinkWidth; };
	void setVisKelvinClampWidth (unsigned int width) { m_visKelvinClampWidth = width; };
	unsigned int getVisKelvinClampWidth() const { return m_visKelvinClampWidth; };
	void setVisPwrAmpWidth (unsigned int width) { m_visPwrAmpWidth = width; };
	unsigned int getVisPwrAmpWidth() const { return m_visPwrAmpWidth; };
	void setVisVForceWidth (unsigned int width) { m_visVForceWidth = width; };
	unsigned int getVisVForceWidth() const { return m_visVForceWidth; };
	void setVisVForceRangeWidth (unsigned int width) { m_visVForceRangeWidth = width; };
	unsigned int getVisVForceRangeWidth() const { return m_visVForceRangeWidth; };
	void setVisClampPlusWidth (unsigned int width) { m_visClampPlusWidth = width; };
	unsigned int getVisClampPlusWidth() const { return m_visClampPlusWidth; };
	void setVisClampMinusWidth (unsigned int width) { m_visClampMinusWidth = width; };
	unsigned int getVisClampMinusWidth() const { return m_visClampMinusWidth; };
	void setVisClampRangeWidth (unsigned int width) { m_visClampRangeWidth = width; };
	unsigned int getVisClampRangeWidth() const { return m_visClampRangeWidth; };
	void setVisIRangeWidth (unsigned int width) { m_visIRangeWidth = width; };
	unsigned int getVisIRangeWidth() const { return m_visIRangeWidth; };
	void setVisMeasModeWidth (unsigned int width) { m_visMeasModeWidth = width; };
	unsigned int getVisMeasModeWidth() const { return m_visMeasModeWidth; };
	void setVisDiffVRangeWidth (unsigned int width) { m_visDiffVRangeWidth = width; };
	unsigned int getVisDiffVRangeWidth() const { return m_visDiffVRangeWidth; };
	void setVisFilterWidth (unsigned int width) { m_visFilterWidth = width; };
	unsigned int getVisFilterWidth() const { return m_visFilterWidth; };
	void setVisSampleModeWidth (unsigned int width) { m_visSampleModeWidth = width; };
	unsigned int getVisSampleModeWidth() const { return m_visSampleModeWidth; };
	void setVisSampleNumberWidth (unsigned int width) { m_visSampleNumberWidth = width; };
	unsigned int getVisSampleNumberWidth() const { return m_visSampleNumberWidth; };
	void setVisFreqWidth (unsigned int width) { m_visFreqWidth = width; };
	unsigned int getVisFreqWidth() const { return m_visFreqWidth; };
	void setVisPeriodicWidth (unsigned int width) { m_visPeriodicWidth = width; };
	unsigned int getVisPeriodicWidth() const { return m_visPeriodicWidth; };
	void setVisSlewRateWidth (unsigned int width) { m_visSlewRateWidth = width; };
	unsigned int getVisSlewRateWidth() const { return m_visSlewRateWidth; };
	void setVisCompWidth (unsigned int width) { m_visCompWidth = width; };
	unsigned int getVisCompWidth() const { return m_visCompWidth; };
	void setVisDelayWidth (unsigned int width) { m_visDelayWidth = width; };
	unsigned int getVisDelayWidth() const { return m_visDelayWidth; };
	void setVisLimitHiWidth (unsigned int width) { m_visLimitHiWidth = width; };
	unsigned int getVisLimitHiWidth() const { return m_visLimitHiWidth; };
	void setVisLimitLoWidth (unsigned int width) { m_visLimitLoWidth = width; };
	unsigned int getVisLimitLoWidth() const { return m_visLimitLoWidth; };
	void setVisResultWidth (unsigned int width) { m_visResultWidth = width; };
	unsigned int getVisResultWidth() const { return m_visResultWidth; };
	void setVisPFResultWidth (unsigned int width) { m_visPFResultWidth = width; };
	unsigned int getVisPFResultWidth() const { return m_visPFResultWidth; };

	// DIBU column widths
	void setDibuSignalWidth (unsigned int width) { m_dibuSignalWidth = width; };
	unsigned int getDibuSignalWidth() const { return m_dibuSignalWidth; };
	void setDibuChanTypeWidth (unsigned int width) { m_dibuChanTypeWidth = width; };
	unsigned int getDibuChanTypeWidth() const { return m_dibuChanTypeWidth; };
	void setDibuStatusWidth (unsigned int width) { m_dibuStatusWidth = width; };
	unsigned int getDibuStatusWidth() const { return m_dibuStatusWidth; };
	void setDibuConnectWidth (unsigned int width) { m_dibuConnectWidth = width; };
	unsigned int getDibuConnectWidth() const { return m_dibuConnectWidth; };
	void setDibuSupplyStatWidth (unsigned int width) { m_dibuSupplyStatWidth = width; };
	unsigned int getDibuSupplyStatWidth() const { return m_dibuSupplyStatWidth; };
	void setDibuSupplyModeWidth (unsigned int width) { m_dibuSupplyModeWidth = width; };
	unsigned int getDibuSupplyModeWidth() const { return m_dibuSupplyModeWidth; };
	void setDibuCBitsValWidth (unsigned int width) { m_dibuCBitsValWidth = width; };
	unsigned int getDibuCBitsValWidth() const { return m_dibuCBitsValWidth; };
	void setDibuCBitsReadValWidth (unsigned int width) { m_dibuCBitsReadValWidth = width; };
	unsigned int getDibuCBitsReadValWidth() const { return m_dibuCBitsReadValWidth; };

	// HDVI column widths
	unsigned int getHdviSignalWidth() const { return m_hdviSignalWidth; }
	void setHdviSignalWidth (unsigned int width) { m_hdviSignalWidth = width; }
	unsigned int getHdviModeWidth() const {return m_hdviModeWidth;}
	void setHdviModeWidth(unsigned int width) {m_hdviModeWidth = width;}
	unsigned int getHdviOnOffStatusWidth() const { return m_hdviOnOffStatusWidth; }
	void setHdviOnOffStatusWidth (unsigned int width) { m_hdviOnOffStatusWidth = width; }
	unsigned int getHdviConForceLoopWidth() const {return m_hdviConForceLoopWidth;}
	void setHdviConForceLoopWidth(unsigned int width) {m_hdviConForceLoopWidth = width;}
	unsigned int getHdviConSenseWidth() const {return m_hdviConSenseWidth;}
	void setHdviConSenseWidth(unsigned int width) {m_hdviConSenseWidth = width;}
	unsigned int getHdviForceModeWidth() const {return m_hdviForceModeWidth;}
	void setHdviForceModeWidth(unsigned int width) {m_hdviForceModeWidth = width;}
	unsigned int getHdviVForceWidth() const {return m_hdviVForceWidth;}
	void setHdviVForceWidth(unsigned int width) {m_hdviVForceWidth = width;}
	unsigned int getHdviVForceRangeWidth() const {return m_hdviVForceRangeWidth;}
	void setHdviVForceRangeWidth (unsigned int width) {m_hdviVForceRangeWidth = width;}
	unsigned int getHdviIForceWidth() const {return m_hdviIForceWidth;}
	void setHdviIForceWidth(unsigned int width) {m_hdviIForceWidth = width;}
	unsigned int getHdviIForceRangeWidth() const {return m_hdviIForceRangeWidth;}
	void setHdviIForceRangeWidth(unsigned int width) {m_hdviIForceRangeWidth = width;}
	unsigned int getHdviVClampStatusWidth() const {return m_hdviVClampStatusWidth;}
	void setHdviVClampStatusWidth(unsigned int width) {m_hdviVClampStatusWidth = width;}
	unsigned int getHdviVClampHiWidth() const {return m_hdviVClampHiWidth;}
	void setHdviVClampHiWidth(unsigned int width) {m_hdviVClampHiWidth = width;}
	unsigned int getHdviVClampHiRangeWidth() const {return m_hdviVClampHiRangeWidth;}
	void setHdviVClampHiRangeWidth(unsigned int width) {m_hdviVClampHiRangeWidth = width;}
	unsigned int getHdviVClampLoWidth() const {return m_hdviVClampLoWidth;}
	void setHdviVClampLoWidth(unsigned int width) {m_hdviVClampLoWidth = width;}
	unsigned int getHdviVClampLoRangeWidth() const {return m_hdviVClampLoRangeWidth;}
	void setHdviVClampLoRangeWidth(unsigned int width) {m_hdviVClampLoRangeWidth = width;}
	unsigned int getHdviIClampStatusWidth() const {return m_hdviIClampStatusWidth;}
	void setHdviIClampStatusWidth(unsigned int width) {m_hdviIClampStatusWidth = width;}
	unsigned int getHdviIClampSrcWidth() const {return m_hdviIClampSrcWidth;}
	void setHdviIClampSrcWidth(unsigned int width) {m_hdviIClampSrcWidth = width;}
	unsigned int getHdviIClampSrcRangeWidth() const {return m_hdviIClampSrcRangeWidth;}
	void setHdviIClampSrcRangeWidth(unsigned int width) {m_hdviIClampSrcRangeWidth = width;}
	unsigned int getHdviIClampSinkWidth() const {return m_hdviIClampSinkWidth;}
	void setHdviIClampSinkWidth(unsigned int width) {m_hdviIClampSinkWidth = width;}
	unsigned int getHdviIClampSinkRangeWidth() const {return m_hdviIClampSinkRangeWidth;}
	void setHdviIClampSinkRangeWidth(unsigned int width) {m_hdviIClampSinkRangeWidth = width;}
	unsigned int getHdviVLimitHiWidth() const {return m_hdviVLimitHiWidth;}
	void setHdviVLimitHiWidth(unsigned int width) {m_hdviVLimitHiWidth = width;}
	unsigned int getHdviVLimitHiRangeWidth() const {return m_hdviVLimitHiRangeWidth;}
	void setHdviVLimitHiRangeWidth(unsigned int width) {m_hdviVLimitHiRangeWidth = width;}
	unsigned int getHdviVLimitLoWidth() const {return m_hdviVLimitLoWidth;}
	void setHdviVLimitLoWidth(unsigned int width) {m_hdviVLimitLoWidth = width;}
	unsigned int getHdviVLimitLoRangeWidth() const {return m_hdviVLimitLoRangeWidth;}
	void setHdviVLimitLoRangeWidth(unsigned int width) {m_hdviVLimitLoRangeWidth = width;}
	unsigned int getHdviILimitHiWidth() const {return m_hdviILimitHiWidth;}
	void setHdviILimitHiWidth(unsigned int width) {m_hdviILimitHiWidth = width;}
	unsigned int getHdviILimitHiRangeWidth() const {return m_hdviILimitHiRangeWidth;}
	void setHdviILimitHiRangeWidth(unsigned int width) {m_hdviILimitHiRangeWidth = width;}
	unsigned int getHdviILimitLoWidth() const {return m_hdviILimitLoWidth;}
	void setHdviILimitLoWidth(unsigned int width) {m_hdviILimitLoWidth = width;}
	unsigned int getHdviILimitLoRangeWidth() const {return m_hdviILimitLoRangeWidth;}
	void setHdviILimitLoRangeWidth(unsigned int width) {m_hdviILimitLoRangeWidth = width;}
	unsigned int getHdviSlewRateSettingWidth() const {return m_hdviSlewRateSettingWidth;}
	void setHdviSlewRateSettingWidth(unsigned int width) { m_hdviSlewRateSettingWidth = width;}
	unsigned int getHdviCaptureSampleCountWidth() const {return m_hdviCaptureSampleCountWidth;}
	void setHdviCaptureSampleCountWidth(unsigned int width) {m_hdviCaptureSampleCountWidth = width;}
	unsigned int getHdviLoopModeWidth() const {return m_hdviLoopModeWidth;}
	void setHdviLoopModeWidth(unsigned int width) {m_hdviLoopModeWidth = width;}
	unsigned int getHdviStartAddressWidth() const {return m_hdviStartAddrWidth;}
	void setHdviStartAddressWidth(unsigned int width){m_hdviStartAddrWidth = width;}
	unsigned int getHdviStopAddressWidth() const {return m_hdviStopAddrWidth;}
	void setHdviStopAddressWidth(unsigned int width){m_hdviStopAddrWidth = width;}
	unsigned int getHdviClockFrequencyWidth() const {return m_hdviClockFrequenceyWidth;}
	void setHdviClockFrequencyWidth(unsigned int width) {m_hdviClockFrequenceyWidth = width;}
	unsigned int getHdviRunModeWidth() const {return m_hdviRunModeWidth;}
	void setHdviRunModeWidth(unsigned int width) {m_hdviRunModeWidth = width;}
	unsigned int getHdviIsBusyWidth() const {return m_hdviIsBusyWidth;}
	void setHdviIsBusyWidth(unsigned int width) {m_hdviIsBusyWidth= width;}
	unsigned int getHdviHasAlarmWidth() const {return m_hdviHasAlarmWidth;}
	void setHdviHasAlarmWidth(unsigned int width) {m_hdviHasAlarmWidth = width;}
	unsigned int getHdviAlarmCondWidth() const {return m_hdviAlarmCondWidth;}
	void setHdviAlarmCondWidth(unsigned int width) {m_hdviAlarmCondWidth = width;}
	unsigned int getHdviAlarmLimitWidth() const {return m_hdviAlarmLimitWidth;}
	void setHdviAlarmLimitWidth(unsigned int width) {m_hdviAlarmLimitWidth = width;}
	unsigned int getHdviRealtimeAlarmWidth() const {return m_hdviRealtimeAlarmWidth;}
	void setHdviRealtimeAlarmWidth(unsigned int width) {m_hdviRealtimeAlarmWidth = width;}
	unsigned int getHdviLatchedAlarmWidth() const {return m_hdviLatchedAlarmWidth;}
	void setHdviLatchedAlarmWidth(unsigned int width) {m_hdviLatchedAlarmWidth = width;}
	unsigned int getHdviWaveformNumWidth() const {return m_hdviWaveformNumWidth;}
	void setHdviWaveformNumWidth(unsigned int width) {m_hdviWaveformNumWidth = width;}
	unsigned int getHdviWaveformNameWidth() const {return m_hdviWaveformNameWidth;}
	void setHdviWaveformNameWidth(unsigned int width) {m_hdviWaveformNameWidth = width;}
	unsigned int getHdviWaveformAddrWidth() const {return m_hdviWaveformAddrWidth;}
	void setHdviWaveformAddrWidth(unsigned int width) {m_hdviWaveformAddrWidth = width;}
	unsigned int getHdviWaveformSizeWidth() const {return m_hdviWaveformSizeWidth;}
	void setHdviWaveformSizeWidth(unsigned int width) {m_hdviWaveformSizeWidth = width;}
    unsigned int getHdviMeasResultWidth() const {return m_hdviMeasResultWidth;}
    void setHdviMeasResultWidth(unsigned int width) {m_hdviMeasResultWidth = width;}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::VisualizeJobOptions;
	}

private:
	void copyData(const CSCVisualizeJobOptions& source) {
	  m_jobVisualizeSetting = source.m_jobVisualizeSetting;

	  m_globalSignalIdWidth = source.m_globalSignalIdWidth;
	  m_globalModWidth = source.m_globalModWidth;
	  m_globalSlotWidth = source.m_globalSlotWidth;
	  m_globalChanWidth = source.m_globalChanWidth;
	  m_globalTypeWidth = source.m_globalTypeWidth;

	  m_pinstateSignalWidth = source.m_pinstateSignalWidth;
	  m_pinstateVihWidth = source.m_pinstateVihWidth;
	  m_pinstateVilWidth = source.m_pinstateVilWidth;
	  m_pinstateVihhWidth = source.m_pinstateVihhWidth;
	  m_pinstateDRangeWidth = source.m_pinstateDRangeWidth;
	  m_pinstateDEnableWidth = source.m_pinstateDEnableWidth;
	  m_pinstateStateWidth = source.m_pinstateStateWidth;
	  m_pinstateModeWidth = source.m_pinstateModeWidth;
	  m_pinstateVohWidth = source.m_pinstateVohWidth;
	  m_pinstateVolWidth = source.m_pinstateVolWidth;
	  m_pinstateCRangeWidth = source.m_pinstateCRangeWidth;
	  m_pinstateCEnableWidth = source.m_pinstateCEnableWidth;

	  m_pinpmuSignalWidth = source.m_pinpmuSignalWidth;
	  m_pinpmuModeWidth = source.m_pinpmuModeWidth;
	  m_pinpmuConnectWidth = source.m_pinpmuConnectWidth;
	  m_pinpmuTurnOnWidth = source.m_pinpmuTurnOnWidth;
	  m_pinpmuVForceWidth = source.m_pinpmuVForceWidth;
	  m_pinpmuVLimitHiWidth = source.m_pinpmuVLimitHiWidth;
	  m_pinpmuVLimitLoWidth = source.m_pinpmuVLimitLoWidth;
	  m_pinpmuVRangeWidth = source.m_pinpmuVRangeWidth;
	  m_pinpmuIForceWidth = source.m_pinpmuIForceWidth;
	  m_pinpmuILimitHiWidth = source.m_pinpmuILimitHiWidth;
	  m_pinpmuILimitLoWidth = source.m_pinpmuILimitLoWidth;
	  m_pinpmuIRangeWidth = source.m_pinpmuIRangeWidth;
	  m_pinpmuClampHiWidth = source.m_pinpmuClampHiWidth;
	  m_pinpmuClampLoWidth = source.m_pinpmuClampLoWidth;
	  m_pinpmuClampRangeWidth = source.m_pinpmuClampRangeWidth;
	  m_pinpmuClampEnableWidth = source.m_pinpmuClampEnableWidth;
	  m_pinpmuADCCmpPFResultWidth = source.m_pinpmuADCCmpPFResultWidth;
	  m_pinpmuADCConnectWidth = source.m_pinpmuADCConnectWidth;
	  m_pinpmuADCDelayWidth = source.m_pinpmuADCDelayWidth;
	  m_pinpmuADCMeasureWidth = source.m_pinpmuADCMeasureWidth;

	  m_timingTimingWidth = source.m_timingTimingWidth;
	  m_timingWftWidth = source.m_timingWftWidth;
	  m_timingPeriodWidth = source.m_timingPeriodWidth;
	  m_timingSignalWidth = source.m_timingSignalWidth;
	  m_timingWfcWidth = source.m_timingWfcWidth;;
	  m_timingEvt0Width = source.m_timingEvt0Width;
	  m_timingEvt0ValWidth = source.m_timingEvt0ValWidth;
	  m_timingEvt1Width = source.m_timingEvt1Width;
	  m_timingEvt1ValWidth = source.m_timingEvt1ValWidth;
	  m_timingEvt2Width = source.m_timingEvt2Width;
	  m_timingEvt2ValWidth = source.m_timingEvt2ValWidth;
	  m_timingEvt3Width = source.m_timingEvt3Width;
	  m_timingEvt3ValWidth = source.m_timingEvt3ValWidth;

	  m_dpsSignalWidth = source.m_dpsSignalWidth;
	  m_dpsIndexWidth = source.m_dpsIndexWidth;
	  m_dpsConnectWidth = source.m_dpsConnectWidth;
	  m_dpsVForceWidth = source.m_dpsVForceWidth;
	  m_dpsVForceRangeWidth = source.m_dpsVForceRangeWidth;
	  m_dpsModeWidth = source.m_dpsModeWidth;
	  m_dpsFilterWidth = source.m_dpsFilterWidth;
	  m_dpsLimitHiWidth = source.m_dpsLimitHiWidth;
	  m_dpsLimitLoWidth = source.m_dpsLimitLoWidth;
	  m_dpsIRangeWidth = source.m_dpsIRangeWidth;
	  m_dpsVRangeWidth = source.m_dpsVRangeWidth;
	  m_dpsSampleWidth = source.m_dpsSampleWidth;
	  m_dpsIntervalWidth = source.m_dpsIntervalWidth;
	  m_dpsDelayWidth = source.m_dpsDelayWidth;
	  m_dpsClampWidth = source.m_dpsClampWidth;
	  m_dpsClampRangeWidth = source.m_dpsClampRangeWidth;
	  m_dpsResultWidth = source.m_dpsResultWidth;
	  m_dpsPFResultWidth = source.m_dpsPFResultWidth;

	  m_visSignalWidth = source.m_visSignalWidth;
	  m_visVGateStateWidth = source.m_visVGateStateWidth;
	  m_visIGateStateWidth  = source.m_visIGateStateWidth;
	  m_visOGateHiWidth  = source.m_visOGateHiWidth;
	  m_visOGateLoWidth  = source.m_visOGateLoWidth;
	  m_visKelvinLinkWidth  = source.m_visKelvinLinkWidth;
	  m_visKelvinClampWidth = source.m_visKelvinClampWidth;
	  m_visPwrAmpWidth  = source.m_visPwrAmpWidth;
	  m_visVForceWidth  = source.m_visVForceWidth;
	  m_visVForceRangeWidth  = source.m_visVForceRangeWidth;
	  m_visClampPlusWidth = source.m_visClampPlusWidth;
	  m_visClampMinusWidth = source.m_visClampMinusWidth;
	  m_visClampRangeWidth = source.m_visClampRangeWidth;
	  m_visIRangeWidth = source.m_visIRangeWidth;
	  m_visMeasModeWidth = source.m_visMeasModeWidth;
	  m_visDiffVRangeWidth = source.m_visDiffVRangeWidth;
	  m_visFilterWidth = source.m_visFilterWidth;
	  m_visSampleModeWidth = source.m_visSampleModeWidth;
	  m_visSampleNumberWidth = source.m_visSampleNumberWidth;
	  m_visFreqWidth = source.m_visFreqWidth;
	  m_visPeriodicWidth = source.m_visPeriodicWidth;
	  m_visSlewRateWidth = source.m_visSlewRateWidth;
	  m_visCompWidth = source.m_visCompWidth;
	  m_visDelayWidth = source.m_visDelayWidth;
	  m_visLimitHiWidth = source.m_visLimitHiWidth;
	  m_visLimitLoWidth = source.m_visLimitLoWidth;
	  m_visResultWidth = source.m_visResultWidth;
	  m_visPFResultWidth = source.m_visPFResultWidth;

	  m_dibuSignalWidth = source.m_dibuSignalWidth;
	  m_dibuChanTypeWidth = source.m_dibuChanTypeWidth;
	  m_dibuStatusWidth = source.m_dibuStatusWidth;
	  m_dibuConnectWidth = source.m_dibuConnectWidth;
	  m_dibuSupplyStatWidth = source.m_dibuSupplyStatWidth;
	  m_dibuSupplyModeWidth = source.m_dibuSupplyModeWidth;
	  m_dibuCBitsValWidth = source.m_dibuCBitsValWidth;
	  m_dibuCBitsReadValWidth = source.m_dibuCBitsReadValWidth;

		m_hdviSignalWidth= source.m_hdviSignalWidth;
		m_hdviModeWidth= source.m_hdviModeWidth;
		m_hdviOnOffStatusWidth = source.m_hdviOnOffStatusWidth;
		m_hdviConForceLoopWidth= source.m_hdviConForceLoopWidth;
		m_hdviConSenseWidth= source.m_hdviConSenseWidth;
		m_hdviForceModeWidth= source.m_hdviForceModeWidth;
		m_hdviVForceWidth= source.m_hdviVForceWidth;
		m_hdviVForceRangeWidth= source.m_hdviVForceRangeWidth;
		m_hdviIForceWidth= source.m_hdviIForceWidth;
		m_hdviIForceRangeWidth= source.m_hdviIForceRangeWidth;
		m_hdviVClampStatusWidth= source.m_hdviVClampStatusWidth;
		m_hdviVClampHiWidth= source.m_hdviVClampHiWidth;
		m_hdviVClampHiRangeWidth= source.m_hdviVClampHiRangeWidth;
		m_hdviVClampLoWidth= source.m_hdviVClampLoWidth;
		m_hdviVClampLoRangeWidth= source.m_hdviVClampLoRangeWidth;
		m_hdviIClampStatusWidth= source.m_hdviIClampStatusWidth;
		m_hdviIClampSrcWidth= source.m_hdviIClampSrcWidth;
		m_hdviIClampSrcRangeWidth= source.m_hdviIClampSrcRangeWidth;
		m_hdviIClampSinkWidth= source.m_hdviIClampSinkWidth;
		m_hdviIClampSinkRangeWidth= source.m_hdviIClampSinkRangeWidth;
		m_hdviVLimitHiWidth = source.m_hdviVLimitHiWidth;
		m_hdviVLimitHiRangeWidth = source.m_hdviVLimitHiRangeWidth;
		m_hdviVLimitLoWidth = source.m_hdviVLimitLoWidth;
		m_hdviVLimitLoRangeWidth = source.m_hdviVLimitLoRangeWidth;
		m_hdviILimitHiWidth = source.m_hdviILimitHiWidth;
		m_hdviILimitHiRangeWidth = source.m_hdviILimitHiRangeWidth;
		m_hdviILimitLoWidth = source.m_hdviILimitLoWidth;
		m_hdviILimitLoRangeWidth = source.m_hdviILimitLoRangeWidth;
		m_hdviSlewRateSettingWidth= source.m_hdviSlewRateSettingWidth;
		m_hdviCaptureSampleCountWidth= source.m_hdviCaptureSampleCountWidth;
		m_hdviLoopModeWidth= source.m_hdviLoopModeWidth;
		m_hdviStartAddrWidth= source.m_hdviStartAddrWidth;
		m_hdviStopAddrWidth= source.m_hdviStopAddrWidth;
		m_hdviRunModeWidth= source.m_hdviRunModeWidth;
		m_hdviClockFrequenceyWidth= source.m_hdviClockFrequenceyWidth;
		m_hdviIsBusyWidth= source.m_hdviIsBusyWidth;
		m_hdviHasAlarmWidth= source.m_hdviHasAlarmWidth;
		m_hdviAlarmLimitWidth= source.m_hdviAlarmLimitWidth;
		m_hdviAlarmCondWidth= source.m_hdviAlarmCondWidth;
		m_hdviRealtimeAlarmWidth= source.m_hdviRealtimeAlarmWidth;
		m_hdviLatchedAlarmWidth= source.m_hdviLatchedAlarmWidth;
		m_hdviWaveformNumWidth= source.m_hdviWaveformNumWidth;
		m_hdviWaveformNameWidth= source.m_hdviWaveformNameWidth;
		m_hdviWaveformAddrWidth= source.m_hdviWaveformAddrWidth;
		m_hdviWaveformSizeWidth= source.m_hdviWaveformSizeWidth;
        m_hdviMeasResultWidth= source.m_hdviMeasResultWidth;
	}

	// Global column widths
	unsigned int m_globalSignalIdWidth;
	unsigned int m_globalModWidth;
	unsigned int m_globalSlotWidth;
	unsigned int m_globalChanWidth;
	unsigned int m_globalTypeWidth;

	// Pinstate column widths
	unsigned int m_pinstateSignalWidth;
	unsigned int m_pinstateVihWidth;
	unsigned int m_pinstateVilWidth;
	unsigned int m_pinstateVihhWidth;
	unsigned int m_pinstateDRangeWidth;
	unsigned int m_pinstateDEnableWidth;
	unsigned int m_pinstateStateWidth;
	unsigned int m_pinstateModeWidth;
	unsigned int m_pinstateVohWidth;
	unsigned int m_pinstateVolWidth;
	unsigned int m_pinstateCRangeWidth;
	unsigned int m_pinstateCEnableWidth;


	// PinPmu column widths
	unsigned int m_pinpmuSignalWidth;
	unsigned int m_pinpmuModeWidth;
	unsigned int m_pinpmuConnectWidth;
	unsigned int m_pinpmuTurnOnWidth;
	unsigned int m_pinpmuVForceWidth;
	unsigned int m_pinpmuVLimitHiWidth;
	unsigned int m_pinpmuVLimitLoWidth;
	unsigned int m_pinpmuVRangeWidth;
	unsigned int m_pinpmuIForceWidth;
	unsigned int m_pinpmuILimitHiWidth;
	unsigned int m_pinpmuILimitLoWidth;
	unsigned int m_pinpmuIRangeWidth;
	unsigned int m_pinpmuClampHiWidth;
	unsigned int m_pinpmuClampLoWidth;
	unsigned int m_pinpmuClampRangeWidth;
	unsigned int m_pinpmuClampEnableWidth;
	unsigned int m_pinpmuADCCmpPFResultWidth;
	unsigned int m_pinpmuADCConnectWidth;
	unsigned int m_pinpmuADCDelayWidth;
	unsigned int m_pinpmuADCMeasureWidth;

	// Timing column widths
	unsigned int m_timingTimingWidth;
	unsigned int m_timingWftWidth;
	unsigned int m_timingPeriodWidth;
	unsigned int m_timingSignalWidth;
	unsigned int m_timingWfcWidth;
	unsigned int m_timingEvt0Width;
	unsigned int m_timingEvt0ValWidth;
	unsigned int m_timingEvt1Width;
	unsigned int m_timingEvt1ValWidth;
	unsigned int m_timingEvt2Width;
	unsigned int m_timingEvt2ValWidth;
	unsigned int m_timingEvt3Width;
	unsigned int m_timingEvt3ValWidth;

	//  DPS widths
	unsigned int m_dpsSignalWidth;
	unsigned int m_dpsIndexWidth;
	unsigned int m_dpsConnectWidth;
	unsigned int m_dpsVForceWidth;
	unsigned int m_dpsVForceRangeWidth;
	unsigned int m_dpsModeWidth;
	unsigned int m_dpsFilterWidth;
	unsigned int m_dpsLimitHiWidth;
	unsigned int m_dpsLimitLoWidth;
	unsigned int m_dpsIRangeWidth;
	unsigned int m_dpsVRangeWidth;
	unsigned int m_dpsSampleWidth;
	unsigned int m_dpsIntervalWidth;
	unsigned int m_dpsDelayWidth;
	unsigned int m_dpsClampWidth;
	unsigned int m_dpsClampRangeWidth;
	unsigned int m_dpsResultWidth;
	unsigned int m_dpsPFResultWidth;

	//  VIS widths
	unsigned int m_visSignalWidth;
	unsigned int m_visVGateStateWidth;
	unsigned int m_visIGateStateWidth;
	unsigned int m_visOGateHiWidth;
	unsigned int m_visOGateLoWidth;
	unsigned int m_visKelvinLinkWidth;
	unsigned int m_visKelvinClampWidth;
	unsigned int m_visPwrAmpWidth;
	unsigned int m_visVForceWidth;
	unsigned int m_visVForceRangeWidth;
	unsigned int m_visClampPlusWidth;
	unsigned int m_visClampMinusWidth;
	unsigned int m_visClampRangeWidth;
	unsigned int m_visIRangeWidth;
	unsigned int m_visMeasModeWidth;
	unsigned int m_visDiffVRangeWidth;
	unsigned int m_visFilterWidth;
	unsigned int m_visSampleModeWidth;
	unsigned int m_visSampleNumberWidth;
	unsigned int m_visFreqWidth;
	unsigned int m_visPeriodicWidth;
	unsigned int m_visSlewRateWidth;
	unsigned int m_visCompWidth;
	unsigned int m_visDelayWidth;
	unsigned int m_visLimitHiWidth;
	unsigned int m_visLimitLoWidth;
	unsigned int m_visResultWidth;
	unsigned int m_visPFResultWidth;

	//  Dibu widths
	unsigned int m_dibuSignalWidth;
	unsigned int m_dibuChanTypeWidth;
	unsigned int m_dibuStatusWidth;
	unsigned int m_dibuConnectWidth;
	unsigned int m_dibuSupplyStatWidth;
	unsigned int m_dibuSupplyModeWidth;
	unsigned int m_dibuCBitsValWidth;
	unsigned int m_dibuCBitsReadValWidth;

	// Hdvi widths
	unsigned int m_hdviSignalWidth;
	unsigned int m_hdviModeWidth;
	unsigned int m_hdviOnOffStatusWidth;
	unsigned int m_hdviConForceLoopWidth;
	unsigned int m_hdviConSenseWidth;
	unsigned int m_hdviForceModeWidth;
	unsigned int m_hdviVForceWidth;
	unsigned int m_hdviVForceRangeWidth;
	unsigned int m_hdviIForceWidth;
	unsigned int m_hdviIForceRangeWidth;
	unsigned int m_hdviVClampStatusWidth;
	unsigned int m_hdviVClampHiWidth;
	unsigned int m_hdviVClampHiRangeWidth;
	unsigned int m_hdviVClampLoWidth;
	unsigned int m_hdviVClampLoRangeWidth;
	unsigned int m_hdviIClampStatusWidth;
	unsigned int m_hdviIClampSrcWidth;
	unsigned int m_hdviIClampSrcRangeWidth;
	unsigned int m_hdviIClampSinkWidth;
	unsigned int m_hdviIClampSinkRangeWidth;
	unsigned int m_hdviVLimitHiWidth;
	unsigned int m_hdviVLimitHiRangeWidth;
	unsigned int m_hdviVLimitLoWidth;
	unsigned int m_hdviVLimitLoRangeWidth;
	unsigned int m_hdviILimitHiWidth;
	unsigned int m_hdviILimitHiRangeWidth;
	unsigned int m_hdviILimitLoWidth;
	unsigned int m_hdviILimitLoRangeWidth;
	unsigned int m_hdviSlewRateSettingWidth;
	unsigned int m_hdviCaptureSampleCountWidth;
	unsigned int m_hdviLoopModeWidth;
	unsigned int m_hdviStartAddrWidth;
	unsigned int m_hdviStopAddrWidth;
	unsigned int m_hdviRunModeWidth;
	unsigned int m_hdviClockFrequenceyWidth;
	unsigned int m_hdviIsBusyWidth;
	unsigned int m_hdviHasAlarmWidth;
	unsigned int m_hdviAlarmLimitWidth;
	unsigned int m_hdviAlarmCondWidth;
	unsigned int m_hdviRealtimeAlarmWidth;
	unsigned int m_hdviLatchedAlarmWidth;
	unsigned int m_hdviWaveformNumWidth;
	unsigned int m_hdviWaveformNameWidth;
	unsigned int m_hdviWaveformAddrWidth;
	unsigned int m_hdviWaveformSizeWidth;
    unsigned int m_hdviMeasResultWidth;

	std::map<std::string, CSCJobVisualizeSetting*> m_jobVisualizeSetting;

};

#define _VISUALIZETOOL_OPTIONS_H_
#endif //_VISUALIZETOOL_OPTIONS_H_
