#ifndef _CMI_LOAD_HARDWARE_H_

#include <iostream>
#include <fstream>
#include "CmiSyscon.h"
#include "XmlHWPropertyReader.h"

class cmiLoadHW
{
public:
	enum CMILoadFwType {
	  LOAD_AUTO = 1,
	  LOAD_MANUAL,
	  LOAD_BOTH 
	};
    cmiLoadHW(cmiSyscon::Syscon* iter, std::string swRelease);

	unsigned int getModule() { return m_module; }
	unsigned int getSlot() { return m_slot; }
	std::string getSwRelease () { return m_swRelease; }
	std::string getName() { return m_name; }
	std::string getType() { return m_type; }
	std::string getHwRev() { return m_hwRev; }
	XmlHWPropertyReader::InstFWRev* getMinimum() { return m_minimum; }
	XmlHWPropertyReader::InstFWRev* getCurrent() { return m_current; }
	std::map <std::string, std::string> const getLoaded() { return m_loaded; }
	std::vector<XmlHWPropertyReader::InstFWRev*> const getValid() { return m_validFwRevs; }

	bool loadFw(XmlHWPropertyReader::InstFWRev* fwRev, std::string inst_type, CMILoadFwType loadFwType);
	bool saveCal(std::string initSwRelease, std::string newSwRelease);
	bool loadCal(std::string initSwRelease, std::string newSwRelease);
	void changeSwRelease(const std::string swRelease);
	bool isLoadCmd(XmlHWPropertyReader::InstFWRev* fwRev);
	bool isLoadMsg(XmlHWPropertyReader::InstFWRev* fwRev);
	
	~cmiLoadHW() { 
	  m_validFwRevs.clear();
	  m_loaded.clear();
	}

private:

	void setFwRevs();
	
	unsigned int m_module;
	unsigned int m_slot;
	std::string m_swRelease;
	std::string m_name;
	std::string m_type;
	std::string m_hwRev;
	std::vector<XmlHWPropertyReader::InstFWRev*> m_validFwRevs;
	XmlHWPropertyReader::InstFWRev* m_minimum;
	XmlHWPropertyReader::InstFWRev* m_current;
	std::map <std::string, std::string> m_loaded;
};

#define  _CMI_LOAD_FIRMWARE_H_
#endif //_CMI_LOAD_FIRMWARE_H_
