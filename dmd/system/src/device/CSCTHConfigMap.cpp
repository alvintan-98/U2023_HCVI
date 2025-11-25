#include "CSCTHConfigMap.h"

#include "config/infrastructures/DmdInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace csc;
using namespace LTXC;
                                                        
namespace {
	CSCTHConfigMap *_pTHConfigMap(0);
    const CSCTHConfigMap::SlotConfigMap nullEntry(0);
    const std::string emptyStr;

	enum {
		DEVICE_ID_DPS16  = 0x5454,
		DEVICE_ID_DPIN96 = 0x5450,
		DEVICE_ID_THMB   = 0x5451,
		DEVICE_ID_VIS16  = 0x7109,
		DEVICE_ID_DIBU   = 0x7045,
		DEVICE_ID_MWAVE  = 0x7119,
		DEVICE_ID_HDVI   = 0x7642,
		DEVICE_ID_VI1    = 0x1708};
}

//-----------------------------------------------------------------------
CSCTHConfigMap* CSCTHConfigMap::getInstance()
{
   if (!_pTHConfigMap)
	   _pTHConfigMap = new CSCTHConfigMap();

   return _pTHConfigMap;
}

CSCTHConfigMap::~CSCTHConfigMap()
{
}

//-----------------------------------------------------------------------

void CSCTHConfigMap::setThmbPresent(bool value) 
{
	m_isThmbPresent = value;
}

void CSCTHConfigMap::setSlotActive(unsigned int s, bool act)
{
	SlotConfigTable::iterator itr(_configTable.find(s));
	SlotConfigTable::iterator const iEnd(_configTable.end());
	if (itr != iEnd) itr->second.m_active = act;
}

//-----------------------------------------------------------------------
// ConfigTable access methods.
const CSCTHConfigMap::SlotConfigMap &CSCTHConfigMap::getSlotConfig(unsigned int s) const
{
	SlotConfigTable::const_iterator itr(_configTable.find(s));
	SlotConfigTable::const_iterator const iEnd(_configTable.end());
	return (itr == iEnd) ? nullEntry /*No matching entry exists*/: itr->second;
}
	
CSCTHConfigMap::SlotConfigMap &CSCTHConfigMap::getConfigMapBySlot(unsigned int s)
{
	SlotConfigTable::iterator itr(_configTable.find(s));
	SlotConfigTable::iterator const iEnd(_configTable.end());
	if (itr == iEnd) {
		std::ostringstream detail;
		detail<<"Slot="<<s;
		COSMOS_THROW(Cosmos::RuntimeError, "DMD::THConfigMap: SlotConfigMap not available.", detail.str());
	}
	return itr->second;
}

CSCTHConfigMap::CSCTHConfigMap():
    m_onlineMode(csc::keOffline), m_isStarBPM(false), m_isThmbPresent(false)
{
	std::map<int, Cosmos::AutoInt> typeCount;
	Core::HWContext hwc; // Fill in the DMD instrument table.
	Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	Cosmos::BitMask dmdSlots(iTbl.getLabeledSlots("DMD"));
	const Core::TesterBus::UserSystemTranslator &translator(Core::TesterBusIf().getUserSystemTranslator());

	for(Cosmos::BitMask::iterator sitr(dmdSlots.begin()); !sitr.atEnd(); ++sitr) {
		Core::Instrument *instr(iTbl.getInstrument(*sitr));
		if (!instr) continue;

		Diamond::BusSM &busSM(static_cast<Diamond::BusSM&>(instr->getModule("DMDbus")));

		// Create instrument entry, we have a Diamond busSM.
		int slotId(instr->getSlotId());
		int devid(busSM.getPciDevice().getDeviceID());
		csc::teInstrumentType itype(keInstrumentType_Unknown);
		switch (devid) {
		case DEVICE_ID_DPS16 : itype = keInstrumentType_DPS16;      break;
		case DEVICE_ID_DPIN96: itype = keInstrumentType_DPin96;     break;
		case DEVICE_ID_VI1   :
		case DEVICE_ID_VIS16 : itype = keInstrumentType_VIS16;      break;
		case DEVICE_ID_HDVI  : itype = keInstrumentType_HDVI;       break;
		case DEVICE_ID_DIBU  : itype = keInstrumentType_DIBU;       break;
		case DEVICE_ID_THMB  : itype = keInstrumentType_THMB;       break;
		case DEVICE_ID_MWAVE : itype = keInstrumentType_MULTI_WAVE; break;
		default:               itype = keInstrumentType_Unknown;    break;
		}
		_configTable.insert(SlotConfigTable::value_type(slotId, SlotConfigMap(&instr->getInstrInfo(), itype, typeCount[devid]++, slotId)));
	}

    // Check user's requested state of  online / offline / simulation mode.
    const char *szMode;
    if (((szMode=getenv("DMD_TESTER_MODE")) != NULL))  {
		if (strcmp(szMode, "simulation") == 0) 
            m_onlineMode = csc::keSimulation;
	}
	if (!iTbl.isSimMode()) // Real HW forces online mode.
		m_onlineMode = csc::keOnline;

    CSCTesterMode::getInstance()->setTesterMode( m_onlineMode );
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
CSCTHConfigMap::SlotConfigMap::SlotConfigMap(const Core::InstrumentInfo *iInfo, csc::teInstrumentType itype, unsigned int seq, unsigned int slot):
	m_iInfo(iInfo), m_instrumentType(itype),
	m_sequence(seq), m_slot(slot), m_active(false)
{
}

CSCTHConfigMap::SlotConfigMap::SlotConfigMap(const CSCTHConfigMap::SlotConfigMap &rhs):
	m_iInfo(rhs.m_iInfo), m_instrumentType(rhs.m_instrumentType),
	m_sequence(rhs.m_sequence), m_slot(rhs.m_slot), m_active(rhs.m_active),
	m_fpgaRevMap(rhs.m_fpgaRevMap)
{
}

CSCTHConfigMap::SlotConfigMap &CSCTHConfigMap::SlotConfigMap::operator=(const CSCTHConfigMap::SlotConfigMap &rhs)
{
	if (&rhs != this) {
		m_iInfo           = rhs.m_iInfo;
		m_instrumentType  = rhs.m_instrumentType;
		m_sequence        = rhs.m_sequence;
		m_slot            = rhs.m_slot;
		m_active          = rhs.m_active;
		m_fpgaRevMap      = rhs.m_fpgaRevMap;
	}
	return *this;
}

CSCTHConfigMap::SlotConfigMap::~SlotConfigMap()
{
}

const std::string &CSCTHConfigMap::SlotConfigMap::get_m_serialNum() const
{
	if (!m_iInfo) return emptyStr;
	return m_iInfo->getId().serialNum();
}
void CSCTHConfigMap::SlotConfigMap::set_m_FW_Rev(const std::string &n, const std::string &r)
{
	m_fpgaRevMap[n] = r;
}

//-----------------------------------------------------------------------
