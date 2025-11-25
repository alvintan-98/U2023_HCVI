#ifndef _CMD_COLOR_H_
#include "CmdResult.h"

class CSCCmdColor
{
public:
	CSCCmdColor()
	  : m_red(0),
		m_green(0),
		m_blue(0) {}
	CSCCmdColor(unsigned char red, unsigned char green, unsigned char blue)
	  : m_red(red),
		m_green(green),
		m_blue(blue) {}
	~CSCCmdColor() {}
	CSCCmdColor(const CSCCmdColor& source) {
		m_red = source.m_red;
		m_green = source.m_green;
		m_blue = source.m_blue;
	}
	CSCCmdColor& operator=(const CSCCmdColor& source) {
		if (this != &source) {
			m_red = source.m_red;
			m_green = source.m_green;
			m_blue = source.m_blue;
		}
		return *this;
	}

	unsigned char red() const { return m_red; }
	unsigned char green() const { return m_green; }
	unsigned char blue() const { return m_blue; }

	void setPixel(unsigned int pixel) {
		m_red = (unsigned char)pixel;
		m_green = (unsigned char)(pixel >> 8);
		m_blue = (unsigned char)(pixel >> 16);
	}
	unsigned int getPixel() const {
		unsigned int pixel = m_red;
		pixel |= ((unsigned int)(m_green) << 8);
		pixel |= ((unsigned int)(m_blue) << 16);
		return pixel;
	}

	void toXML(xercesc::DOMDocument& doc, DOMNode& parent, const std::string& tag);
	void fromXML(const DOMNode& node);

private:
	unsigned char m_red;
	unsigned char m_green;
	unsigned char m_blue;
};

#define  _CMD_COLOR_H_
#endif //_CMD_COLOR_H_
