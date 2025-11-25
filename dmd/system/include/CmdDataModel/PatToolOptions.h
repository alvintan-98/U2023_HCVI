#ifndef _PATTOOL_OPTIONS_H_

#include <bitset>
#include <limits>
#include <map>
#include <vector>
#include "CmdResult.h"
#include "CmdColor.h"

class CSCPatToolOptions : public CSCCmdResult
{
 public:
	CSCPatToolOptions()
	  : m_frameX(0),
		m_frameY(0),
		m_frameWidth(0),
		m_frameHeight(0),
		m_numbersWidth(0),
		m_addressesWidth(0),
		m_cyclesWidth(0),
		m_wftWidth(0),
		m_instructionWidth(0),
		m_loopsWidth(0),
		m_headerHeight(0),
		m_failCaptureCount(std::numeric_limits<unsigned int>::max()),
		m_numBeforeFail(2),
		m_numAfterFail(2),
		m_backgroundColor(255, 255, 255),
		m_textColor(0, 0, 0),
		m_editColor(127, 255, 0),
		m_modifyColor(255, 215, 0),
		m_failColor(255, 0, 0),
		m_multiFailColor(255, 140, 0),
		m_maskColor(0, 255, 255),
		m_selectPenColor(175, 175, 175),
		m_selectBrushColor(225, 225, 225),
		m_cursorPenColor(165, 42, 42),
		m_cursorBrushColor(255, 255, 0),
		m_inactiveColor(175, 175, 175),
		m_inactiveFailColor(185, 100, 100),
		m_inactiveMultiFailColor(220, 165, 50),
		m_inactiveMaskColor(100, 180, 180),
    	m_learnPassedColor(0, 255, 0),
    	m_learnFailedColor(255, 0, 0),
    	m_learnUnstableColor(255, 165, 0),
    	m_learnErrorColor(255, 255, 0)
	{
		m_options[ViewNumbers] = true;
		m_options[ViewWft] = true;
		m_options[ViewInstruction] = true;
		m_options[ViewLabels] = true;
		m_options[ViewFails] = true;
		m_options[ViewExpected] = true;
		m_options[ViewMasks] = true;
		m_options[ViewEdits] = true;
	}
	~CSCPatToolOptions(){}
	CSCPatToolOptions(const CSCPatToolOptions& source) {
		copyData(source);
	}
	CSCPatToolOptions& operator=(const CSCPatToolOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::PatToolOptions;
	}

	typedef enum {
		ViewNumbers = 0,
		ViewAddresses,
		ViewCycles,
		ViewWft,
		ViewInstruction,
		ViewLoops,
		ViewLabels,
		ViewFails,
		ViewExpected,
		ViewActual,
		ViewMasks,
		ViewEdits,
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
	void setNumbersWidth(unsigned int width) { m_numbersWidth = width; }
	unsigned int getNumbersWidth() const { return m_numbersWidth; }
	void setAddressesWidth(unsigned int width) { m_addressesWidth = width; }
	unsigned int getAddressesWidth() const { return m_addressesWidth; }
	void setCyclesWidth(unsigned int width) { m_cyclesWidth = width; }
	unsigned int getCyclesWidth() const { return m_cyclesWidth; }
	void setWftWidth(unsigned int width) { m_wftWidth = width; }
	unsigned int getWftWidth() const { return m_wftWidth; }
	void setInstructionWidth(unsigned int width) { m_instructionWidth = width; }
	unsigned int getInstructionWidth() const { return m_instructionWidth; }
	void setLoopsWidth(unsigned int width) { m_loopsWidth = width; }
	unsigned int getLoopsWidth() const { return m_loopsWidth; }
	void setHeaderHeight(unsigned int height) { m_headerHeight = height; }
	unsigned int getHeaderHeight() const { return m_headerHeight; }

	unsigned int getFailCaptureCount() const { return m_failCaptureCount; }
	void setFailCaptureCount(unsigned int num) { m_failCaptureCount = num; }

	unsigned int getNumBeforeFail() const { return m_numBeforeFail; }
	void setNumBeforeFail(unsigned int num) { m_numBeforeFail = num; }

	unsigned int getNumAfterFail() const { return m_numAfterFail; }
	void setNumAfterFail(unsigned int num) { m_numAfterFail = num; }

	const CSCCmdColor& getBackgroundColor() const {
		return m_backgroundColor;
	}
	void setBackgroundColor(const CSCCmdColor& color) {
		m_backgroundColor = color;
	}

	const CSCCmdColor& getTextColor() const {
		return m_textColor;
	}
	void setTextColor(const CSCCmdColor& color) {
		m_textColor = color;
	}

	const CSCCmdColor& getEditColor() const {
		return m_editColor;
	}
	void setEditColor(const CSCCmdColor& color) {
		m_editColor = color;
	}

	const CSCCmdColor& getModifyColor() const {
		return m_modifyColor;
	}
	void setModifyColor(const CSCCmdColor& color) {
		m_modifyColor = color;
	}

	const CSCCmdColor& getFailColor() const {
		return m_failColor;
	}
	void setFailColor(const CSCCmdColor& color) {
		m_failColor = color;
	}

	const CSCCmdColor& getMultiFailColor() const {
		return m_multiFailColor;
	}
	void setMultiFailColor(const CSCCmdColor& color) {
		m_multiFailColor = color;
	}

	const CSCCmdColor& getMaskColor() const {
		return m_maskColor;
	}
	void setMaskColor(const CSCCmdColor& color) {
		m_maskColor = color;
	}

	const CSCCmdColor& getSelectPenColor() const {
		return m_selectPenColor;
	}
	void setSelectPenColor(const CSCCmdColor& color) {
		m_selectPenColor = color;
	}

	const CSCCmdColor& getSelectBrushColor() const {
		return m_selectBrushColor;
	}
	void setSelectBrushColor(const CSCCmdColor& color) {
		m_selectBrushColor = color;
	}

	const CSCCmdColor& getCursorPenColor() const {
		return m_cursorPenColor;
	}
	void setCursorPenColor(const CSCCmdColor& color) {
		m_cursorPenColor = color;
	}

	const CSCCmdColor& getCursorBrushColor() const {
		return m_cursorBrushColor;
	}
	void setCursorBrushColor(const CSCCmdColor& color) {
		m_cursorBrushColor = color;
	}

	const CSCCmdColor& getInactiveColor() const {
		return m_inactiveColor;
	}
	void setInactiveColor(const CSCCmdColor& color) {
		m_inactiveColor = color;
	}

	const CSCCmdColor& getInactiveFailColor() const {
		return m_inactiveFailColor;
	}
	void setInactiveFailColor(const CSCCmdColor& color) {
		m_inactiveFailColor = color;
	}

	const CSCCmdColor& getInactiveMultiFailColor() const {
		return m_inactiveMultiFailColor;
	}
	void setInactiveMultiFailColor(const CSCCmdColor& color) {
		m_inactiveMultiFailColor = color;
	}

	const CSCCmdColor& getInactiveMaskColor() const {
		return m_inactiveMaskColor;
	}
	void setInactiveMaskColor(const CSCCmdColor& color) {
		m_inactiveMaskColor = color;
	}

	const CSCCmdColor& getLearnPassedColor() const {
		return m_learnPassedColor;
	}
	void setLearnPassedColor(const CSCCmdColor& color) {
		m_learnPassedColor = color;
	}

	const CSCCmdColor& getLearnFailedColor() const {
		return m_learnFailedColor;
	}
	void setLearnFailedColor(const CSCCmdColor& color) {
		m_learnFailedColor = color;
	}

	const CSCCmdColor& getLearnUnstableColor() const {
		return m_learnUnstableColor;
	}
	void setLearnUnstableColor(const CSCCmdColor& color) {
		m_learnUnstableColor = color;
	}

	const CSCCmdColor& getLearnErrorColor() const {
		return m_learnErrorColor;
	}
	void setLearnErrorColor(const CSCCmdColor& color) {
		m_learnErrorColor = color;
	}

private:
	void copyData(const CSCPatToolOptions& source) {
		m_options = source.m_options;
		m_frameX = source.m_frameX;
		m_frameY = source.m_frameY;
		m_frameWidth = source.m_frameWidth;
		m_frameHeight = source.m_frameHeight;
		m_numbersWidth = source.m_numbersWidth;
		m_addressesWidth = source.m_addressesWidth;
		m_cyclesWidth = source.m_cyclesWidth;
		m_wftWidth = source.m_wftWidth;
		m_instructionWidth = source.m_instructionWidth;
		m_loopsWidth = source.m_loopsWidth;
		m_headerHeight = source.m_headerHeight;
		m_failCaptureCount = source.m_failCaptureCount;
		m_numBeforeFail = source.m_numBeforeFail;
		m_numAfterFail = source.m_numAfterFail;
    	m_backgroundColor = source.m_backgroundColor;
    	m_textColor = source.m_textColor;
    	m_editColor = source.m_editColor;
    	m_modifyColor = source.m_modifyColor;
    	m_failColor = source.m_failColor;
    	m_multiFailColor = source.m_multiFailColor;
    	m_maskColor = source.m_maskColor;
    	m_selectPenColor = source.m_selectPenColor;
    	m_selectBrushColor = source.m_selectBrushColor;
    	m_cursorPenColor = source.m_cursorPenColor;
    	m_cursorBrushColor = source.m_cursorBrushColor;
    	m_inactiveColor = source.m_inactiveColor;
    	m_inactiveFailColor = source.m_inactiveFailColor;
    	m_inactiveMultiFailColor = source.m_inactiveMultiFailColor;
    	m_inactiveMaskColor = source.m_inactiveMaskColor;
    	m_learnPassedColor = source.m_learnPassedColor;
    	m_learnFailedColor = source.m_learnFailedColor;
    	m_learnUnstableColor = source.m_learnUnstableColor;
    	m_learnErrorColor = source.m_learnErrorColor;
	}

	std::bitset<NumOptions>m_options;
	unsigned int m_frameX;
	unsigned int m_frameY;
	unsigned int m_frameWidth;
	unsigned int m_frameHeight;
	unsigned int m_numbersWidth;
	unsigned int m_addressesWidth;
	unsigned int m_cyclesWidth;
	unsigned int m_wftWidth;
	unsigned int m_instructionWidth;
	unsigned int m_loopsWidth;
	unsigned int m_headerHeight;
	unsigned int m_failCaptureCount;
	unsigned int m_numBeforeFail;
	unsigned int m_numAfterFail;
    CSCCmdColor m_backgroundColor;
    CSCCmdColor m_textColor;
    CSCCmdColor m_editColor;
    CSCCmdColor m_modifyColor;
    CSCCmdColor m_failColor;
    CSCCmdColor m_multiFailColor;
    CSCCmdColor m_maskColor;
    CSCCmdColor m_selectPenColor;
    CSCCmdColor m_selectBrushColor;
    CSCCmdColor m_cursorPenColor;
    CSCCmdColor m_cursorBrushColor;
    CSCCmdColor m_inactiveColor;
    CSCCmdColor m_inactiveFailColor;
    CSCCmdColor m_inactiveMultiFailColor;
    CSCCmdColor m_inactiveMaskColor;
    CSCCmdColor m_learnPassedColor;
    CSCCmdColor m_learnFailedColor;
    CSCCmdColor m_learnUnstableColor;
    CSCCmdColor m_learnErrorColor;
};

// Pattern Specific Options
class CSCPatToolJobOptions : public CSCCmdResult
{
 public:
	CSCPatToolJobOptions()
	{
	}
	~CSCPatToolJobOptions(){}
	CSCPatToolJobOptions(const CSCPatToolJobOptions& source) {
		copyData(source);
	}
	CSCPatToolJobOptions& operator=(const CSCPatToolJobOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::PatToolJobOptions;
	}

	void setDisplaySignals(const std::string& path,
	  const std::vector<std::string>& signalNames);


	typedef enum {
		VectorChars = 0,
		Binary,
		Octal,
		Hex
	} Radix;

	void setDisplayRadix(const std::string& path, const std::string& groupName,
	  Radix radix);
	Radix getDisplayRadix(const std::string& path, const std::string&
	  groupName) const;

	void addRadixValue(const std::string& path, char vectorChar,
	  unsigned int value);


private:
	void copyData(const CSCPatToolJobOptions& source) {
		m_displaySignals = source.m_displaySignals;
		m_displayRadicies = source.m_displayRadicies;
		m_radixValues = source.m_radixValues;
	}

	std::map<std::string,std::vector<std::string> >m_displaySignals;
	std::map<std::string,std::map<std::string,Radix> >m_displayRadicies;
	std::map<std::string,std::map<char,unsigned int> >m_radixValues;
};


#define  _PATTOOL_OPTIONS_H_
#endif //_PATTOOL_OPTIONS_H_
