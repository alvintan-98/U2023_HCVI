#pragma once

#include "CSCTesterMode.h"
#include <iomanip>
#include <fstream>
#include <iostream>
#include <map>

namespace LTXC { namespace Core { class InstrumentInfo; } }

//##Documentation
//## This is the master testhead configuration map (actual config).  It shows
//## the board type and location of every DIAMOND board in the tester.
//## 
//## There is one instance per tester.
class CSCTHConfigMap
{
 public:
	//##Documentation
	//## Return a pointer to the singleton class.
	static CSCTHConfigMap* getInstance();

	csc::teOnlineMode get_THConfigMode() const { return m_onlineMode; }
	unsigned int   get_m_configMapSize() const { return _configTable.size(); }

	bool isStarBPM() const     { return m_isStarBPM; } 
	bool isThmbPresent() const { return m_isThmbPresent; } 

	void setSlotActive(unsigned int slot, bool act);
	void setThmbPresent(bool value);

	//------------------------------------------------------------------------
	// Nested class!
	class SlotConfigMap {
		const LTXC::Core::InstrumentInfo *m_iInfo; // all info derived from this.
		csc::teInstrumentType  m_instrumentType; // DMD sw type 

		unsigned int m_sequence; // Enumeration sequence number, by board type.
		unsigned int m_slot;
		bool m_active;           // Active in current TestProgram.

		// FPGA revision information
		typedef std::map<std::string, std::string> NameMap;
		NameMap m_fpgaRevMap;

	public: 
          SlotConfigMap(const LTXC::Core::InstrumentInfo *iInfo, csc::teInstrumentType itype = csc::keInstrumentType_Invalid, unsigned int seq = 0, unsigned int slot = 0);
		SlotConfigMap &operator=(const SlotConfigMap&);
		SlotConfigMap(const SlotConfigMap&);
		~SlotConfigMap();

		bool doesExist() const { return m_iInfo != 0; }

		const LTXC::Core::InstrumentInfo *get_m_instInfoPtr() const { return m_iInfo; }

		csc::teInstrumentType get_m_instrumentType() const { return m_instrumentType; }

		bool             get_m_active() const { return m_active;   }
		unsigned int   get_m_sequence() const { return m_sequence; }
		unsigned int       get_m_slot() const { return m_slot; }

		// Info pulled from InstrumentInfo.
		const std::string &get_m_serialNum() const; 

		// Legacy info read from Instrument EEprom.
		//const std::string   &get_m_cardNum() const { return m_cardNum; }
		//unsigned int        get_m_vendorID() const;
		//unsigned int        get_m_deviceID() const;
		//unsigned int get_m_instrumentRev() const { return m_instrumentRev; }
		//unsigned int get_m_instrumentVer() const { return m_instrumentVer; }

		// FPGA information.
		unsigned int get_num_FW_Rev() const { return m_fpgaRevMap.size(); }
		// Only modifiable interface, to allow hwdriver to update.
		void set_m_FW_Rev(const std::string &name, const std::string &rev);

	private:
		friend class CSCTHConfigMap; // Only CSCTHConfigMap can modify
	};
	typedef std::map<int, SlotConfigMap> SlotConfigTable; // by slot
	//----------------------------------------------------------------------------

	const SlotConfigTable &getConfigTable() const { return _configTable; }
	const SlotConfigMap &getSlotConfig(unsigned int slot) const;
	SlotConfigMap &getConfigMapBySlot(unsigned int slot);

 private:
    CSCTHConfigMap();
    ~CSCTHConfigMap();

	csc::teOnlineMode    m_onlineMode;

	SlotConfigTable _configTable;

	bool m_isStarBPM;
	bool m_isThmbPresent;
};
