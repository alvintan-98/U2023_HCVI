#ifndef _STILTOOL_OPTIONS_H_

#include <bitset>
#include <map>
#include <vector>
#include "CmdResult.h"
#include "CmdColor.h"

class CSCStilToolOptions : public CSCCmdResult
{
 public:
	CSCStilToolOptions()
	  : m_frameX(0),
		m_frameY(0),
		m_frameWidth(0),
		m_frameHeight(0),
		m_sashPosition(165),

		m_readOnlyTxtColor(0, 0, 0),           // black	  
		m_readOnlyBgdColor(192, 192, 192),     // gray
		m_editableTxtColor(0, 0, 0),           // black	  
		m_editableBgdColor(255, 255, 255),     // white
		m_modifiedTxtColor(0, 0, 0),     // black	  
		m_modifiedBgdColor(255, 204, 0), // orange
		m_afterExecuteTxtColor(0, 0, 0),        // black	  
		m_afterExecuteBgdColor(0, 255, 0),      // green
		m_dependTxtColor(0, 0, 0),       // black @@@ keep same as modifiedTxtColor  
		m_dependBgdColor(255, 204, 0),    // orange @@@ keep same as modifiedBgdColor  
		m_searchedTxtColor(0, 0, 0),	// black
		m_searchedBgdColor(100, 140, 252) // blue
	{
		m_options[ViewToolBar] = true;
		m_options[ViewPatExecExp] = true;
		m_options[ViewSpecBlkExp] = true;
		m_options[ViewLogWin] = false;
	}
	~CSCStilToolOptions(){}
	CSCStilToolOptions(const CSCStilToolOptions& source) {
		copyData(source);
	}
	CSCStilToolOptions& operator=(const CSCStilToolOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::StilToolOptions;
	}

	typedef enum {
		ViewToolBar,
		ViewPatExecExp,
		ViewSpecBlkExp,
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

	void setSashPosition(int pos) {
		m_sashPosition = pos;
	}
	unsigned int getSashPosition() { return m_sashPosition; }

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

	const CSCCmdColor& getModifiedTxtColor() const {
		return m_modifiedTxtColor;
	}
	void setModifiedTxtColor(const CSCCmdColor& color) {
		m_modifiedTxtColor = color;
	}
	const CSCCmdColor& getModifiedBgdColor() const {
		return m_modifiedBgdColor;
	}
	void setModifiedBgdColor(const CSCCmdColor& color) {
		m_modifiedBgdColor = color;
	}

	const CSCCmdColor& getAfterExecuteTxtColor() const {
		return m_afterExecuteTxtColor;
	}
	void setAfterExecuteTxtColor(const CSCCmdColor& color) {
		m_afterExecuteTxtColor = color;
	}
	const CSCCmdColor& getAfterExecuteBgdColor() const {
		return m_afterExecuteBgdColor;
	}
	void setAfterExecuteBgdColor(const CSCCmdColor& color) {
		m_afterExecuteBgdColor = color;
	}

	const CSCCmdColor& getDependTxtColor() const {
		//return m_dependTxtColor; //@@@ keep same as modifiedTxtColor  
		return m_modifiedTxtColor;

	}
	void setDependTxtColor(const CSCCmdColor& color) {
		m_dependTxtColor = color;
	}
	const CSCCmdColor& getDependBgdColor() const {
		//return m_dependBgdColor; //@@@ keep same as modifiedTxtColor  
		return m_modifiedBgdColor;
	}
	void setDependBgdColor(const CSCCmdColor& color) {
		m_dependBgdColor = color;
	}

	const CSCCmdColor& getSearchedTxtColor() const {
		return m_searchedTxtColor; 
	}
	void setSearchedTxtColor(const CSCCmdColor& color) {
		m_searchedTxtColor = color;
	}
	const CSCCmdColor& getSearchedBgdColor() const {
		return m_searchedBgdColor; 
	}
	void setSearchedBgdColor(const CSCCmdColor& color) {
		m_searchedBgdColor = color;
	}

private:
	void copyData(const CSCStilToolOptions& source) {
		m_options = source.m_options;
		m_frameX = source.m_frameX;
		m_frameY = source.m_frameY;
		m_frameWidth = source.m_frameWidth;
		m_frameHeight = source.m_frameHeight;
		m_sashPosition = source.m_sashPosition;

		m_readOnlyTxtColor = source.m_readOnlyTxtColor;
		m_readOnlyBgdColor = source.m_readOnlyBgdColor;
		m_editableTxtColor = source.m_editableTxtColor;
		m_editableBgdColor = source.m_editableBgdColor;
		m_modifiedTxtColor = source.m_modifiedTxtColor;
		m_modifiedBgdColor = source.m_modifiedBgdColor;
		m_afterExecuteTxtColor = source.m_afterExecuteTxtColor;
		m_afterExecuteBgdColor = source.m_afterExecuteBgdColor;
		m_dependTxtColor = source.m_dependTxtColor;
		m_dependBgdColor = source.m_dependBgdColor;
		m_searchedTxtColor = source.m_searchedTxtColor;
		m_searchedBgdColor = source.m_searchedBgdColor;

	}

	std::bitset<NumOptions>m_options;
	unsigned int m_frameX;
	unsigned int m_frameY;
	unsigned int m_frameWidth;
	unsigned int m_frameHeight;
	unsigned int m_sashPosition;
	
	CSCCmdColor m_readOnlyTxtColor;
	CSCCmdColor m_readOnlyBgdColor;
	CSCCmdColor m_editableTxtColor;
	CSCCmdColor m_editableBgdColor;
	CSCCmdColor m_modifiedTxtColor;
	CSCCmdColor m_modifiedBgdColor;
	CSCCmdColor m_afterExecuteTxtColor;
	CSCCmdColor m_afterExecuteBgdColor;
	CSCCmdColor m_dependTxtColor;
	CSCCmdColor m_dependBgdColor;
	CSCCmdColor m_searchedTxtColor;
	CSCCmdColor m_searchedBgdColor;
};

// STIL Pattern Specific Options
class CSCStilToolJobOptions : public CSCCmdResult
{
 public:
  CSCStilToolJobOptions()
	  : m_categoryVarWidth(80),
	    m_categorySelectorWidth(60),
	    m_categorySelectorNameWidth(120),
	    m_categoryMeasValueWidth(80),
	    m_categoryMinExprWidth(80),
	    m_categoryMinValWidth(80),
	    m_categoryTypExprWidth(80),
	    m_categoryTypValWidth(80),
	    m_categoryMaxExprWidth(80),
	    m_categoryMaxValWidth(80),

	    m_dclevelsSignalWidth(60),
	    m_dclevelsVIHExprWidth(80),
	    m_dclevelsVIHValWidth(80),
	    m_dclevelsVILExprWidth(80),
	    m_dclevelsVILValWidth(80),
	    m_dclevelsVIHHExprWidth(80),
	    m_dclevelsVIHHValWidth(80),
	    m_dclevelsVOHExprWidth(80),
	    m_dclevelsVOHValWidth(80),
	    m_dclevelsVOLExprWidth(80),
	    m_dclevelsVOLValWidth(80),
	
		m_hdviSignalWidth(80),
		m_hdviVisVForceExprWidth(80),
		m_hdviVisVForceValWidth(80),
		m_hdviVisVForceRngExprWidth(80),
		m_hdviVisVForceRngValWidth(80),
		m_hdviVisIForceExprWidth(80),
		m_hdviVisIForceValWidth(80),
		m_hdviVisIForceRngExprWidth(80),
		m_hdviVisIForceRngValWidth(80),
		m_hdviVisVClampHiExprWidth(80),
		m_hdviVisVClampHiValWidth(80),
		m_hdviVisVClampHiRngExprWidth(80),
		m_hdviVisVClampHiRngValWidth(80),
		m_hdviVisVClampLoExprWidth(80),
		m_hdviVisVClampLoValWidth(80),
		m_hdviVisVClampLoRngExprWidth(80),
		m_hdviVisVClampLoRngValWidth(80),
		m_hdviVisIClampSrcExprWidth(80),
		m_hdviVisIClampSrcValWidth(80),
		m_hdviVisIClampSrcRngExprWidth(80),
		m_hdviVisIClampSrcRngValWidth(80),
		m_hdviVisIClampSinkExprWidth(80),
		m_hdviVisIClampSinkValWidth(80),
		m_hdviVisIClampSinkRngExprWidth(80),
		m_hdviVisIClampSinkRngValWidth(80),
		m_hdviVisVLimitHiExprWidth(80),
		m_hdviVisVLimitHiValWidth(80),
		m_hdviVisVLimitHiRngExprWidth(80),
		m_hdviVisVLimitHiRngValWidth(80),
		m_hdviVisVLimitLoExprWidth(80),
		m_hdviVisVLimitLoValWidth(80),
		m_hdviVisVLimitLoRngExprWidth(80),
		m_hdviVisVLimitLoRngValWidth(80),
		m_hdviVisILimitHiExprWidth(80),
		m_hdviVisILimitHiValWidth(80),
		m_hdviVisILimitHiRngExprWidth(80),
		m_hdviVisILimitHiRngValWidth(80),
		m_hdviVisILimitLoExprWidth(80),
		m_hdviVisILimitLoValWidth(80),
		m_hdviVisILimitLoRngExprWidth(80),
		m_hdviVisILimitLoRngValWidth(80),
		m_hdviPasVForceExprWidth(80),
		m_hdviPasVForceValWidth(80),
		m_hdviPasVForceRngExprWidth(80),
		m_hdviPasVForceRngValWidth(80),
		m_hdviPasClockFreqExprWidth(80),
		m_hdviPasClockFreqValWidth(80),

	    m_timingWftWidth(80),
	    m_timingPeriodExprWidth(80),
	    m_timingPeriodValWidth(80),
	    m_timingSignalWidth(100),
	    m_timingWfcWidth(60),
	    m_timingEvt0ExprWidth(80),
	    m_timingEvt0ValWidth(80),
	    m_timingEvt0EventWidth(80),
	    m_timingEvt1ExprWidth(80),
	    m_timingEvt1ValWidth(80),
	    m_timingEvt1EventWidth(80),
	    m_timingEvt2ExprWidth(80),
	    m_timingEvt2ValWidth(80),
	    m_timingEvt2EventWidth(80),
	    m_timingEvt3ExprWidth(80),
	    m_timingEvt3ValWidth(80),
	    m_timingEvt3EventWidth(80),

	    m_patBurstPatternWidth(100),
	    m_patBurstStartAddrWidth(150),
	    m_patBurstSizeWidth(80),
	    m_patBurstLabelWidth(200),
	    m_patBurstAddressWidth(80)
	{
	}

	~CSCStilToolJobOptions(){}
	CSCStilToolJobOptions(const CSCStilToolJobOptions& source) {
		copyData(source);
	}
	CSCStilToolJobOptions& operator=(const CSCStilToolJobOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	void setCategoryVarWidth (unsigned int width) { m_categoryVarWidth = width; };
	unsigned int getCategoryVarWidth() const { return m_categoryVarWidth; };
	void setCategorySelectorWidth (unsigned int width) { m_categorySelectorWidth = width; };
	unsigned int getCategorySelectorWidth() const { return m_categorySelectorWidth; };
	void setCategorySelectorNameWidth (unsigned int width) { m_categorySelectorNameWidth = width; };
	unsigned int getCategorySelectorNameWidth() const { return m_categorySelectorNameWidth; };
	void setCategoryMeasValueWidth (unsigned int width) { m_categoryMeasValueWidth = width; };
	unsigned int getCategoryMeasValueWidth() const { return m_categoryMeasValueWidth; };
	void setCategoryMinExprWidth (unsigned int width) { m_categoryMinExprWidth = width; };
	unsigned int getCategoryMinExprWidth() const { return m_categoryMinExprWidth; };
	void setCategoryMinValWidth (unsigned int width) { m_categoryMinValWidth = width; };
	unsigned int getCategoryMinValWidth() const { return m_categoryMinValWidth; };
	void setCategoryTypExprWidth (unsigned int width) { m_categoryTypExprWidth = width; };
	unsigned int getCategoryTypExprWidth() const { return m_categoryTypExprWidth; };
	void setCategoryTypValWidth (unsigned int width) { m_categoryTypValWidth = width; };
	unsigned int getCategoryTypValWidth() const { return m_categoryTypValWidth; };
	void setCategoryMaxExprWidth (unsigned int width) { m_categoryMaxExprWidth = width; };
	unsigned int getCategoryMaxExprWidth() const { return m_categoryMaxExprWidth; };
	void setCategoryMaxValWidth (unsigned int width) { m_categoryMaxValWidth = width; };
	unsigned int getCategoryMaxValWidth() const { return m_categoryMaxValWidth; };

	void setDcLevelsSignalWidth (unsigned int width) { m_dclevelsSignalWidth = width; };
	unsigned int getDcLevelsSignalWidth() const { return m_dclevelsSignalWidth; };
	void setDcLevelsVIHExprWidth (unsigned int width) { m_dclevelsVIHExprWidth = width; };
	unsigned int getDcLevelsVIHExprWidth() const { return m_dclevelsVIHExprWidth; };
	void setDcLevelsVIHValWidth (unsigned int width) { m_dclevelsVIHValWidth = width; };
	unsigned int getDcLevelsVIHValWidth() const { return m_dclevelsVIHValWidth; };
	void setDcLevelsVILExprWidth (unsigned int width) { m_dclevelsVILExprWidth = width; };
	unsigned int getDcLevelsVILExprWidth() const { return m_dclevelsVILExprWidth; };
	void setDcLevelsVILValWidth (unsigned int width) { m_dclevelsVILValWidth = width; };
	unsigned int getDcLevelsVILValWidth() const { return m_dclevelsVILValWidth; };
	void setDcLevelsVIHHExprWidth (unsigned int width) { m_dclevelsVIHHExprWidth = width; };
	unsigned int getDcLevelsVIHHExprWidth() const { return m_dclevelsVIHHExprWidth; };
	void setDcLevelsVIHHValWidth (unsigned int width) { m_dclevelsVIHHValWidth = width; };
	unsigned int getDcLevelsVIHHValWidth() const { return m_dclevelsVIHHValWidth; };
	void setDcLevelsVOHExprWidth (unsigned int width) { m_dclevelsVOHExprWidth = width; };
	unsigned int getDcLevelsVOHExprWidth() const { return m_dclevelsVOHExprWidth; };
	void setDcLevelsVOHValWidth (unsigned int width) { m_dclevelsVOHValWidth = width; };
	unsigned int getDcLevelsVOHValWidth() const { return m_dclevelsVOHValWidth; };
	void setDcLevelsVOLExprWidth (unsigned int width) { m_dclevelsVOLExprWidth = width; };
	unsigned int getDcLevelsVOLExprWidth() const { return m_dclevelsVOLExprWidth; };
	void setDcLevelsVOLValWidth (unsigned int width) { m_dclevelsVOLValWidth = width; };
	unsigned int getDcLevelsVOLValWidth() const { return m_dclevelsVOLValWidth; };

	void setHdviSignalWidth (unsigned int width) { m_hdviSignalWidth = width; };
	unsigned int getHdviSignalWidth() const { return m_hdviSignalWidth; };
	void setHdviVisVForceExprWidth(unsigned int width) { m_hdviVisVForceExprWidth = width; };
	unsigned int getHdviVisVForceExprWidth() const { return m_hdviVisVForceExprWidth;}
	void setHdviVisVForceValWidth(unsigned int width) { m_hdviVisVForceValWidth = width; };
	unsigned int getHdviVisVForceValWidth() const { return m_hdviVisVForceValWidth;}
	void setHdviVisVForceRngExprWidth(unsigned int width) { m_hdviVisVForceRngExprWidth = width; };
	unsigned int getHdviVisVForceRngExprWidth() const { return m_hdviVisVForceRngExprWidth;}
	void setHdviVisVForceRngValWidth(unsigned int width) { m_hdviVisVForceRngValWidth = width; };
	unsigned int getHdviVisVForceRngValWidth() const { return m_hdviVisVForceRngValWidth;}
	void setHdviVisIForceExprWidth(unsigned int width) { m_hdviVisIForceExprWidth = width; };
	unsigned int getHdviVisIForceExprWidth() const { return m_hdviVisIForceExprWidth;}
	void setHdviVisIForceValWidth(unsigned int width) { m_hdviVisIForceValWidth = width; };
	unsigned int getHdviVisIForceValWidth() const { return m_hdviVisIForceValWidth;}
	void setHdviVisIForceRngExprWidth(unsigned int width) { m_hdviVisIForceRngExprWidth = width; };
	unsigned int getHdviVisIForceRngExprWidth() const { return m_hdviVisIForceRngExprWidth;}
	void setHdviVisIForceRngValWidth(unsigned int width) { m_hdviVisIForceRngValWidth = width; };
	unsigned int getHdviVisIForceRngValWidth() const { return m_hdviVisIForceRngValWidth;}
	void setHdviVisVClampHiExprWidth(unsigned int width) { m_hdviVisVClampHiExprWidth = width; };
	unsigned int getHdviVisVClampHiExprWidth() const { return m_hdviVisVClampHiExprWidth;}
	void setHdviVisVClampHiValWidth(unsigned int width) { m_hdviVisVClampHiValWidth = width; };
	unsigned int getHdviVisVClampHiValWidth() const { return m_hdviVisVClampHiValWidth;}
	void setHdviVisVClampHiRngExprWidth(unsigned int width) { m_hdviVisVClampHiRngExprWidth = width; };
	unsigned int getHdviVisVClampHiRngExprWidth() const { return m_hdviVisVClampHiRngExprWidth;}
	void setHdviVisVClampHiRngValWidth(unsigned int width) { m_hdviVisVClampHiRngValWidth = width; };
	unsigned int getHdviVisVClampHiRngValWidth() const { return m_hdviVisVClampHiRngValWidth;}
	void setHdviVisVClampLoExprWidth(unsigned int width) { m_hdviVisVClampLoExprWidth = width; };
	unsigned int getHdviVisVClampLoExprWidth() const { return m_hdviVisVClampLoExprWidth;}
	void setHdviVisVClampLoValWidth(unsigned int width) { m_hdviVisVClampLoValWidth = width; };
	unsigned int getHdviVisVClampLoValWidth() const { return m_hdviVisVClampLoValWidth;}
	void setHdviVisVClampLoRngExprWidth(unsigned int width) { m_hdviVisVClampLoRngExprWidth = width; };
	unsigned int getHdviVisVClampLoRngExprWidth() const { return m_hdviVisVClampLoRngExprWidth;}
	void setHdviVisVClampLoRngValWidth(unsigned int width) { m_hdviVisVClampLoRngValWidth = width; };
	unsigned int getHdviVisVClampLoRngValWidth() const { return m_hdviVisVClampLoRngValWidth;}
	void setHdviVisIClampSrcExprWidth(unsigned int width) { m_hdviVisIClampSrcExprWidth = width; };
	unsigned int getHdviVisIClampSrcExprWidth() const { return m_hdviVisIClampSrcExprWidth;}
	void setHdviVisIClampSrcValWidth(unsigned int width) { m_hdviVisIClampSrcValWidth = width; };
	unsigned int getHdviVisIClampSrcValWidth() const { return m_hdviVisIClampSrcValWidth;}
	void setHdviVisIClampSrcRngExprWidth(unsigned int width) { m_hdviVisIClampSrcRngExprWidth = width; };
	unsigned int getHdviVisIClampSrcRngExprWidth() const { return m_hdviVisIClampSrcRngExprWidth;}
	void setHdviVisIClampSrcRngValWidth(unsigned int width) { m_hdviVisIClampSrcRngValWidth = width; };
	unsigned int getHdviVisIClampSrcRngValWidth() const { return m_hdviVisIClampSrcRngValWidth;}
	void setHdviVisIClampSinkExprWidth(unsigned int width) { m_hdviVisIClampSinkExprWidth = width; };
	unsigned int getHdviVisIClampSinkExprWidth() const { return m_hdviVisIClampSinkExprWidth;}
	void setHdviVisIClampSinkValWidth(unsigned int width) { m_hdviVisIClampSinkValWidth = width; };
	unsigned int getHdviVisIClampSinkValWidth() const { return m_hdviVisIClampSinkValWidth;}
	void setHdviVisIClampSinkRngExprWidth(unsigned int width) { m_hdviVisIClampSinkRngExprWidth = width; };
	unsigned int getHdviVisIClampSinkRngExprWidth() const { return m_hdviVisIClampSinkRngExprWidth;}
	void setHdviVisIClampSinkRngValWidth(unsigned int width) { m_hdviVisIClampSinkRngValWidth = width; };
	unsigned int getHdviVisIClampSinkRngValWidth() const { return m_hdviVisIClampSinkRngValWidth;}
	void setHdviVisVLimitHiExprWidth(unsigned int width) { m_hdviVisVLimitHiExprWidth = width; };
	unsigned int getHdviVisVLimitHiExprWidth() const { return m_hdviVisVLimitHiExprWidth;}
	void setHdviVisVLimitHiValWidth(unsigned int width) { m_hdviVisVLimitHiValWidth = width; };
	unsigned int getHdviVisVLimitHiValWidth() const { return m_hdviVisVLimitHiValWidth;}
	void setHdviVisVLimitHiRngExprWidth(unsigned int width) { m_hdviVisVLimitHiRngExprWidth = width; };
	unsigned int getHdviVisVLimitHiRngExprWidth() const { return m_hdviVisVLimitHiRngExprWidth;}
	void setHdviVisVLimitHiRngValWidth(unsigned int width) { m_hdviVisVLimitHiRngValWidth = width; };
	unsigned int getHdviVisVLimitHiRngValWidth() const { return m_hdviVisVLimitHiRngValWidth;}
	void setHdviVisVLimitLoExprWidth(unsigned int width) { m_hdviVisVLimitLoExprWidth = width; };
	unsigned int getHdviVisVLimitLoExprWidth() const { return m_hdviVisVLimitLoExprWidth;}
	void setHdviVisVLimitLoValWidth(unsigned int width) { m_hdviVisVLimitLoValWidth = width; };
	unsigned int getHdviVisVLimitLoValWidth() const { return m_hdviVisVLimitLoValWidth;}
	void setHdviVisVLimitLoRngExprWidth(unsigned int width) { m_hdviVisVLimitLoRngExprWidth = width; };
	unsigned int getHdviVisVLimitLoRngExprWidth() const { return m_hdviVisVLimitLoRngExprWidth;}
	void setHdviVisVLimitLoRngValWidth(unsigned int width) { m_hdviVisVLimitLoRngValWidth = width; };
	unsigned int getHdviVisVLimitLoRngValWidth() const { return m_hdviVisVLimitLoRngValWidth;}
	void setHdviVisILimitHiExprWidth(unsigned int width) { m_hdviVisILimitHiExprWidth = width; };
	unsigned int getHdviVisILimitHiExprWidth() const { return m_hdviVisILimitHiExprWidth;}
	void setHdviVisILimitHiValWidth(unsigned int width) { m_hdviVisILimitHiValWidth = width; };
	unsigned int getHdviVisILimitHiValWidth() const { return m_hdviVisILimitHiValWidth;}
	void setHdviVisILimitHiRngExprWidth(unsigned int width) { m_hdviVisILimitHiRngExprWidth = width; };
	unsigned int getHdviVisILimitHiRngExprWidth() const { return m_hdviVisILimitHiRngExprWidth;}
	void setHdviVisILimitHiRngValWidth(unsigned int width) { m_hdviVisILimitHiRngValWidth = width; };
	unsigned int getHdviVisILimitHiRngValWidth() const { return m_hdviVisILimitHiRngValWidth;}
	void setHdviVisILimitLoExprWidth(unsigned int width) { m_hdviVisILimitLoExprWidth = width; };
	unsigned int getHdviVisILimitLoExprWidth() const { return m_hdviVisILimitLoExprWidth;}
	void setHdviVisILimitLoValWidth(unsigned int width) { m_hdviVisILimitLoValWidth = width; };
	unsigned int getHdviVisILimitLoValWidth() const { return m_hdviVisILimitLoValWidth;}
	void setHdviVisILimitLoRngExprWidth(unsigned int width) { m_hdviVisILimitLoRngExprWidth = width; };
	unsigned int getHdviVisILimitLoRngExprWidth() const { return m_hdviVisILimitLoRngExprWidth;}
	void setHdviVisILimitLoRngValWidth(unsigned int width) { m_hdviVisILimitLoRngValWidth = width; };
	unsigned int getHdviVisILimitLoRngValWidth() const { return m_hdviVisILimitLoRngValWidth;}
	void setHdviPasVForceExprWidth(unsigned int width) { m_hdviPasVForceExprWidth = width; };
	unsigned int getHdviPasVForceExprWidth() const { return m_hdviPasVForceExprWidth;}
	void setHdviPasVForceValWidth(unsigned int width) { m_hdviPasVForceValWidth = width; };
	unsigned int getHdviPasVForceValWidth() const { return m_hdviPasVForceValWidth;}
	void setHdviPasVForceRngExprWidth(unsigned int width) { m_hdviPasVForceRngExprWidth = width; };
	unsigned int getHdviPasVForceRngExprWidth() const { return m_hdviPasVForceRngExprWidth;}
	void setHdviPasVForceRngValWidth(unsigned int width) { m_hdviPasVForceRngValWidth = width; };
	unsigned int getHdviPasVForceRngValWidth() const { return m_hdviPasVForceRngValWidth;}
	void setHdviPasClockFreqExprWidth(unsigned int width) { m_hdviPasClockFreqExprWidth = width; };
	unsigned int getHdviPasClockFreqExprWidth() const { return m_hdviPasClockFreqExprWidth;}
	void setHdviPasClockFreqValWidth(unsigned int width) { m_hdviPasClockFreqValWidth = width; };
	unsigned int getHdviPasClockFreqValWidth() const { return m_hdviPasClockFreqValWidth;}

	void setTimingWftWidth (unsigned int width) { m_timingWftWidth = width; };
	unsigned int getTimingWftWidth() const { return m_timingWftWidth; };
	void setTimingPeriodExprWidth (unsigned int width) { m_timingPeriodExprWidth = width; };
	unsigned int getTimingPeriodExprWidth() const { return m_timingPeriodExprWidth; };
	void setTimingPeriodValWidth (unsigned int width) { m_timingPeriodValWidth = width; };
	unsigned int getTimingPeriodValWidth() const { return m_timingPeriodValWidth; };
	void setTimingSignalWidth (unsigned int width) { m_timingSignalWidth = width; };
	unsigned int getTimingSignalWidth() const { return m_timingSignalWidth; };
	void setTimingWfcWidth (unsigned int width) { m_timingWfcWidth = width; };
	unsigned int getTimingWfcWidth() const { return m_timingWfcWidth; };
	void setTimingEvt0ExprWidth (unsigned int width) { m_timingEvt0ExprWidth = width; };
	unsigned int getTimingEvt0ExprWidth() const { return m_timingEvt0ExprWidth; };
	void setTimingEvt0ValWidth (unsigned int width) { m_timingEvt0ValWidth = width; };
	unsigned int getTimingEvt0ValWidth() const { return m_timingEvt0ValWidth; };
	void setTimingEvt0EventWidth (unsigned int width) { m_timingEvt0EventWidth = width; };
	unsigned int getTimingEvt0EventWidth() const { return m_timingEvt0EventWidth; };
	void setTimingEvt1ExprWidth (unsigned int width) { m_timingEvt1ExprWidth = width; };
	unsigned int getTimingEvt1ExprWidth() const { return m_timingEvt1ExprWidth; };
	void setTimingEvt1ValWidth (unsigned int width) { m_timingEvt1ValWidth = width; };
	unsigned int getTimingEvt1ValWidth() const { return m_timingEvt1ValWidth; };
	void setTimingEvt1EventWidth (unsigned int width) { m_timingEvt1EventWidth = width; };
	unsigned int getTimingEvt1EventWidth() const { return m_timingEvt1EventWidth; };
	void setTimingEvt2ExprWidth (unsigned int width) { m_timingEvt2ExprWidth = width; };
	unsigned int getTimingEvt2ExprWidth() const { return m_timingEvt2ExprWidth; };
	void setTimingEvt2ValWidth (unsigned int width) { m_timingEvt2ValWidth = width; };
	unsigned int getTimingEvt2ValWidth() const { return m_timingEvt2ValWidth; };
	void setTimingEvt2EventWidth (unsigned int width) { m_timingEvt2EventWidth = width; };
	unsigned int getTimingEvt2EventWidth() const { return m_timingEvt2EventWidth; };
	void setTimingEvt3ExprWidth (unsigned int width) { m_timingEvt3ExprWidth = width; };
	unsigned int getTimingEvt3ExprWidth() const { return m_timingEvt3ExprWidth; };
	void setTimingEvt3ValWidth (unsigned int width) { m_timingEvt3ValWidth = width; };
	unsigned int getTimingEvt3ValWidth() const { return m_timingEvt3ValWidth; };
	void setTimingEvt3EventWidth (unsigned int width) { m_timingEvt3EventWidth = width; };
	unsigned int getTimingEvt3EventWidth() const { return m_timingEvt3EventWidth; };

	void setPatBurstPatternWidth (unsigned int width) { m_patBurstPatternWidth = width; };
	unsigned int getPatBurstPatternWidth() const { return m_patBurstPatternWidth; };
	void setPatBurstStartAddrWidth (unsigned int width) { m_patBurstStartAddrWidth = width; };
	unsigned int getPatBurstStartAddrWidth() const { return m_patBurstStartAddrWidth; };
	void setPatBurstSizeWidth (unsigned int width) { m_patBurstSizeWidth = width; };
	unsigned int getPatBurstSizeWidth() const { return m_patBurstSizeWidth; };
	void setPatBurstLabelWidth (unsigned int width) { m_patBurstLabelWidth = width; };
	unsigned int getPatBurstLabelWidth() const { return m_patBurstLabelWidth; };
	void setPatBurstAddressWidth (unsigned int width) { m_patBurstAddressWidth = width; };
	unsigned int getPatBurstAddressWidth() const { return m_patBurstAddressWidth; };


	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::StilToolJobOptions;
	}

private:
	void copyData(const CSCStilToolJobOptions& source) {

		m_categoryVarWidth = source.m_categoryVarWidth;
		m_categorySelectorWidth = source.m_categorySelectorWidth;
		m_categorySelectorNameWidth = source.m_categorySelectorNameWidth;
		m_categoryMeasValueWidth = source.m_categoryMeasValueWidth;
		m_categoryMinExprWidth = source.m_categoryMinExprWidth;
		m_categoryMinValWidth = source.m_categoryMinValWidth;
		m_categoryTypExprWidth = source.m_categoryTypExprWidth;
		m_categoryTypValWidth = source.m_categoryTypValWidth;
		m_categoryMaxExprWidth = source.m_categoryMaxExprWidth;
		m_categoryMaxValWidth = source.m_categoryMaxValWidth;

		m_dclevelsSignalWidth = source.m_dclevelsSignalWidth;
		m_dclevelsVIHExprWidth = source.m_dclevelsVIHExprWidth;
		m_dclevelsVIHValWidth = source.m_dclevelsVIHValWidth;
		m_dclevelsVILExprWidth = source.m_dclevelsVILExprWidth;
		m_dclevelsVILValWidth = source.m_dclevelsVILValWidth;
		m_dclevelsVIHHExprWidth = source.m_dclevelsVIHHExprWidth;
		m_dclevelsVIHHValWidth = source.m_dclevelsVIHHValWidth;
		m_dclevelsVOHExprWidth = source.m_dclevelsVOHExprWidth;
		m_dclevelsVOHValWidth = source.m_dclevelsVOHValWidth;
		m_dclevelsVOLExprWidth = source.m_dclevelsVOLExprWidth;
		m_dclevelsVOLValWidth = source.m_dclevelsVOLValWidth;
	
		m_hdviSignalWidth= source.m_hdviSignalWidth;
		m_hdviVisVForceExprWidth= source.m_hdviVisVForceExprWidth;
		m_hdviVisVForceValWidth= source.m_hdviVisVForceValWidth;
		m_hdviVisVForceRngExprWidth= source.m_hdviVisVForceRngExprWidth;
		m_hdviVisVForceRngValWidth= source.m_hdviVisVForceRngValWidth;
		m_hdviVisIForceExprWidth= source.m_hdviVisIForceExprWidth;
		m_hdviVisIForceValWidth= source.m_hdviVisIForceValWidth;
		m_hdviVisIForceRngExprWidth= source.m_hdviVisIForceRngExprWidth;
		m_hdviVisIForceRngValWidth= source.m_hdviVisIForceRngValWidth;
		m_hdviVisVClampHiExprWidth= source.m_hdviVisVClampHiExprWidth;
		m_hdviVisVClampHiValWidth= source.m_hdviVisVClampHiValWidth;
		m_hdviVisVClampHiRngExprWidth= source.m_hdviVisVClampHiRngExprWidth;
		m_hdviVisVClampHiRngValWidth= source.m_hdviVisVClampHiRngValWidth;
		m_hdviVisVClampLoExprWidth= source.m_hdviVisVClampLoExprWidth;
		m_hdviVisVClampLoValWidth= source.m_hdviVisVClampLoValWidth;
		m_hdviVisVClampLoRngExprWidth= source.m_hdviVisVClampLoRngExprWidth;
		m_hdviVisVClampLoRngValWidth= source.m_hdviVisVClampLoRngValWidth;
		m_hdviVisIClampSrcExprWidth= source.m_hdviVisIClampSrcExprWidth;
		m_hdviVisIClampSrcValWidth= source.m_hdviVisIClampSrcValWidth;
		m_hdviVisIClampSrcRngExprWidth= source.m_hdviVisIClampSrcRngExprWidth;
		m_hdviVisIClampSrcRngValWidth= source.m_hdviVisIClampSrcRngValWidth;
		m_hdviVisIClampSinkExprWidth= source.m_hdviVisIClampSinkExprWidth;
		m_hdviVisIClampSinkValWidth= source.m_hdviVisIClampSinkValWidth;
		m_hdviVisIClampSinkRngExprWidth= source.m_hdviVisIClampSinkRngExprWidth;
		m_hdviVisIClampSinkRngValWidth= source.m_hdviVisIClampSinkRngValWidth;
		m_hdviVisVLimitHiExprWidth= source.m_hdviVisVLimitHiExprWidth;
		m_hdviVisVLimitHiValWidth= source.m_hdviVisVLimitHiValWidth;
		m_hdviVisVLimitHiRngExprWidth= source.m_hdviVisVLimitHiRngExprWidth;
		m_hdviVisVLimitHiRngValWidth= source.m_hdviVisVLimitHiRngValWidth;
		m_hdviVisVLimitLoExprWidth= source.m_hdviVisVLimitLoExprWidth;
		m_hdviVisVLimitLoValWidth= source.m_hdviVisVLimitLoValWidth;
		m_hdviVisVLimitLoRngExprWidth= source.m_hdviVisVLimitLoRngExprWidth;
		m_hdviVisVLimitLoRngValWidth= source.m_hdviVisVLimitLoRngValWidth;
		m_hdviVisILimitHiExprWidth= source.m_hdviVisILimitHiExprWidth;
		m_hdviVisILimitHiValWidth= source.m_hdviVisILimitHiValWidth;
		m_hdviVisILimitHiRngExprWidth= source.m_hdviVisILimitHiRngExprWidth;
		m_hdviVisILimitHiRngValWidth= source.m_hdviVisILimitHiRngValWidth;
		m_hdviVisILimitLoExprWidth= source.m_hdviVisILimitLoExprWidth;
		m_hdviVisILimitLoValWidth= source.m_hdviVisILimitLoValWidth;
		m_hdviVisILimitLoRngExprWidth= source.m_hdviVisILimitLoRngExprWidth;
		m_hdviVisILimitLoRngValWidth= source.m_hdviVisILimitLoRngValWidth;
		m_hdviPasVForceExprWidth= source.m_hdviPasVForceExprWidth;
		m_hdviPasVForceValWidth= source.m_hdviPasVForceValWidth;
		m_hdviPasVForceRngExprWidth= source.m_hdviPasVForceRngExprWidth;
		m_hdviPasVForceRngValWidth= source.m_hdviPasVForceRngValWidth;
		m_hdviPasClockFreqExprWidth= source.m_hdviPasClockFreqExprWidth;
		m_hdviPasClockFreqValWidth= source.m_hdviPasClockFreqValWidth;

		m_timingWftWidth = source.m_timingWftWidth;
		m_timingPeriodExprWidth = source.m_timingPeriodExprWidth;
		m_timingPeriodValWidth = source.m_timingPeriodValWidth;
		m_timingSignalWidth = source.m_timingSignalWidth;
		m_timingWfcWidth = source.m_timingWfcWidth;
		m_timingEvt0ExprWidth = source.m_timingEvt0ExprWidth;
		m_timingEvt0ValWidth = source.m_timingEvt0ValWidth;
		m_timingEvt0EventWidth = source.m_timingEvt0EventWidth;
		m_timingEvt1ExprWidth = source.m_timingEvt1ExprWidth;
		m_timingEvt1ValWidth = source.m_timingEvt1ValWidth;
		m_timingEvt1EventWidth = source.m_timingEvt1EventWidth;
		m_timingEvt2ExprWidth = source.m_timingEvt2ExprWidth;
		m_timingEvt2ValWidth = source.m_timingEvt2ValWidth;
		m_timingEvt2EventWidth = source.m_timingEvt2EventWidth;
		m_timingEvt3ExprWidth = source.m_timingEvt3ExprWidth;
		m_timingEvt3ValWidth = source.m_timingEvt3ValWidth;
		m_timingEvt3EventWidth = source.m_timingEvt3EventWidth;

		m_patBurstPatternWidth = source.m_patBurstPatternWidth;
		m_patBurstStartAddrWidth = source.m_patBurstStartAddrWidth;
		m_patBurstSizeWidth = source.m_patBurstSizeWidth;
		m_patBurstLabelWidth = source.m_patBurstLabelWidth;
		m_patBurstAddressWidth = source.m_patBurstAddressWidth;
	}

	// Spec and PatExec Category and Selector Windows
	unsigned int m_categoryVarWidth;
	unsigned int m_categorySelectorWidth;
	unsigned int m_categorySelectorNameWidth;
	unsigned int m_categoryMeasValueWidth;
	unsigned int m_categoryMinExprWidth;
	unsigned int m_categoryMinValWidth;
	unsigned int m_categoryTypExprWidth;
	unsigned int m_categoryTypValWidth;
	unsigned int m_categoryMaxExprWidth;
	unsigned int m_categoryMaxValWidth;

	// DC Levels Window
	unsigned int m_dclevelsSignalWidth;
	unsigned int m_dclevelsVIHExprWidth;
	unsigned int m_dclevelsVIHValWidth;
	unsigned int m_dclevelsVILExprWidth;
	unsigned int m_dclevelsVILValWidth;
	unsigned int m_dclevelsVIHHExprWidth;
	unsigned int m_dclevelsVIHHValWidth;
	unsigned int m_dclevelsVOHExprWidth;
	unsigned int m_dclevelsVOHValWidth;
	unsigned int m_dclevelsVOLExprWidth;
	unsigned int m_dclevelsVOLValWidth;

	// hdvi window
	unsigned int m_hdviSignalWidth;
	unsigned int m_hdviVisVForceExprWidth;
	unsigned int m_hdviVisVForceValWidth;
	unsigned int m_hdviVisVForceRngExprWidth;
	unsigned int m_hdviVisVForceRngValWidth;
	unsigned int m_hdviVisIForceExprWidth;
	unsigned int m_hdviVisIForceValWidth;
	unsigned int m_hdviVisIForceRngExprWidth;
	unsigned int m_hdviVisIForceRngValWidth;
	unsigned int m_hdviVisVClampHiExprWidth;
	unsigned int m_hdviVisVClampHiValWidth;
	unsigned int m_hdviVisVClampHiRngExprWidth;
	unsigned int m_hdviVisVClampHiRngValWidth;
	unsigned int m_hdviVisVClampLoExprWidth;
	unsigned int m_hdviVisVClampLoValWidth;
	unsigned int m_hdviVisVClampLoRngExprWidth;
	unsigned int m_hdviVisVClampLoRngValWidth;
	unsigned int m_hdviVisIClampSrcExprWidth;
	unsigned int m_hdviVisIClampSrcValWidth;
	unsigned int m_hdviVisIClampSrcRngExprWidth;
	unsigned int m_hdviVisIClampSrcRngValWidth;
	unsigned int m_hdviVisIClampSinkExprWidth;
	unsigned int m_hdviVisIClampSinkValWidth;
	unsigned int m_hdviVisIClampSinkRngExprWidth;
	unsigned int m_hdviVisIClampSinkRngValWidth;
	unsigned int m_hdviVisVLimitHiExprWidth;
	unsigned int m_hdviVisVLimitHiValWidth;
	unsigned int m_hdviVisVLimitHiRngExprWidth;
	unsigned int m_hdviVisVLimitHiRngValWidth;
	unsigned int m_hdviVisVLimitLoExprWidth;
	unsigned int m_hdviVisVLimitLoValWidth;
	unsigned int m_hdviVisVLimitLoRngExprWidth;
	unsigned int m_hdviVisVLimitLoRngValWidth;
	unsigned int m_hdviVisILimitHiExprWidth;
	unsigned int m_hdviVisILimitHiValWidth;
	unsigned int m_hdviVisILimitHiRngExprWidth;
	unsigned int m_hdviVisILimitHiRngValWidth;
	unsigned int m_hdviVisILimitLoExprWidth;
	unsigned int m_hdviVisILimitLoValWidth;
	unsigned int m_hdviVisILimitLoRngExprWidth;
	unsigned int m_hdviVisILimitLoRngValWidth;
	unsigned int m_hdviPasVForceExprWidth;
	unsigned int m_hdviPasVForceValWidth;
	unsigned int m_hdviPasVForceRngExprWidth;
	unsigned int m_hdviPasVForceRngValWidth;
	unsigned int m_hdviPasClockFreqExprWidth;
	unsigned int m_hdviPasClockFreqValWidth;
	
	// Timing Window
	unsigned int m_timingWftWidth;	
	unsigned int m_timingPeriodExprWidth;	
	unsigned int m_timingPeriodValWidth;	
	unsigned int m_timingSignalWidth;	
	unsigned int m_timingWfcWidth;	
	unsigned int m_timingEvt0ExprWidth;	
	unsigned int m_timingEvt0ValWidth;	
	unsigned int m_timingEvt0EventWidth;	
	unsigned int m_timingEvt1ExprWidth;	
	unsigned int m_timingEvt1ValWidth;	
	unsigned int m_timingEvt1EventWidth;	
	unsigned int m_timingEvt2ExprWidth;	
	unsigned int m_timingEvt2ValWidth;	
	unsigned int m_timingEvt2EventWidth;	
	unsigned int m_timingEvt3ExprWidth;	
	unsigned int m_timingEvt3ValWidth;	
	unsigned int m_timingEvt3EventWidth;	

	// Pattern Burst Window
	unsigned int m_patBurstPatternWidth;
	unsigned int m_patBurstStartAddrWidth;
	unsigned int m_patBurstSizeWidth;
	unsigned int m_patBurstLabelWidth;
	unsigned int m_patBurstAddressWidth;
};

#define  _STILTOOL_OPTIONS_H_
#endif //_STILTOOL_OPTIONS_H_
