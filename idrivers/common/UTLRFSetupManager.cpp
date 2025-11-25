//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLRFSetupManager.cpp
//--------------------------------------------------------------------------------
// 2009-10-21 jfulco
//--------------------------------------------------------------------------------

//--------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------
// unison

#include "UTLSyncRefSupport.h"
#include "utl_PinML.h"
#include <UTLSerMapIterSupport.h>
#include "testerbus/hwaccess/HWContext.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include <boost/array.hpp>

// property manager pointer
extern UTL_PROPERTY_MANAGER* RFPropertyManager;

using namespace std;
using namespace UTL;
using namespace LTXC;

//------------------------------------------------------------------------------
namespace {
	unsigned int dbgFlags(Cosmos::EnvAccess::getInt("UTL_RFSetupDebug", 0));

    enum RFContextType { RFUndefCT, RFSetupCT, V2SetupCT, RFGetCT };
	typedef std::vector<UTL_RF_SETUP::OVERLAY_HELPER*> OverlayHelpers;
	class RFSetup_RootHelper {
		Cosmos::Mutex  _mutex;
		OverlayHelpers _overlayHelpers;
		PinML          _nullPinML;
		BoolM1D        _nullBoolM1D;
		StringS        _nullStrS;

        enum RFContextType _contextType;

		RFSetup_RootHelper():
			_nullPinML(UTL_VOID), 
			_nullBoolM1D(UTL_VOID),
			_nullStrS(UTL_VOID) {
		}
		~RFSetup_RootHelper() { }
	public:
		static RFSetup_RootHelper &get() {
			static RFSetup_RootHelper *self(new RFSetup_RootHelper()); // Compiler assures one time thread safe creation.
			return *self;
		}		

		const PinML   &getNullPinML()   const { return _nullPinML;   }
		const BoolM1D &getNullBoolM1D() const { return _nullBoolM1D; }
		const StringS &getNullStrS()    const { return _nullStrS;    }

        enum RFContextType getContextType() const { return _contextType; }
        void setContextType(enum RFContextType t) { _contextType = t; }
        bool isCompatibleContext(bool isV2Setup) const { 
            return true;
            return isV2Setup ? _contextType != RFSetupCT : _contextType != V2SetupCT; 
        }

		Cosmos::Mutex &getMutex() { return _mutex; }
		void addOverlayHelper(UTL_RF_SETUP::OVERLAY_HELPER *h) { 
			Cosmos::Mutex::Lock lock(_mutex);
			_overlayHelpers.push_back(h); 
		}
		const OverlayHelpers &getOverlayHelpers() const { return _overlayHelpers; }

		RFSetup_RootHelper(const RFSetup_RootHelper&) = delete;
		RFSetup_RootHelper &operator=(const RFSetup_RootHelper&) = delete;
	};
}

//------------------------------------------------------------------------------
UTL_RF_SETUP::RFGetContext:: RFGetContext()         { RFSetup_RootHelper::get().setContextType(RFGetCT);   }
UTL_RF_SETUP::RFGetContext::~RFGetContext()         { RFSetup_RootHelper::get().setContextType(RFUndefCT); }
UTL_RF_SETUP::RFSetupContext:: RFSetupContext()     { RFSetup_RootHelper::get().setContextType(RFSetupCT); }
UTL_RF_SETUP::RFSetupContext::~RFSetupContext()     { RFSetup_RootHelper::get().setContextType(RFUndefCT); }
UTL_RF_SETUP::RFV2SetupContext:: RFV2SetupContext() { RFSetup_RootHelper::get().setContextType(V2SetupCT); }
UTL_RF_SETUP::RFV2SetupContext::~RFV2SetupContext() { RFSetup_RootHelper::get().setContextType(RFUndefCT); }

//------------------------------------------------------------------------------
UTL_RF_SETUP_PIN_MAP::UTL_RF_SETUP_PIN_MAP():
	m_mode(RF_MODULATION_I), m_tone(RF_TONE_1), m_resolved(false)
{
	// Default generator array to None.
	for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
		for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
			m_generator[port - RF_PORT_1][tone - RF_TONE_1]= RF_GENERATOR_NONE;
}

UTL_RF_SETUP_PIN_MAP::~UTL_RF_SETUP_PIN_MAP()
{
  // get waveform manager
  UTL_WAVEFORM_MANAGER* wm = UTL_WAVEFORM_MANAGER::GetDSPInstance();

  // destroy dig pins
  for (unsigned short index(0), n_pins(m_dig_pins.GetNumPins()); index < n_pins; ++index) {
    PinM const &dpin(m_dig_pins[index]);
    if (dpin.ValidPin()) {
      UTL_CONST_WAVEFORM_MAP_ITERATOR i_wave;
      UTL_WAVEFORM* waveform = wm->GetFirstWaveform(i_wave);
      while (waveform) {
        if (waveform->GetSelectedPins() >= dpin) {
          // delete waveform from dsp driver
          static UTL_PROPERTY_MANAGER *const DSPPropertyManager(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp"));
          DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT(UTL_DSP_WAVEFORM_DELETE_TASK, dynamic_cast<UTL_DSP_WAVEFORM*>( waveform)));
          wm->Delete(waveform);
          waveform = wm->GetFirstWaveform(i_wave);
        }
        else
          waveform = wm->GetNextWaveform(i_wave);
      }
      UTL_DeallocDynamicPin(dpin);
    }
  }
	// destroy awg pins
	for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
		for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone) {
			for (unsigned short index(0), n_pins(m_awg_pins[mode - RF_MODULATION_I][tone - RF_TONE_1].GetNumPins()); index < n_pins; ++index) {
				PinM const &apin(m_awg_pins[mode - RF_MODULATION_I][tone - RF_TONE_1][index]);
				if (apin.ValidPin()) {
					UTL_CONST_WAVEFORM_MAP_ITERATOR i_wave;
					UTL_WAVEFORM* waveform = wm->GetFirstWaveform(i_wave);
					while (waveform) {
						if (waveform->GetSelectedPins() >= apin) {
							if (wm->IsWavelet(waveform)) {
								UTL_CONST_SEQUENCE_MAP_ITERATOR i_sequence;
								UTL_SEQUENCE* sequence = wm->GetFirstSequence(i_sequence);
								while (sequence) {
									if (sequence->Find(waveform)) {
										wm->Delete(sequence);
										sequence = wm->GetFirstSequence(i_sequence);
									}
									else
										sequence = wm->GetNextSequence(i_sequence);
								}
							}
							wm->Delete(waveform);
							waveform = wm->GetFirstWaveform(i_wave);
						}
						else
							waveform = wm->GetNextWaveform(i_wave);
					}
					UTL_DeallocDynamicPin(apin);
				}
			}
		}
}

//------------------------------------------------------------------------------
void UTL_RF_SETUP_PIN_MAP::SetResolved(bool resolved)
{
	m_resolved = resolved;
}

bool UTL_RF_SETUP_PIN_MAP::GetResolved() const
{
	return m_resolved;
}

void UTL_RF_SETUP_PIN_MAP::SetAWGPins(RF_MODULATION_MODE mode, RF_TONE tone, const PinML& awg_pins)
{
	if ((mode < 0) || (mode > RF_MODULATION_I_Q) || // first check for legal array index.
		(tone < 0) || (tone > RF_TONE_BOTH)) return; 

	m_awg_pins[mode - RF_MODULATION_I][tone - RF_TONE_1] = awg_pins;
}

void UTL_RF_SETUP_PIN_MAP::SetDIGPins(const PinML& dig_pins)
{
	m_dig_pins = dig_pins;
}

void UTL_RF_SETUP_PIN_MAP::SetDIGSystemCoax(const BoolM1D& dig_system_coax)
{
	m_dig_system_coax = dig_system_coax;
}

void UTL_RF_SETUP_PIN_MAP::SetGenerator(RF_PORT port, RF_TONE tone, RF_GENERATOR generator)
{
	if ((port < 0) || (port > RF_PORT_32) ||
		(tone < 0) || (tone > RF_TONE_BOTH)) return; 

	m_generator[port - RF_PORT_1][tone - RF_TONE_1] = generator;
}

//------------------------------------------------------------------------------
RF_GENERATOR UTL_RF_SETUP_PIN_MAP::GetGenerator(RF_PORT port, RF_TONE tone) const
{
	if ((port < 0) || (port > RF_PORT_32) ||
		(tone < 0) || (tone > RF_TONE_BOTH)) return RF_GENERATOR_NONE;

	return m_generator[port - RF_PORT_1][tone - RF_TONE_1];
}

const PinML &UTL_RF_SETUP_PIN_MAP::GetAWGPins(RF_MODULATION_MODE mode, RF_TONE tone, PinML &bldPins) const
{
	if (mode == RF_MODULATION_I_Q || tone == RF_TONE_BOTH) {  // MultiPin.

		bldPins = UTL_VOID; // Start from empty group and combine pins
		for (RF_MODULATION_MODE imode = RF_MODULATION_I; imode <= RF_MODULATION_Q; ++imode)
			if (mode == RF_MODULATION_I_Q || mode == imode)
				for (RF_TONE itone = RF_TONE_1; itone <= RF_TONE_2; ++itone)
					if (tone == RF_TONE_BOTH || tone == itone)
						if (m_awg_pins[imode - RF_MODULATION_I][itone - RF_TONE_1].GetNumPins())
							bldPins += m_awg_pins[imode - RF_MODULATION_I][itone - RF_TONE_1];
		return bldPins;
	}
	// single pin
	return m_awg_pins[mode - RF_MODULATION_I][tone - RF_TONE_1];
}

PinML UTL_RF_SETUP_PIN_MAP::GetAWGPins(RF_MODULATION_MODE mode, RF_TONE tone)
{
	PinML tmpPins;
	return GetAWGPins(mode, tone, tmpPins);
}

const PinML &UTL_RF_SETUP_PIN_MAP::GetDIGPins() const
{
	return m_dig_pins;
}

const BoolM1D &UTL_RF_SETUP_PIN_MAP::GetDIGSystemCoax() const
{
	return m_dig_system_coax;
}

//------------------------------------------------------------------------------
void UTL_RF_SETUP_PIN_MAP::Dump() const
{
	// dump generators
	bool has_generators = false;
	for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
		for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
			if (m_generator[port - RF_PORT_1][tone - RF_TONE_1] != RF_GENERATOR_NONE) {
				has_generators = true;
				break;
			}
	if (has_generators)
		for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone) {
			printf("      %s", tone == RF_TONE_1 ? "GEN" : "   ");
			printf(" TONE %d: ", (short) (tone + 1));
			for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
				printf("%c", m_generator[port - RF_PORT_1][tone - RF_TONE_1] == RF_GENERATOR_NONE ? '.' 
					   : (char) ((short) m_generator[port - RF_PORT_1][tone - RF_TONE_1] + '0'));
			printf("\n");
		}

	// dump awg pins
	for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
		for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
			if (m_awg_pins[mode - RF_MODULATION_I][tone - RF_TONE_1].GetNumPins()) {
				printf("      AWG: %c%d = ", mode == RF_MODULATION_I ? 'I' : 'Q', tone - RF_TONE_1 + 1);
				for (unsigned short pin_index = 0; pin_index < m_awg_pins[mode - RF_MODULATION_I][tone - RF_TONE_1].GetNumPins(); ++pin_index) {
					printf(" %s (", (const char*) m_awg_pins[mode - RF_MODULATION_I][tone - RF_TONE_1][pin_index].GetName());
					utl_IPinML ipins = UTL_GetInternalPinML(m_awg_pins[mode - RF_MODULATION_I][tone - RF_TONE_1][pin_index]);
					for (utl_IPinMLIter i_pin = ipins.Begin(); !i_pin.End(); ++i_pin)
						printf("%s%d:%d", i_pin == ipins.Begin() ? "" : ",", i_pin->GetBoardSlot(), i_pin->GetBoardChannel());
					printf("), ");
				}
				printf("\n");
			}

	// dump dig pins
	if (m_dig_pins.GetNumPins()) {
		printf("      DIG: ");
		for (unsigned short pin_index = 0; pin_index < m_dig_pins.GetNumPins(); ++pin_index) {
			printf(" %s (", (const char*) m_dig_pins[pin_index].GetName());
			utl_IPinML ipins = UTL_GetInternalPinML(m_dig_pins[pin_index]);
			for (utl_IPinMLIter i_pin = ipins.Begin(); !i_pin.End(); ++i_pin)
				printf("%s%d:%d", i_pin == ipins.Begin() ? "" : ",", i_pin->GetBoardSlot(), i_pin->GetBoardChannel());
			printf("), ");
		}
		printf("\n");
	}

	// dump dig coax info
	if (m_dig_system_coax != UTL_VOID) {
		printf("      COAX: ");
		m_dig_system_coax.Print();
	}
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
#define dcv_srcOption  m_resource_option[0] 
#define dcv_measOption m_resource_option[1] 
//------------------------------------------------------------------------------
UTL_RF_SETUP_PIN::UTL_RF_SETUP_PIN(const PinML& pins, RF_SETUP_MODE smode, RF_RESOURCE_MODE rmode, unsigned int ropt) :
	m_pins(pins), m_setup_mode(smode), m_resource_mode(rmode), 
	m_map(NULL), m_ovPins(UTL_VOID)
{
    dcv_srcOption  = (smode & RF_SETUP_SOURCE  ? ropt : 0);
	dcv_measOption = (smode & RF_SETUP_MEASURE ? ropt : 0);

	// Check to see if we're creating the pin inside an iteration
	// loop and how many maps should be created.
	int numMaps(1);
	if (UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex() != -1)
		numMaps = UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex();  //If we're in a loop

	AllocMaps(numMaps); // Allocate maps and set current to first.
}

UTL_RF_SETUP_PIN::~UTL_RF_SETUP_PIN()
{
	while(!m_maps.empty()) {
		delete m_maps.back();
		m_maps.pop_back();
	}
}

void UTL_RF_SETUP_PIN::UpdatePin(RF_SETUP_MODE smode, RF_RESOURCE_MODE rmode, unsigned int ropt)
{
    if (smode & RF_SETUP_SOURCE)  dcv_srcOption  = ropt;
    if (smode & RF_SETUP_MEASURE) dcv_measOption = ropt;
	m_setup_mode    = (RF_SETUP_MODE)   (m_setup_mode    | smode);
	m_resource_mode = (RF_RESOURCE_MODE)(m_resource_mode | rmode);
}

//------------------------------------------------------------------------------
void UTL_RF_SETUP_PIN::AllocMaps(unsigned short usrShort)
{
	unsigned int numMaps(usrShort);
	if (m_maps.size() > numMaps) { 
		// Need to cleanup.  Flush all current maps to assure all Waveform references are cleaned out.
		while(!m_maps.empty()) {
			delete m_maps.back();
			m_maps.pop_back();
		}
	}
	// Now grow assignment size.
	while(m_maps.size() < numMaps)
		m_maps.push_back(new UTL_RF_SETUP_PIN_MAP());

	m_map = m_maps.front();
}

void UTL_RF_SETUP_PIN::SetMaps(unsigned short usrShort)
{
	unsigned int midx(usrShort);
	m_map = (midx < m_maps.size() ? m_maps[midx] : 0);
}

void UTL_RF_SETUP_PIN::SetAWGPins(const UnsignedM1D (&awg_resources)[2][2])
{
	// loop modulation modes and tones
	for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
		for (RF_TONE tone = RF_TONE_1; tone <= GetLastTone(); ++tone)
			if (IsModulated(tone)) {
				// loop pins
				PinML awg_pins;
				for (unsigned short pin_index = 0; pin_index < GetNumPins(); ++pin_index) {
					// loop sites
					std::vector<int> resources;
					resources.push_back(-1);
					SITE next_site = SITE_1;
					for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
						if (*site > next_site)
							for (SITE deactivated_site = next_site; deactivated_site <= (SITE) ((int) (*site) - 1); deactivated_site = (SITE) ((int) deactivated_site + 1))
								resources.push_back(-1);
						resources.push_back(awg_resources[mode - RF_MODULATION_I][tone - RF_TONE_1][*site][pin_index]);
						next_site = (SITE) ((int) (*site) + 1);
					}
					// create pin
					awg_pins += UTL_AllocateDynamicPin(std::string(GetPins()[pin_index].GetName()) + std::string("_AWG") + std::string(mode == RF_MODULATION_I ? "_I" : "_Q") + std::string(tone == RF_TONE_1 ? "_1" : "_2"), resources);
				}
				// set awg pins
				m_map->SetAWGPins(mode, tone, awg_pins);
			}
}

void UTL_RF_SETUP_PIN::SetDIGPins(const UnsignedM1D& dig_resources, const BoolM1D& system_coax)
{
	// Check to see if the resolve has a serialization map.  The dynamic pins need
	// to be concatenated if it does.
	PinML dig_pins;
	int lpc = 0;
	int lpm = 0;
	bool first_loop = false;

	// Check to see if we're creating the pin inside an iteration
	// loop if this is the first loop. *** NOTE: Assumes Begin() and forward loop
	lpc = UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex();
	lpm = UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex();

	// If we're not in a loop (lpc == -1) or this is the first loop (lpc = 1) then just
	// create the pin as usual.
	if ((lpc == -1) || (lpc == 1)) {
		first_loop = true;
		// loop all pins
		int numSites = LoadedSites.GetLargestSite();
		std::vector<int> rsrcArr(numSites + 1, -1);  // initialize to all -1's
		for(int pinIdx(0); pinIdx < GetNumPins(); ++pinIdx) {
			for (SiteIter site(ActiveSites.Begin()); !site.End(); ++site)
				rsrcArr[int(*site)] = dig_resources[*site][pinIdx];

			// add pin to pin list
			dig_pins += UTL_AllocateDynamicPin(std::string(GetPins()[pinIdx].GetName())+"_DIG", rsrcArr);
		}
	}
	else { // Serialization iteration 2 or larger.
		Sites saveSites(ActiveSites);
		int numSites = LoadedSites.GetLargestSite();

		// generate resources, then add old resources in and update the pin.
		for(int pinIdx(0); pinIdx < GetNumPins(); ++pinIdx) {
			std::vector<int> rsrcArr(numSites + 1, -1);  // initialize to all -1's
			for(SiteIter site(ActiveSites.Begin()); !site.End(); ++site)
				rsrcArr[int(*site)] = dig_resources[*site][pinIdx];

			// Set all sites active so we can see previous site's resources.
			RunTime.SetActiveSites(EnabledSites);

			// The resources of the first iteration (front) should be sufficient since
			//  all entries should contain the same resources for any given pin.
			PinML prev_dig_pins = m_maps.front()->GetDIGPins();
			
			if (pinIdx < prev_dig_pins.GetNumPins())
			{
                PinM prev_dig_pin   = prev_dig_pins[pinIdx];
    
                utl_IPinML ipin = UTL_GetInternalPinML(prev_dig_pin);
                for (utl_IPinMLIter i_pin = ipin.Begin(); !i_pin.End(); ++i_pin) {
                    int prev_resource = i_pin->GetResource();
                    int prev_instance = i_pin->GetInstance();
                    SITE prev_site = i_pin->GetSite();
    
                    if ((rsrcArr[int(prev_site)] == -1) && (prev_instance != -1))
                        rsrcArr[int(prev_site)] = prev_resource;
                }
    
                UTL_UpdateDynamicPin(prev_dig_pin, rsrcArr);
    
                // add pin to pin list
                dig_pins += prev_dig_pin;
			}
			else
			{
                // SerMap #1 not being used, just do the resources for this SerMap
                dig_pins += UTL_AllocateDynamicPin(std::string(GetPins()[pinIdx].GetName())+"_DIG", rsrcArr);
                
                //save the DIG Pins to SerMap#1 so they're still resolved outside SerMap iterator
                m_maps.front()->SetDIGPins(dig_pins);              
			}

			// Put the active sites back
			RunTime.SetActiveSites(saveSites);
		}
	}

	// set dig pins save coax info
	m_map->SetDIGPins(dig_pins);
	m_map->SetDIGSystemCoax(system_coax);
}

void UTL_RF_SETUP_PIN::SetGenerator(RF_PORT port, RF_TONE tone, RF_GENERATOR generator)
{
	if (m_map) m_map->SetGenerator(port, tone, generator);
}

void UTL_RF_SETUP_PIN::SetAWGPins(RF_MODULATION_MODE mode, RF_TONE tone, const PinML &pins)
{
	if (m_map) m_map->SetAWGPins(mode, tone, pins);
}

void UTL_RF_SETUP_PIN::SetDIGPins(const PinML& pins)
{
	if (m_map) m_map->SetDIGPins(pins);
}

void UTL_RF_SETUP_PIN::SetDIGSystemCoax(const BoolM1D& system_coax)
{
	if (m_map) m_map->SetDIGSystemCoax(system_coax);
}

void UTL_RF_SETUP_PIN::SetResolved(const bool resolved)
{
	if (m_map) m_map->SetResolved(resolved);
}

bool UTL_RF_SETUP_PIN::GetResolved() const 
{
	return m_map ? m_map->GetResolved() : false;
}

//------------------------------------------------------------------------------------------
unsigned int UTL_RF_SETUP_PIN::GetAWGsNeeded() const
{
	return (IsModulated(RF_TONE_2) ? 2 : (IsModulated(RF_TONE_1) ? 1 : 0));
}

const PinML &UTL_RF_SETUP_PIN::GetAWGPins(const RF_MODULATION_MODE mode, const RF_TONE tone) const 
{
	if (!m_map ||
		(mode < 0) || (mode > RF_MODULATION_I_Q) || // first check for legal array index.
		(tone < 0) || (tone > RF_TONE_BOTH)) 
		return RFSetup_RootHelper::get().getNullPinML();

	return m_map->GetAWGPins(mode, tone, m_tmpAwgPins);
}

const PinML &UTL_RF_SETUP_PIN::GetDIGPins() const
{
	return m_map ? m_map->GetDIGPins() : RFSetup_RootHelper::get().getNullPinML();
}

const BoolM1D &UTL_RF_SETUP_PIN::GetDIGSystemCoax() const
{
	return m_map ? m_map->GetDIGSystemCoax() : RFSetup_RootHelper::get().getNullBoolM1D();
}

RF_GENERATOR UTL_RF_SETUP_PIN::GetGenerator(RF_PORT port, RF_TONE tone) const
{
	return m_map ? m_map->GetGenerator(port, tone) : RF_GENERATOR_NONE;
}

const PinML &UTL_RF_SETUP_PIN::GetPins() const
{
	return m_pins; // These are the base RFPort pins
}

const PinML &UTL_RF_SETUP_PIN::GetOverlayPins() const
{
	return m_ovPins; // These are the overlayed pins, UDC or HMM.
}

RF_RESOURCE_MODE UTL_RF_SETUP_PIN::GetResourceMode() const
{
	return m_resource_mode;
}

unsigned int UTL_RF_SETUP_PIN::GetResourceOption(RF_SETUP_MODE mode) const
{
	if (mode & RF_SETUP_SOURCE)  return dcv_srcOption;
	if (mode & RF_SETUP_MEASURE) return dcv_measOption;
	return 0;
}

RF_SETUP_MODE UTL_RF_SETUP_PIN::GetSetupMode() const
{
	return m_setup_mode;
}

unsigned int UTL_RF_SETUP_PIN::GetNumPins() const
{
	return GetPins().GetNumPins();
}

bool UTL_RF_SETUP_PIN::IsSource() const
{
	return GetSetupMode() & RF_SETUP_SOURCE;
}

bool UTL_RF_SETUP_PIN::IsMeasure() const
{
	return GetSetupMode() & RF_SETUP_MEASURE;
}

bool UTL_RF_SETUP_PIN::IsVector() const
{
	return GetSetupMode() & RF_SETUP_VECTOR;
}

bool UTL_RF_SETUP_PIN::IsSwept() const
{
	//There's no RF_SETUP_SWEPT, this is the definition from
	// /vobs/idrivers/include/user/UnisonRFCommon.h
	return ((GetSetupMode() & RF_SETUP_VECTOR) && (GetSetupMode() & RF_SETUP_AWG));
}

bool UTL_RF_SETUP_PIN::IsMeasureExtended() const
{
	return ((GetSetupMode() & RF_SETUP_EXTENDED) && (GetSetupMode() & RF_SETUP_MEASURE));
}

bool UTL_RF_SETUP_PIN::IsModulated(RF_TONE tone) const
{
	return GetSetupMode() & (tone == RF_TONE_1 ? RF_SETUP_AWG : RF_SETUP_2ND_AWG);
}

bool UTL_RF_SETUP_PIN::IsMultiTone() const
{
	return GetSetupMode() & RF_SETUP_2ND_GEN;
}

bool UTL_RF_SETUP_PIN::IsNoise() const 
{
	return GetSetupMode() == RF_SOURCE_NOISE;
}

bool UTL_RF_SETUP_PIN::UseDigitizer() const
{
	return GetSetupMode() & RF_SETUP_DIG;
}

bool UTL_RF_SETUP_PIN::UseLogAmp() const
{
	return GetSetupMode() & RF_SETUP_LOG_AMP;
}

bool UTL_RF_SETUP_PIN::IsDistinctBoard() const
{
	return GetResourceMode() & RF_DIG_DISTINCT_BOARD;
}

bool UTL_RF_SETUP_PIN::IsSameBoard() const
{
	return GetResourceMode() & RF_DIG_SAME_BOARD;
}

bool UTL_RF_SETUP_PIN::IsShared() const
{
	return GetResourceMode() & RF_GEN_SHARED;
}

bool UTL_RF_SETUP_PIN::IsSplit() const
{
	return GetResourceMode() & RF_GEN_SPLIT;
}

bool UTL_RF_SETUP_PIN::IsPMESplit() const
{
	return GetResourceMode() & RF_PORTEXP_SPLIT;
}

unsigned int UTL_RF_SETUP_PIN::GetGeneratorsNeeded() const
{
	return (IsMultiTone() ? 2 : (GetSetupMode() & RF_SETUP_GEN ? 1 : 0));
}

RF_TONE UTL_RF_SETUP_PIN::GetLastTone() const
{
	return IsMultiTone() ? RF_TONE_2 : RF_TONE_1;
}

unsigned int UTL_RF_SETUP_PIN::GetTones() const
{
	return IsMultiTone() ? 2 : 1;
}


void UTL_RF_SETUP_PIN::Dump() const
{
	// dump pin info
	printf("    PIN: MAPS=%zd MODE=%04X MEASURE EXTENDED=%s RESOURCE=%d PIN=", m_maps.size(), GetSetupMode(), (IsMeasureExtended() ? "YES" : "NO"), GetResourceMode());
	GetPins().Print();

	// dump all maps
	for (unsigned short i = 0; i < m_maps.size(); ++i) {
		printf("   MAP[%d]:\n", i);
		m_maps[i]->Dump();
	}
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
UTL_RF_SETUP::UTL_RF_SETUP(const StringS& setup, int id, int bCnt):
    m_setup_name(setup), m_setup_id(id), m_setup_type(0), m_resolved(false), m_processed(false),
    m_rfv2_setup(RFSetup_RootHelper::get().getContextType()==V2SetupCT), m_transaction(bCnt), 
    m_pin(0), m_pins_index(-1), m_ser_map_size(0), m_reported_id(0)
{
}

UTL_RF_SETUP::~UTL_RF_SETUP()
{
	while(!m_pins.empty()) {	// delete pin objects
		delete m_pins.back();
		m_pins.pop_back();
	}
}

void UTL_RF_SETUP::AddPin(const PinML& pins, RF_SETUP_MODE sMode, RF_RESOURCE_MODE rMode, unsigned int dcvOpt)
{
	// add pins to vector and set as current pin.
	m_pins.push_back(new UTL_RF_SETUP_PIN(pins, sMode, rMode, dcvOpt));
	m_pin = m_pins.back();

	// save setup type (src and/or msr)
	m_setup_type |= (sMode & (RF_SETUP_SOURCE | RF_SETUP_MEASURE));

	bool overlaid(false);
	{
		RFSetup_RootHelper &root(RFSetup_RootHelper::get());
		Cosmos::Mutex::Lock lock(root.getMutex());
		const OverlayHelpers &helpers(root.getOverlayHelpers());
		if (!helpers.empty())
			for(OverlayHelpers::const_iterator itr(helpers.begin()), etr(helpers.end()); itr != etr; ++itr) 
				overlaid |= (*itr)->adjustPins(m_pin->m_pins, m_pin->m_ovPins, HWAttr, sMode, rMode);
	}
	if (!overlaid) { // Or the HWType of the pins
		utl_IPinML ipins(UTL_GetInternalPinML(pins));
		HWAttr += ipins.GetAllTypes();
	}
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP::FirstPin()
{
	if (!m_pins.empty()) {
		m_pins_index = 0;
		return m_pins.front();
	}
	m_pins_index = -1; // At end. Terminate sequence.
	return NULL; // Done with sequence.
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP::NextPin()
{
	if (m_pins_index >= 0)  // In sequence
		if (++m_pins_index < m_pins.size())
			return m_pins[m_pins_index]; // Return next pin.

	m_pins_index = -1; // At end. Terminate sequence.
	return NULL; // Done with sequence.
}

//------------------------------------------------------------------------------
namespace {
	bool pinsAreEqual(const PinML& lhPins, const utl_PinDriverCache **lhCache, const PinML& rhPins) {
		if (rhPins == UTL_VOID) return false;
        Cosmos::CpuTickTime tag0, tag1(0), tag2(0);
        const utl_PinDriverCache *lhc(*lhCache);
        if (!lhc) {
            utl_PinML *lhUPin(utl_PinML::GetInternal(lhPins));
            if (lhUPin) lhc = lhUPin->GetInternalPinML().GetCache();
            *lhCache = lhc; // Save pointer for next check.
            tag1.tag();
        }
        const utl_PinDriverCache *rhc(0);
        utl_PinML *rhUPin(utl_PinML::GetInternal(rhPins));
        if (rhUPin) rhc = rhUPin->GetInternalPinML().GetCache();

        bool areEq(false);
        if (lhc && rhc) { // no cache or non-matching HwTypes, not EQ
            if (lhc->GetAllTypes() == rhc->GetAllTypes()) {
                tag2.tag();
                if (lhc == rhc) areEq = true; // Same cache. no need to check further.
                else if (lhc->GetNumSites() == rhc->GetNumSites() &&
                         lhc->GetNumPins()  == rhc->GetNumPins()) {
                    areEq = true; // Must be dimensionally equal to need pin check.
                    for(int s(UTL::SITE_1), ns(rhc->GetNumSites()); s <= ns; ++s)
                        for(int p(0), np(rhc->GetNumPins()); p < np; ++p) {
                            const utl_PinSRec &lpin(lhc->GetPinRec((UTL::SITE)s,p));
                            const utl_PinSRec &rpin(rhc->GetPinRec((UTL::SITE)s,p));
                            if (lpin.GetResource() != rpin.GetResource()) {
                                areEq = false;
                                break;
                            }
                        }
                }
            }
        }
		if (dbgFlags & 1) {
            Cosmos::CpuTickTime tagE;
            std::string lname(lhPins.GetName()); 
            utl_PinML *lhUPin(utl_PinML::GetInternal(lhPins));
            if (lname.empty() && lhUPin) lname = lhUPin->GetName();
            if (lname.empty() && lhUPin) lname = lhUPin->GetText();
            if (lname.empty() && lhc) lname = "pgid"+std::to_string(lhc->GetPgid());
            std::string rname(rhPins.GetName()); 
            if (rname.empty() && rhUPin) rname = rhUPin->GetName();
            if (rname.empty() && rhUPin) rname = rhUPin->GetText();
            if (rname.empty() && rhc) rname = "pgid"+std::to_string(rhc->GetPgid());
			std::cout<<" RFSetupManager::pinsAreEqual="<<areEq<<", "<<Cosmos::SecondsValue(tagE.time(tag0))
                     <<",LPins="<<lname<<",RPins="<<rname;

            if (tag1.count()) 
				std::cout<<",LSet:"<<Cosmos::SecondsValue(tag1.time(tag0));
            else tag1 = tag0;

            if (!tag2.count()) 
                std::cout<<",RChk:"<<Cosmos::SecondsValue(tagE.time(tag1));
            else
                std::cout<<",RSet:"<<Cosmos::SecondsValue(tag2.time(tag1))
                         <<",CChk:"<<Cosmos::SecondsValue(tagE.time(tag2))
                         <<",lhc="<<lhc<<",rhc="<<rhc;
			if (lhc || rhc) {
                if (lhc->GetNumRecs() == rhc->GetNumRecs() && lhc->GetNumPins() == rhc->GetNumPins())
                    std::cout<<",Dim:"<<rhc->GetNumSites()<<","<<rhc->GetNumPins()<<"="<<rhc->GetNumRecs();
                else
                    std::cout<<",LDim:"<<lhc->GetNumSites()<<","<<lhc->GetNumPins()<<"="<<lhc->GetNumRecs()
                             <<",RDim:"<<rhc->GetNumSites()<<","<<rhc->GetNumPins()<<"="<<rhc->GetNumRecs();
            }
            std::cout<<std::endl;
		}
		return areEq;
	}
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP::FindPin(const PinML& pins, bool chkSerMap) const
{
	// Check for Serialization map and get current index or set to default 0
	const StringS &smapName(GetSerialMapName());
	int smidx(UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex());
	if (chkSerMap) {
		// Check that we're in a SMap loop if one was used in resolve
		if ((smapName == UTL_VOID) && (smidx != -1)) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No SerMap used with resolve, but running inside SerMapIter index is ", UTL_VOID, NO_SITES, "", IntS(smidx), __FILE__, __LINE__);
			return NULL;
		}
		
		if ((smapName != UTL_VOID) && (smidx == -1)) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SerMap used with resolve, but not running inside SerMapIter ", UTL_VOID, NO_SITES, "", StringS(smapName), __FILE__, __LINE__);
			return NULL;
		}
	}
	smidx = (smidx != -1) ? smidx -1 : 0;    // Loop counter is one based, map array is 0 based

    const utl_PinDriverCache *cachePtr(0); // Only look up on first check.
	// check if pin is the same as the current pin
	if (m_pin)
		if (pinsAreEqual(pins, &cachePtr, m_pin->GetPins()) ||
			pinsAreEqual(pins, &cachePtr, m_pin->GetOverlayPins())) {
			m_pin->SetMaps(smidx); // Set the map to the right index
			return m_pin;  // Done with find, returning curPin.
		}
	
	// look for the pin in the entire vector
	for(PinTable::const_iterator pinItr(m_pins.begin()), 
			etr(m_pins.end()); pinItr != etr; ++pinItr) 
		if (pinsAreEqual(pins, &cachePtr, (*pinItr)->GetPins()) ||
			pinsAreEqual(pins, &cachePtr, (*pinItr)->GetOverlayPins())) {
			(*pinItr)->SetMaps(smidx); // Set the map to the right index
			return (*pinItr); // Done with find returning found pin.
		}
	return NULL; // not found.
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP::BuildPinSets(const PinML& pins)
{
	// Need to build matching pin sets
	// save the current sites in case we need to restore them
	int smidx(UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex());
	int max_smidx(UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex());
	if (smidx != -1)
		smidx = smidx - 1;    // Loop counter is one based, map array is 0 based
	else {                    // Loop counter is -1 if we're not in a Serialization Map loop
		max_smidx = 1;
		smidx = 0;
	}
	Sites save_sites(ActiveSites);

	// look for subsets.
	for(PinTable::const_iterator pinItr(m_pins.begin()), 
			etr(m_pins.end()); pinItr != etr; ++pinItr) {
		UTL_RF_SETUP_PIN *rfPin(*pinItr);

		// look for all individual pins in each setup pin
		PinML new_pins;
		RF_GENERATOR generators[max_smidx][32][2];
		for (int idx = 0; idx < max_smidx; ++idx)
			for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
				for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
					generators[idx][port - RF_PORT_1][tone - RF_TONE_1] = RF_GENERATOR_NONE;

		// Variable sized C arrays of non-POD types is not a standard feature for c++
		std::vector<PinML> dig_pins(max_smidx);
		typedef boost::array<PinML, 2> dim1_type;
		typedef boost::array<dim1_type, 2> dim2_type;
		std::vector<dim2_type> awg_pins(max_smidx);
		int npins = pins.GetNumPins();
		BoolM2D system_coax(max_smidx, npins);

		bool ovM(false), rfM(false);
		unsigned int found(0);
		for (unsigned short i_pin1 = 0; i_pin1 < pins.GetNumPins(); ++i_pin1)
			for (unsigned short i_pin2 = 0; i_pin2 < rfPin->GetNumPins(); ++i_pin2) {
				bool match(false);
				if (!ovM) { // Match basePins if not overlay
					match = pins[i_pin1] == rfPin->GetPins()[i_pin2];
					if (match) rfM = true; // flags as baseRf pins.
				}
				if (!match && !rfM) { // not baseRF pins, check for overlay.
					match = pins[i_pin1] == rfPin->GetOverlayPins()[i_pin2];
					if (match) ovM = true; // flags as overlay pins.
				}
				if (match) {
					++found;  // increment found counter
					new_pins += pins[i_pin1]; // combine pins

					//Since copying is involved, do this across all maps and enable all sites
					RunTime.SetActiveSites(EnabledSites);
					for (int idx = 0; idx < max_smidx; ++idx) {
						rfPin->SetMaps(idx); // Set the map to the next index

						// combine generators -- FIXME not good, getBoardChannel is not port#
						utl_IPinML ipins = UTL_GetInternalPinML(pins[i_pin1]);
						for (utl_IPinMLIter i_pin = ipins.Begin(); !i_pin.End(); ++i_pin)
							for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
								if (rfPin->GetGenerator((RF_PORT) (i_pin->GetBoardChannel()), tone) != RF_GENERATOR_NONE) {
									generators[idx][(RF_PORT) (i_pin->GetBoardChannel()) - RF_PORT_1][tone - RF_TONE_1] = 
										rfPin->GetGenerator((RF_PORT)(i_pin->GetBoardChannel()), tone);
								}
						// combine awg pins
						for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
							for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
								if (rfPin->GetAWGPins(mode, tone).GetNumPins())
									awg_pins[idx][mode - RF_MODULATION_I][tone - RF_TONE_1] += rfPin->GetAWGPins(mode, tone)[i_pin2];
							
						// combine dig pins
						if (rfPin->GetDIGPins().GetNumPins())
							dig_pins[idx] += rfPin->GetDIGPins()[i_pin2];

						// combine dig coax info
						if (rfPin->GetDIGPins().GetNumPins())
							system_coax.SetValue(idx, i_pin1, rfPin->GetDIGSystemCoax()[i_pin2]);
					}
					RunTime.SetActiveSites(save_sites); // Set the sites back to original sites
					rfPin->SetMaps(smidx);     // Set the map to the current index  (probably will always be 0)
				}
			}
		
		if (found != 0 && found == pins.GetNumPins()) { // if all pins found
			// add new subset pin
			AddPin(new_pins, rfPin->GetSetupMode(), rfPin->GetResourceMode(), 
				   rfPin->GetResourceOption(rfPin->GetSetupMode()));
				
			// update generators, dig and awg pins
			UTL_RF_SETUP_PIN* p_pin(FindPin(pins, false));

			RunTime.SetActiveSites(EnabledSites);
			for (int idx = 0; idx < max_smidx; ++idx) {
				p_pin->SetMaps(idx); // Set the map to the right index
				for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
					for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
						if (generators[idx][port - RF_PORT_1][tone - RF_TONE_1] != RF_GENERATOR_NONE)
							p_pin->SetGenerator(port, tone, generators[idx][port - RF_PORT_1][tone - RF_TONE_1]);
				for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
					for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
						p_pin->SetAWGPins(mode, tone, awg_pins[idx][mode - RF_MODULATION_I][tone - RF_TONE_1]);
				p_pin->SetDIGPins(dig_pins[idx]);
				p_pin->SetDIGSystemCoax(system_coax[idx]);
			}
			RunTime.SetActiveSites(save_sites); // Set the sites back to original sites
			p_pin->SetMaps(smidx); // Set the map to the current index
			return p_pin;
		}
		rfPin->SetMaps(smidx); // Set the map back to the current index
	} // End of rfPin = pinTable[#] loop.
		
	// look for supersets
	// look for each pins in all setup pins
	PinML new_pins;
	RF_SETUP_MODE setup_mode = (RF_SETUP_MODE) RF_SETUP_NONE;
	RF_RESOURCE_MODE resource_mode = RF_DEFAULT_MODE;
	RF_GENERATOR generators[max_smidx][32][2];
	for (int idx = 0; idx < max_smidx; ++idx)
		for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
			for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
				generators[idx][port - RF_PORT_1][tone - RF_TONE_1] = RF_GENERATOR_NONE;
	std::vector<PinML> dig_pins(max_smidx);
	typedef boost::array<PinML, 2> dim1_type;
	typedef boost::array<dim1_type, 2> dim2_type;
	std::vector<dim2_type> awg_pins(max_smidx);
	BoolM2D system_coax(max_smidx, pins.GetNumPins());
	bool ovM(false), rfM(false);
	unsigned int found = 0;
	for (unsigned short i_pin1 = 0; i_pin1 < pins.GetNumPins(); ++i_pin1)
		for(PinTable::const_iterator pinItr(m_pins.begin()), 
				etr(m_pins.end()); pinItr != etr; ++pinItr) {
			UTL_RF_SETUP_PIN *rfPin(*pinItr);
			for (unsigned short i_pin2 = 0; i_pin2 < rfPin->GetNumPins(); ++i_pin2) {
				bool match(false);
				if (!ovM) { // Match basePins if not overlay
					match = pins[i_pin1] == rfPin->GetPins()[i_pin2];
					if (match) rfM = true; // flags as baseRf pins.
				}
				if (!match && !rfM) { // not baseRF pins, check for overlay.
					match = pins[i_pin1] == rfPin->GetOverlayPins()[i_pin2];
					if (match) ovM = true; // flags as overlay pins.
				}
				if (match) {
					++found; // increment found counter

					new_pins += pins[i_pin1]; // combine pins

					// combine modes
					setup_mode = (RF_SETUP_MODE) (setup_mode | rfPin->GetSetupMode());
					resource_mode = (RF_RESOURCE_MODE) (resource_mode | rfPin->GetResourceMode());

					//Since copying is involved, do this across all maps and sites
					RunTime.SetActiveSites(EnabledSites);
					for (int idx = 0; idx < max_smidx; ++idx) {
						rfPin->SetMaps(idx); // Set the map to the next index

						// combine generators
						utl_IPinML ipins = UTL_GetInternalPinML(pins[i_pin1]);
						for (utl_IPinMLIter i_pin = ipins.Begin(); !i_pin.End(); ++i_pin)
							for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone) {
								if (rfPin->GetGenerator((RF_PORT) (i_pin->GetBoardChannel()), tone) != RF_GENERATOR_NONE)
									generators[idx][(RF_PORT) (i_pin->GetBoardChannel()) - RF_PORT_1][tone - RF_TONE_1] = 
										rfPin->GetGenerator((RF_PORT) (i_pin->GetBoardChannel()), tone);
							}
						// combine awg pins
						for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
							for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
								if (rfPin->GetAWGPins(mode, tone).GetNumPins())
									awg_pins[idx][mode - RF_MODULATION_I][tone - RF_TONE_1] += rfPin->GetAWGPins(mode, tone)[i_pin2];

						// combine dig pins
						if (rfPin->GetDIGPins().GetNumPins())
							dig_pins[idx] += rfPin->GetDIGPins()[i_pin2];

						// combine dig coax info
						if (rfPin->GetDIGPins().GetNumPins())
							system_coax.SetValue(idx, i_pin1, rfPin->GetDIGSystemCoax()[i_pin2]);
					}
					RunTime.SetActiveSites(save_sites); // Set the sites back to original sites
					rfPin->SetMaps(smidx);     // Set the map to the current index  (probably will always be 0)
				}
			}
			rfPin->SetMaps(smidx); // Set the map back to the current index
		}

	// if all pins found
	if (found != 0 && found == pins.GetNumPins()) {
		// add new superset pin
		AddPin(new_pins, setup_mode, resource_mode, 0);

		// update generators, dig and awg pins
		UTL_RF_SETUP_PIN* p_pin = FindPin(pins, false);

		RunTime.SetActiveSites(EnabledSites);
		for (int idx = 0; idx < max_smidx; ++idx) {
			p_pin->SetMaps(idx); // Set the map to the right index
			for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
				for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
					if (generators[idx][port - RF_PORT_1][tone - RF_TONE_1] != RF_GENERATOR_NONE)
						p_pin->SetGenerator(port, tone, generators[idx][port - RF_PORT_1][tone - RF_TONE_1]);
			for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
				for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
					p_pin->SetAWGPins(mode, tone, awg_pins[idx][mode - RF_MODULATION_I][tone - RF_TONE_1]);
			p_pin->SetDIGPins(dig_pins[idx]);
			p_pin->SetDIGSystemCoax(system_coax[idx]);
		}
		RunTime.SetActiveSites(save_sites); // Set the sites back to original sites
		p_pin->SetMaps(smidx); // Set the map to the current index
		return p_pin;
	}
	return NULL; // The subset/superset pin was not found
}

//------------------------------------------------------------------------------
bool UTL_RF_SETUP::FindAndUpdatePin(const PinML& pins, RF_SETUP_MODE sMode, RF_RESOURCE_MODE rMode, unsigned int rOpt)
{
	UTL_RF_SETUP_PIN* p_pin(FindPin(pins, false));
	if (!p_pin) return false;
	p_pin->UpdatePin(sMode, rMode, rOpt);
	return true;
}

bool UTL_RF_SETUP::CurrentPin(const bool issue_message) const
{
	// check for current pin
	if (issue_message && !m_pin)
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No pin currently selected", UTL_VOID, NO_SITES, "", StringS(""), __FILE__, __LINE__);

	// returns true if there is a current pin (false otherwise)
	return m_pin;
}

bool UTL_RF_SETUP::SelectPin(const PinML& pins, bool buildSets)
{
	UTL_RF_SETUP_PIN* p_pin(FindPin(pins, true));
	if (buildSets && !p_pin) p_pin = BuildPinSets(pins); // Try building a matching pinSet.
	m_pin = p_pin; // Set curPin good or bad.
	return p_pin != 0;
}

void UTL_RF_SETUP::SetResolved(const bool resolved)
{
	m_resolved = resolved;
	m_processed = true;
}

void UTL_RF_SETUP::SetSetupType(int type)
{
	m_setup_type = type;
}

void UTL_RF_SETUP::SetReportedID(int reported_id)
{
	m_reported_id = reported_id;
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP::GetPin() const
{
	return m_pin;
}

bool UTL_RF_SETUP::GetProcessed() const
{
	return m_processed;
}

bool UTL_RF_SETUP::GetResolved() const
{
	return m_resolved && GetProcessed();
}

const StringS &UTL_RF_SETUP::GetSetupName() const
{
	return m_setup_name;
}

int UTL_RF_SETUP::GetSetupID() const
{
	return m_setup_id;
}

int UTL_RF_SETUP::GetSetupType() const
{
	return m_setup_type;
}

int UTL_RF_SETUP::GetBuildCount() const
{
	return m_transaction;
}

void UTL_RF_SETUP::SetSerialMapName(const StringS& name)
{
	m_ser_map_name = name;
}

void UTL_RF_SETUP::SetSerialMapSize(int size)
{
	m_ser_map_size = size;
}

const StringS &UTL_RF_SETUP::GetSerialMapName() const
{
	return m_ser_map_name;
}

int UTL_RF_SETUP::GetSerialMapSize() const
{
	return m_ser_map_size;
}

int UTL_RF_SETUP::GetReportedID() const 
{
	return m_reported_id;
}

bool UTL_RF_SETUP::IsHWTypeValid(int hw_type) const
{
	return HWAttr.Contains(hw_type);
}

bool UTL_RF_SETUP::IsRFV2Setup() const 
{
	return m_rfv2_setup;
}

//------------------------------------------------------------------------------
void UTL_RF_SETUP::Dump() const
{
	// dump setup
    std::cout<<"  SETUP: NAME=["<<GetSetupName()
             <<"] PINS="<<m_pins.size()
             <<" ID="<<GetSetupID()
             <<" RESOLVED="<<(GetResolved() ? 'Y' : 'N')
             <<" PROCESSED="<<(GetProcessed() ? 'Y' : 'N');
    if (IsRFV2Setup()) std::cout<<" RFV2";
    std::cout<<std::endl;

	for(PinTable::const_iterator pinItr(m_pins.begin()), 
			etr(m_pins.end()); pinItr != etr; ++pinItr)
		(*pinItr)->Dump();
}

//------------------------------------------------------------------------------
// TPRA interface for legacy usage.  Remove on next LTS
bool UTL_RF_SETUP::CurrentPin(bool issueMsg) 
{
	const UTL_RF_SETUP *constSelf(this);
	return constSelf->CurrentPin(issueMsg);
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP::FindPin(const PinML &pin, bool setCurr, bool buildSets, bool chkSerMap)
{
	UTL_RF_SETUP_PIN *rfPin(FindPin(pin, chkSerMap));
	if (rfPin) {
		if (setCurr) m_pin = rfPin;
	}
	else if (buildSets) {
		rfPin = BuildPinSets(pin);
		m_pin = rfPin; // set rfPin as current when building pinSets.
	}
	return rfPin;
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
UTL_RF_SETUP::OVERLAY_HELPER::OVERLAY_HELPER(int hwType):
	m_hwType(hwType)
{
	RFSetup_RootHelper::get().addOverlayHelper(this);
}

UTL_RF_SETUP::OVERLAY_HELPER::~OVERLAY_HELPER()
{
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace UTL {
	UTL_RF_SETUP_MANAGER* UTL_RF_SETUP_MANAGER::m_instance = NULL; // Our static pointer.
}

UTL_RF_SETUP_MANAGER::UTL_RF_SETUP_MANAGER() :
	m_resolve_setup(0), m_setup_id(0), m_type(RF_SETUP_NONE), m_trigger_resolved(true),
	m_debug(Cosmos::EnvAccess::getInt("RF32_DEBUG_SETUPS",0))
{
	m_setup[0] = 0; // currSrc  = 0;
	m_setup[1] = 0; // currMeas = 0;

	m_instance = this; // Assure our static instance is initialized.
}

UTL_RF_SETUP_MANAGER::~UTL_RF_SETUP_MANAGER()
{ // Setup Manager is never deleted. It dies with the process.
}

UTL_RF_SETUP_MANAGER* UTL_RF_SETUP_MANAGER::GetRFSetupManager() 
{
	static UTL_RF_SETUP_MANAGER* self(new UTL_RF_SETUP_MANAGER()); // Compiler assures one time thread-safe instantiation.
	return self;
}

//------------------------------------------------------------------------------
// UTL_RF_SETUP_MANAGER::DefineSetup()
//------------------------------------------------------------------------------
void UTL_RF_SETUP_MANAGER::DefineSetup(const StringS& setup, const PinML& pins, const RFSetupModeS& setup_mode, const RFResourceModeS& resource_mode, 
									   const StringS& syncref_start, const StringS& syncref_step, const UnsignedS& resource_option)
{
	// check for null setup
	if (StringS("") == setup) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup name", pins, NO_SITES, "", StringS(""), __FILE__, __LINE__);
		return;
	}

	UTL_RF_SETUP* p_setup(0); 
	SetupTable::iterator foundSetup(FindSetup(setup));// look for setup
	if (foundSetup == m_setups.end()) { // Not found,
		// create new setup object
		p_setup = new UTL_RF_SETUP(setup, ++m_setup_id, 1);
		m_setups.push_back(p_setup); // add new setup to map (new setup id)
	}
	else if ((*foundSetup)->GetProcessed()) { // Setup found but already processed, replace it
        RFSetup_RootHelper &root(RFSetup_RootHelper::get());
        if (!root.isCompatibleContext((*foundSetup)->IsRFV2Setup())) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mixing RF.DefineSetup and RFV2.DefineSetup not allowed on same setup name",
                            pins, NO_SITES, "", setup, __FILE__, __LINE__);
            return;
        }
		unsigned int setup_id((*foundSetup)->GetSetupID()); // save setup id and rebuild count
		unsigned int buildCount((*foundSetup)->GetBuildCount());

		bool cclr(false);
		if ((*foundSetup) == m_setup[0]) m_setup[0] = 0, cclr = true; // unselect as current setup 
		if ((*foundSetup) == m_setup[1]) m_setup[1] = 0, cclr = true;
		if (cclr) m_type = RF_SETUP_NONE;
		delete (*foundSetup); // delete setup object

		// replace setup on vector with new setup object (keep setup id but increment buildCount)
		*foundSetup = p_setup = new UTL_RF_SETUP(setup, setup_id, buildCount+1);
	}
	else { // otherwise, add/update pin.
        RFSetup_RootHelper &root(RFSetup_RootHelper::get());
        if (!root.isCompatibleContext((*foundSetup)->IsRFV2Setup())) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Mixing RF.DefineSetup and RFV2.DefineSetup not allowed on same setup name",
                            pins, NO_SITES, "", setup, __FILE__, __LINE__);
            return;
        }
		// look for pin, if found, just update it
		if ((*foundSetup)->FindAndUpdatePin(pins, setup_mode, resource_mode, resource_option))
			(*foundSetup)->SetSetupType((*foundSetup)->GetSetupType() | (setup_mode & (RF_SETUP_SOURCE | RF_SETUP_MEASURE)));
		else // pin not found, need to add it
			p_setup = (*foundSetup);
	}
	if (p_setup)
		p_setup->AddPin(pins, setup_mode, resource_mode, (unsigned short) resource_option); // add pin to setup
}

//------------------------------------------------------------------------------
// UTL_RF_SETUP_MANAGER::DeleteSetup()
//------------------------------------------------------------------------------
// deletes setup
// . check for valid setup name and issues error message otherwise
// . if setup found in vector
// .   if same as current, clears current pointer
// .   delete dynamically allocated setup object
// .   remove it from setups vector
//------------------------------------------------------------------------------
void UTL_RF_SETUP_MANAGER::DeleteSetup(const StringS& setup)
{
	// check for null setup
	if (StringS("") == setup) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup name", UTL_VOID, NO_SITES, "", StringS(""), __FILE__, __LINE__);
		return;
	}

	// look for setup
	SetupTable::iterator foundSetup(FindSetup(setup));

	// if setup found, delete it
	if (foundSetup != m_setups.end()) {
        RFSetup_RootHelper &root(RFSetup_RootHelper::get());
        if (!root.isCompatibleContext((*foundSetup)->IsRFV2Setup())) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot mix RF/RFV2 areas with DeleteSetup",
                            UTL_VOID, NO_SITES, "", setup, __FILE__, __LINE__);
            return;
        }
		// report deleted setup
		UTL_ReportDeletedRFSetup((*foundSetup)->GetReportedID() != 0 ? (*foundSetup)->GetReportedID() : GetSetupID());

		bool cclr(false); // clear current setup if applicable
		if ((*foundSetup) == m_setup[0])      m_setup[0]      = 0, cclr = true;;
		if ((*foundSetup) == m_setup[1])      m_setup[1]      = 0, cclr = true;;
		if ((*foundSetup) == m_resolve_setup) m_resolve_setup = 0;
		if (cclr) m_type = RF_SETUP_NONE; // Assure pinIter type is cleared also.
		// delete setup object
		delete (*foundSetup);

		// remove setup from vector
		m_setups.erase(foundSetup);
	}
}

//------------------------------------------------------------------------------
// UTL_RF_SETUP_MANAGER::ResolveSetup()
//------------------------------------------------------------------------------
// mark setup to be resolved
// . look for setup
// . save pointer to setup object if setup found (null otherwise)
// . return true if setup found, false otherwise
//------------------------------------------------------------------------------
bool UTL_RF_SETUP_MANAGER::ResolveSetup(const StringS& setup, const StringS& serMapName)
{
	int lc = 1;  // Default if serialization name is null
	SetupTable::iterator foundSetup(FindSetup(setup)); // look for setup
	m_resolve_setup = (foundSetup != m_setups.end() ? (*foundSetup) : 0); // save pointer to setup (or null if not found)
    if (m_resolve_setup) {
        RFSetup_RootHelper &root(RFSetup_RootHelper::get());
        if (!root.isCompatibleContext(m_resolve_setup->IsRFV2Setup())) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot mix RF/RFV2 areas with ResolveSetup",
                            UTL_VOID, NO_SITES, "", setup, __FILE__, __LINE__);
            return false;
        }
    }
	if (serMapName != UTL_VOID) { // Get the serial map object here, just to see if we can
		SerMap smap(serMapName);
		if (!smap.Valid()) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Serialization Map", UTL_VOID, NO_SITES, "", serMapName, __FILE__, __LINE__);
			return false;
		}
        //Get Total Number of SerMaps in LoadedSites
		SerMapIter smap_iter(smap);
		for(smap_iter.Begin(); !smap_iter.End(); ++smap_iter)
		{
            lc = UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex();
            break;
		}
	}
	if (m_resolve_setup) {
		m_resolve_setup->SetSerialMapName(serMapName); // Set up the serialization map stuff
		m_resolve_setup->SetSerialMapSize(lc);         // Set up the serialization map size
	}

	// return true if setup was found and false otherwise
	return m_resolve_setup != 0;
}

// UTL_RF_SETUP_MANAGER::SelectPin()
//------------------------------------------------------------------------------
bool UTL_RF_SETUP_MANAGER::SelectPin(const PinML& pins, int type, bool issueMsg)
{
	if (RFPropertyManager->GetProgramRunning()) {
		// if pin found on current setup
		UTL_RF_SETUP *currSetup(GetSetup(type, issueMsg));
        if (currSetup) {
            RFSetup_RootHelper &root(RFSetup_RootHelper::get());
            if (!root.isCompatibleContext(currSetup->IsRFV2Setup())) {
                if (issueMsg)
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot mix RF/RFV2 areas with SelectPin",
                                    pins, NO_SITES, "", UTL_VOID, __FILE__, __LINE__);
                return false;
            }

			if (currSetup->SelectPin(pins, true)) 
				return true;

			if (issueMsg)
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Pins not found in current setup", pins, NO_SITES, "", StringS(""), __FILE__, __LINE__);
		}
	}
	return false;
}

//------------------------------------------------------------------------------
// UTL_RF_SETUP_MANAGER::SelectSetup()
//------------------------------------------------------------------------------
bool UTL_RF_SETUP_MANAGER::SelectSetup(const StringS& setup)
{
	if (StringS("") == setup) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup name", UTL_VOID, NO_SITES, "", StringS(""), __FILE__, __LINE__);
		return false;
	}

	// returns true if the current setup is the one to be selected
	bool src((m_setup[0]) && (m_setup[0]->GetSetupName() == setup));
	bool msr((m_setup[1]) && (m_setup[1]->GetSetupName() == setup));
	if (src && msr)
		return true;

	// if not current setup, look for it
	SetupTable::iterator foundSetup(FindSetup(setup));
	if (foundSetup == m_setups.end()) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup not found", UTL_VOID, NO_SITES, "Setup", setup, __FILE__, __LINE__);
		return false;
	}
    else {
        RFSetup_RootHelper &root(RFSetup_RootHelper::get());
        if (!root.isCompatibleContext((*foundSetup)->IsRFV2Setup())) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot mix RF/RFV2 areas with SelectSetup",
                            UTL_VOID, NO_SITES, "", setup, __FILE__, __LINE__);
            return false;
        }
    }

	bool cclr(false); // if setup found, make it current and return true
	if (!src and ((*foundSetup)->GetSetupType() & RF_SETUP_SOURCE))
    {    
        m_setup[0] = (*foundSetup), cclr=true;
        
        //if selected measure setup(m_setup[1]) is also source (due to prevous selected setup with both Source and Measure with the same setup name)
        //and we are selecting a new source setup, clear the pointer to old measure setup, otherwise we will try to use the pins from the previous setup in Prepare
        if ((m_setup[1]) and (m_setup[0] != m_setup[1]) and m_setup[1]->GetSetupType() & RF_SETUP_SOURCE)
            m_setup[1] = NULL;
	}
	if (!msr and ((*foundSetup)->GetSetupType() & RF_SETUP_MEASURE))
	{	
        m_setup[1] = (*foundSetup), cclr=true;
        
        //if selected source setup is also measure (due to previous setup having both source and measure with the same setup name)
        //clear the pointer to the previous  source setup, otherwise the pins from the previous setup will also be used in Prepare and lead to
        //undefined behavior
        if ((m_setup[0]) and (m_setup[0] != m_setup[1]) and m_setup[0]->GetSetupType() & RF_SETUP_MEASURE)
            m_setup[0] = NULL; 
    }
	if (cclr) m_type = RF_SETUP_NONE; // Assure pinIter type is cleared also.
	return true;
}

//------------------------------------------------------------------------------
// UTL_RF_SETUP_MANAGER::GetSetups()
//------------------------------------------------------------------------------
StringS1D UTL_RF_SETUP_MANAGER::GetSetups() const
{
	if (m_setups.empty()) return UTL_VOID;

	// create list of setup names.
	StringS1D setups(m_setups.size());
	for(unsigned int idx(0); idx < m_setups.size(); ++idx)
		setups[idx] = m_setups[idx]->GetSetupName();

	return setups;
}

//------------------------------------------------------------------------------
// UTL_RF_SETUP_MANAGER::Dump()
//------------------------------------------------------------------------------
void UTL_RF_SETUP_MANAGER::Dump() const
{
	// dump setup manager  info
	printf("RF SETUP: SETUPS=%zd\n", m_setups.size());

	// dump all setups
	for (unsigned int i_setup = 0; i_setup < m_setups.size(); ++i_setup)
		m_setups[i_setup]->Dump();
}

//------------------------------------------------------------------------------
// Non-const interfaces TPRA.  To be removed on next LTS
bool UTL_RF_SETUP_MANAGER::CurrentSetup(int type, bool errMsg)
{
	const UTL_RF_SETUP_MANAGER *constSelf(this);
	return constSelf->GetSetup(type, errMsg);
}

StringS1D UTL_RF_SETUP_MANAGER::GetSetups()
{
	const UTL_RF_SETUP_MANAGER *constSelf(this);
	return constSelf->GetSetups();
}

void UTL_RF_SETUP_MANAGER::Dump()
{
	const UTL_RF_SETUP_MANAGER *constSelf(this);
	constSelf->Dump();
}

int UTL_RF_SETUP_MANAGER::GetSetupID()
{
	const UTL_RF_SETUP_MANAGER *constSelf(this);
	return constSelf->GetSetupID();
}


int UTL_RF_SETUP_MANAGER::GetTransactionCounter()
{
	const UTL_RF_SETUP_MANAGER *constSelf(this);
	return constSelf->GetTransactionCounter();
}

bool UTL_RF_SETUP_MANAGER::IsHWTypeValid(int hwt)
{
	const UTL_RF_SETUP_MANAGER *constSelf(this);
	return constSelf->IsHWTypeValid(hwt);
}

//------------------------------------------------------------------------------
// UTL_RF_SETUP_MANAGER::FindSetup()
//------------------------------------------------------------------------------
UTL_RF_SETUP_MANAGER::SetupTable::iterator UTL_RF_SETUP_MANAGER::FindSetup(const StringS& setup)
{
	SetupTable::iterator i_setup(m_setups.begin());
	for(; i_setup != m_setups.end(); ++i_setup)
		if ((*i_setup)->GetSetupName() == setup)
			break;
	return i_setup;
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP_MANAGER::FirstPin()
{
    RFSetup_RootHelper &root(RFSetup_RootHelper::get());
	UTL_RF_SETUP_PIN *pin(0); 
	if (m_setup[0] && (root.isCompatibleContext(m_setup[0]->IsRFV2Setup()))) {
		m_type = RF_SETUP_SOURCE;
		pin = m_setup[0]->FirstPin();
    }
    if (!pin && m_setup[1] && (root.isCompatibleContext(m_setup[1]->IsRFV2Setup()))) {
		m_type = RF_SETUP_MEASURE;
		pin = m_setup[1]->FirstPin();
	}
	if (!pin) m_type = RF_SETUP_NONE;
	return pin;
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP_MANAGER::NextPin()
{
    RFSetup_RootHelper &root(RFSetup_RootHelper::get());
	UTL_RF_SETUP_PIN* next(0);
	if (m_type == RF_SETUP_SOURCE) {
		next = m_setup[0]->NextPin();
		if (!next && m_setup[1] && (m_setup[1] != m_setup[0])
            && (root.isCompatibleContext(m_setup[1]->IsRFV2Setup()))) {
			m_type = RF_SETUP_MEASURE;
			next = m_setup[1]->FirstPin();
		}
	}
	else if (m_type == RF_SETUP_MEASURE)
		next = m_setup[1]->NextPin();

	if (!next) m_type = RF_SETUP_NONE; // assure iteration is terminated.
	return next;
}

//------------------------------------------------------------------------------
bool UTL_RF_SETUP_MANAGER::IsHWTypeValid(int hw_type) const
{
	if (m_setup[0] && m_setup[0]->IsHWTypeValid(hw_type)) return true;
	if (m_setup[1] && m_setup[1]->IsHWTypeValid(hw_type)) return true;
	return false;
}

int UTL_RF_SETUP_MANAGER::GetSetupID() const
{
	int ids = 0, idm = 0;
	if (m_setup[0]) ids = m_setup[0]->GetSetupID() -1;
	if (m_setup[1]) idm = m_setup[1]->GetSetupID() -1;
	return ((ids << 16) | idm);
}

int UTL_RF_SETUP_MANAGER::GetTransactionCounter() const
{
	int tcs = 0, tcm = 0;
	if (m_setup[0]) tcs = m_setup[0]->GetBuildCount();
	if (m_setup[1]) tcm = m_setup[1]->GetBuildCount();
	return ((tcs << 16) | tcm);
}

//------------------------------------------------------------------------------
void UTL_RF_SETUP_MANAGER::SetTriggerResolved(bool resolved)
{
	m_trigger_resolved = resolved;
}

bool UTL_RF_SETUP_MANAGER::GetTriggerResolved() const
{
	return m_trigger_resolved;
}

UTL_RF_SETUP* UTL_RF_SETUP_MANAGER::GetSetupToResolve() const
{
	return m_resolve_setup;
}

bool UTL_RF_SETUP_MANAGER::CurrentSetup(int type, bool errMsg) const
{
	return GetSetup(type, errMsg) != 0;
}

//------------------------------------------------------------------------------
// UTL_RF_SETUP_MANAGER::SetResolved()
//------------------------------------------------------------------------------
void UTL_RF_SETUP_MANAGER::SetResolved(bool resolved)
{
	if (m_resolve_setup) { // if setup to be resolved
		m_resolve_setup->SetResolved(resolved); // save state.
		if (resolved) { // set as current if resolved
			if (m_resolve_setup->GetSetupType() & RF_SETUP_SOURCE)  m_setup[0] = m_resolve_setup;
			if (m_resolve_setup->GetSetupType() & RF_SETUP_MEASURE) m_setup[1] = m_resolve_setup;
		}
	}
	if (m_debug) Dump();
}

BoolS UTL_RF_SETUP_MANAGER::GetResolved() const
{
	if (m_resolve_setup) return m_resolve_setup->GetResolved();
	return false;
}

BoolS UTL_RF_SETUP_MANAGER::GetProcessed() const
{
	if (m_resolve_setup) return m_resolve_setup->GetProcessed();
	return false;
}

//-- Type access methods -----------------
void UTL_RF_SETUP_MANAGER::FindPin(const PinML& pins, int type, bool buildSets)
{
	UTL_RF_SETUP *setup(GetSetup(type, true));
	if (setup) setup->SelectPin(pins, buildSets);
}

const PinML &UTL_RF_SETUP_MANAGER::GetPins(int type, unsigned int index) const
{
	UTL_RF_SETUP *setup(GetSetup(type, true));
	if (setup && (index < setup->m_pins.size()))
		return setup->m_pins[index]->GetPins();

	return RFSetup_RootHelper::get().getNullPinML();
}

void UTL_RF_SETUP_MANAGER::SetReportedID(int type) const
{
	UTL_RF_SETUP *setup(GetSetup(type, false));
	if (setup) setup->SetReportedID(GetSetupID());
}

const StringS &UTL_RF_SETUP_MANAGER::GetSetupName(int type) const
{
	UTL_RF_SETUP *setup(GetSetup(type, false));
	if(setup) return setup->GetSetupName();

	return RFSetup_RootHelper::get().getNullStrS();
}

const PinML &UTL_RF_SETUP_MANAGER::GetCurrentPin(int type) const
{
	UTL_RF_SETUP_PIN *pin(GetPin(type, false));
	if (pin) return pin->GetPins();

	return RFSetup_RootHelper::get().getNullPinML();
}

RFResourceModeS UTL_RF_SETUP_MANAGER::GetResourceMode(int type) const
{
	UTL_RF_SETUP_PIN *pin(GetPin(type));
	if (pin) return pin->GetResourceMode();
	return RF_DEFAULT_MODE;
}

unsigned short UTL_RF_SETUP_MANAGER::GetResourceOption(int type, RF_SETUP_MODE mode) const
{
	UTL_RF_SETUP_PIN *pin(GetPin(type));
	if (pin) return pin->GetResourceOption(mode);
	return 0;
}

RFSetupModeS UTL_RF_SETUP_MANAGER::GetSetupMode(int type) const
{
	UTL_RF_SETUP_PIN *pin(GetPin(type));
	if (pin) return RFSetupModeS(pin->GetSetupMode());
	return RFSetupModeS(RF_SETUP_NONE);
}

//-- Source methods -----------------
const PinML &UTL_RF_SETUP_MANAGER::GetAWGPins(const RF_MODULATION_MODE mode, RF_TONE tone) const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->GetAWGPins(mode, tone);

	return RFSetup_RootHelper::get().getNullPinML();
}

RF_GENERATOR UTL_RF_SETUP_MANAGER::GetGenerator(RF_PORT port, RF_TONE tone) const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->GetGenerator(port, tone);
	return RF_GENERATOR_NONE;
}

RF_TONE UTL_RF_SETUP_MANAGER::GetLastTone() const 
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->GetLastTone();
	return RF_TONE_1;
}

unsigned short UTL_RF_SETUP_MANAGER::GetTones() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->GetTones();
	return 0;
}

bool UTL_RF_SETUP_MANAGER::IsModulated(RF_TONE tone) const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->IsModulated(tone);
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsMultiTone() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->IsMultiTone();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsNoise() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->IsNoise();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsShared() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->IsShared();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsSource() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->IsSource();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsSplit() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->IsSplit();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsPMESplit() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->IsPMESplit();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsVector() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_SOURCE));
	if (pin) return pin->IsVector();
	return false;
}

//-- Measure methods -----------------
const PinML &UTL_RF_SETUP_MANAGER::GetDIGPins() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->GetDIGPins();

	return RFSetup_RootHelper::get().getNullPinML();
}

const BoolM1D &UTL_RF_SETUP_MANAGER::GetDIGSystemCoax() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->GetDIGSystemCoax();

	return RFSetup_RootHelper::get().getNullBoolM1D();
}

bool UTL_RF_SETUP_MANAGER::IsDistinctBoard() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->IsDistinctBoard();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsMeasureExtended() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->IsMeasureExtended();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsMeasure() const 
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->IsMeasure();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsSameBoard() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->IsSameBoard();
	return false;
}

bool UTL_RF_SETUP_MANAGER::IsSwept() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->IsSwept();
	return false;
}

bool UTL_RF_SETUP_MANAGER::UseDigitizer() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->UseDigitizer();
	return false;
}

bool UTL_RF_SETUP_MANAGER::UseLogAmp() const
{
	UTL_RF_SETUP_PIN *pin(GetPin(RF_SETUP_MEASURE));
	if (pin) return pin->UseLogAmp();
	return false;
}

UTL_RF_SETUP_PIN* UTL_RF_SETUP_MANAGER::GetPin(int type, bool eMsg) const
{
	UTL_RF_SETUP* setup(GetSetup(type, eMsg));
	if (!setup || !setup->CurrentPin()) return 0;
	return setup->GetPin();
}

UTL_RF_SETUP* UTL_RF_SETUP_MANAGER::GetSetup(int type, bool eMsg) const
{
	UTL_RF_SETUP *setup((type == RF_SETUP_SOURCE)  ? m_setup[0] :
						(type == RF_SETUP_MEASURE) ? m_setup[1] : 0);
	if (setup != 0) return setup;
	if (eMsg) {
		const char *msg("No setup currently selected");
		if      (type == RF_SETUP_SOURCE)  msg = "No source  setup currently selected";
		else if (type == RF_SETUP_MEASURE) msg = "No measure setup currently selected";
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No setup currently selected", UTL_VOID, NO_SITES, "", StringS(""), __FILE__, __LINE__);
	}
	return 0;
}

//------------------------------------------------------------------------------
// UTL_GetCurrentRFSetupID
//------------------------------------------------------------------------------
// returns setup id for sync resolver
//------------------------------------------------------------------------------
int UTL_GetCurrentRFSetupID()
{
	return UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetSetupID();
}

//------------------------------------------------------------------------------
// UTL_GetCurrentRFSetupTransactionCounter
//------------------------------------------------------------------------------
// returns the current setup build count for sync resolver
//------------------------------------------------------------------------------
int UTL_GetCurrentRFSetupTransactionCounter()
{
	return UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetTransactionCounter();
}
