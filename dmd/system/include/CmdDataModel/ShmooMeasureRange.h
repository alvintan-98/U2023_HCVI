#ifndef _SHMOO_MEASURE_RANGE_H_

#include "CmdResult.h"
#include "CSCCmdDataDefs.h"

class CSCShmooMeasureRange : public CSCCmdResult
{
public:  
	CSCShmooMeasureRange();
	CSCShmooMeasureRange(const CSCShmooMeasureRange& source);
	CSCShmooMeasureRange& operator=(const CSCShmooMeasureRange& source);
	~CSCShmooMeasureRange() {};

	void setIndex(int index) { m_index = index; };
	double getIndex() const { return m_index; };
	void setMin(double min) { m_min = min; };
	double getMin() const { return m_min; };
	void setMax(double max) { m_max = max; };
	double getMax() const { return m_max; };
	void setRed(unsigned int red) { m_red = red; };
	unsigned int getRed() const { return m_red; }; 
	void setGreen(unsigned int green) { m_green = green; };
	unsigned int getGreen() const { return m_green; }; 
	void setBlue(unsigned int blue) { m_blue = blue; };
	unsigned int getBlue() const { return m_blue; }; 
	void setDisplayMult(cscCmdData::MULT mult) { m_mult = mult; }
	cscCmdData::MULT getDisplayMult() const { return m_mult; }
	void setDisplayUnit(cscCmdData::UNIT unit) { m_unit = unit; }
	cscCmdData::UNIT getDisplayUnit() const { return m_unit; }

	virtual void marshal(DOMElement *elem);
	virtual void unmarshal(DOMElement *elem);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::ShmooMeasureRange;
	}

private:
	void copyData(const CSCShmooMeasureRange &source);

	int m_index;
	double m_min;
	double m_max;
	unsigned int m_red;
	unsigned int m_green;
	unsigned int m_blue;
	cscCmdData::MULT m_mult;
	cscCmdData::UNIT m_unit;
};

#define   _SHMOO_MEASURE_RANGE_H_
#endif // _SHMOO_MEASURE_RANGE_H_
