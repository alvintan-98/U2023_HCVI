//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_driver.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-04 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UTLWaveformManager.h"
#include "UTLPropertyManager.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
	namespace DIGHB
	{
		// pointer to waveform manager object
		extern UTL_WAVEFORM_MANAGER* UTLWM;
		 
		// pointer to delay manager
		extern UTL_DELAY_MANAGER* UTLDM;

		// pointer to DSP property manager object
		extern UTL_PROPERTY_MANAGER* DSPPM;
		
		// debug
		extern unsigned short DIGHBDBG;
		
	}
}

using SlotChannelAndRegister = std::tuple<unsigned, unsigned, unsigned>;
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS DIGHB_DRIVER 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class DIGHB_DRIVER : public UTL_DRIVER
{
  public:

		// constructor creates single object 
		DIGHB_DRIVER();

		// destructor 
		~DIGHB_DRIVER();

		// create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode);

		// handle each event accordingly
		void ProcessEvent(UTL_DRIVER_EVENT driver_event);

		// initialize properties cache
		void InitializeEntirePropertyCache();

		// initialize all hb boards
		void InitializeAllBoards();

		// set board IDs
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &ok_to_unload);

		// return hardware type
		int GetHardwareType() { return _hw_type; }

		// resources
		void SetResource(LTXC::Core::Register& reg, const LTXC::Core::Resource& res, unsigned boardChannel);

		// write register
		void Write(LTXC::Core::Register& reg, const unsigned short address, const unsigned int value);

		// read register
		unsigned int Read(LTXC::Core::Register& reg, const unsigned short address);

		// debug
		void Debug(const unsigned short debug, const char *format, ...);

		// returns true if diag program
		bool IsDiag() { return _diag; }
		
        void LoadEEpromSwitchCountData (unsigned slot);
        
        std::map<unsigned, std::vector<unsigned>>& GetSwitchCountMap();
        
        std::map<SlotChannelAndRegister, unsigned>& GetShadowRegisterMap();
        
        std::map<unsigned, unsigned>& GetFirstResourcePerSlotMap();
        
        void BuildShadowRegisters (unsigned slot);

	private:

		void UpdateSwitchCount (unsigned slot, unsigned channel, unsigned reg, unsigned valueToWrite);

		void WriteEEpromSwitchCountData();

		// hardware type
		int _hw_type;

		// apps or diag
		bool _diag;

		// last resource
		std::string _res;
		
		// Map for switch count (key = slot, value= vector of all Switch Counts)
		// gets loaded from EEPROM on driver load, counts during program execution,
		// then new data is saved to EEPROM on driver unload
		std::map<unsigned, std::vector<unsigned>> _switchCountMap;
		
		bool _switchCountDebugEnabled;
		
		unsigned _curResourceSlot;
		std::string _curResourceName;
		unsigned _curResourceChannel;
		
		std::map<unsigned, unsigned> _firstResourcePerSlot;
		
		std::map<SlotChannelAndRegister, unsigned int> _shadowRegisters;

};

namespace LTXC
{
	namespace DIGHB
	{
		// pointer to awghb driver object
		extern DIGHB_DRIVER* DIGHBDRV;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS DIGHB_RESOURCE_DESCRIPTOR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class DIGHB_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
{
	public:
		// constructor
		DIGHB_RESOURCE_DESCRIPTOR(std::string const &resource_type_name, 
                              int 				num_channels_per_board, 
                              int 				num_resources_per_channel, 
                              int 				instance_offset, 
                              evC_PinResourceType legacy_resource_type) :
      UTL_RESOURCE_DESCRIPTOR(resource_type_name, num_channels_per_board, num_resources_per_channel, instance_offset, legacy_resource_type, UTL::PINTYPE_DSP_PIN ) {}

		// trigger flag
		bool GetIndirectTriggerFlag() 																									{ return true; }
};
