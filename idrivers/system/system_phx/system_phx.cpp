///////////////////////////////////////////////////////
// SYSTEM driver on Phoenix
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
// UTL

#include "utl_support/UTLDMDHelpers.h" // including UnisonDriver.h
#include "system_phx.h"
#include "modelsProperties.h"
#include "sequencerProperties.h"
#include "UTLSyncReference.h"
#include "dev/UTLConnectionManager.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLSystem.h"
#include "dev/UTLSystemSupport.h" // for UTL_XS_SystemDriver
#include "target_name.h"
#include "utl_PinML.h"
#include "testerbus/manager/InstanceTable.h"
#include "UTL_ModelInterface.h"

// lc-comp/core
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"

// idrivers/config
#include "config/phx_sdu/SDUGlobals.h"
#include "config/phx_vbp/VTAPGlobals.h"
#include "config/rack_hp34401/DMMGlobals.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
// objects/include/dev
// source/include
#include "UTL_CosmosExceptions.h"

// Xseries includes
#include "SystemInit.h" // testscape/Source/Core/SolarisPort
#include "classlib/tester.hxx" // ltx_libs for GetTesterDir
#include "extm_opcodes.h" // ltx_drivers/include for EXTM_BOARD_ENTRY
// XDB registers
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"
#include "XDB/Phoenix/derived/registers/SDU.h"

// IDrivers
#include "Dctm/Dctm.h"

#include "cap/area/CapArea.h"
#include "cap/worker/capconnect/SysMutex.h"
#include "testerbus/manager/InstanceTable.h"

// pointer to sti idriver object
Dctm* DCTMIDRV = NULL;

//#define SYSTEM_PHX_DEBUG_FLAG

extern int CX_TH_TYPE;

using namespace LTXC;

namespace {
    class PhxSysRoot {
        Cosmos::SysMutex _sysMu;
        PhxSysRoot(): 
            _sysMu("system_phx", Core::TesterBus::InstanceTable::Reference().isActive()) {
        }
        ~PhxSysRoot() { 
        }
    public:
        static PhxSysRoot &get() {
            static PhxSysRoot *self(new PhxSysRoot()); // Compiler assures thread safe onetime instantiation.
            return *self;
        }
        // System level mutex for access to system_phx HW across all instances.
        Cosmos::SysMutex &mutex() { return _sysMu; }

        PhxSysRoot(const PhxSysRoot&) = delete;
        PhxSysRoot &operator=(const PhxSysRoot&) = delete;
    };


  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *sysPropMgr = NULL;
  typedef utl_IRWDataM1DIter<SV_STRING> utl_IRWStringM1DIter;
  char const BOARD_NAME_SDU[] = "PHX_SDU";
  char const BOARD_NAME_SDU2[] = "PHX_SDU2";
  char const BOARD_NAME_SDU3[] = "PHX_SDU3";
  char const BOARD_NAME_THCTL[] = "PHX_THCTL";
  char const BOARD_NAME_THCTL3[] = "PHX_THCTL3";
  char const BOARD_NAME_VBP[] = "PHX_VBP";
  char const UTL_PHX_HWTYPE_SYSTEM[] = "SYSTEM";

  int hwTypePinless(UTL_INVALID_HARDWARE_TYPE);
  int const MAX_SYSTEM_USER_TRIGGER_LINES(64); // user trigger lines
  int _dmmThctlSlot = 30; // Stores the thctl slot that will make the connection to the DMM. 62 for the second cage connection.

  Cosmos::BitMask SduCalPinMask;
  bool isDmmToDut = false;
  bool startupAborted = false;
  UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

  // This descriptor is for PHX system resources (system, systrigs) tied to THCTL board.
  class UTL_PHX_SYSTEM_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_DESCRIPTOR
  {
  public:
    UTL_PHX_SYSTEM_RESOURCE_DESCRIPTOR(std::string const &typeName, int maxChannelsPerBoard ) :
        UTL_RESOURCE_DESCRIPTOR(typeName, maxChannelsPerBoard, 1,1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN, true )
    {}

    void GetSlotAndChannel(int resource, int &slot, int &channel) const {
      UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel(resource, slot, channel);
		if ( channel > 0 ) --channel;
    }
};

  // properties
  // These are the properties to be used in the setup_structures.
  // If its a enumeration type then AddConstraint will be used instead of
  // getconstraints (UTL_PROPERTY_ENUM_PM1D).

  // If the property constraints are not a function of the setup (e.g. range)
  // the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in the property
  // description and the new type of GetConstraints method should be
  // implemented. In this scenario the base class Validate functions for
  // HW types and pins will pick up the constraints and don't need to be
  // implemented in this class.
  // UTL_PROPERTY_CONSTANT_CONSTRAINTS is default now you specify when there are not constant constraints

  // System DUT Power
  class SYSTEM_PR_POWER_PHX : public UTL_PROPERTY_ENUM_PM1D<SYS_POWER_STATE>
  {
  public:
    SYSTEM_PR_POWER_PHX(int maxResources, SYS_POWER_STATE status = SYS_POWER_OFF) :
      UTL_PROPERTY_ENUM_PM1D<SYS_POWER_STATE>(SYSTEM_PR_POWER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_GLOBAL_SS ), maxResources, status),
      isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
      AddConstraint(SYS_POWER_ON);
      AddConstraint(SYS_POWER_OFF);
    }
    ~SYSTEM_PR_POWER_PHX() {}

    bool Validate(utl_IPinML const &pins, EnumM1D<SYS_POWER_STATE> const &value) const;
    bool Validate(int hwType, EnumM<SYS_POWER_STATE> const &value) const;
    void Write(utl_IPinML const &pins, SYSPowerStateM1D const &status);
    void Read(utl_IPinML const &pins, SYSPowerStateM1D &status);

    bool isPowered();
    void setCacheDirty();

  private:
    typedef std::map<int, SYS_POWER_STATE> SAPowerStatusMap;
    SAPowerStatusMap saPowerStatuses;

    bool isPowerStateRedundant(int rsrcNum, int state);
    bool isVTAP;
  };
  SYSTEM_PR_POWER_PHX *pDutPowerPr = 0;

  // System Inventory
  class SYSTEM_PR_HEAD_POWER_PHX : public UTL_PROPERTY_BOOL_S
  {
  public:
    SYSTEM_PR_HEAD_POWER_PHX() :
      UTL_PROPERTY_BOOL_S(SYSTEM_PR_HEAD_POWER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), false) {}
    ~SYSTEM_PR_HEAD_POWER_PHX() {}

    void Read(BoolS &value);
  };
  class SYSTEM_PR_HEAD_POWER_VTAP : public UTL_PROPERTY_BOOL_S
  {
  public:
    SYSTEM_PR_HEAD_POWER_VTAP() :
      UTL_PROPERTY_BOOL_S(SYSTEM_PR_HEAD_POWER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), false) {}
    ~SYSTEM_PR_HEAD_POWER_VTAP() {}

    void Read(BoolS &value);
  };

  class SYSTEM_PR_DB_PRESENT_PHX : public UTL_PROPERTY_BOOL_S
  {
  public:
    SYSTEM_PR_DB_PRESENT_PHX() :
      UTL_PROPERTY_BOOL_S(SYSTEM_PR_DB_PRESENT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), false) {}
    ~SYSTEM_PR_DB_PRESENT_PHX() {}

    void Read(BoolS &value);
  };
  class SYSTEM_PR_DB_POWER_PHX : public UTL_PROPERTY_BOOL_S
  {
  public:
    SYSTEM_PR_DB_POWER_PHX() :
      UTL_PROPERTY_BOOL_S(SYSTEM_PR_DB_POWER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), false) {}
    ~SYSTEM_PR_DB_POWER_PHX() {}

    void Read(BoolS &value);
  };
  class SYSTEM_PR_DB_IDPROM_PHX : public UTL_PROPERTY_ENUM_S<DUT_BOARD_IDPROM>
  {
  public:
    SYSTEM_PR_DB_IDPROM_PHX() :
      UTL_PROPERTY_ENUM_S<DUT_BOARD_IDPROM>(SYSTEM_PR_DB_IDPROM, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), DUT_BOARD_MAIN) {
      AddConstraint(DUT_BOARD_MAIN);
      AddConstraint(DUT_BOARD_AUX1);
      AddConstraint(DUT_BOARD_AUX2);
      AddConstraint(DUT_BOARD_AUX3);
      AddConstraint(DUT_BOARD_AUX4);
      AddConstraint(DUT_BOARD_AUX5);
      AddConstraint(DUT_BOARD_AUX6);
      AddConstraint(DUT_BOARD_AUX7);
    }
    ~SYSTEM_PR_DB_IDPROM_PHX() {}

    void Write(DUTBoardIDPromS const &IDProm);

  private:
    std::string idPromToString(DUTBoardIDPromS const &IDProm);
    unsigned int extractPrefix    (std::string const &str);
    unsigned int extractPartNumber(std::string const &str);
    unsigned int convertVariation (std::string const &str);
  };

  class SYSTEM_PR_DB_EEPROM_SETUP_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
	  SYSTEM_PR_DB_EEPROM_SETUP_PHX () :
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DB_EEPROM_SETUP,
    		  	  	     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WRITE_ONLY)) {}

    void Write(const UTL_GENERIC_STRUCT& value);
  };

  class SYSTEM_PR_DB_READ_EEPROM_PHX : public UTL_PROPERTY_UNSIGNED_S1D
  {
   public:
   	SYSTEM_PR_DB_READ_EEPROM_PHX()
       : UTL_PROPERTY_UNSIGNED_S1D(UTL::SYSTEM_PR_DB_READ_EEPROM,
    		   	   	   	   	      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_READ_ONLY)) {}

   	void Read(UnsignedS1D& data);
  };

  class SYSTEM_PR_DB_PREFIX_PHX : public UTL_PROPERTY_UNSIGNED_S
  {
  public:
    SYSTEM_PR_DB_PREFIX_PHX() :
      UTL_PROPERTY_UNSIGNED_S(SYSTEM_PR_DB_PREFIX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), 0) {}
    ~SYSTEM_PR_DB_PREFIX_PHX() {}
  };

  class SYSTEM_PR_DB_PART_NUMBER_PHX : public UTL_PROPERTY_UNSIGNED_S
  {
  public:
    SYSTEM_PR_DB_PART_NUMBER_PHX() :
      UTL_PROPERTY_UNSIGNED_S(SYSTEM_PR_DB_PART_NUMBER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), 0) {}
    ~SYSTEM_PR_DB_PART_NUMBER_PHX() {}
  };

  class SYSTEM_PR_DB_VARIATION_PHX : public UTL_PROPERTY_UNSIGNED_S
  {
  public:
    SYSTEM_PR_DB_VARIATION_PHX() :
      UTL_PROPERTY_UNSIGNED_S(SYSTEM_PR_DB_VARIATION, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), 0) {}
    ~SYSTEM_PR_DB_VARIATION_PHX() {}
  };

  class SYSTEM_PR_DB_REVISION_PHX : public UTL_PROPERTY_STRING_S
  {
  public:
    SYSTEM_PR_DB_REVISION_PHX() :
      UTL_PROPERTY_STRING_S(SYSTEM_PR_DB_REVISION, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), "N/A") {}
    ~SYSTEM_PR_DB_REVISION_PHX() {}
  };

  class SYSTEM_PR_DB_SERIAL_NUMBER_PHX : public UTL_PROPERTY_STRING_S
  {
  public:
    SYSTEM_PR_DB_SERIAL_NUMBER_PHX() :
      UTL_PROPERTY_STRING_S(SYSTEM_PR_DB_SERIAL_NUMBER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ),"N/A") {}
    ~SYSTEM_PR_DB_SERIAL_NUMBER_PHX() {}
  };

  class SYSTEM_PR_DB_DATE_PHX : public UTL_PROPERTY_STRING_S
  {
  public:
    SYSTEM_PR_DB_DATE_PHX() :
      UTL_PROPERTY_STRING_S(SYSTEM_PR_DB_DATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ),"N/A") {}
    ~SYSTEM_PR_DB_DATE_PHX() {}
  };

  class SYSTEM_PR_HEAD_TYPE_PHX : public UTL_PROPERTY_STRING_S
  {
  public:
    SYSTEM_PR_HEAD_TYPE_PHX() :
      UTL_PROPERTY_STRING_S(SYSTEM_PR_HEAD_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), "N/A"),
      isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP")
   
{}
    ~SYSTEM_PR_HEAD_TYPE_PHX() {}

    void Read(StringS &Value);
  private:
    bool isVTAP;
  };

  // System Sync References
  class SYSTEM_PHX_PR_TRIGGER_STATUS_CPU: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
  {
  public:
	  SYSTEM_PHX_PR_TRIGGER_STATUS_CPU( int maxResources ):
          UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
          		SYSTEM_PR_TRIGGER_STATUS_CPU,
              UTL_PROPERTY_CACHE_ONLY, maxResources, CONNECT_OFF)
      {
          AddConstraint (CONNECT_ON);
          AddConstraint (CONNECT_OFF);
      }
	    void Read (const utl_IPinML& pins,   ConnectStateM1D& invalue);
  };


  class SYSTEM_PHX_PR_TRIGGER_SYNCREF_CPU: public UTL_PROPERTY_STRING_PM1D
  {
  public:
  	SYSTEM_PHX_PR_TRIGGER_SYNCREF_CPU( int maxResources ):
          UTL_PROPERTY_STRING_PM1D (SYSTEM_PR_TRIGGER_SYNCREF_CPU,
           	UTL_PROPERTY_CACHE_ONLY, maxResources, "") {}

    void Read (const utl_IPinML& pins,   StringM1D& invalue);
  };

  class SYSTEM_PHX_PR_TRIGGER_STATUS_SEQUENCE: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
  {
  public:
  	SYSTEM_PHX_PR_TRIGGER_STATUS_SEQUENCE( int maxResources ):
          UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (
          		SYSTEM_PR_TRIGGER_STATUS_SEQUENCE,
              UTL_PROPERTY_CACHE_ONLY, maxResources, CONNECT_OFF)
      {
          AddConstraint (CONNECT_ON);
          AddConstraint (CONNECT_OFF);
      }
  };


  class SYSTEM_PHX_PR_TRIGGER_SYNCREF_SEQUENCE: public UTL_PROPERTY_STRING_PM1D
  {
  public:
  	SYSTEM_PHX_PR_TRIGGER_SYNCREF_SEQUENCE( int maxResources ):
          UTL_PROPERTY_STRING_PM1D (SYSTEM_PR_TRIGGER_SYNCREF_SEQUENCE,
           	UTL_PROPERTY_CACHE_ONLY, maxResources, "") {}

  };

  SYSTEM_PHX_PR_TRIGGER_STATUS_CPU  *SysPRTrigOutStatusCpu;
  SYSTEM_PHX_PR_TRIGGER_SYNCREF_CPU *SysPRTrigOutSyncRefCpu;
  SYSTEM_PHX_PR_TRIGGER_STATUS_CPU  *SysPRTrigInStatus;
  SYSTEM_PHX_PR_TRIGGER_SYNCREF_CPU *SysPRTrigInSyncRef;
  SYSTEM_PHX_PR_TRIGGER_STATUS_SEQUENCE *SysPRTrigOutStatusSequence;
  SYSTEM_PHX_PR_TRIGGER_SYNCREF_SEQUENCE *SysPRTrigOutSyncRefSequence;
  UTL_PROPERTY_STRING_PM1D *prTrigInSyncRefLastConnected(0);

  void SYSTEM_PHX_PR_TRIGGER_STATUS_CPU::Read (const utl_IPinML& pins,   ConnectStateM1D& invalue)
  {
      utl_IPinMLIter   pIter;
  	utl_IRWEnumM1DIter   invalueItr(invalue, pIter);
  	for (pIter = pins.Begin(); !pIter.End(); pIter++) {
  		int instance = (*pIter).GetInstance();
        utl_PinSRec const &pinSrec(*pIter);
  		if ( pinSrec.GetHardwareType() == SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() )
  			*invalueItr = SysPRTrigInStatus->GetCache(instance);
  		else
  			*invalueItr = SysPRTrigOutStatusCpu->GetCache(instance);
  	}
  }

  void SYSTEM_PHX_PR_TRIGGER_SYNCREF_CPU::Read (const utl_IPinML& pins,   StringM1D& invalue)
  {
      utl_IPinMLIter   pIter;
  	utl_IRWStringM1DIter   invalueItr(invalue, pIter);
  	for (pIter = pins.Begin(); !pIter.End(); pIter++) {
  		int instance = (*pIter).GetInstance();
        utl_PinSRec const &pinSrec(*pIter);
  		if ( pinSrec.GetHardwareType() == SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() )
  			*invalueItr = SysPRTrigInSyncRef->GetCache(instance);
  		else
  			*invalueItr = SysPRTrigOutSyncRefCpu->GetCache(instance);
  	}
  }

  // SYS.ConnectSyncRef(), SYS.DisconnectSyncRef()
  class SYSTEM_PHX_PR_SYNC_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    SYSTEM_PHX_PR_SYNC_SETUP() :
      UTL_PROPERTY_STRUCT_PINML(SYSTEM_PR_SYNC_SETUP, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
    typedef std::map<int, int> SyncLineByRsrc;
    SyncLineByRsrc syncLineByRsrc;
  };
  // SYS.GenerateTrigger()
  class SYSTEM_PHX_PR_SYNC_TRIGGER : public UTL_PROPERTY_INT_PINML
  {
  public:
    SYSTEM_PHX_PR_SYNC_TRIGGER() :
      UTL_PROPERTY_INT_PINML(SYSTEM_PR_SYNC_TRIGGER, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate(utl_IPinML const &pins, int const &value) const;
    bool Validate(int hwType, int pinIdx, int const &value) const;
    void Write(utl_IPinML const &pins, int const &value);
  };
  // SYS.ClearTrigger()
  class SYSTEM_PHX_PR_SYNC_CLEAR_TRIGGER : public UTL_PROPERTY_INT_PINML
  {
  public:
    SYSTEM_PHX_PR_SYNC_CLEAR_TRIGGER() :
      UTL_PROPERTY_INT_PINML(SYSTEM_PR_SYNC_CLEAR_TRIGGER, UTL_PROPERTY_WRITE_ONLY) {}

    bool Validate(utl_IPinML const &pins, int const &value) const;
    bool Validate(int hwType, int pinIdx, int const &value) const;
    void Write(utl_IPinML const &pins, int const &value);
  };
  // SYS.ReadTriggerState()
  class SYSTEM_PHX_PR_SYNC_READ_TRIGGER : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    SYSTEM_PHX_PR_SYNC_READ_TRIGGER() :
      UTL_PROPERTY_BOOL_PM1D(SYSTEM_PR_SYNC_READ_TRIGGER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE ), 1, false) {}

    // no Validate for read only (never called)
    void Read(utl_IPinML const &pins, BoolM1D &value);
  };

  // System CalBus and Analog Bus
  class SYSTEM_PR_CONNECT_PIN_SETUP_PHX: public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_CONNECT_PIN_SETUP_PHX(UTL_PROPERTY_MANAGER *const digitalPropMgr, UTL_PROPERTY_MANAGER *const dspPropMgr, UTL_PROPERTY_MANAGER *const viPropMgr, UTL_PROPERTY_MANAGER *const tailorPropMgr) :
      UTL_PROPERTY_STRUCT(SYSTEM_PR_CONNECT_PIN_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE )),
      digitalPropMgr(digitalPropMgr), dspPropMgr(dspPropMgr), viPropMgr(viPropMgr), tailorPropMgr(tailorPropMgr), isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {}
    ~SYSTEM_PR_CONNECT_PIN_SETUP_PHX() {}

    bool Validate(UTL_GENERIC_STRUCT const &Value) const;
    void Write(UTL_GENERIC_STRUCT const &Value);

  private:
    UTL_PROPERTY_MANAGER *const digitalPropMgr;
    UTL_PROPERTY_MANAGER *const dspPropMgr;
    UTL_PROPERTY_MANAGER *const viPropMgr;
    UTL_PROPERTY_MANAGER *const tailorPropMgr;
    bool isVTAP;

    void sysDisconnect(SYSTEM_CONNECT_PIN_SETUP_STRUCT const &connectStruct);
    void SysDisconnectAll(const SYSTEM_CONNECT_PIN_SETUP_STRUCT &connectStruct);
    void Disconnect(const UTL_SYS_CONNECTION& conn, int conn_index);
    int disconnectSysBus(int thctlSlot, unsigned cp);
    int connectSysBus(int thctlSlot, unsigned cp);
    void getBestConnection(SITE s1, SITE s2, int p1, int p2,
                           UTL_ABUS_CONNECT_QUERY_STRUCT &connect_1,
                           UTL_ABUS_CONNECT_QUERY_STRUCT &connect_2,
                           unsigned usage1, unsigned usage2, unsigned usage_sys,
                           int &cindex1, int &cindex2, int &cmismatch);
    int modeToPropMgr(SYSConnectModeS mode, UTL_PROPERTY_MANAGER *&propMgr, int &connProp, int &queryProp);
    const PinML& getRefPins1(SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val);
    const PinML& getRefPins2(SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val);
    void print(UTL_ABUS_CONNECT_QUERY_STRUCT &qs, char const *note);
    void printBusUsage(char const *note) { std::cout << note << std::endl; }
  };
  class SYSTEM_PR_ABUS_CONNECT_QUERY_PHX: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    SYSTEM_PR_ABUS_CONNECT_QUERY_PHX () :
      UTL_PROPERTY_STRUCT_PINML(SYSTEM_PR_ABUS_CONNECT_QUERY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)) {}
    ~SYSTEM_PR_ABUS_CONNECT_QUERY_PHX () {}

    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
  };
  class SYSTEM_PR_ABUS_CONNECT_SETUP_PHX: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    SYSTEM_PR_ABUS_CONNECT_SETUP_PHX (UTL_PROPERTY_MANAGER *const dmmPropMgr) :
      UTL_PROPERTY_STRUCT_PINML(SYSTEM_PR_ABUS_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE|UTL_PROPERTY_WITHOUT_GLOBAL_SS )), dmmPropMgr(dmmPropMgr), isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {}
    ~SYSTEM_PR_ABUS_CONNECT_SETUP_PHX () {}

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
    UTL_PROPERTY_MANAGER *const dmmPropMgr;
    bool isVTAP;

    Core::RegisterBus &getRegBus(int slot, unsigned int segment);
    bool check_thctl_busy(int slot); //status poller for THC::TH_CSR_BSY3
    bool check_sdu_busy(int slot); //status poller for SDU::STATUS_CAL_BUSY
		PinML filterDmmPins(utl_IPinML ipins);
  };
  class SYSTEM_PR_DMM_CONNECT_STATE_PHX: public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
  {
  public:
    SYSTEM_PR_DMM_CONNECT_STATE_PHX(CONNECT_STATE state = CONNECT_OFF) :
      UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(SYSTEM_PR_DMM_CONNECT_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_CACHE_ONLY), 1, state) {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
    ~SYSTEM_PR_DMM_CONNECT_STATE_PHX() {}
  };
  SYSTEM_PR_DMM_CONNECT_STATE_PHX *SysDmmConnectState = NULL;

  //System DUT Board
  SYSTEM_DUT_BOARD_DATA_STRUCT *dutBoardReadSetup = NULL;

  // System DUT Bus
  SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT *noPinBusReadSetup = NULL;
  SYSTEM_BUS_IO_SETUP_STRUCT *busReadSetup = NULL;

  class SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_PHX : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_PHX(int maxBusInstance) :
      UTL_PROPERTY_STRUCT(SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP, UTL_PROPERTY_WRITE_ONLY),
      MAX_BUSINSTANCE(maxBusInstance)
    {}

    ~SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_PHX() {}
    bool Validate( const UTL_GENERIC_STRUCT &Value) const;
    void Write( const UTL_GENERIC_STRUCT &Value);

  private:
    int const MAX_BUSINSTANCE;
  };

  class SYSTEM_PR_CONFIG_BUS_SETUP_PHX : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    SYSTEM_PR_CONFIG_BUS_SETUP_PHX() : UTL_PROPERTY_STRUCT_PINML(SYSTEM_PR_CONFIG_BUS_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {}
    ~SYSTEM_PR_CONFIG_BUS_SETUP_PHX() {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  class SYSTEM_PR_BUS_IO_SETUP_PHX : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    SYSTEM_PR_BUS_IO_SETUP_PHX() : UTL_PROPERTY_STRUCT_PINML(SYSTEM_PR_BUS_IO_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {}
    ~SYSTEM_PR_BUS_IO_SETUP_PHX() {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  class SYSTEM_PR_BUS_READ_DATA_PHX : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    SYSTEM_PR_BUS_READ_DATA_PHX() : UTL_PROPERTY_UNSIGNED_PM1D(SYSTEM_PR_BUS_READ_DATA, UTL_PROPERTY_READ_ONLY, 10, 0)
    {}
    ~SYSTEM_PR_BUS_READ_DATA_PHX() {}

    void GetConstraints(unsigned int &mini, unsigned int &maxi) const {
      mini = 0;
      maxi = 0xFF;
    }
    void Read(utl_IPinML const &pins, UnsignedM1D &result);
  };

  class SYSTEM_PHX_PR_BUS_NO_PIN_IO_SETUP : public UTL_PROPERTY_STRUCT
  {
  public:
    SYSTEM_PHX_PR_BUS_NO_PIN_IO_SETUP(int maxBusInstance) :
      UTL_PROPERTY_STRUCT(SYSTEM_PR_BUS_NO_PIN_IO_SETUP, UTL_PROPERTY_WRITE_ONLY),
      MAX_BUSINSTANCE(maxBusInstance)
    {}

    bool Validate(const UTL_GENERIC_STRUCT& value) const;
    void Write(const UTL_GENERIC_STRUCT& value);

  private:
    int const MAX_BUSINSTANCE;
  };

  class SYSTEM_PHX_PR_BUS_NO_PIN_READ_DATA : public UTL_PROPERTY_UNSIGNED_S1D
  {
  public:
    SYSTEM_PHX_PR_BUS_NO_PIN_READ_DATA()
      : UTL_PROPERTY_UNSIGNED_S1D(SYSTEM_PR_BUS_NO_PIN_READ_DATA,
                                UTL_PROPERTY_READ_ONLY) {}
    void Read (UnsignedS1D& data);
  };

  //XSystemWrapper class is created to assist in the timely removal of the shared memory segments (that are created inside SystemStartup() function)
  class XSystemWrapper
  {
  public:
    XSystemWrapper() : isSystemStarted(false) {}
    ~XSystemWrapper() {
      if (isSystemStarted) {
        ::SystemShutdown();
        isSystemStarted = false;
      }
    }

    void startup();

  private:
    bool isSystemStarted;
  };
  XSystemWrapper xSystem;

  // Waits user answer (usually one letter) from input stream of DataViewer
  // Stack of calls of this function is:
  //    /vobs/testscape/Source/Core/SolarisPort/SystemInit.cpp -    cx_read_from_tester
  //    /vobs/testscape/Source/Core/DataCore/DeviceTestObject.cpp - StiDeviceTestObject::PromptBox
  //    /vobs/testscape/Source/IDrivers/TesterApi.cpp -             StiTesterApi::PromptBox
  //
  // pointer to this function is intiated in InitializeXSystemEnvironment() (see below)
  // by using call to SetExtmReadFromTester(read_from_tester_uop)
  // See /vobs/testscape/Source/Core/SolarisPort/SystemInit.cpp for SetExtmReadFromTester
  void read_from_tester(char *buff) {
    StringS strS;
    std::cout << buff;
    IO.Scan(IO.Stdin, "%s", strS);
    char const *str(strS);
    if (strS.Length() > 255) // parameter buff has length 256
      strncpy(buff, str, 255);
    else
      strcpy(buff, str);
  }

void UTL_XInit()
{
  //TODO need to be thread safe
  static bool isDone(false);
  if (isDone)
    return;

  // if here we are on a PHX (no need to check for it)
  Core::TesterBusIf testerBusIf;
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  Cosmos::BitMask const &xslots(itable.getLabeledSlots("Xseries"));
  Cosmos::BitMask const &rfeSlots(itable.getLabeledSlots("RFSupp"));
  if (xslots.empty() && rfeSlots.empty())
    return; // no adapted Xseries boards, nothing to init

  std::string const &testerType(testerBusIf.getSystemTypeName());
  CX_TH_TYPE = ((!testerType.compare("RX")) ? 1 :
                (!testerType.compare("EX")) ? 2 :
                (!testerType.compare("DX")) ? 3 :
                (!testerType.compare("MX")) ? 4 :
                (!testerType.compare("MX20C")) ? 5 :
                (!testerType.compare("LX")) ? 6 :
                                              0); // default is CX

  // Init Xseries system Environment
  char dir[4096];

  if (!LtxSoftwareUnitTest) {
    char *tester_name     = getenv("LTX_TESTER"); // ptomashe_cx_sim
    char *calibration_dir = getenv("CALFILES"); // /opt/ltx/releases/pt_124941/i686_linux_2.6.9/testers/ptomashe_qfvi_mx_fx_sim/calfiles
    char *ltx_path        = getenv("LTXHOME");
    char *ltx_extmlib     = getenv("LTX_EXTMLIB");// if LTX_EXTMLIB exists - use it to load pattertn files

    if (!ltx_extmlib)
      snprintf(dir, 4096, "%s/extm/cx/bin/patterns/", ltx_path);
    else
      snprintf(dir, 4096, "%s/cx/bin/patterns/", ltx_extmlib);
    EnvisionSetPatternDir(dir);

    if (!ltx_extmlib)
      snprintf(dir, 4096, "%s/extm/cx/cx_data/", ltx_path);
    else
      snprintf(dir, 4096, "%s/cx/cx_data/", ltx_extmlib);
    EnvisionSetVarDir(dir);

    snprintf(dir, 4096, "%s/cx_data/", calibration_dir);
    EnvisionSetCalibrationDir(dir);

    snprintf(dir, 4096, "%s/cx_var/", calibration_dir);
    EnvisionSetLocalVarDir(dir);

    snprintf(dir, 4096, "%s/", calibration_dir);
    EnvisionSetInventoryDir(dir);

    snprintf(dir, 4096, "%s/dlog/", GetTesterDir(tester_name)); // defined in tester.hxx
    EnvisionSetDlogDir(dir);

    if (!ltx_extmlib)
      snprintf(dir, 4096, "%s/extm", ltx_path);
    else
      strncpy(dir, ltx_extmlib, 4096);
    EnvisionSetLtxDir(dir);

    // For simulator we need to read user_config to get a testhead type
    sprintf(dir, "%s/pwrup/user_config", GetTesterDir(tester_name)); // defined in tester.hxx

    // For correct working of diags "PromtBox" function,
    // is needed to initiate the pointer to function in the file
    // /vobs/testscape/Source/Core/SolarisPort/SystemInit.cpp
    SetExtmReadFromTester(read_from_tester);
  }
  else {
    // Use current directory for everything
    strcpy(dir, ".");
    EnvisionSetCalibrationDir(dir);
    EnvisionSetLocalVarDir(dir);
    EnvisionSetInventoryDir(dir);
    EnvisionSetDlogDir(dir);

    char *ltx_path = getenv("CUSTOMER_DIR");
    if (ltx_path) {
      snprintf(dir, 4096, "%s/extm", ltx_path);
      EnvisionSetLtxDir(dir);

      snprintf(dir, 4096, "%s/extm/cx/bin/patterns/", ltx_path);
      EnvisionSetPatternDir(dir);

      snprintf(dir, 4096, "%s/extm/cx/cx_data/", ltx_path);
      EnvisionSetVarDir(dir);
    }
    else {
      EnvisionSetLtxDir(dir);
      EnvisionSetPatternDir(dir);
      EnvisionSetVarDir(dir);
    }
  }
  isDone = true;
}

  // Classes used to create the SYSTEM GDT panels and enumerations.
  class SYSTEM_PHX_IO_GDT_Instrument : public SYSTEM_DUTBUS_IO_GDT_Instrument
  {
  public:
    SYSTEM_PHX_IO_GDT_Instrument(int hwtype, char const *const hwtypeName) :
      SYSTEM_DUTBUS_IO_GDT_Instrument(hwtype), hwtypeName(hwtypeName) {}
    ~SYSTEM_PHX_IO_GDT_Instrument() {}

    void InitializeSpecific();

  private:
    char const *const hwtypeName;
  };

  class SYSTEM_PHX_I2C_GDT_Instrument : public SYSTEM_I2C_GDT_Instrument
  {
  public:
    SYSTEM_PHX_I2C_GDT_Instrument(int hwtype, char const *const hwtypeName) :
      SYSTEM_I2C_GDT_Instrument(hwtype), hwtypeName(hwtypeName) {}
    ~SYSTEM_PHX_I2C_GDT_Instrument() {}

    void InitializeSpecific();

  private:
    char const *const hwtypeName;
  };

  class SYSTEM_PHX_SPI_GDT_Instrument : public SYSTEM_SPI_GDT_Instrument
  {
  public:
    SYSTEM_PHX_SPI_GDT_Instrument(int hwtype, char const *const hwtypeName) :
      SYSTEM_SPI_GDT_Instrument(hwtype), hwtypeName(hwtypeName) {}
    ~SYSTEM_PHX_SPI_GDT_Instrument() {}

    void InitializeSpecific();

  private:
    char const *const hwtypeName;
  };

  class SYSTEM_PHX_PWR_GDT_Instrument : public SYSTEM_GDT_Instrument
  {
  public:
    SYSTEM_PHX_PWR_GDT_Instrument(int hwtype, char const *const hwtypeName) :
      SYSTEM_GDT_Instrument(hwtype), hwtypeName(hwtypeName) {}
    ~SYSTEM_PHX_PWR_GDT_Instrument() {}

    void InitializeSpecific();

  private:
    char const *const hwtypeName;
  };


  int SlotToCage(int slot)
  {
    int cage;
    Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(slot, cage);
    return cage;
  }

  UTL_SYS_BUS SlotToBus(int slot)
  {
    int cage = SlotToCage(slot);
    // Set up the cage enumerations
    if      (cage == 0) return UTL_SYS_BUS_CAGE0_ABUS;
    else if (cage == 1) return UTL_SYS_BUS_CAGE1_ABUS;
    else if (cage == 2) return UTL_SYS_BUS_CAGE2_ABUS;
    else                return UTL_SYS_BUS_CAGE3_ABUS;
  }

  int getThctlSlotFromSlot(int slot)
  {
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int cage;
    translator.systemSlot2physicalCageSlot(slot, cage);
    return translator.physicalCageSlot2systemSlot(cage, 30);
  }

  // This function takes the PHX slot as a param not the UTL slot#
  void sysWriteReg(XDB::REG_ADDR_TYPE regAddr, unsigned int slot, unsigned int segment, unsigned int data)
  {
	  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
	  if (instr) {
		  Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
		  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		  Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
		  reg.setRegisterBus( regBus );
		  reg.write(regAddr, data);
	  }
	  else {
		  std::stringstream detail;
		  detail<<"Slot="<<slot;
		  COSMOS_THROW(Cosmos::RuntimeError,
					   "system_phx::sysWriteReg instrument does not exist.", detail.str());
	  }
  }

  void SysWrite(Core::HWContext &hwc, int regAddr, unsigned int value)
  {
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(regAddr, value);
    }
  }

  unsigned int sysReadReg(XDB::REG_ADDR_TYPE regAddr, unsigned int slot, unsigned int segment)
  {
	  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
	  if (instr) {
		  Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
		  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		  Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
		  reg.setRegisterBus( regBus );
		  return reg.read(regAddr);
	  }
	  else {
		  std::stringstream detail;
		  detail<<"Slot="<<slot;
		  COSMOS_THROW(Cosmos::RuntimeError,
					   "system_phx::sysReadReg instrument does not exist.", detail.str());
		  return 0;
	  }
  }

  unsigned int SysRead(Core::HWContext &hwc, int regAddr)
  {
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());
    return reg.read(regAddr);
  }

  // helper to minimize slow instantiation of CapArea ita
  Cosmos::CapArea::Pointer &getItaConnectSyncCapArea() {
    static Cosmos::CapArea::Pointer ita;
    if (!ita.valid()) {
      ita = Cosmos::CapArea::rootArea(""); // rootArea "" forces cap connection to current process if any
      ita->setAreaName("Ita.Connect.Sync");
    }
    return ita;
  }
}

extern bool isDMDRsrcMgrInitialized; // from modelsProperties.cpp

int SYSTEM_PHX_DRIVER::hwTypeP5V  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeN5V  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeR5V  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeP12V = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeP15V = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeN15V = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeP48V = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeIO   = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeI2C  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeSPI  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeCAL  = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeDMM34401A = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeDMM34461A = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeDMM3458A = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeSYSTRIGIn = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeSYSTRIGOut = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeSYSPXISYNC = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeABUS = UTL_INVALID_HARDWARE_TYPE;
int SYSTEM_PHX_DRIVER::hwTypeSYNC = UTL_INVALID_HARDWARE_TYPE;

// constructor creates single object
// driver name is the unique driver directory name
SYSTEM_PHX_DRIVER::SYSTEM_PHX_DRIVER() :
  UTL_DRIVER(SYSTEM_PHX_NAME, SYSTEM_NAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwTypeP5V 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUP5V);
  hwTypeN5V 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUN5V);
  hwTypeR5V 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUR5V);
  hwTypeP12V 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUP12V);
  hwTypeP15V 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUP15V);
  hwTypeN15V 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUN15V);
  hwTypeP48V 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUP48V);
  hwTypeIO   		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUIO);
  hwTypeSPI 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUSPI);
  hwTypeI2C 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUI2C);
  hwTypeCAL 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUCAL);
  hwTypeDMM34401A 	= RegisterHardwareType		 (UTL_DMM_HWTYPE_DMM34401A);
  hwTypeDMM3458A        = RegisterHardwareType           (UTL_DMM_HWTYPE_DMM3458A);
  hwTypeSYSTRIGIn 	= RegisterHardwareType		 (UTL_PHX_HWTYPE_SYSTRIGIN);
  hwTypeSYSTRIGOut 	= RegisterHardwareType		 (UTL_PHX_HWTYPE_SYSTRIGOUT);
  hwTypeSYSPXISYNC 	= RegisterHardwareType		 (UTL_PHX_HWTYPE_SYSPXISYNC);
  hwTypeABUS 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUABUS);
  hwTypeSYNC 		= RegisterHardwareType		 (UTL_PHX_HWTYPE_SDUSYNC);
  hwTypeDMM34461A = RegisterHardwareType(UTL_DMM_HWTYPE_DMM34461A);
  hwTypePinless = RegisterPinlessHardwareType(UTL_PHX_HWTYPE_SYSTEM);
}

void SYSTEM_PHX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // no tester type found (when no user_config) or not PHX tester

  if (Core::TesterBusIf().getSystemTypeName() == "DMDxES") {
      // DMDxES.  Check for slot licenses for registered boards.
      Cosmos::BitMask testerSlots = Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
      Cosmos::BitMask chkSlots("0-29,32-61");
      enum { DMDxES_PwrLimit=10 };
      testerSlots &= chkSlots; // Mask to the slots of interest.
      int numSlots = testerSlots.numBits();
      int hdlrSlot(-1);
      if (numSlots < DMDxES_PwrLimit) { // Less than pwrLimit, discount the first Loadboard handler instrument.
          Core::Resource lbRrc("LoadBoardHandler");
          if (!lbRrc.empty()) {
              CommonSys::LoadBoard &lBrd(static_cast<CommonSys::LoadBoard&>(lbRrc.getFirstResourceItem().getInstrument()));
              hdlrSlot = lBrd.getHwInterface().getProvider().getSlotId();
          }
      }
      if (hdlrSlot >= 0) {
          testerSlots -= hdlrSlot;
          numSlots = testerSlots.numBits();
      }
      bool licOk(UTLRuntimeSupport::TestAndCheckoutLicense("DMDx-Slot", numSlots));
      if (!licOk || (numSlots > DMDxES_PwrLimit)) {
          startupAborted = true;
          std::stringstream detail; 
          if (!licOk) {
              detail<<"DMDxES number of licensed slots exceeded: "<<numSlots<<" detected";
              if (hdlrSlot >= 0)
                  detail<<", not including loadboard support slot "<<hdlrSlot; // May not be SDU so don't use that name.
          }
          if (numSlots > DMDxES_PwrLimit) {
              if (!licOk) detail<<". ";
              detail<<"DMDxES system power limit exceeded: "<<DMDxES_PwrLimit<<" slots max can be supported";
          }
          detail<<". Unison startup aborted!!";
          UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, detail.str().c_str(),
                          NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
  }
  
  bool isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP");
  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());

    // system drivers are initialized first or else this does not work here
  GetResourceManager()->SetSlotsPerCage(translator.getMaxLogicalSlotsPerCage());
    GetResourceManager()->SetCagesPerTester(2);

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptors:
    int const MAX_PHYSICAL_SLOTS_PER_BUCKET(translator.getMaxPhysicalSlotsPerCage());
    struct SystemRsrcs {
      int hwType; // resource hwType
      std::string name;         // resource type name
      int maxRsrcsPerBucket; // total number of resources per bucket
      int maxChansPerBoard; // channels per board
      std::string prefix;       // prefix to use with resource
      evC_PinResourceType type; // legacy resource type
    };
    //    Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
    UTL_RESOURCE_BOARD_INFO boardInfo;
    Core::Resource allRsrcs("AllSystemResources");
    for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
      //      Core::HWContext::ResourcePusher push(hwc, *rItr);
      Core::Instrument &instr(rItr.getInstrument());
      if (instr.getName().compare(4,3,"SDU") == 0 ||
	  instr.getName().compare(4,4,"SDU2") == 0) { // DxV may not have an SDU, don't create SDU only resources if no SDU present.
	int const MAX_SDUSYSTEMRSRCS(6); // SDU specific resources
	SystemRsrcs const rsrcs[MAX_SDUSYSTEMRSRCS] = {
      {hwTypeN5V,  "SDUN5V",  MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_CHANNELS_PER_BOARD_SDUN5V,  MAX_CHANNELS_PER_BOARD_SDUN5V,  "N5V", 		EVc_AnalogPin},
      {hwTypeR5V,  "SDUR5V",  MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_CHANNELS_PER_BOARD_SDUR5V,  MAX_CHANNELS_PER_BOARD_SDUR5V,  "R5V",		EVc_AnalogPin},
      {hwTypeP12V, "SDUP12V", MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_CHANNELS_PER_BOARD_SDUP12V, MAX_CHANNELS_PER_BOARD_SDUP12V, "P12V",		EVc_AnalogPin},
      {hwTypeP48V, "SDUP48V", MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_CHANNELS_PER_BOARD_SDUP48V, MAX_CHANNELS_PER_BOARD_SDUP48V, "P48V", 	EVc_AnalogPin},
      {hwTypeABUS, "SDUABUS", MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_CHANNELS_PER_BOARD_SDUABUS, MAX_CHANNELS_PER_BOARD_SDUABUS, "ABUS", 	EVc_AnalogPin},
      {hwTypeIO,   "SDUIO",   MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_CHANNELS_PER_BOARD_SDUIO, 	MAX_CHANNELS_PER_BOARD_SDUIO, 	"IO", 		EVc_AnalogPin},
      //{hwTypeSTP,"SDUSTP",  MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_CHANNELS_PER_BOARD_SDUSTP,  MAX_CHANNELS_PER_BOARD_SDUSTP,  "STP", 		EVc_AnalogPin},
    };

	for (int idx(0); idx < MAX_SDUSYSTEMRSRCS; ++idx) {
      SystemRsrcs const &cfg(rsrcs[idx]);
      UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(cfg.name, cfg.maxChansPerBoard, 1, 1, cfg.type, UTL::PINTYPE_RESOURCE_PIN);
      rsrc->SetPrefix(cfg.prefix);
      boardInfo.HardwareType = cfg.hwType;
      boardInfo.BoardName    = BOARD_NAME_SDU;
      boardInfo.PartNumber   = "974-1300";
      boardInfo.Revision     = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
      rsrc->AddHardwareType(cfg.hwType, boardInfo);

      boardInfo.PartNumber   = "979-1300";
      rsrc->AddHardwareType(cfg.hwType, boardInfo);

      RegisterResource(rsrc);
    }
	break; // Only need to do it once.
      }
    }
    int const MAX_COMMONSYSTEMRSRCS(7); // Resources that are common between SDU and DxV (SDU3)
    SystemRsrcs const COMMONrsrcs[MAX_COMMONSYSTEMRSRCS] = {
      {hwTypeP5V,  "SDUP5V",  MAX_CHANNELS_PER_BOARD_SDUP5V,  MAX_CHANNELS_PER_BOARD_SDUP5V,  "P5V",		EVc_AnalogPin},
      {hwTypeP15V, "SDUP15V", MAX_CHANNELS_PER_BOARD_SDUP15V, MAX_CHANNELS_PER_BOARD_SDUP15V, "P15V",		EVc_AnalogPin},
      {hwTypeN15V, "SDUN15V", MAX_CHANNELS_PER_BOARD_SDUN15V, MAX_CHANNELS_PER_BOARD_SDUN15V, "N15V", 	EVc_AnalogPin},
      {hwTypeI2C,  "SDUI2C",  MAX_CHANNELS_PER_BOARD_SDUI2C,  MAX_CHANNELS_PER_BOARD_SDUI2C,  "I2C", 		EVc_AnalogPin},
      {hwTypeSPI,  "SDUSPI",  MAX_CHANNELS_PER_BOARD_SDUSPI,  MAX_CHANNELS_PER_BOARD_SDUSPI,  "SPI", 		EVc_AnalogPin},
      {hwTypeCAL,  "SDUCAL",  MAX_CHANNELS_PER_BOARD_SDUCAL,  MAX_CHANNELS_PER_BOARD_SDUCAL,  "CAL", 		EVc_AnalogPin},
      {hwTypeSYNC, "SDUSYNC", MAX_CHANNELS_PER_BOARD_SDUSYNC, MAX_CHANNELS_PER_BOARD_SDUSYNC, "SYNC", 	EVc_AnalogPin}
    };
    for (int idx(0); idx < MAX_COMMONSYSTEMRSRCS; ++idx) {
      SystemRsrcs const &cfg(COMMONrsrcs[idx]);
      if (isVTAP && cfg.hwType == hwTypeCAL)
	continue;
      UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(cfg.name, cfg.maxChansPerBoard, 1, 1, cfg.type, UTL::PINTYPE_RESOURCE_PIN);
      rsrc->SetPrefix(cfg.prefix);
      boardInfo.HardwareType = cfg.hwType;
      boardInfo.BoardName    = BOARD_NAME_SDU3;
      boardInfo.PartNumber   = "979-1681";
      boardInfo.Revision     = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
      rsrc->AddHardwareType(cfg.hwType, boardInfo);
      
      boardInfo.BoardName    = BOARD_NAME_SDU;
      boardInfo.PartNumber   = "974-1300";
      rsrc->AddHardwareType(cfg.hwType, boardInfo);
      
      boardInfo.PartNumber   = "979-1300";
      rsrc->AddHardwareType(cfg.hwType, boardInfo);
      
      RegisterResource(rsrc);
    }
  	UTLTestProgSupport::SetMasterClock(
	        50e6,           // Master clock default is 50MHz
	        49e6,           // Master clock minimum is 49MHz (-2%)
	        1.0/524288.0);  // synthesizer has resolution of 1/524288 Hz (2 to the 19th power)

    // Tell the pattern sim to use dmdx style loop counters
    UTLTestProgSupport::SetLoopCounterStyle(UTL_PatternGeneratorLoopCounterStyle_A);

    // required for GDT SYSTEM panel
      if (GetResourceManager()->GetResourceType(UTL_PHX_HWTYPE_SYSTEM) != -1)
        // already registered, do special registration
        RegisterResource(UTL_PHX_HWTYPE_SYSTEM);
      else { // not yet registered, do creation and initial registration
          UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_PHX_SYSTEM_RESOURCE_DESCRIPTOR(UTL_PHX_HWTYPE_SYSTEM, 1);
      rsrc->SetPrefix(UTL_PHX_HWTYPE_SYSTEM);
      boardInfo.HardwareType = hwTypePinless;
      boardInfo.Revision     = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
      if (isVTAP) {
	boardInfo.BoardName    = BOARD_NAME_VBP;
	boardInfo.PartNumber   = "974-1675";
	rsrc->AddHardwareType(hwTypePinless, boardInfo);
      }
      else {
	boardInfo.BoardName    = BOARD_NAME_THCTL;
	boardInfo.PartNumber   = "974-1297";
	rsrc->AddHardwareType(hwTypePinless, boardInfo);

	boardInfo.PartNumber   = "979-1297";
	rsrc->AddHardwareType(hwTypePinless, boardInfo);

	boardInfo.BoardName    = BOARD_NAME_THCTL3;
	boardInfo.PartNumber   = "974-1784";
	rsrc->AddHardwareType(hwTypePinless, boardInfo);
      }
      RegisterResource(rsrc);
      }

      // max 64 lines per system (still 8 * phy slots potential location), max 8 lines per slot
      int const maxUserTriggerResources(MAX_SYSTEM_USER_TRIGGER_LINES / GetResourceManager()->GetCagesPerTester());
      if (GetResourceManager()->GetResourceType(UTL_PHX_HWTYPE_SYSTRIGIN) != -1)
        // already registered, do special registration
        RegisterResource(UTL_PHX_HWTYPE_SYSTRIGIN);
      else { // not yet registered, do creation and initial registration
      UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_PHX_SYSTEM_RESOURCE_DESCRIPTOR(UTL_PHX_HWTYPE_SYSTRIGIN, MAX_SYSTEM_USER_TRIGGER_LINES);
      rsrc->SetPrefix(UTL_PHX_HWTYPE_SYSTRIGIN);
      boardInfo.HardwareType = hwTypeSYSTRIGIn;
      boardInfo.Revision     = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
      if (isVTAP) {
	boardInfo.BoardName    = BOARD_NAME_VBP;
	boardInfo.PartNumber   = "974-1675";
	rsrc->AddHardwareType(hwTypeSYSTRIGIn, boardInfo);
      }
      else {
	boardInfo.BoardName    = BOARD_NAME_THCTL;
	boardInfo.PartNumber   = "974-1297";
	rsrc->AddHardwareType(hwTypeSYSTRIGIn, boardInfo);
	
	boardInfo.PartNumber   = "979-1297";
	rsrc->AddHardwareType(hwTypeSYSTRIGIn, boardInfo);

	boardInfo.BoardName    = BOARD_NAME_THCTL3;
	boardInfo.PartNumber   = "974-1784";
	rsrc->AddHardwareType(hwTypeSYSTRIGIn, boardInfo);
      }
        RegisterResource(rsrc);
      }
      if (GetResourceManager()->GetResourceType(UTL_PHX_HWTYPE_SYSTRIGOUT) != -1)
        // already registered, do special registration
        RegisterResource(UTL_PHX_HWTYPE_SYSTRIGOUT);
      else { // not yet registered, do creation and initial registration
      UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_PHX_SYSTEM_RESOURCE_DESCRIPTOR(UTL_PHX_HWTYPE_SYSTRIGOUT, MAX_SYSTEM_USER_TRIGGER_LINES);
      rsrc->SetPrefix(UTL_PHX_HWTYPE_SYSTRIGOUT);
      boardInfo.HardwareType = hwTypeSYSTRIGOut;
      boardInfo.Revision     = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
      if (isVTAP) {
	boardInfo.BoardName    = BOARD_NAME_VBP;
	boardInfo.PartNumber   = "974-1675";
	rsrc->AddHardwareType(hwTypeSYSTRIGOut, boardInfo);
      }
      else {
	boardInfo.BoardName    = BOARD_NAME_THCTL;
	boardInfo.PartNumber   = "974-1297";
	rsrc->AddHardwareType(hwTypeSYSTRIGOut, boardInfo);

	boardInfo.PartNumber	= "979-1297";
	rsrc->AddHardwareType(hwTypeSYSTRIGOut, boardInfo);

	boardInfo.BoardName    = BOARD_NAME_THCTL3;
	boardInfo.PartNumber   = "974-1784";
	rsrc->AddHardwareType(hwTypeSYSTRIGOut, boardInfo);
      }

      RegisterResource(rsrc);
    }
    if (GetResourceManager()->GetResourceType(UTL_PHX_HWTYPE_SYSPXISYNC) != -1)
      // already registered, do special registration
      RegisterResource(UTL_PHX_HWTYPE_SYSPXISYNC);
    else { // not yet registered, do creation and initial registration
      if (Core::Resource("PXISYNC").any()) {
        UTL_RESOURCE_DESCRIPTOR *pxiSyncResource = new UTL_RESOURCE_DESCRIPTOR("PXISYNC", 4, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN );
        boardInfo.HardwareType    = hwTypeSYSPXISYNC;
        boardInfo.BoardName	  = "mmw";
        boardInfo.PartNumber      = "982-1844";
        boardInfo.Revision	  = "";
        boardInfo.MinVariation    = 0;
        boardInfo.MaxVariation    = 255;
        pxiSyncResource->AddHardwareType(hwTypeSYSPXISYNC, boardInfo);
        pxiSyncResource->SetPrefix("SYNC");
        RegisterResource(pxiSyncResource);
      }
    }
  }

  InitializeDiags();
  if (isVTAP)
    InitializeDiagsVTap();
  else 
    InitializeDiagsThctl();

  // register all properties
  // System Models
  RegisterProperty(new SYS_PR_ADAPTERBOARD_PHX());
  RegisterProperty(new SYS_PR_SITE_CHANGE_PHX());
  RegisterProperty(new SYS_PR_SYNC_MODEL_TASK_PHX());
  RegisterProperty(new SYS_PR_PIN_FILTER_PHX());
  RegisterProperty(new SYS_PR_MASTER_CLOCK_PHX());
  RegisterProperty(new SYS_PR_MASTER_TICKS_PHX());
  Core::TesterBusIf testerBusIf;
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  bool isAnyBoardD(itable.getLabeledSlots("DMD").any());

  //  if (isAnyBoardD)
  //    UTLPattern::RegisterDigitalTypeName("D96");

  // else (X-Series): do not set = defaulted to FX1
  // TODO need rework to handle X and DMD adapted digital boards
  // Enable concurrent test execution on Diamondx system
  UTLTestProgSupport::UpdateSystemSupportsConcurrentExec(true);

  int const MAX_PHYSICAL_SLOTS(translator.getMaxPhysicalSlots());
  // System DUT Power
  RegisterProperty(pDutPowerPr = new SYSTEM_PR_POWER_PHX(MAX_CHANNELS_PER_BOARD_SDUPS * MAX_PHYSICAL_SLOTS));

  // System Inventory
  if (isVTAP)
    RegisterProperty(new SYSTEM_PR_HEAD_POWER_VTAP());
  else
  RegisterProperty(new SYSTEM_PR_HEAD_POWER_PHX());
  RegisterProperty(new SYSTEM_PR_DB_PRESENT_PHX());
  RegisterProperty(new SYSTEM_PR_DB_POWER_PHX());
  RegisterProperty(new SYSTEM_PR_DB_IDPROM_PHX());
  RegisterProperty(new SYSTEM_PR_DB_EEPROM_SETUP_PHX());
  RegisterProperty(new SYSTEM_PR_DB_READ_EEPROM_PHX());
  RegisterProperty(new SYSTEM_PR_DB_PREFIX_PHX());
  RegisterProperty(new SYSTEM_PR_DB_PART_NUMBER_PHX());
  RegisterProperty(new SYSTEM_PR_DB_VARIATION_PHX());
  RegisterProperty(new SYSTEM_PR_DB_REVISION_PHX());
  RegisterProperty(new SYSTEM_PR_DB_SERIAL_NUMBER_PHX());
  RegisterProperty(new SYSTEM_PR_DB_DATE_PHX());
  RegisterProperty(new SYSTEM_PR_HEAD_TYPE_PHX());

  // System Sync References
  RegisterProperty(new SYSTEM_PHX_PR_SYNC_SETUP());
  RegisterProperty(new SYSTEM_PHX_PR_SYNC_TRIGGER());
  RegisterProperty(new SYSTEM_PHX_PR_SYNC_CLEAR_TRIGGER());
  RegisterProperty(new SYSTEM_PHX_PR_SYNC_READ_TRIGGER());
  RegisterProperty(SysPRTrigOutStatusCpu  = new SYSTEM_PHX_PR_TRIGGER_STATUS_CPU( MAX_SYSTEM_USER_TRIGGER_LINES ));
  RegisterProperty(SysPRTrigOutSyncRefCpu = new SYSTEM_PHX_PR_TRIGGER_SYNCREF_CPU( MAX_SYSTEM_USER_TRIGGER_LINES ));
  RegisterProperty(SysPRTrigOutStatusSequence  = new SYSTEM_PHX_PR_TRIGGER_STATUS_SEQUENCE( MAX_SYSTEM_USER_TRIGGER_LINES ));
  RegisterProperty(SysPRTrigOutSyncRefSequence = new SYSTEM_PHX_PR_TRIGGER_SYNCREF_SEQUENCE( MAX_SYSTEM_USER_TRIGGER_LINES ));
  SysPRTrigInStatus  = new SYSTEM_PHX_PR_TRIGGER_STATUS_CPU( MAX_SYSTEM_USER_TRIGGER_LINES );
  SysPRTrigInSyncRef = new SYSTEM_PHX_PR_TRIGGER_SYNCREF_CPU( MAX_SYSTEM_USER_TRIGGER_LINES );
  prTrigInSyncRefLastConnected = new UTL_PROPERTY_STRING_PM1D(SYSTEM_PR_INVALID, UTL_PROPERTY_CACHE_ONLY, MAX_SYSTEM_USER_TRIGGER_LINES, ""); // local cache

  // System Power Sequence Levels support
  RegisterProperty(new SYSTEM_MCL_EXECUTIVE(this));

  // System CalBus and Analog Bus
  UTL_DRIVER_MANAGER *const dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  RegisterProperty(new SYSTEM_PR_CONNECT_PIN_SETUP_PHX(
    dvrMgr->GetPropertyManager("digital"),
    dvrMgr->GetPropertyManager("dsp"),
    dvrMgr->GetPropertyManager("vi"),
    dvrMgr->GetPropertyManager("tailor")));
  RegisterProperty(new SYSTEM_PR_ABUS_CONNECT_QUERY_PHX());
  //  if (!isVTAP)
  RegisterProperty(new SYSTEM_PR_ABUS_CONNECT_SETUP_PHX(dvrMgr->GetPropertyManager(DMM_NAME)));

  // System DUT Bus
  RegisterProperty(new SYSTEM_PR_CONFIG_BUS_SETUP_PHX());
  RegisterProperty(new SYSTEM_PR_BUS_IO_SETUP_PHX());
  RegisterProperty(new SYSTEM_PR_BUS_READ_DATA_PHX());
  RegisterProperty(new SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_PHX(MAX_PHYSICAL_SLOTS - 1));
  RegisterProperty(new SYSTEM_PHX_PR_BUS_NO_PIN_IO_SETUP(MAX_PHYSICAL_SLOTS - 1));
  RegisterProperty(new SYSTEM_PHX_PR_BUS_NO_PIN_READ_DATA());

  // Sequencer
  RegisterProperty(new SYSTEM_PR_SEQ_DELAY_SETUP_PHX(sysPropMgr));
  RegisterProperty(new SYSTEM_PR_SEQ_SETUP_PHX(sysPropMgr));
  RegisterProperty(new SYSTEM_PR_SEQ_TIMEOUT_PHX());
  RegisterProperty(new SYSTEM_PR_SEQ_WAIT_PHX(sysPropMgr));
  RegisterProperty(new SYSTEM_PR_SEQ_TRIGGER_SETUP_PHX(sysPropMgr));
  RegisterProperty(new SYSTEM_PR_SEQ_NAMES_PHX());
#if 0
  RegisterProperty(new SYSTEM_PR_SEQ_MEM_SIZE_PHX());
#endif

  // DMM connect
  RegisterProperty(SysDmmConnectState = new SYSTEM_PR_DMM_CONNECT_STATE_PHX());

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new SYSTEM_PHX_PWR_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeP5V(), UTL_PHX_HWTYPE_SDUP5V));
  RegisterGDTInstrument(new SYSTEM_PHX_PWR_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeN5V(), UTL_PHX_HWTYPE_SDUN5V));
  RegisterGDTInstrument(new SYSTEM_PHX_PWR_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeR5V(), UTL_PHX_HWTYPE_SDUR5V));
  RegisterGDTInstrument(new SYSTEM_PHX_PWR_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeP12V(), UTL_PHX_HWTYPE_SDUP12V));
  RegisterGDTInstrument(new SYSTEM_PHX_PWR_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeP15V(), UTL_PHX_HWTYPE_SDUP15V));
  RegisterGDTInstrument(new SYSTEM_PHX_PWR_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeN15V(), UTL_PHX_HWTYPE_SDUN15V));
  RegisterGDTInstrument(new SYSTEM_PHX_PWR_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeP48V(), UTL_PHX_HWTYPE_SDUP48V));
  RegisterGDTInstrument(new SYSTEM_PHX_IO_GDT_Instrument (SYSTEM_PHX_DRIVER::GetHWTypeIO(), UTL_PHX_HWTYPE_SDUIO));
  RegisterGDTInstrument(new SYSTEM_PHX_I2C_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeI2C(), UTL_PHX_HWTYPE_SDUI2C));
  RegisterGDTInstrument(new SYSTEM_PHX_SPI_GDT_Instrument(SYSTEM_PHX_DRIVER::GetHWTypeSPI(), UTL_PHX_HWTYPE_SDUSPI));
}

void SYSTEM_PHX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.compare("PHX") != 0)
    return; // no tester type found (when no user_config) or not supported here

  bool OkayToUnloadSdu(true);
  bool isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP");
  if (isVTAP)
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_VBP);
  else {
      UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_THCTL);
      UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, BOARD_NAME_THCTL3);
  }
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnloadSdu, BoardIDs, BOARD_NAME_SDU);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnloadSdu, BoardIDs, BOARD_NAME_SDU2);
  // TODO: for now no unload if THCTL only to allow inventory on HW
  //OkayToUnload |= OkayToUnloadSdu; // need to detect both THCTL and SDU

  if (!OkayToUnload) { // TODO for now init and startup X in system_phx and not config/xseries_initMgr to avoid dealing with library dependencies issues
    UTL_XInit();
    xSystem.startup();
  }
}

void SYSTEM_PHX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  Core::TesterBusIf testerBusIf;
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  bool isAnyBoardD(itable.getLabeledSlots("DMD").any());
  bool isAnyBoardP(itable.getLabeledSlots("PHX").any());
  bool isAnyBoardX(itable.getLabeledSlots("Xseries").any());
//std::cout << "SYSTEM_PHX_DRIVER::ProcessEvent PHX" << isAnyBoardD << isAnyBoardP << isAnyBoardX << std::endl;
  UTL_DMDHelpers *dItf(UTL_DMDHelpers::Instance());

  //UTL_SYS_CONNECTION_MANAGER *connMgr((!isAnyBoardX) ? 0 : UTL_SYS_CONNECTION_MANAGER::GetInstance());
  bool isSeqRecording(UTL_DataSeqManager::getInstance().IsSeqRecording());

  if (startupAborted)
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "system_phx startup aborted. Unison execution disallowed",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
      
  // Handle the the reset events if you need to reset the system when the user resets the system.
  // SDU cbits events handled in cbit_sdu
  // handle SDU non-cbits here
  try {
    switch (driver_event) {
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
      // Init all PHX boards for simulation; if HW is available, no init will happen
      if (isAnyBoardD)
        ;//DMD_Simulator::initAll();

      // each physical idrivers is responsible to init their own caches
      // initialize property cache to match the hardware
      break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
      if (isSeqRecording) {
        UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->CloseStoredState();
        UTL_DataSeqManager::getInstance().EndSequenceRecording();
      }
      if (isAnyBoardD)
        UTL_PHXSyncActiveSites();

      // initialize all property cache to match the hardware
      for (int idx = GetPropertiesNum(); --idx >= 0;)
        if (GetProperty(idx))
          GetProperty(idx)->InitializeCache();
      break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
      break;
    case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
      if (isDMDRsrcMgrInitialized)
        dItf->unload();
      // initialize property cache to match the hardware
      break;
    case UTL_DRIVER_EVENT_PROGRAM_START:
      if (isAnyBoardD)
        dItf->startOfTest();
      // initialize property cache to match the hardware
      GetProperty(SYSTEM_PR_POWER)->InitializeCache();
      GetProperty(SYSTEM_PR_SEQ_TIMEOUT)->InitializeCache();
      prTrigInSyncRefLastConnected->InitializeCache();
      UTL_SyncMasterClockCache();
      break;
    case UTL_DRIVER_EVENT_END_OF_TEST:
      if (isSeqRecording) { // this must be called before any calls to eot
        UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->CloseStoredState();
        UTL_DataSeqManager::getInstance().EndSequenceRecording();
      }
      if (isAnyBoardD)
        dItf->endOfTest();
      SysSyncReferenceMgr::Instance()->clearAllSyncRefBySectionNum();
      // initialize property cache to match the hardware
      GetProperty(SYSTEM_PR_POWER)->InitializeCache();
      GetProperty(SYSTEM_PR_SEQ_TIMEOUT)->InitializeCache();
      prTrigInSyncRefLastConnected->InitializeCache();
      break;
    case UTL_DRIVER_EVENT_POST_INITIALIZE: {
      if (isAnyBoardX)
        UTL_XS_SystemDriver(UTL_XS_SYSTEM_DRIVER_INIT_TPA); // Call TPA initialization
      // Initialize PXISyncs if they exist
      try {
        static std::string const pxiSyncRsrcName("PXISYNC");
        if (Core::Resource(pxiSyncRsrcName).any()) {
          Cosmos::CapArea::Pointer &ita(getItaConnectSyncCapArea());
          if (ita.valid()) {
            ita->setS("HwContext.Resource", pxiSyncRsrcName);
            // Assure all PXISYNC SyncLines clear in PXISyncConnect::makeConn
            for (int line=0; line<8; ++line) {
              ita->setI("Generator",   ~line);
              ita->setI("Destination", ~line);
            }
          }
        }
      }
      // UTL_COSMOS_HANDLE_EXCEPTIONS handles exceptions thrown by lc-comp Cosmos/Core methods
      // and reports them to UTL_ReportError. Cap area throws lc-comp/cosmos exceptions.
      // Throw exception if there is an error initializing (disconnecting) PXISYNC SyncRef
      UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, StringS("SYSTEM_PHX_DRIVER::ProcessEvent(): Error initializing PXISYNC trigger lines"))
      break;
    }
    case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
    default:
      break;
    }
  }
  UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}


bool SYSTEM_PR_POWER_PHX::Validate(utl_IPinML const &pins, EnumM1D<SYS_POWER_STATE> const &value) const
{
  bool valid = true;
  for (utl_IPinMLIter ipin(pins.Begin()); !ipin.End() && valid; ++ipin) {
    // get HW type from the iterator and check if it's any of the power HW types
    int hwType = ipin->GetHardwareType();
    valid = (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP5V() ||
             hwType == SYSTEM_PHX_DRIVER::GetHWTypeN5V() ||
             hwType == SYSTEM_PHX_DRIVER::GetHWTypeR5V() ||
             hwType == SYSTEM_PHX_DRIVER::GetHWTypeP12V() ||
             hwType == SYSTEM_PHX_DRIVER::GetHWTypeP15V() ||
             hwType == SYSTEM_PHX_DRIVER::GetHWTypeN15V() ||
             hwType == SYSTEM_PHX_DRIVER::GetHWTypeP48V());
  }
  if (!valid) {
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
    return false;
  }

  return UTL_PROPERTY_ENUM_PM1D<SYS_POWER_STATE>::Validate(pins, value);
}

bool SYSTEM_PR_POWER_PHX::Validate(int hwType, EnumM<SYS_POWER_STATE> const &value) const
{
  if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP5V() ||
      hwType == SYSTEM_PHX_DRIVER::GetHWTypeN5V() ||
      hwType == SYSTEM_PHX_DRIVER::GetHWTypeR5V() ||
      hwType == SYSTEM_PHX_DRIVER::GetHWTypeP12V() ||
      hwType == SYSTEM_PHX_DRIVER::GetHWTypeP15V() ||
      hwType == SYSTEM_PHX_DRIVER::GetHWTypeN15V() ||
      hwType == SYSTEM_PHX_DRIVER::GetHWTypeP48V())

    return UTL_PROPERTY_ENUM_PM1D<SYS_POWER_STATE>::Validate(hwType, value);

  UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", UTL_VOID, NO_SITES, "Value", GetName(), __FILE__, __LINE__);
  return false;
}

void SYSTEM_PR_POWER_PHX::Write(utl_IPinML const &pins, SYSPowerStateM1D const &status)
{
  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  utl_IPinMLIter pinItr;
  utl_IREnumM1DIter statusItr(status, pinItr);
  Core::HWContext hwc;
  Core::Resource rsrc;

  bool notRedundant = false;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int rsrcNum(pinItr->GetResource());
    int hwType(pinItr->GetHardwareType());
    int slot(pinItr->GetBoardSlot());
    try {
	  rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);

      unsigned int data(0);
      SYS_POWER_STATE const status((SYS_POWER_STATE) (*statusItr));
      if (rsrc.getInstrument().getName() == "PHX_SDU3") {// Power supplies on VTAP
	using namespace PHX_VTAP::SEG2;
	unsigned int lbStat(SysRead(hwc, VTMC::STATUS));
	if ((!sysPropMgr->GetSimulation() && (lbStat & VTMC::STATUS_LBPRSNT) && !(lbStat & VTMC::STATUS_PWR_EN_STAT)) || !isPowerStateRedundant(rsrcNum, status)) {
	  if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP5V()) {
	    data = VTMC::LBPS_CSR_PWR_EN_5V_WE;
	    if (status == SYS_POWER_ON)
	      data |= VTMC::LBPS_CSR_PWR_EN_5V;
	  } else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP15V()) {
	    data = VTMC::LBPS_CSR_PWR_EN_15V_WE;
	    if (status == SYS_POWER_ON)
	      data |= VTMC::LBPS_CSR_PWR_EN_15V;
	  } else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeN15V()) {
	    data = VTMC::LBPS_CSR_PWR_EN_M15V_WE;
	    if (status == SYS_POWER_ON)
	      data |= VTMC::LBPS_CSR_PWR_EN_M15V;
	  }
	  SysWrite(hwc, VTMC::LBPS_CSR, data);
	  notRedundant = true;
	  saPowerStatuses[rsrcNum] = status;
	}
	data = VTMC::LB_CSR_PS_EN_WE | VTMC::LB_CSR_PS_EN;
	SysWrite(hwc, VTMC::LB_CSR, data);
      }
      else {
	unsigned int lbStat(SysRead(hwc, SDU::SEG1::SDU::STATUS));
      if ((!sysPropMgr->GetSimulation() && (lbStat & SDU::SEG1::SDU::STATUS_LBPRSNT) && !(lbStat & SDU::SEG1::SDU::STATUS_PWR_EN_STAT)) || !isPowerStateRedundant(rsrcNum, status)) {
        if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP5V()) {
          data = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_5V_WE;
          if (status == SYS_POWER_ON)
            data |= SDU::SEG1::SDU::LBPS_CSR_PWR_EN_5V;
        } else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeN5V()) {
          data = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_M5V_WE;
          if (status == SYS_POWER_ON)
            data |= SDU::SEG1::SDU::LBPS_CSR_PWR_EN_M5V;
        } else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeR5V()) {
          data = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_5VR_WE;
          if (status == SYS_POWER_ON)
            data |= SDU::SEG1::SDU::LBPS_CSR_PWR_EN_5VR;
        } else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP12V()) {
          data = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_12V_WE;
          if (status == SYS_POWER_ON)
            data |= SDU::SEG1::SDU::LBPS_CSR_PWR_EN_12V;
        } else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP15V()) {
          data = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_15V_WE;
          if (status == SYS_POWER_ON)
            data |= SDU::SEG1::SDU::LBPS_CSR_PWR_EN_15V;
        } else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeN15V()) {
          data = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_M15V_WE;
          if (status == SYS_POWER_ON)
            data |= SDU::SEG1::SDU::LBPS_CSR_PWR_EN_M15V;
        } else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP48V()) {
          data = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_48V_WE;
          if (status == SYS_POWER_ON)
            data |= SDU::SEG1::SDU::LBPS_CSR_PWR_EN_48V;
        }
        data |= SDU::SEG1::SDU::LBPS_CSR_PWR_ENA_WE | SDU::SEG1::SDU::LBPS_CSR_PWR_ENA;
        SysWrite(hwc, SDU::SEG1::SDU::LBPS_CSR, data);
        notRedundant = true;
        saPowerStatuses[rsrcNum] = status;
      }
      data = SDU::SEG1::SDU::LB_CSR_PS_EN_WE | SDU::SEG1::SDU::LB_CSR_PS_EN;
      SysWrite(hwc, SDU::SEG1::SDU::LB_CSR, data);
    }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(),
                                 pinItr->GetSite(),
                                 sysPropMgr->GetPropertyName(SYSTEM_PR_POWER));
  }
  if (notRedundant)
    driverInstance->GetDelayManager()->QueueSystemDelay(0.05);
}

void SYSTEM_PR_POWER_PHX::Read(utl_IPinML const &pins, SYSPowerStateM1D &status)
{
  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  utl_IPinMLIter pinItr;
  utl_IRWEnumM1DIter statusItr(status, pinItr);
  Core::HWContext hwc;
  Core::Resource rsrc;

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int rsrcNum(pinItr->GetResource());
    int hwType(pinItr->GetHardwareType());
    int slot(pinItr->GetBoardSlot());
    try {
	  rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);

      if (rsrc.getInstrument().getName() == "PHX_SDU3") {// Power supplies on VTAP
	using namespace PHX_VTAP::SEG2;
	unsigned int data(SysRead(hwc, VTMC::LBPS_CSR));
	if (!sysPropMgr->GetSimulation()) {
	  if (SysRead(hwc, VTMC::STATUS) & VTMC::STATUS_LBPS_GOOD) {
	    if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP5V())
	      *statusItr = (data & VTMC::LBPS_CSR_PWR_STAT_5V) ? SYS_POWER_ON : SYS_POWER_OFF;
	    else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP15V())
	      *statusItr = (data & VTMC::LBPS_CSR_PWR_STAT_15V) ? SYS_POWER_ON : SYS_POWER_OFF;
	    else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeN15V())
	      *statusItr = (data & VTMC::LBPS_CSR_PWR_STAT_M15V) ? SYS_POWER_ON : SYS_POWER_OFF;
	    else
	      *statusItr = SYS_POWER_OFF;
	  } else {
	    *statusItr = SYS_POWER_OFF;
	  }
	  saPowerStatuses[rsrcNum] = (SYS_POWER_STATE)(*statusItr);
	} else {
	  SAPowerStatusMap::iterator itr(saPowerStatuses.find(rsrcNum));
	  *statusItr = (itr == saPowerStatuses.end()) ?  SYS_POWER_OFF : itr->second;
	}
      }
      else {
      unsigned int data(SysRead(hwc, SDU::SEG1::SDU::LBPS_CSR));
      if (!sysPropMgr->GetSimulation()) {
        if (data & SDU::SEG1::SDU::LBPS_CSR_PWR_GOOD) {
          if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP5V())
            *statusItr = (data & SDU::SEG1::SDU::LBPS_CSR_PWR_STAT_5V) ? SYS_POWER_ON : SYS_POWER_OFF;
          else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeN5V())
            *statusItr = (data & SDU::SEG1::SDU::LBPS_CSR_PWR_STAT_M5V) ? SYS_POWER_ON : SYS_POWER_OFF;
          else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeR5V())
            *statusItr = (data & SDU::SEG1::SDU::LBPS_CSR_PWR_STAT_5VR) ? SYS_POWER_ON : SYS_POWER_OFF;
          else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP12V())
            *statusItr = (data & SDU::SEG1::SDU::LBPS_CSR_PWR_STAT_12V) ? SYS_POWER_ON : SYS_POWER_OFF;
          else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP15V())
            *statusItr = (data & SDU::SEG1::SDU::LBPS_CSR_PWR_STAT_15V) ? SYS_POWER_ON : SYS_POWER_OFF;
          else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeN15V())
            *statusItr = (data & SDU::SEG1::SDU::LBPS_CSR_PWR_STAT_M15V) ? SYS_POWER_ON : SYS_POWER_OFF;
          else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeP48V())
            *statusItr = (data & SDU::SEG1::SDU::LBPS_CSR_PWR_STAT_48V) ? SYS_POWER_ON : SYS_POWER_OFF;
          else
            *statusItr = SYS_POWER_OFF;
        } else {
          *statusItr = SYS_POWER_OFF;
        }
        saPowerStatuses[rsrcNum] = (SYS_POWER_STATE)(*statusItr);
      } else {
        SAPowerStatusMap::iterator itr(saPowerStatuses.find(rsrcNum));
        *statusItr = (itr == saPowerStatuses.end()) ?  SYS_POWER_OFF : itr->second;
      }
    }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(*sysPropMgr->GetCurrentPins(),
                                 pinItr->GetSite(),
                                 sysPropMgr->GetPropertyName(SYSTEM_PR_POWER));
  }
}

bool SYSTEM_PR_POWER_PHX::isPowerStateRedundant(int rsrcNum, int state)
{
  SAPowerStatusMap::iterator itr(saPowerStatuses.find(rsrcNum));
  return ((itr == saPowerStatuses.end()) ? false : (state == itr->second));
}

bool SYSTEM_PR_POWER_PHX::isPowered()
{
  bool status(false);
  for (SAPowerStatusMap::iterator itr(saPowerStatuses.begin()); itr != saPowerStatuses.end() && !status; ++itr) {
    if (itr->second == SYS_POWER_ON)
      status = true;
  }
  return status;
}

void SYSTEM_PR_POWER_PHX::setCacheDirty()
{
  saPowerStatuses.clear();
}

void SYSTEM_PR_HEAD_POWER_PHX::Read(BoolS &value)
{
  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  Core::Resource sysRrc(BOARD_NAME_THCTL);
  if (sysRrc.empty()) {
      Core::Resource sysRrc1(BOARD_NAME_THCTL3);
      if (sysRrc1.empty())
	  value = false;
      else {
	  Core::Instrument &sys1(sysRrc1.getFirstResourceItem().getInstrument());
          Core::HWContext hwc;
          Core::HWContext::ResourcePusher pusher(hwc, sysRrc);
          value = sys1.getBus().isPowerOn(hwc);
      }
  }
  else {
      Core::Instrument &sys1(sysRrc.getFirstResourceItem().getInstrument());
      Core::HWContext hwc;
      Core::HWContext::ResourcePusher pusher(hwc, sysRrc);
      value = sys1.getBus().isPowerOn(hwc);
  }
}

void SYSTEM_PR_HEAD_POWER_VTAP::Read(BoolS &value)
{
  Core::Resource sysRrc(BOARD_NAME_VBP);
  if (sysRrc.empty())
	  value = false;
  else {
      Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
	  Core::Instrument &sys1(sysRrc.getFirstResourceItem().getInstrument());
    Core::HWContext hwc;
    Core::HWContext::ResourcePusher pusher(hwc, sysRrc);
    value = sys1.getBus().isPowerOn(hwc);
  }
}

void SYSTEM_PR_DB_PRESENT_PHX::Read(BoolS &value)
{
  value = false;
  Core::Resource lbRrc("LoadBoardHandler");
  if (lbRrc.empty()) {
    return;
  }
  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  Core::Resource lb1(lbRrc.getFirstResourceItem());
  Core::HWContext hwc;
  Core::HWContext::ResourcePusher pusher(hwc, lb1);
  value = (static_cast<CommonSys::LoadBoard &>(lb1.getInstrument())).getHwInterface().isLbrdPresent(hwc);
}

void SYSTEM_PR_DB_POWER_PHX::Read(BoolS &value)
{
  Core::Resource lbRrc("LoadBoardHandler");
  if (lbRrc.empty())
	  value = false;
  else {
      Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
	  Core::Resource lb1(lbRrc.getFirstResourceItem());
	  Core::HWContext hwc;
	  Core::HWContext::ResourcePusher pusher(hwc, lb1);
	  CommonSys::LoadBoard::HwInterface &lbIf(static_cast<CommonSys::LoadBoard &>(lb1.getInstrument()).getHwInterface());
	  if (!sysPropMgr->GetSimulation()) {
		  value = lbIf.isLbrdPowerOk(hwc) && lbIf.isLbrdPowerEnable(hwc) && pDutPowerPr->isPowered();
    } else {
      value = pDutPowerPr->isPowered(); // TBD
    }
  }
}

void SYSTEM_PR_DB_IDPROM_PHX::Write(DUTBoardIDPromS const &IDProm)
{
  // Initialize the Cache() for all corresponding properties to "no loadboard"
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_PREFIX, UnsignedS(0));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_PART_NUMBER, UnsignedS(0));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_VARIATION, UnsignedS(0));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_REVISION, StringS(""));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_SERIAL_NUMBER, StringS(""));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_DATE, StringS(""));

  Core::Resource lbrdHandlers("LoadBoardHandler");
  if (lbrdHandlers.empty()) {
    std::string msg("LoadBoardHandler not found. Is an SDU installed?");
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.c_str(), NO_SITES, IDProm, __FILE__, __LINE__);
    return;
  }

  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  // Issue redetection to the loadboard handler.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);
  {
    // Get a separate LoadBoard to update ID. If loadboard changed, it is no longer valid
  CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());

  CommonSys::LoadBoardHandler &lbh = static_cast<CommonSys::LoadBoardHandler &>(loadBoard.getHwInterface().getHandler());
  lbh.initialize(hwc); // Reads the eeprom
  }
  // Get loadboard after possible changes
  CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
  const Core::InstrumentId *instId(0);
  if (IDProm == DUT_BOARD_MAIN) {
    instId = &loadBoard.getId();
    std::string lbName(instId->partName());
    // Simulating a loadboard in the unison_config file is internal-use-only-feature.
    // This API supports the unit test feature by assuming that neither a real or simulated loadboard
    // will be called "NotPresent".  "NotPresent" is a fake name created by the LoadBoardHandler.
    // For customers running in simulation mode, (or real tester with no loadboard) this API returns all zeros.
    if ( !lbName.compare("NotPresent")) {
      return;
    }
  }
  else {
    const Core::Instrument::InstrModList &mlist(loadBoard.getModules());
    Core::InstrumentModule *mod(0);
    char idChar((IDProm-DUT_BOARD_MAIN)+'0');
    for(unsigned int i(0); i < mlist.size() && !mod; ++i) {
      const std::string &mName(mlist[i]->getName());
      if (!mName.empty() && (mName[mName.size()-1] == idChar))
        mod = mlist[i]; // Match names ending in 1-7
    }
    if(!mod) {
      std::string msg("Instrument Module not found for IDProm: ");
      msg += idPromToString(IDProm);
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.c_str(), NO_SITES, IDProm, __FILE__, __LINE__);
      return;
    }
    instId = &mod->getId();
  }
  if (!instId) {
    std::string msg("InstrumentId not found for IDProm: ");
    msg += idPromToString(IDProm);
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.c_str(), NO_SITES, IDProm, __FILE__, __LINE__);
    return;
  }

  // Accessing some loadboard may turn on some loadboard power supplies, thus invalidate power supplies caches
  pDutPowerPr->setCacheDirty();

  //  SetCache() for all corresponding properties
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_PREFIX,        UnsignedS(extractPrefix    (instId->partNum())));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_PART_NUMBER,   UnsignedS(extractPartNumber(instId->partNum())));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_VARIATION,     UnsignedS(convertVariation (instId->variationId())));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_REVISION,      StringS  (instId->revisionId().c_str()));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_SERIAL_NUMBER, StringS  (instId->serialNum().c_str()));
  sysPropMgr->WriteProperty(SYSTEM_PR_DB_DATE,          StringS  (instId->comment().c_str()));
}

// Used for error messages
std::string SYSTEM_PR_DB_IDPROM_PHX::idPromToString(DUTBoardIDPromS const &IDProm)
{
  switch (IDProm) {
  case DUT_BOARD_MAIN: return "DUT_BOARD_MAIN";
  case DUT_BOARD_AUX1: return "DUT_BOARD_AUX1";
  case DUT_BOARD_AUX2: return "DUT_BOARD_AUX2";
  case DUT_BOARD_AUX3: return "DUT_BOARD_AUX3";
  case DUT_BOARD_AUX4: return "DUT_BOARD_AUX4";
  case DUT_BOARD_AUX5: return "DUT_BOARD_AUX5";
  case DUT_BOARD_AUX6: return "DUT_BOARD_AUX6";
  case DUT_BOARD_AUX7: return "DUT_BOARD_AUX7";
  default: return "Unexpected IDProm";
  }
}

//--------------------------------------------
// expected format is ppp-nnnn-vv, where
//   ppp  is prefix,
//   nnnn is part number,
//   vv   is variation
//--------------------------------------------
unsigned int SYSTEM_PR_DB_IDPROM_PHX::extractPrefix(std::string const &str)
{
  if (str.length() < 8 || '-' != str.at(3))
    return 0; // not of minimum length and format for "ppp-nnnn"

  unsigned int var(atoi(str.substr(0, 3).c_str()));
  return var;
}

unsigned int SYSTEM_PR_DB_IDPROM_PHX::extractPartNumber(std::string const &str)
{
  if (str.length() < 8 || '-' != str.at(3))
    return 0; // not of minimum length and format for "ppp-nnnn"

  unsigned int partNum(atoi(str.substr(4, 4).c_str()));
  return partNum;
}

unsigned int SYSTEM_PR_DB_IDPROM_PHX::convertVariation(std::string const &str)
{
  if (str.empty())
    return 0; // not of minimum length and format for "vv"

  unsigned int var(atoi(str.c_str()));
  return var;
}

void SYSTEM_PR_DB_READ_EEPROM_PHX::Read(UnsignedS1D& data)
{
	Core::Resource lbrdHandlers("LoadBoardHandler");
	CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
	CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);

	std::string eepName("Adapter");
	if (dutBoardReadSetup->IDProm == DUT_BOARD_MAIN)
	  eepName = "Lbrd";
	else {
	  char idChar((dutBoardReadSetup->IDProm-DUT_BOARD_MAIN)+'0');
	  eepName += idChar;
	}
	eepName += "-User";
	Core::Eeprom *user_section(loadBoard.findEeprom(eepName));
	
	if (!user_section)
	  {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "InstrumentId not found for LoadBoard IDProm");
	    return;
	  }

    Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
	//read process will be terminated if the customer
	//tries to read more bytes than will fit into eeprom
	if ((dutBoardReadSetup->Address + dutBoardReadSetup->Count) > user_section->getSize())
	{
		std::stringstream space;
		space << "Address + Count is out of eeprom user space( " << user_section->getSize() << " )";
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, space.str().c_str());
		return;
	}

	unsigned char result[(unsigned int)dutBoardReadSetup->Count];
	user_section->read(hwc, dutBoardReadSetup->Address, result, dutBoardReadSetup->Count);
	for(int i = 0; i < (unsigned int)dutBoardReadSetup->Count; ++i)
		data[i] = (unsigned int)result[i];
}

void SYSTEM_PR_DB_EEPROM_SETUP_PHX::Write(const UTL_GENERIC_STRUCT& value)
{
	SYSTEM_DUT_BOARD_DATA_STRUCT& st = (SYSTEM_DUT_BOARD_DATA_STRUCT&)value;
	if (sysPropMgr->GetSimulation())
		return;

    Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
    switch (st.Task)
    {
    	case SYSTEM_DUT_WRITE_TASK:
    	{
    		Core::Resource lbrdHandlers("LoadBoardHandler");
    		CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
    		CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());

    		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    		Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);

		std::string eepName("Adapter");
		if (st.IDProm == DUT_BOARD_MAIN)
		  eepName = "Lbrd";
		else {
		  char idChar((st.IDProm-DUT_BOARD_MAIN)+'0');
		  eepName += idChar;
		}
		eepName += "-User";
		Core::Eeprom *user_section(loadBoard.findEeprom(eepName));

		if (!user_section)
		  {
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "InstrumentId not found for LoadBoard IDProm");
		    return;
		  }
    		int size = st.Data.GetSize();
    		unsigned char data[size];

			//write process will be terminated if the customer
			//tries to write more bytes than will fit into eeprom
			if ((st.Address + size) > user_section->getSize())
			{
				std::stringstream space;
				space << "Address + Count is out of eeprom user space( " << user_section->getSize() << " )";
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, space.str().c_str());
				return;
			}

    		for(int i = 0; i < size; ++i)
    		{
    			if (st.Data[i] < 0 || st.Data[i] > 255)
    			{
    				std::stringstream element;
    				element << "Data element[" << i << "]=" << st.Data[i] << " exceeds range. Value must be 0 to 255.";
    				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, element.str().c_str());
    				return;
    			}
    			data[i] = (unsigned int)st.Data[i];
    		}

    		user_section->write(hwc, st.Address, data, size); //will write array of 1-byte data into eeprom
    	}
    	break;

    	case SYSTEM_DUT_READ_TASK:
    	{
    		//save the setup to global variable 'dutBoardReadSetup'
    		//'dutBoardReadSetup' is used in SYSTEM_PR_DB_READ_EEPROM property
    		dutBoardReadSetup = &st;
    		//SYSTEM_PR_DB_READ_EEPROM_PHX property is called
    		//from generic driver to finish reading data
    	}
    	break;
    }
}

void SYSTEM_PR_HEAD_TYPE_PHX::Read(StringS &value)
{
  // SPR 140115:  Convert the internal tester name "PHX" to the
  // customer-visible name "DMDx".  There's no need to call
  // Core::TesterBusIf().getSystemTypeName() anymore.  If you are here in the
  // system_phx driver, it is a DMDx tester.

  static std::string systemTypeNameDMDx = "DMDx";
  static std::string systemTypeNameDxV = "DxV";
  if (isVTAP)
    value = systemTypeNameDxV.c_str();
  else
    value = systemTypeNameDMDx.c_str();
}

bool SYSTEM_PHX_PR_SYNC_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  bool isValid(true);
  SYSTEM_SYNC_SETUP_STRUCT const &val(static_cast<SYSTEM_SYNC_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case SYSTEM_SYNC_CONNECT_TASK:
  case SYSTEM_SYNC_DISCONNECT_TASK:
    // Applies to SYSTRIGOUTs, SYSTRIGINs and SDUSYNCx only
    for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
      int const hwType(pinItr->GetHardwareType());
      isValid = (SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGOut() == hwType ||
                 SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() == hwType ||
                 SYSTEM_PHX_DRIVER::GetHWTypeSYNC() == hwType);
    }
    if (!isValid)
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(),
                      __FILE__, __LINE__);
    // no validation of val.SyncRefSource (all values accepted)
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (SYSTEM_PHX/SYS_SYNC_CONNECT)", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    isValid = false;
  }
  return isValid;
}

bool SYSTEM_PHX_PR_SYNC_SETUP::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  bool isValid(true);
  SYSTEM_SYNC_SETUP_STRUCT const &val(static_cast<SYSTEM_SYNC_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case SYSTEM_SYNC_CONNECT_TASK:
  case SYSTEM_SYNC_DISCONNECT_TASK:
    // Applies to SYSTRIGOUTs, SYSTRIGINs and SDUSYNCx only
    isValid = (SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGOut() == hwType ||
               SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() == hwType ||
               SYSTEM_PHX_DRIVER::GetHWTypeSYNC() == hwType);
    if (!isValid)
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                      hwType,
                      "Property", GetName(),
                      __FILE__, __LINE__);
    // no validation of val.SyncRefSource (all values accepted)
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (SYSTEM_PHX/SYS_SYNC_CONNECT)", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    isValid = false;
  }
  return isValid;
}

void SYSTEM_PHX_PR_SYNC_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // Applies to SYSTRIGOUTs, SYSTRIGINs and SDUSYNCx only
  SysSyncReference *const syncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1)); // return current active phxsyncref
  if (!syncRef)
    return; // TODO error is no active synctable?

  SYSTEM_SYNC_SETUP_STRUCT const &val(static_cast<SYSTEM_SYNC_SETUP_STRUCT const &>(value));
  utl_IPinMLIter pinItr;
  Core::HWContext hwc;
  Core::Resource rsrc;

  // Setup for PXISYNC
  const SYSTEM_SYNC_SETUP_STRUCT& syncSetup = static_cast<SYSTEM_SYNC_SETUP_STRUCT const &> (value);
  utl_IRIntM1DIter syncRefLineIter(syncSetup.SyncRefLine, pinItr);

  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  using namespace SDU::SEG1::SDU;
  switch (val.Task) {
  case SYSTEM_SYNC_CONNECT_TASK: {
    Core::Resource pxiRsrcProcessed;
    utl_IRIntM1DIter syncRefLineItr(val.SyncRefLine, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int const syncRefLine(*syncRefLineItr);
      int const hwType(pinItr->GetHardwareType());
      int inst = pinItr->GetInstance();
      // No connection for SYSTRIGINx and SYSTRIGOUTx
      if (SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGOut() == hwType) {
        if (val.SyncRefSource == SYNC_REF_SOURCE_SEQUENCE) {
          SysPRTrigOutStatusSequence->SetCache (inst, CONNECT_ON);
          SysPRTrigOutSyncRefSequence->SetCache (inst, val.Name);
          SysPRTrigOutStatusCpu->SetCache (inst, CONNECT_OFF);
          SysPRTrigOutSyncRefCpu->SetCache (inst, "");
        }
        else {
          SysPRTrigOutStatusCpu->SetCache (inst, CONNECT_ON);
          SysPRTrigOutSyncRefCpu->SetCache (inst, val.Name);
          SysPRTrigOutStatusSequence->SetCache (inst, CONNECT_OFF);
          SysPRTrigOutSyncRefSequence->SetCache (inst, "");
        }
    	  if (SysPRTrigInSyncRef->GetCache(inst) != val.Name) {
    		  SysPRTrigInStatus->SetCache(inst, CONNECT_OFF);
    		  SysPRTrigInSyncRef->SetCache(inst, "");
    	  }
      }
      else if (SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() == hwType) {
    	  SysPRTrigInStatus->SetCache (inst, CONNECT_ON);
    	  SysPRTrigInSyncRef->SetCache (inst, val.Name);
    	  prTrigInSyncRefLastConnected->SetCache(inst, val.Name);
    	  if (SysPRTrigOutSyncRefCpu->GetCache(inst) != val.Name &&
            SysPRTrigOutSyncRefSequence->GetCache(inst) != val.Name) {
    		  SysPRTrigOutStatusCpu->SetCache(inst, CONNECT_OFF);
    		  SysPRTrigOutSyncRefCpu->SetCache(inst, "");
    		  SysPRTrigOutStatusSequence->SetCache(inst, CONNECT_OFF);
    		  SysPRTrigOutSyncRefSequence->SetCache(inst, "");
    	  }
      }
      else if (SYSTEM_PHX_DRIVER::GetHWTypeSYSPXISYNC() == hwType) {
        // now Resource(pinResource->GetResourceName()) guaranteed to exist
        try {
          Core::ResourceItem const &pxiRsrcItem(pinItr->GetTesterBusResourceItem());
          if (pxiRsrcProcessed.contains(pxiRsrcItem))
            ; // skip if processed rsrc (ie. shared rsrc)
          else {
            Cosmos::CapArea::Pointer &ita(getItaConnectSyncCapArea());
            ita->setS("HwContext.Resource", pinItr->GetResourceName().operator char const *());
            ita->setI((syncSetup.SyncRefSource == SYNC_REF_SOURCE_CPU) ? "Generator" : "Destination", *syncRefLineIter); // 0-7 backplane sync line (zero based)
            pxiRsrcProcessed |= pxiRsrcItem;
          }
        }
        UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, GetName());
        // TODO need update cache?
      }
      else {
      if (syncRefLine < 0)
        continue; // invalid syncref

      // if here, Validate() guarantees pin is SDUSYNCx
      try {
        rsrc = pinItr->GetTesterBusResourceItem();
        // Push resource into the context for access.
        Core::HWContext::ResourcePusher pushit(hwc, rsrc);
        int rsrcIdPerBoard(rsrc.getFirstResourceItem().getInstrRelativeId() % 2);
#ifdef SYSTEM_PHX_DEBUG_FLAG
        std::cout << "SYSTEM_PHX_PR_SYNC_SETUP::Write connect rsrc=" << rsrc << ", rsrcIdPerBoard=" << rsrcIdPerBoard << std::endl;
#endif
        if (syncRef->isGenerator(rsrc.getName())) {
          unsigned int data((EVNTI_CSR_SEL0_WE | rsrcIdPerBoard) << (syncRefLine << 1));
          SysWrite(hwc, EVNTI_CSR, data);
          if (rsrcIdPerBoard) { // store for deletion only if to evtlbB
            syncLineByRsrc[rsrc.getFirstResourceItem().getInstrRelativeId()] = syncRefLine;
          }
        }
        else { // isActor
          unsigned int data((rsrcIdPerBoard) ?
                            EVNTO_CSR_OE1_WE | EVNTO_CSR_OE1 |
                            EVNTO_CSR_SEL1_WE | (syncRefLine << EVNTO_CSR_SEL1_OFFSET) :
                            EVNTO_CSR_OE0_WE | EVNTO_CSR_OE0 |
                            EVNTO_CSR_SEL0_WE | (syncRefLine << EVNTO_CSR_SEL0_OFFSET));
          SysWrite(hwc, EVNTO_CSR, data);
        }
      }
      UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, GetName())
    }
    }
    break;
  }
  case SYSTEM_SYNC_DISCONNECT_TASK: {
    Core::Resource pxiRsrcProcessed;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int const hwType(pinItr->GetHardwareType());
      int inst = pinItr->GetInstance();
      // No connection for SYSTRIGINx and SYSTRIGOUTx
      if (SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGOut() == hwType)
      {
    	  SysPRTrigOutStatusCpu->SetCache(inst, CONNECT_OFF);
    	  SysPRTrigOutSyncRefCpu->SetCache(inst, "");
    	  SysPRTrigOutStatusSequence->SetCache(inst, CONNECT_OFF);
    	  SysPRTrigOutSyncRefSequence->SetCache(inst, "");
      }
      else if (SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() == hwType)
      {
    	  SysPRTrigInStatus->SetCache(inst, CONNECT_OFF);
    	  SysPRTrigInSyncRef->SetCache(inst, "");
      }
      else if (SYSTEM_PHX_DRIVER::GetHWTypeSYSPXISYNC() == hwType)
      {
        // now Resource(pinResource->GetResourceName()) guaranteed to exist
        try {
          Core::ResourceItem const &pxiRsrcItem(pinItr->GetTesterBusResourceItem());
          if (pxiRsrcProcessed.contains(pxiRsrcItem))
            ; // skip if processed rsrc (ie. shared rsrc)
          else {
            Cosmos::CapArea::Pointer &ita(getItaConnectSyncCapArea());
            ita->setS("HwContext.Resource", pinItr->GetResourceName().operator char const *());
            SYNCBUS_LINE const systemSyncLine(static_cast<SYNCBUS_LINE>(*syncRefLineIter)); // 0-7 backplane sync line (zero based)
            ita->setI("Generator",   ~systemSyncLine);
            ita->setI("Destination", ~systemSyncLine);
            pxiRsrcProcessed |= pxiRsrcItem;
          }
        }
        UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, GetName())
        // TODO need update cache?
      }
      else
      {
      // if here, Validate() guarantees pin is SDUSYNCx
      try {
        rsrc = pinItr->GetTesterBusResourceItem();
        // Push resource into the context for access.
        Core::HWContext::ResourcePusher pushit(hwc, rsrc);
        int rsrcId(rsrc.getFirstResourceItem().getInstrRelativeId());
#ifdef SYSTEM_PHX_DEBUG_FLAG
        std::cout << "SYSTEM_PHX_PR_SYNC_SETUP::Write disconnect rsrc=" << rsrc << ", rsrcIdPerBoard=" << (rsrcId % 2) << std::endl;
#endif
        if (syncRef->isGenerator(rsrc.getName())) {
          SyncLineByRsrc::iterator itr(syncLineByRsrc.find(rsrcId));
          if (itr != syncLineByRsrc.end()) {
            // do any cleanup if not as default
            unsigned int data(EVNTI_CSR_SEL0_WE << (itr->second << 1));
            SysWrite(hwc, EVNTI_CSR, data);
            syncLineByRsrc.erase(itr);
          }
        }
        else { // isActor
          // default to sync line 0
          unsigned int data((rsrcId % 2) ?
                            EVNTO_CSR_OE1_WE | EVNTO_CSR_SEL1_WE :
                            EVNTO_CSR_OE0_WE | EVNTO_CSR_SEL0_WE);
          SysWrite(hwc, EVNTO_CSR, data);
        }
      }
      UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, GetName())
    }
    }
    break;
  }
  default:
    break; // should never reach here thanks to Validate
  }
}

bool SYSTEM_PHX_PR_SYNC_TRIGGER::Validate(utl_IPinML const &pins, int const &value) const
{
  // only SYSTRIGOut can generate triggers
#ifdef DEBUG_SYNC_TIME
    LTXC::Cosmos::CpuTickTime startTime;
#endif
  bool isValid(true);
  for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
    isValid = pinItr->GetHardwareType() == SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGOut();
    if (!isValid) {
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin. Pins must be of type SYSTRIGOUT",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(),
                      __FILE__, __LINE__);
      break;
    }

    int const instance(pinItr->GetInstance());
    if (SysPRTrigOutStatusCpu->GetCache(instance) == CONNECT_OFF &&
        SysPRTrigOutStatusSequence->GetCache(instance) == CONNECT_OFF) {
      isValid = false;
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "No Sync Reference has been selected for the pin. Call ConnectSyncRef() first",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(),
                      __FILE__, __LINE__);
      break;
    }
  }
#ifdef DEBUG_SYNC_TIME
    LTXC::Cosmos::CpuTickTime endTime;
    std::cout << "SYSTEM_PHX_PR_SYNC_TRIGGER::Validate elapsedTime," << endTime.time(startTime) << std::endl;
#endif
  return isValid;
}

bool SYSTEM_PHX_PR_SYNC_TRIGGER::Validate(int hwType, int pinIdx, const int &Value) const
{
  // only SYSTRIGOut can generate triggers
  bool isValid(hwType == SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGOut());
  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin. Pin must be of type SYSTRIGOUT",
                    hwType,
                    "Property", GetName(),
                    __FILE__, __LINE__);
  return isValid;
}

void SYSTEM_PHX_PR_SYNC_TRIGGER::Write(utl_IPinML const &pins, int const &value)
{
  // only SYSTRIGOut can generate triggers
  SysSyncReference *const syncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1)); // return current active phxsyncref
  if (!syncRef)
    return; // TODO error is no active synctable?

  // warning: utl_IPinML::Remove used when necessary only since it's slow and corrupts iterated data value
  // Must be used here to avoid multiple event generation
  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(utl_IPinML::Remove); !pinItr.End(); ++pinItr) {
#ifdef DEBUG_SYNC_TIME
    LTXC::Cosmos::CpuTickTime startTime;
#endif
    int const instance(pinItr->GetInstance());
    try {
      // Validate() guarantees syncRef must be either from SysPRTrigOutSyncRefCpu or SysPRTrigOutSyncRefSequence
      syncRef->generateEvent(*pinItr, ((SysPRTrigOutStatusSequence->GetCache(instance) == CONNECT_ON) ?
                                       SysPRTrigOutSyncRefSequence->GetCache(instance) :
                                       SysPRTrigOutSyncRefCpu->GetCache(instance)));
#ifdef DEBUG_SYNC_TIME
    LTXC::Cosmos::CpuTickTime endTime;
    std::cout << "SYSTEM_PHX_PR_SYNC_TRIGGER::Write - syncRef->generateEvent(*pinItr, syncRef) elapsed time," << endTime.time(startTime) << std::endl;
#endif
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, GetName())
  }
}

bool SYSTEM_PHX_PR_SYNC_CLEAR_TRIGGER::Validate(utl_IPinML const &pins, int const &value) const
{
  // only SYSTRIGIn can control triggers state
  bool isValid(true);
  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); isValid && !pinItr.End(); ++pinItr)
    isValid = SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() == pinItr->GetHardwareType();

  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin. Pins must be of type SYSTRIGIN",
                    *sysPropMgr->GetCurrentPins(), NO_SITES,
                    "Property", GetName(),
                    __FILE__, __LINE__);

  if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
    for (pinItr = pins.Begin(); isValid && !pinItr.End(); ++pinItr) {    
      // Warn if clearing trigger out of context
      if(SysPRTrigInStatus->GetCache(pinItr->GetInstance()) == CONNECT_OFF) {
        isValid = false;
        std::ostringstream errMsg;
        errMsg << "No Sync Reference has been selected for the pin. Call ConnectSyncRef() first" 
               << "\nPins: "      << *sysPropMgr->GetCurrentPins() 
               << "\nProperty: " << GetName();
        UTL_ReportExtValidationWarning(errMsg.str().c_str());
      }
    }
  }
  return isValid;
}

bool SYSTEM_PHX_PR_SYNC_CLEAR_TRIGGER::Validate(int hwType, int pinIdx, int const &Value) const
{
  // only SYSTRIGIn can control triggers state
  bool isValid(SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() == hwType);
  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin. Pin must be of type SYSTRIGIN",
                    hwType,
                    "Property", GetName(),
                    __FILE__, __LINE__);
  return isValid;
}

namespace {
  void syncEventHistory(Core::HWContext &hwc) {
    Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(hwc.getThreadInfo().getActiveEvents());
    // On first available folder initial a SW/HW syncronization.  
    //  This flushes an Tag-event throught the Hw Fifo and waits for this thread to see it.
    //  This assures all other events that occured prior to this sync-point have been seen/recorded also.
    for(int i(0); i<activeEvents.size(); i++)
      if (activeEvents[i] != 0) {
        activeEvents[i]->syncronizeHistory(hwc);
        break;
      }
  }
}

void SYSTEM_PHX_PR_SYNC_CLEAR_TRIGGER::Write(utl_IPinML const &pins, int const &value)
{
  // only SYSTRIGIn can control triggers state
  SysSyncReference *const syncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1)); // return current active phxsyncref
  if (!syncRef)
    return; // TODO error is no active synctable?

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  syncEventHistory(hwc);

  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    StringS const &syncRefName(prTrigInSyncRefLastConnected->GetCache(pinItr->GetInstance()));
    if (syncRefName.Length()) {
      try {
        syncRef->clearHistory(*pinItr, syncRefName);
      }
      UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, GetName());
    }
  }
}

void SYSTEM_PHX_PR_SYNC_READ_TRIGGER::Read(utl_IPinML const &pins, BoolM1D &value)
{
  // only SYSTRIGIn can control triggers state
  SysSyncReference *const syncRef(SysSyncReferenceMgr::Instance()->GetSyncReference(-1)); // return current active phxsyncref
  if (!syncRef)
    return; // TODO error is no active synctable?

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  syncEventHistory(hwc);

  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    if (SYSTEM_PHX_DRIVER::GetHWTypeSYSTRIGIn() != pinItr->GetHardwareType()) {
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin. Pins must be of type SYSTRIGIN",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(),
                      __FILE__, __LINE__);
      return;
    }
    
  if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {    
      // Warn if clearing trigger out of context
      if(SysPRTrigInStatus->GetCache(pinItr->GetInstance()) == CONNECT_OFF) {
        std::ostringstream errMsg;
        errMsg << "No Sync Reference has been selected for the pin. Call ConnectSyncRef() first" 
               << "\nPins: "      << *sysPropMgr->GetCurrentPins() 
               << "\nProperty: " << GetName();
        UTL_ReportExtValidationWarning(errMsg.str().c_str());
        return;
      }
    }
  }

    StringS const &syncRefName(prTrigInSyncRefLastConnected->GetCache(pinItr->GetInstance()));
    try {
      *valueItr = (!syncRefName.Length()) ? false : syncRef->hasOccured(*pinItr, syncRefName);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(*pinItr, GetName());
  }
}

bool SYSTEM_PR_CONNECT_PIN_SETUP_PHX::Validate(UTL_GENERIC_STRUCT const &value) const
{
  bool valid = false;
  SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val(static_cast<SYSTEM_CONNECT_PIN_SETUP_STRUCT const &>(value));

  // Pins are UTL_VOIDS on DisconnectAll
  if (val.Task == SYSTEM_DISCONNECT_ALL_TASK)
    return true;

  PinML pins1(val.Pins1), pins2(val.Pins2);
  if (pins1.Valid() && pins2.Valid()) {
    if (pins1.GetNumPins() == pins2.GetNumPins() ||
        pins1.GetNumPins() == 1 || pins2.GetNumPins() == 1) {
      if (val.Task == SYSTEM_DISCONNECT_PIN_TASK)
        valid = true;
      else {
        // Valid mode values are between 0 and SYS_MODE_LAST/SYS_PATH_LAST
        // Warning: Assuming start at index 0 and last index is SYS_MODE_LAST/SYS_PATH_LAST
        if (val.Mode1 >= 0 && val.Mode1 < SYS_MODE_LAST &&
            val.Mode2 >= 0 && val.Mode2 < SYS_MODE_LAST) {
          if (val.Path1 >= 0 && val.Path1 < SYS_PATH_LAST &&
              val.Path2 >= 0 && val.Path2 < SYS_PATH_LAST)
            valid = true;
          else
            UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid Path", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        else
          UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid Mode", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
    }
    else
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid Pin numbers", NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
  else
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin", NO_SITES, UTL_VOID, __FILE__, __LINE__);
  return valid;
}

void SYSTEM_PR_CONNECT_PIN_SETUP_PHX::Write(UTL_GENERIC_STRUCT const &value)
{
  SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val(static_cast<SYSTEM_CONNECT_PIN_SETUP_STRUCT const &>(value));

  if (val.Task == SYSTEM_DISCONNECT_ALL_TASK) {
    SysDisconnectAll(val);
    return;
  }

  UTL_SYS_CONNECTION_MANAGER *connMgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
#ifdef SYSTEM_PHX_DEBUG_FLAG
  printBusUsage("Start of connect");
  connMgr->DumpConnection(-1);
#endif

  const PinML &pins1(val.Pins1), &pins2(val.Pins2);

  const utl_IPinML &IPins1 = UTL_GetInternalPinML(pins1);
  const utl_IPinML &IPins2 = UTL_GetInternalPinML(pins2);

  const int thctlType = SYSTEM_PHX_DRIVER::GetHWTypeTHCTL();
  const int vtrefType = SYSTEM_PHX_DRIVER::GetHWTypeVTREF();
  const bool skipPin1 = IPins1.GetHWTypes().Contains(thctlType) | IPins1.GetHWTypes().Contains(vtrefType);
  const bool skipPin2 = IPins2.GetHWTypes().Contains(thctlType) | IPins2.GetHWTypes().Contains(vtrefType);

  if (val.Task == SYSTEM_DISCONNECT_PIN_TASK) {
    sysDisconnect(val);
    return;
  }

  SYSConnectPathS path1(val.Path1), path2(val.Path2);
  SYSConnectModeS mode1(val.Mode1), mode2(val.Mode2);
  const bool isReplacePath1 = path1 == SYS_PATH_INSTRUMENT_REPLACE;
  const bool isReplacePath2 = path2 == SYS_PATH_INSTRUMENT_REPLACE;
  const bool isReplacePath = isReplacePath1 || isReplacePath2;
  const int num_pins1 = pins1.GetNumPins();
  const int num_pins2 = pins2.GetNumPins();
  int stistatus = 0;
  UnsignedM1D connID1(num_pins1, 0), connID2(num_pins2, 0);
  UnsignedM1D connPoints1(num_pins1, 0), connPoints2(num_pins2, 0);

  // Reserve space for 5 connections:
  UnsignedM1D tmpCNum1(num_pins1, 1);
  // for thctl or vtref, it will skip ReadProperty(), so connect_x.ConnectionPoints will not be updated,
  // but getBestConnection() requires both ConnectionPoint1 and ConnectPoint2 to be non-zero to get a valid connection,
  // so use a non-zero value instead of UTL_ABUS_DISCONNECTED as the ConnectionPoint for thctl or vtref
  UnsignedM2D tmpCPts1(num_pins1, 5, skipPin1 ? 2 : UTL_ABUS_DISCONNECTED);
  UnsignedM2D tmpCID1(num_pins1, 5, 3);
  UTL_ABUS_CONNECT_QUERY_STRUCT connect_1(path1, mode1, tmpCPts1, tmpCNum1, tmpCID1, getRefPins1(val));

  // Reserve space for 5 connections:
  UnsignedM1D tmpCNum2(num_pins2, 4);
  // Same situation as tmpCPts1
  UnsignedM2D tmpCPts2(num_pins2, 5, skipPin2 ? 5 : UTL_ABUS_DISCONNECTED);
  UnsignedM2D tmpCID2(num_pins2, 5, 6);
  UTL_ABUS_CONNECT_QUERY_STRUCT connect_2(path2, mode2, tmpCPts2, tmpCNum2, tmpCID2, getRefPins2(val));

  UTL_PROPERTY_MANAGER *propMgr1, *propMgr2;
  int connProp1, connProp2, queryProp1, queryProp2;
  if (!modeToPropMgr(mode1, propMgr1, connProp1, queryProp1)) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Failed to convert connection mode",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }
  if(!skipPin1) {
  propMgr1->ReadProperty(queryProp1, pins1, connect_1);
#ifdef SYSTEM_PHX_DEBUG_FLAG
  print(connect_1, propMgr1->GetGenericDriverName());
#endif
  }

   if (!modeToPropMgr(mode2, propMgr2, connProp2, queryProp2)) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Failed to convert connection mode",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }
  if(!skipPin2) {
  propMgr2->ReadProperty(queryProp2, pins2, connect_2);
#ifdef SYSTEM_PHX_DEBUG_FLAG
  print(connect_2, propMgr2->GetGenericDriverName());
#endif
  }

  // Check for valid pin counts. 1 to 1, 1 to many, many to 1, many to many
  // If many to many is used, then the number of pins must be equal. (DONE IN VALIDATE)
  const int pin_num1 = connect_1.ConnectionNum.GetSize(); // Sized by number of pins
  const int pin_num2 = connect_2.ConnectionNum.GetSize(); // Sized by number of pins
  int conn_num1 = 0;
  int conn_num2 = 0;
  unsigned cp1 = 0;
  unsigned cp2 = 0;
  // Best connection identifiers
  int cindex1 = -1;
  int cindex2 = -1;
  int cmismatch = -1;
  int failed_connections = 0;
  unsigned usage1 = 0;
  unsigned usage2 = 0;
  unsigned current_usage = 0;
  int prev_conn1 = connMgr->GetPinConnectionNum(pins1);
  int prev_conn2 = connMgr->GetPinConnectionNum(pins2);
  int toBeReplacedConnIdx(-1);
  if (isReplacePath) { // find an exsiting connection that can be replaced by requested connection
    for (int i = 0; i < connMgr->GetConnectionNum(); ++i) {
        UTL_SYS_CONNECTION conn = connMgr->GetConnection(i);
        if (isReplacePath1 && isReplacePath2) {
            if (conn.GetPath1() == SYS_PATH_INSTRUMENT_REPLACE && conn.GetPath2() == SYS_PATH_INSTRUMENT_REPLACE) {
                toBeReplacedConnIdx = i;
                break;
            }
        }
        else if (isReplacePath1) {
            if ((conn.GetPath1() == SYS_PATH_INSTRUMENT_REPLACE && conn.GetPin2() == pins2) ||
                (conn.GetPath2() == SYS_PATH_INSTRUMENT_REPLACE && conn.GetPin1() == pins2)  )
            {
                toBeReplacedConnIdx = i;
                break;
            }
        }
        else if (isReplacePath2) {
            if ((conn.GetPath1() == SYS_PATH_INSTRUMENT_REPLACE && conn.GetPin2() == pins1) ||
                (conn.GetPath2() == SYS_PATH_INSTRUMENT_REPLACE && conn.GetPin1() == pins1)  )
            {
                toBeReplacedConnIdx = i;
                break;
            }
        }
    }

    if (toBeReplacedConnIdx >= 0) {
        UTL_SYS_CONNECTION conn = connMgr->GetConnection(toBeReplacedConnIdx);
        if (conn.GetPin1() == pins1 || conn.GetPin2() == pins1)
            prev_conn1--;
        if (conn.GetPin1() == pins2 || conn.GetPin2() == pins2)
            prev_conn2--;
    }
  }

  utl_IPinMLIter piter1, piter2;
  utl_IRUnsignedM1DIter cniter1, cniter2;

  // Some pins can collide with previous pins.  These keep track of usage
  // of earlier best connections.
  // unsigned prev_usage1 = 0;
  //unsigned prev_usage2 = 0;
  unsigned prev_usage1[UTL_SYS_BUS_NUM] = {}; //zero-initialization
  unsigned prev_usage2[UTL_SYS_BUS_NUM] = {}; //zero-initialization
  unsigned prev_usage_sys = 0;

  //###########################################################################
  // Loop to see if there are any errors
  //###########################################################################
  if (pin_num1 == 1 && pin_num2 == 1) {
    const int p1 = 0;
    const int p2 = 0;

    Cosmos::BitMask processedInstances;
    int instance(-1);
    for (piter1 = IPins1.Begin(), piter2 = IPins2.Begin(); !(piter1.End() || piter2.End()) && !processedInstances[instance = piter1->GetInstance()]; ++piter1, ++piter2) {
      processedInstances += instance;

      const SITE s1 = piter1->GetSite();
      const SITE s2 = piter2->GetSite();
      conn_num1 = connect_1.ConnectionNum[s1][p1];  // number of connections
      conn_num2 = connect_2.ConnectionNum[s2][p2];

      const int slot1(piter1->GetBoardSlot());
      const int slot2(piter2->GetBoardSlot());  

      UTL_SYS_BUS bus1 = SlotToBus(slot1);
      UTL_SYS_BUS bus2 = SlotToBus(slot2);

      int thctlSlot1 = getThctlSlotFromSlot(slot1);
      int thctlSlot2 = getThctlSlotFromSlot(slot2);

      // if any of the 2 pins is a dmm then save the thctl slot of the other pin.
      // Need to use it later when connecting to the meter.
      int hwType1(piter1->GetHardwareType());
      if (hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A() ||
          hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A() ||
          hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A()) {
        _dmmThctlSlot=thctlSlot2;
        thctlSlot1 = thctlSlot2;
         bus1 = bus2;
      }
      int hwType2(piter2->GetHardwareType());
      if (hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A() ||
          hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A() ||
          hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A()) {
        _dmmThctlSlot=thctlSlot1;
        thctlSlot2=thctlSlot1;
        bus2 = bus1;
      }

       if (s1 != s2) {
        printf("1-1p########## ERROR ########## - Sites got out of sync!\n");
        ++failed_connections;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Connection sites out of sync",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
      }

      if (!conn_num1 || !conn_num2) {
        ++failed_connections;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Inconsistent connection counts",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
      }

      // If there is a previous connection on a pin, then usage is disregarded, so set it to 0
      usage1 = (prev_conn1) ? (connMgr->GetBusUsage(bus1) | prev_usage1[bus1]) : 0;
      usage2 = (prev_conn2) ? (connMgr->GetBusUsage(bus2) | prev_usage2[bus2]) : 0;
      current_usage = (prev_conn1 && prev_conn2) ?
        (connMgr->GetBusUsage(UTL_SYS_BUS_SYSTEM_ABUS) | prev_usage_sys) : 0;
      getBestConnection(s1, s2, p1, p2, connect_1, connect_2,
                        usage1 | prev_usage1[bus1], usage2 | prev_usage2[bus2],
                        (bus1 == bus2) ? 0 : current_usage,
                        cindex1, cindex2, cmismatch);

      // Check if a valid connection was found.
      if (cindex1 == -1) {
        ++failed_connections;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "No valid connection found",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
      }

      usage1 = connect_1.ConnectionPoints[s1][p1][cindex1];
      usage2 = connect_2.ConnectionPoints[s2][p2][cindex2];
      prev_usage1[bus1] |= usage1;
      prev_usage2[bus2] |= usage2;
      prev_usage_sys |= (bus1 == bus2) ? 0 : (usage1 | usage2);
    }
  }
  else { // Handle multi pin cases
  }

  //################################################################################
  //       OPTIMIZED FOR ONE PIN TO ONE PIN
  //################################################################################
  if (pin_num1 == 1 && pin_num2 == 1) {
    const int p1 = 0;
    const int p2 = 0;

#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("Single-Single connection\n");
#endif

    std::set<int> rsrcUsedSet;
    for (piter1 = IPins1.Begin(), piter2 = IPins2.Begin(); !(piter1.End() || piter2.End()); ++piter1, ++piter2) {
      if (0 == rsrcUsedSet.count(piter1->GetInstance())) // for shared pin, process a single resource only once
        rsrcUsedSet.insert(piter1->GetInstance());
      else
        continue; // the resource have been processed

      // A lot of these are just to support print statements.
      const SITE s1 = piter1->GetSite();
      const SITE s2 = piter2->GetSite();
      conn_num1 = connect_1.ConnectionNum[s1][p1];  // number of connections
      conn_num2 = connect_2.ConnectionNum[s2][p2];
      const int instance1 = piter1->GetInstance();
      const int channel1 = piter1->GetBoardChannel();
      const int instance2 = piter2->GetInstance();
      const int channel2 = piter2->GetBoardChannel();
      const int slot1(piter1->GetBoardSlot());
      const int slot2(piter2->GetBoardSlot());

      int cage1 = SlotToCage(slot1);
      int cage2 = SlotToCage(slot2);

      UTL_SYS_BUS bus1 = SlotToBus(slot1);
      UTL_SYS_BUS bus2 = SlotToBus(slot2);

      int thctlSlot1 = getThctlSlotFromSlot(slot1);
      int thctlSlot2 = getThctlSlotFromSlot(slot2);

      // if any of the 2 pins is a dmm then save the thctl slot of the other pin.
      // Need to use it later on when connecting the instrument to the meter.
      const int hwType1(piter1->GetHardwareType());
      if (hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A() ||
          hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A() ||
          hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A()) {
        _dmmThctlSlot=thctlSlot2;
        thctlSlot1 = thctlSlot2;
         bus1 = bus2;
         cage1 = cage2;
      }
      const int hwType2(piter2->GetHardwareType());
      if (hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A() ||
          hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A() ||
          hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A()) {
        _dmmThctlSlot=thctlSlot1;
        thctlSlot2=thctlSlot1;
        bus2 = bus1;
        cage2 = cage1;
      }

      // If there is a previous connection on a pin, then usage is disregarded, so set it to 0
      // NOTE:
      //   Rather than calling getBestConnection a second time, the index of
      //   the best connection could be stored in the
      //   UTL_ABUS_CONNECT_QUERY_STRUCT either as a new member, or replacing
      //   the value in ConnectionNum.
      usage1 = (prev_conn1) ? connMgr->GetBusUsage(bus1) : 0;
      usage2 = (prev_conn2) ? connMgr->GetBusUsage(bus2) : 0;
      current_usage = (prev_conn1 || prev_conn2) ? connMgr->GetBusUsage(UTL_SYS_BUS_SYSTEM_ABUS) : 0;
      getBestConnection(s1, s2, p1, p2, connect_1, connect_2, usage1, usage2,
                        (bus1 == bus2) ? 0 : current_usage,
                        cindex1, cindex2, cmismatch);
      if (cindex1 == -1) { // This shouldn't happen since previous call should have returned on error
        ++failed_connections;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "No valid connection found",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
      }

      //======================================================================
      // cindex1 and cindex2 contain the best or only connection
      //======================================================================
      const unsigned cp1 = connect_1.ConnectionPoints[s1][p1][cindex1];
      const unsigned cp2 = connect_2.ConnectionPoints[s2][p2][cindex2];
      const unsigned cid1 = connect_1.ConnectionID[s1][p1][cindex1];
      const unsigned cid2 = connect_2.ConnectionID[s2][p2][cindex2];

#ifdef SYSTEM_PHX_DEBUG_FLAG
      printf("Connection is site %d is %x using %s Property Manager to %x using %s Property Manager\n", s1, cp1, propMgr1->GetGenericDriverName(), cp2, propMgr2->GetGenericDriverName());
#endif

      // Set the local cage usage first
      connPoints1[s1][p1] = cp1;
      connID1[s1][p1] = cid1;
      connMgr->AddBusUsage(bus1, cp1);

      connPoints2[s2][p2] = cp2;
      connID2[s2][p2] = cid2;
      connMgr->AddBusUsage(bus2, cp2);

      // Check for System Abus connection need.  Can't connect cal bus here.
      if (bus1 != bus2) {
        connMgr->AddBusUsage(UTL_SYS_BUS_SYSTEM_ABUS, cp1 | cp2);
        if (cage1 != cage2) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
          printf ("**********************************************************************\n");
          printf ("System Bus Connection: from slot %d to %d using lines 0x%0x to 0x%0x\n", thctlSlot1, thctlSlot2, cp1, cp2);
#endif
          stistatus =
            connectSysBus(thctlSlot1, cp1) & // Need to connect the IMA
            connectSysBus(thctlSlot2, cp2);  // Analog Bus if different cage
#ifdef SYSTEM_PHX_DEBUG_FLAG
          printf ("**********************************************************************\n");
#endif
        }
      }
#ifdef SYSTEM_PHX_DEBUG_FLAG
      printf("Connection site %d is %x using %s Property Manager to %x using %s Property Manager\n", s1, cp1, propMgr1->GetGenericDriverName(), cp2, propMgr2->GetGenericDriverName());
      printf("Pin1 instance %d, channel %d, slot %d to Pin2 instance %d, channel %d, slot %d\n", instance1, channel1, slot1, instance2, channel2, slot2);
#endif
    } // pin loop

    if (toBeReplacedConnIdx >= 0) {
        connMgr->DeleteConnection(toBeReplacedConnIdx);
    }
    // Everything should be all set. If there were no failed connections
    connMgr->AddConnection(pins1, pins2, path1, path2, mode1, mode2,
                           connID1, connID2, connPoints1, connPoints2,
                           ActiveSites, false, connect_1.RefPins, connect_2.RefPins);
  }
  else { // Handle all other multi pin cases for now.
  }

  // At this point, take the connect1 and connect2 and see if there are
  // logical connections.  i.e. Abus1 to Abus1 or CalBus to Calbus, or Abus to
  // CalBus.  If there is, write to the <DEVICE>_PR_ABUS_CONNECT_SETUP
  // properties of the appropriate property manager for each end of the
  // connection, and then do the backplane connections if necessary.
  if ((path1 == SYS_PATH_DUT) && (mode1 == SYS_MODE_ABUS) && (mode2 == SYS_DMM_MODE_MEASURE_V || mode2 == SYS_DMM_MODE_MEASURE_I))
  {
	  isDmmToDut = true;
	  propMgr1->WriteProperty(connProp1, pins1,
							  UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path1, mode1, connID1, connPoints1, UTL_VOID, connect_1.RefPins));
	  propMgr2->WriteProperty(connProp2, pins2,
	                          UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path2, mode2, connID2, connPoints2, UTL_VOID, connect_2.RefPins));
  }
  else if ((path2 == SYS_PATH_DUT) && (mode2 == SYS_MODE_ABUS) && (mode1 == SYS_DMM_MODE_MEASURE_V || mode1 == SYS_DMM_MODE_MEASURE_I))
  {
	  isDmmToDut = true;
	  propMgr2->WriteProperty(connProp2, pins2,
							  UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path2, mode2, connID2, connPoints2, UTL_VOID, connect_2.RefPins));
	  propMgr1->WriteProperty(connProp1, pins1,
	                          UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path1, mode1, connID1, connPoints1, UTL_VOID, connect_1.RefPins));
  }
  else if(skipPin1 || skipPin2)
  {
	  isDmmToDut = false;
	  if(!skipPin1) {
		  propMgr1->WriteProperty(connProp1, pins1,
				  UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path1, mode1, connID1, connPoints1, UTL_VOID, connect_1.RefPins));
	  }else {
		  propMgr2->WriteProperty(connProp2, pins2,
				  UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path2, mode2, connID2, connPoints2, UTL_VOID, connect_2.RefPins));
	  }


  } else
  {
	  isDmmToDut = false;
	  propMgr1->WriteProperty(connProp1, pins1,
							  UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path1, mode1, connID1, connPoints1, UTL_VOID, connect_1.RefPins));
	  propMgr2->WriteProperty(connProp2, pins2,
							  UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_CONNECT_TASK, path2, mode2, connID2, connPoints2, UTL_VOID, connect_2.RefPins));
  }
  int connSaved = connMgr->GetConnectionNum();

#ifdef SYSTEM_PHX_DEBUG_FLAG
  printBusUsage("End of connect");
  connMgr->DumpConnection(-1);
#endif
}

const PinML& SYSTEM_PR_CONNECT_PIN_SETUP_PHX::getRefPins1(SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val)
{
  switch (val.Mode1) {
  case SYS_VI_MODE_SE:               // Single-ended for VIs
  case SYS_VI_MODE_DIFF:             // Differential for VIs
  case SYS_VI_MODE_DIFF_HIGH:        // Differential 2 high sense lines for VIs
  case SYS_VI_MODE_DIFF_CME_HIGH:    // Differential common mode error on the high sense line for VIs
    // Save the Property Mgr prt and property for connect WriteProperty.
    return val.RefPins;
  case SYS_VI_MODE_LOCAL:            // Local
  case SYS_VI_MODE_REMOTE:           // Remote
  case SYS_VI_MODE_REMOTE_HIZ:       // Remote with high impedance
  case SYS_VI_MODE_VM:               // Voltmeter
  default:
    return UTL_VOID;
  }
  return UTL_VOID;    
}

const PinML& SYSTEM_PR_CONNECT_PIN_SETUP_PHX::getRefPins2(SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val)
{
  switch (val.Mode2) {
  case SYS_VI_MODE_SE:               // Single-ended for VIs
  case SYS_VI_MODE_DIFF:             // Differential for VIs
  case SYS_VI_MODE_DIFF_HIGH:        // Differential 2 high sense lines for VIs
  case SYS_VI_MODE_DIFF_CME_HIGH:    // Differential common mode error on the high sense line for VIs
    // Save the Property Mgr prt and property for connect WriteProperty.
    return val.RefPins;
  case SYS_VI_MODE_LOCAL:            // Local
  case SYS_VI_MODE_REMOTE:           // Remote
  case SYS_VI_MODE_REMOTE_HIZ:       // Remote with high impedance
  case SYS_VI_MODE_VM:               // Voltmeter
  default:
    return UTL_VOID;
  }
  return UTL_VOID;
}

int SYSTEM_PR_CONNECT_PIN_SETUP_PHX::modeToPropMgr(SYSConnectModeS mode, UTL_PROPERTY_MANAGER *&propMgr, int &connProp, int &queryProp)
{
  switch (mode) {
  case SYS_DSP_MODE_SE:              // Single-ended
  case SYS_DSP_MODE_SE_SHORTED:      // Single-ended on two analog bus lines
  case SYS_DSP_MODE_DIFF:            // Differential
  case SYS_DSP_MODE_DIFF_SHORTED:    // Differential on four lines
  case SYS_DSP_MODE_DIFF_AC:         // AC differential
  case SYS_DSP_MODE_DIFF_AC_SHORTED: // AC differential on four lines
  case SYS_DSP_MODE_PSEUDO_DIFF:     // Pseudo-differential
    // Save the Property Mgr prt and property for connect WriteProperty.
    propMgr = dspPropMgr;
    connProp  = UTL_DSP_PR_ABUS_CONNECT_SETUP;
    queryProp = UTL_DSP_PR_ABUS_CONNECT_QUERY;
    return 1;

  case SYS_VI_MODE_LOCAL:            // Local
  case SYS_VI_MODE_REMOTE:           // Remote
  case SYS_VI_MODE_REMOTE_HIZ:       // Remote with high impedance
  case SYS_VI_MODE_VM:               // Voltmeter
  case SYS_VI_MODE_SE:               // Single-ended for VIs
  case SYS_VI_MODE_DIFF:             // Differential for VIs
  case SYS_VI_MODE_DIFF_HIGH:        // Differential 2 high sense lines for VIs
  case SYS_VI_MODE_DIFF_CME_HIGH:    // Differential common mode error on the high sense line for VIs
    // Save the Property Mgr prt and property for connect WriteProperty.
    propMgr = viPropMgr;
    connProp  = VI_PR_ABUS_CONNECT_SETUP;
    queryProp = VI_PR_ABUS_CONNECT_QUERY;
    return 1;

  case SYS_DIGITAL_MODE_SE_SHORTED:
    propMgr = digitalPropMgr;
    connProp  = DIGITAL_PR_ABUS_CONNECT_SETUP;
    queryProp = DIGITAL_PR_ABUS_CONNECT_QUERY;
    return 1;

  case SYS_DMM_MODE_MEASURE_V:       // Measure voltage
  case SYS_DMM_MODE_MEASURE_I:       // Measure current
  case SYS_DMM_MODE_MEASURE_R2W:     // Measure resistance: 2-wire
  case SYS_DMM_MODE_MEASURE_R4W:     // Measure resistance: 4-wire
  case SYS_MODE_ABUS:                // For DUT connections. will use the SDU to connect the DUT.
    // Save the Property Mgr prt and property for connect WriteProperty.
    propMgr = sysPropMgr;
    connProp  = SYSTEM_PR_ABUS_CONNECT_SETUP;
    queryProp = SYSTEM_PR_ABUS_CONNECT_QUERY;
    return 1;

  case SYS_TAILOR_MODE_LOCAL:        // Local
  case SYS_TAILOR_MODE_REMOTE:       // Remote
    // Save the Property Mgr prt and property for connect WriteProperty.
    propMgr = tailorPropMgr;
    connProp  = TAILOR_PR_ABUS_CONNECT_SETUP;
    queryProp = TAILOR_PR_ABUS_CONNECT_QUERY;
    return 1;
  default:
    break;
  }
  return 0;
}

//=============================================================================
// FIND THE BEST CONNECTION
//
// The best connection is the first connection found that has the smallest mismatch.
// The mismatch is the OR of the connection points minus the AND of the points.  A
// perfect match will result in 0 mismatch
//=============================================================================
void SYSTEM_PR_CONNECT_PIN_SETUP_PHX::getBestConnection(SITE s1, SITE s2, int p1, int p2, UTL_ABUS_CONNECT_QUERY_STRUCT &connect_1, UTL_ABUS_CONNECT_QUERY_STRUCT &connect_2, unsigned int usage1, unsigned int usage2, unsigned int usage_sys, int &cindex1, int &cindex2, int &cmismatch)
{
  int tmismatch = 0;
  int conn_num1 = connect_1.ConnectionNum[s1][p1];
  int conn_num2 = connect_2.ConnectionNum[s2][p2];
  cindex1 = -1;
  cindex2 = -1;
  cmismatch = 10000; // Not magic, just bigger than 32 so anything calculated is less
  for (int ci1 = 0; ci1 < conn_num1; ++ci1){
    for (int ci2 = 0; ci2 < conn_num2; ++ci2){
      unsigned int cp1 = connect_1.ConnectionPoints[s1][p1][ci1];
      unsigned int cp2 = connect_2.ConnectionPoints[s2][p2][ci2];

      // If there is a valid connection
      //   - Matching lines and lines not already in use
      if ((cp1 & cp2) && !(cp1 & usage1) && !(cp2 & usage2) &&
          !((cp1 | cp2) & usage_sys)) {
        unsigned data = ((cp1 | cp2) & ~(cp1 & cp2));
        for (tmismatch = 0; data; data &= data - 1)
          ++tmismatch;

        // Check for a previous best match and compare
        if (cindex1 != -1) {
          if (tmismatch < cmismatch){ // New smaller than previous
            // New best match
            cindex1 = ci1;
            cindex2 = ci2;
            cmismatch = tmismatch;
          }
        }
        else { // No previous best match
          // New best match
          cindex1 = ci1;
          cindex2 = ci2;
          cmismatch = tmismatch;
        }
      }
    }
  }
}

// The following 2 functions connects and disconnect the ANALOGOUT1-4 on the SSBA
// For PHX this function will get called only to connect ANALOG IMA (the 2 pins are in different cages). Not supported on VTAP.
int SYSTEM_PR_CONNECT_PIN_SETUP_PHX::connectSysBus(int thctlSlot, unsigned cp)
{
  if (isVTAP)
    return 0;
  int stistatus = 0;
  const unsigned int segment = 2; // THC FPGA is in bus seg 2
  unsigned int data =0;

  if (cp & UTL_ABUS_1) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("\tconnect IMA abus1 to thctl Slot %d\n", thctlSlot);
#endif
    data |= (1 << THCTL::SEG2::THC::TH_DC_ABUS_R_BAB1_DAB1_OFFSET) | THCTL::SEG2::THC::TH_DC_ABUS_R_BAB1_DAB1_WE;
  }
  if (cp & UTL_ABUS_2) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("\tconnect IMA abus2 to thctl Slot %d\n", thctlSlot);
#endif
    data |= (1 << THCTL::SEG2::THC::TH_DC_ABUS_R_BAB2_DAB2_OFFSET) | THCTL::SEG2::THC::TH_DC_ABUS_R_BAB2_DAB2_WE;
  }
  if (cp & UTL_ABUS_3) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("\tconnect IMA abus3 to thctl Slot %d\n", thctlSlot);
#endif
    data |= (1 << THCTL::SEG2::THC::TH_DC_ABUS_R_BAB3_DAB3_OFFSET) | THCTL::SEG2::THC::TH_DC_ABUS_R_BAB3_DAB3_WE;
  }
  if (cp & UTL_ABUS_4) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("\tconnect IMA abus4 to thctl Slot %d\n", thctlSlot);
#endif
    data |= (1 << THCTL::SEG2::THC::TH_DC_ABUS_R_BAB4_DAB4_OFFSET) | THCTL::SEG2::THC::TH_DC_ABUS_R_BAB4_DAB4_WE;
  }
  //SysWrite(hwc, THCTL::SEG2::THC::TH_DC_ABUS, data); // write to HW
  sysWriteReg(THCTL::SEG2::THC::TH_DC_ABUS, thctlSlot, 2, data);

#ifdef SYSTEM_PHX_DEBUG_FLAG
  printf ("**********************************************************************\n");
#endif
  return stistatus;
}

int SYSTEM_PR_CONNECT_PIN_SETUP_PHX::disconnectSysBus(int thctlSlot, unsigned cp)
{
  if (isVTAP)
    return 0;
  int stistatus = 0;
  const unsigned int segment = 2; // THC FPGA is in bus seg 2
  unsigned int data =0;

  if (cp & UTL_ABUS_1) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("\tdisconnect IMA abus1 to thctl Slot %d\n", thctlSlot);
#endif
    data |=  THCTL::SEG2::THC::TH_DC_ABUS_R_BAB1_DAB1_WE ; // close BAB1_DAB1
  }
  if (cp & UTL_ABUS_2) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("\tdisconnect IMA abus2 to thctl Slot %d\n", thctlSlot);
#endif
    data |=  THCTL::SEG2::THC::TH_DC_ABUS_R_BAB2_DAB2_WE ; // close BAB2_DAB2
  }
  if (cp & UTL_ABUS_3) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("\tdisconnect IMA abus3 to thctl Slot %d\n", thctlSlot);
#endif
    data |=  THCTL::SEG2::THC::TH_DC_ABUS_R_BAB3_DAB3_WE ; // close BAB3_DAB3
  }
  if (cp & UTL_ABUS_4) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("\tdisconnect IMA abus4 to thctl Slot %d\n", thctlSlot);
#endif
    data |=  THCTL::SEG2::THC::TH_DC_ABUS_R_BAB4_DAB4_WE ; // close BAB4_DAB4
   }
  //SysWrite(hwc, THCTL::SEG2::THC::TH_DC_ABUS, data); // write to HW
  sysWriteReg(THCTL::SEG2::THC::TH_DC_ABUS, thctlSlot, 2, data);

  return stistatus;
}

//=============================================================================
//    DISCONNECT
//=============================================================================
void SYSTEM_PR_CONNECT_PIN_SETUP_PHX::sysDisconnect(SYSTEM_CONNECT_PIN_SETUP_STRUCT const &val)
{
  UTL_SYS_CONNECTION_MANAGER *connMgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
#ifdef SYSTEM_PHX_DEBUG_FLAG
  printBusUsage("Start of disconnect");
  connMgr->DumpConnection(-1);
#endif

  // Make sure there are some connections to disconnect
  int conn_saved = connMgr->GetConnectionNum();
  if (!conn_saved) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf ("sysDisconnect: No connections logged to disconnect\n");
#endif
    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
    {
      std::ostringstream errMsg;
      errMsg << "No existing connection for SYS.Disconnect()" 
             << "\nPins1: " << val.Pins1
             << "\nPins2: " << val.Pins2;
      UTL_ReportExtValidationWarning(errMsg.str().c_str());
    }
    return;
  }
#ifdef SYSTEM_PHX_DEBUG_FLAG
  printf ("sysDisconnect.  There are %d connections to check\n", conn_saved);
#endif

  UTL_PROPERTY_MANAGER *propMgr1, *propMgr2;
  int connProp1, connProp2, queryProp1, queryProp2;

  SYSConnectPathS tmpPath1, tmpPath2;
  SYSConnectModeS tmpMode1, tmpMode2;
  UnsignedM1D tmpConnectionID1, tmpConnectionID2;
  UnsignedM1D tmpConnectionPoints1, tmpConnectionPoints2;

  int conn_index = 0;
  int conn_match = -1;
  bool found = false;
  int stistatus = 0;

  utl_IPinMLIter piter1, piter2;
  //UTL_SYS_CONNECTION conn = connMgr->GetConnection(0);

  // For each connection, look for a matching set of pin lists
  // Search backwards so we can remove connections without restarting the search

  bool noMatch = true;
  for (int conn_index = conn_saved; conn_index; --conn_index)
  {
    found = false;
    UTL_SYS_CONNECTION conn = connMgr->GetConnection(conn_index - 1);

    if (val.Task == SYSTEM_DISCONNECT_CPMU_PIN_TASK)
    {
      if ((conn.GetCpmuConnection()) && (val.Pins2 == conn.GetPin2()))
          found = true;
    }
    else if ((val.Pins1 == conn.GetPin1() && val.Pins2 == conn.GetPin2()) ||
             (val.Pins1 == conn.GetPin2() && val.Pins2 == conn.GetPin1()))
    {
      // Regular user connection
      found = true;
    }
    //may pass the refPin to disconnect. Deduce the testPin from refPin
    else if ((val.Pins1 == conn.GetPin1() && val.Pins2 == conn.GetRefPin2()) ||
             (val.Pins2 == conn.GetPin1() && val.Pins1 == conn.GetRefPin2()) ||
             (val.Pins1 == conn.GetPin2() && val.Pins2 == conn.GetRefPin1()) ||
             (val.Pins2 == conn.GetPin2() && val.Pins1 == conn.GetRefPin1()) )
    {
      // Regular user connection
      found = true;
    }

    if (found)
    {
      noMatch = false;
      conn_match = conn_index - 1;
      Disconnect(conn, conn_match);
#ifdef SYSTEM_PHX_DEBUG_FLAG
      printf("Found connection to disconnect.  Index = %d\n", conn_index - 1);
#endif
    }
  }

  if (noMatch && UTL_DRIVER_MANAGER::IsExtendedValidation())
  {
    std::ostringstream errMsg;
    errMsg << "No existing connection for SYS.Disconnect()" 
           << "\nPins1: " << val.Pins1
           << "\nPins2: " << val.Pins2;
    UTL_ReportExtValidationWarning(errMsg.str().c_str());
  }

#ifdef SYSTEM_PHX_DEBUG_FLAG
  printBusUsage("End of disconnect");
  connMgr->DumpConnection(-1);
#endif
}

//=============================================================================
//    DISCONNECT
//=============================================================================

void SYSTEM_PR_CONNECT_PIN_SETUP_PHX::Disconnect(const UTL_SYS_CONNECTION& conn, int conn_index)
{
  UTL_SYS_CONNECTION_MANAGER *connMgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
#ifdef SYSTEM_PHX_DEBUG_FLAG
  printBusUsage("Start of disconnect");
  connMgr->DumpConnection(-1);
#endif

  UTL_PROPERTY_MANAGER *propMgr1, *propMgr2;
  int connProp1, connProp2, queryProp1, queryProp2;

  SYSConnectPathS tmpPath1, tmpPath2;
  SYSConnectModeS tmpMode1, tmpMode2;
  UnsignedM1D tmpConnectionID1, tmpConnectionID2;
  UnsignedM1D tmpConnectionPoints1, tmpConnectionPoints2;

  int conn_match = -1;
  bool found = false;
  int stistatus = 0;

  utl_IPinMLIter piter1, piter2;
  //UTL_SYS_CONNECTION conn = connMgr->GetConnection(0);

  //----------------------------------------------------------------------
  // Disconnect side 1
  //----------------------------------------------------------------------
  tmpPath1 = conn.GetPath1();
  tmpMode1 = conn.GetMode1();
  tmpConnectionID1 = conn.GetConnectionID1();
  tmpConnectionPoints1 = conn.GetConnectionPoints1();
  if (!modeToPropMgr(tmpMode1, propMgr1, connProp1, queryProp1)) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Failed to convert connection mode",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    printf("sysDisconnect: Failed to convert mode %x\n", (int)tmpMode1);
    return;
  }

  // if any of the 2 pins is a dmm then save the thctl slot of the other pin.
  // Need to use it later on when connecting the instrument to the meter.
  utl_IPinML IPins1 = UTL_GetInternalPinML(conn.GetPin1());
  utl_IPinML IPins2 = UTL_GetInternalPinML(conn.GetPin2());
  int thctlType = SYSTEM_PHX_DRIVER::GetHWTypeTHCTL();
  int vtrefType = SYSTEM_PHX_DRIVER::GetHWTypeVTREF();
  bool skipPin1 = IPins1.GetHWTypes().Contains(thctlType); 
  bool skipPin2 = IPins2.GetHWTypes().Contains(thctlType);
  skipPin1 |= IPins1.GetHWTypes().Contains(vtrefType);
  skipPin2 |= IPins2.GetHWTypes().Contains(vtrefType);

  piter1= IPins1.Begin();
  piter2= IPins2.Begin();

  int hwType1(piter1->GetHardwareType());
  if (hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A() ||
	  hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A() ||
      hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A()) {
    int slot2(piter2->GetBoardSlot());  
    _dmmThctlSlot=getThctlSlotFromSlot(slot2);
  }
  int hwType2(piter2->GetHardwareType());
  if (hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A() ||
      hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A() ||
      hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A()) {
    int slot1(piter1->GetBoardSlot());  
    _dmmThctlSlot=getThctlSlotFromSlot(slot1);
  }

  isDmmToDut = ((tmpPath1 == SYS_PATH_DUT) && (tmpMode1 == SYS_MODE_ABUS) && (conn.GetMode2() == SYS_DMM_MODE_MEASURE_V || conn.GetMode2() == SYS_DMM_MODE_MEASURE_I)) ||
			   ((conn.GetPath2() == SYS_PATH_DUT) && (conn.GetMode2() == SYS_MODE_ABUS) && (tmpMode1 == SYS_DMM_MODE_MEASURE_V || tmpMode1 == SYS_DMM_MODE_MEASURE_I));

  // Write property to disconnect side 1
  if (!isDmmToDut && !skipPin1)
	  propMgr1->WriteProperty(connProp1, conn.GetPin1(), UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, tmpPath1, tmpMode1, tmpConnectionID1, tmpConnectionPoints1, UTL_VOID, conn.GetRefPin1()));

  //----------------------------------------------------------------------
  // Disconnect side 2
  //----------------------------------------------------------------------
  tmpPath2 = conn.GetPath2();
  tmpMode2 = conn.GetMode2();
  tmpConnectionID2 = conn.GetConnectionID2();
  tmpConnectionPoints2 = conn.GetConnectionPoints2();
  if (!modeToPropMgr(tmpMode2, propMgr2, connProp2, queryProp2)){
    printf ("sysDisconnect: Failed to convert mode %x\n", (int)tmpMode2);
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Failed to convert connection mode",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  // Write property to disconnect side 2
  if (!isDmmToDut) {
	  if(!skipPin2)
	  propMgr2->WriteProperty(connProp2, conn.GetPin2(), UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, tmpPath2, tmpMode2, tmpConnectionID2, tmpConnectionPoints2, UTL_VOID, conn.GetRefPin2()));
  }
  else
  {
	  if ((tmpPath1 == SYS_PATH_DUT) && (tmpMode1 == SYS_MODE_ABUS) && (tmpMode2 == SYS_DMM_MODE_MEASURE_V || tmpMode2 == SYS_DMM_MODE_MEASURE_I))
	  {
		  propMgr1->WriteProperty(connProp1, conn.GetPin1(), UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, tmpPath1, tmpMode1, tmpConnectionID1, tmpConnectionPoints1, UTL_VOID, conn.GetRefPin1()));
		  propMgr2->WriteProperty(connProp2, conn.GetPin2(), UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, tmpPath2, tmpMode2, tmpConnectionID2, tmpConnectionPoints2, UTL_VOID, conn.GetRefPin2()));
	  }
	  else
	  {
		  propMgr2->WriteProperty(connProp2, conn.GetPin2(), UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, tmpPath2, tmpMode2, tmpConnectionID2, tmpConnectionPoints2, UTL_VOID, conn.GetRefPin2()));
		  propMgr1->WriteProperty(connProp1, conn.GetPin1(), UTL_ABUS_CONNECT_SETUP_STRUCT(UTL_ABUS_DISCONNECT_TASK, tmpPath1, tmpMode1, tmpConnectionID1, tmpConnectionPoints1, UTL_VOID, conn.GetRefPin1()));
	  }
	  isDmmToDut = false;
  }

  //----------------------------------------------------------------------
  //    Now update the usage data and check for system interconnects to remove.
  //----------------------------------------------------------------------

  for (piter1 = IPins1.Begin(), piter2 = IPins2.Begin(); !(piter1.End() || piter2.End()); ++piter1, ++piter2) {
    SITE s1 = piter1->GetSite();
    SITE s2 = piter2->GetSite();
    int pin_index1 = piter1->GetPinIndex();
    int pin_index2 = piter2->GetPinIndex();
    unsigned cp1 = tmpConnectionPoints1[s1][pin_index1];
    unsigned cp2 = tmpConnectionPoints2[s2][pin_index2];

    int slot1(piter1->GetBoardSlot());
    int slot2(piter2->GetBoardSlot());

    UTL_SYS_BUS bus1 = SlotToBus(slot1);
    UTL_SYS_BUS bus2 = SlotToBus(slot2);

    int thctlSlot1 = getThctlSlotFromSlot(slot1);
    int thctlSlot2 = getThctlSlotFromSlot(slot2);

    // if any of the 2 pins is a dmm then save the thctl slot of the other pin.
    // Need to use it later on when connecting the instrument to the meter.
    int hwType1(piter1->GetHardwareType());
    if (hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A() ||
        hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A() ||
        hwType1 == SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A()) {
      _dmmThctlSlot=thctlSlot2;
      thctlSlot1 = thctlSlot2;
      bus1 = bus2;
    }
    int hwType2(piter2->GetHardwareType());
    if (hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A() ||
        hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A() ||
        hwType2 == SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A()) {
      _dmmThctlSlot=thctlSlot1;
      thctlSlot2=thctlSlot1;
      bus2 = bus1;
    }

    // Check for system bus conflicts
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("Connection was site %d is %x using %s Property Manager to %x using %s Property Manager\n", s1, cp1, propMgr1->GetGenericDriverName(), cp2, propMgr2->GetGenericDriverName());
#endif

    // Check for System Abus connection need.  Can't connect cal bus here.
    if (bus1 != bus2 && !(cp1 & UTL_ANY_CALBUS) && !(cp2 & UTL_ANY_CALBUS)) {
      connMgr->RemoveBusUsage(UTL_SYS_BUS_SYSTEM_ABUS, cp1 | cp2);
#ifdef SYSTEM_PHX_DEBUG_FLAG
      printf ("**********************************************************************\n");
      printf ("System Bus DisConnection: IMA ABUS from slot %d to %d using lines 0x%0x to 0x%0x\n", thctlSlot1, thctlSlot2, cp1, cp2);
#endif
      stistatus =
        disconnectSysBus(thctlSlot1, cp1) & // Need to disconnect
        disconnectSysBus(thctlSlot2, cp2);  // the IMA Analog Bus
#ifdef SYSTEM_PHX_DEBUG_FLAG
      printf ("**********************************************************************\n");
#endif
    }
    // Disconnect the local connections
    connMgr->RemoveBusUsage(bus1, cp1);
    connMgr->RemoveBusUsage(bus2, cp2);
    connMgr->DeleteConnection(conn_index);
  }
}

void SYSTEM_PR_CONNECT_PIN_SETUP_PHX::SysDisconnectAll(const SYSTEM_CONNECT_PIN_SETUP_STRUCT &connectStruct)
{

  UTL_SYS_CONNECTION_MANAGER *conn_mgr = UTL_SYS_CONNECTION_MANAGER::GetInstance();
  UTL_PROPERTY_MANAGER *tmpPM1, *tmpPM2;

  int ConnProperty1, ConnProperty2, QueryProperty1, QueryProperty2;
  int success = 0;

  const char * tmp_c1_str;
  const char * tmp_c2_str;

  SYSConnectPathS tmpPath1, tmpPath2;
  SYSConnectModeS tmpMode1, tmpMode2;
  UnsignedM1D tmpConnectionID1, tmpConnectionID2;
  UnsignedM1D tmpConnectionPoints1, tmpConnectionPoints2;

  int conn_index = 0;
  int conn_saved = 0;
  UINT stistatus = 0;

  utl_IPinMLIter piter1, piter2;


#ifdef SYSTEM_PHX_DEBUG_FLAG
    printBusUsage ("Start of disconnect all");
    conn_mgr->DumpConnection(-1);
#endif

  // Make sure there are some connections to disconnect

  conn_saved = conn_mgr->GetConnectionNum();

  if (conn_saved == 0) {
#ifdef SYSTEM_PHX_DEBUG_FLAG
    printBusUsage ("SysDisconnect: No connections logged to disconnect");
#endif
    return;
  }

  //printf ("Disconnect.  There are %d connections to check\n", conn_saved);

  UTL_SYS_CONNECTION conn = conn_mgr->GetConnection(0);

  // For each connection, look for a matching set of pin lists
  // Search backwards so we can remove connections without restarting the search

  for (conn_index = conn_saved; conn_index; conn_index--) {
    conn = conn_mgr->GetConnection(conn_index - 1);
    Disconnect(conn, conn_index - 1);
    // No test for matches... all connections disconnected
  }

  //if (conn_match == -1)
    //printf ("SysDisconnect: No connections logged to disconnect\n");

#ifdef SYSTEM_PHX_DEBUG_FLAG
  printBusUsage ("End of disconnect all");
  conn_mgr->DumpConnection(-1);
#endif
}

//#############################################################################
//                 ABUS CONNECT DRIVER
//#############################################################################

enum DMM_CONNECT_ID: unsigned {
    DMM_CONNECT_ID_CALBUS_FORCE = 0,
    DMM_CONNECT_ID_CALBUS_SENSE,     // HS and LS
};

void SYSTEM_PR_ABUS_CONNECT_QUERY_PHX::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
{
  UTL_ABUS_CONNECT_QUERY_STRUCT const &val(static_cast<UTL_ABUS_CONNECT_QUERY_STRUCT const &>(value));
  int site = 0;
  int index = 0;
  int num_pins = pins.GetNumPins();
#ifdef SYSTEM_PHX_DEBUG_FLAG
  printf( "SYSTEM_PR_ABUS_CONNECT_QUERY::Read  num_pins = %d\n ", num_pins );
#endif
  UnsignedM1D tmpCNum(num_pins, 0);
  UnsignedM2D tmpCPts(num_pins, 2, 0);
  UnsignedM2D tmpCID(num_pins, 2, DMM_CONNECT_ID_CALBUS_FORCE);

  utl_IPinMLIter piter;
  for (piter = pins.Begin(); !piter.End(); ++piter) {
    int instance = piter->GetInstance();
    int channel = piter->GetBoardChannel();
    int slot(piter->GetBoardSlot());
    SITE site = piter->GetSite();
    int  pin_index = piter->GetPinIndex();
    int rsrcNum(piter->GetResource());
    std::string rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(rsrcNum));

#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("Abus DMM query pinloop.  Instance = %d, channel = %d, slot = %d, Path = %d, mode = %d, site = %d, pin_index = %d\n", instance, channel, slot, (int)val.Path, (int)val.Mode, site, pin_index);
#endif

    // Instrument Path
    if (val.Path == SYS_PATH_INSTRUMENT) {
      // DMM can only connect on the instrument path
      switch (val.Mode) {
      case SYS_DMM_MODE_MEASURE_V:
        tmpCNum[site][pin_index] = 2;
        tmpCPts[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF | UTL_CALBUS_GUARD;
        
        tmpCPts[site][pin_index][1] = UTL_CALBUS_HS | UTL_CALBUS_LS;
        tmpCID[site][pin_index][1]  = DMM_CONNECT_ID_CALBUS_SENSE;
        break;

      case SYS_DMM_MODE_MEASURE_I:
        tmpCNum[site][pin_index] = 1;
        tmpCPts[site][pin_index][0] = UTL_CALBUS_LF | UTL_CALBUS_I | UTL_CALBUS_GUARD;
        break;

      case SYS_DMM_MODE_MEASURE_R2W:
        tmpCNum[site][pin_index] = 1;
        tmpCPts[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF | UTL_CALBUS_GUARD;
        break;

      case SYS_DMM_MODE_MEASURE_R4W:
        tmpCNum[site][pin_index] = 1;
        tmpCPts[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_HS | UTL_CALBUS_LF | UTL_CALBUS_LS | UTL_CALBUS_GUARD;
        break;
      default:
        break;
      }
    }
    else if (val.Path == SYS_PATH_DUT) {
      //SYS_MODE_ABUS can only connect on the Dut path
      if (val.Mode == SYS_MODE_ABUS){
          tmpCNum[site][pin_index] = 1;
          tmpCPts[site][pin_index][0] = UTL_ANY_ABUS | UTL_ANY_CALBUS;
      }
    }

    val.ConnectionID = tmpCID;
    val.ConnectionNum = tmpCNum;
    val.ConnectionPoints = tmpCPts;
  }
}

PinML SYSTEM_PR_ABUS_CONNECT_SETUP_PHX::filterDmmPins(utl_IPinML ipins)
{
	// First, filter out non-DMM pins.
	//ipins.DisableInvalidPins(); // may already been done since it's passed in
	std::vector<int> dmmHwTypes;
	dmmHwTypes.push_back(SYSTEM_PHX_DRIVER::GetHWTypeDMM34401A());
	dmmHwTypes.push_back(SYSTEM_PHX_DRIVER::GetHWTypeDMM34461A());
	dmmHwTypes.push_back(SYSTEM_PHX_DRIVER::GetHWTypeDMM3458A());
	ipins.SetFilter(utl_HWAttr(dmmHwTypes));

  // Then, convert utl_IPinML to PinML
	//  We need to iterate over the IPinML to build a PinML
	PinML testPins;
	for (utl_IPinMLIter tempIter = ipins.Begin(); !tempIter.End(); tempIter++) {
		PinM tempPinM(utl_PinMCast(tempIter->GetPgid()));
		if (tempPinM.ValidPin()) {
			testPins += tempPinM;
		}
	}
	return testPins;
}

Core::RegisterBus &SYSTEM_PR_ABUS_CONNECT_SETUP_PHX::getRegBus(int slot, unsigned int segment)
{
  unsigned int data = 0;
  Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
  if (instr) return instr->getRegisterBusByIndex(segment);

  std::stringstream detail;
  detail<<"Slot="<<slot;
  COSMOS_THROW(Cosmos::RuntimeError, "SYSTEM_PR_ABUS_CONNECT_SETUP_PHX::getRegBus instrument does not exist.", detail.str());
}

bool SYSTEM_PR_ABUS_CONNECT_SETUP_PHX::check_thctl_busy(int slot)
{
    using namespace THCTL::SEG2::THC;
    const unsigned int segment = 2;  // THC FPGA is in bus seg 2
    unsigned int timeout = 10000; // in microseconds
    Core::RegisterBus& regBus = getRegBus(slot, segment);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(regBus);
    // Create a status item (i.e. object) that looks at bit 3 of TH_CSR.
    Core::HwStatus::ItemPtr statusItem = regBus.getStatusItem("DCNSEQ_BSY");

    Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
    tag->append(Core::HwStatus::Event(statusItem, Core::HwStatus::IsClear), timeout);
    reg.waitForTag(tag);

    unsigned int afterWait(0);

    reg.postRead(TH_CSR, afterWait);

    if ((afterWait & TH_CSR_BSY3) != 0)
    {
    	std::ostringstream buff;
    	buff << "timeout while polling TH_CSR, value = 0x" << std::hex << afterWait << std::dec << std::endl;
    	UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    	return true;
    }

    return false;
}  // check_thctl_busy()

bool SYSTEM_PR_ABUS_CONNECT_SETUP_PHX::check_sdu_busy(int slot)
{
    using namespace SDU::SEG1::SDU;
    unsigned int sduSegment = 1;
    if (isVTAP && slot == _dmmThctlSlot)
      sduSegment = 2;
    unsigned int timeout = 10000; // in microseconds
    Core::RegisterBus& regBus = getRegBus(slot, sduSegment);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(regBus);
    // Create a status item (i.e. object) that looks at bit 4 of STATUS.

    Core::HwStatus::ItemPtr statusItem = regBus.getStatusItem("CALBUS_BSY");
    Core::HwStatus::TagPtr tag = reg.getTag(0 /*delay*/);
    tag->append(Core::HwStatus::Event(statusItem, Core::HwStatus::IsClear), timeout);
    reg.waitForTag(tag);

    unsigned int afterWait(0);

    reg.postRead(STATUS, afterWait);

    if ((afterWait & STATUS_CAL_BUSY) != 0)
    {
    	std::ostringstream buff;
    	buff << "timeout while polling STATUS, value = 0x" << std::hex << afterWait << std::dec << std::endl;
    	UTL_ReportError(UTL_ERR_GENERIC_WARNING, buff.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    	return true;
    }

    return false;
}  // check_sdu_busy()

///////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
///////////////////////////////////////////////////////////////////////////////
void SYSTEM_PR_ABUS_CONNECT_SETUP_PHX::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_ABUS_CONNECT_SETUP_STRUCT const &val(static_cast<UTL_ABUS_CONNECT_SETUP_STRUCT const &>(value));
  int site = 0;
  int index = 0;
  int num_pins = pins.GetNumPins();
  utl_IPinMLIter pinItr;
  //Core::HWContext hwc;
  //Core::Resource rsrc;
  unsigned int prevDelay;
  bool status;

  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  Cosmos::BitMask processedInstances;
  int instance(-1);
  for (pinItr=pins.Begin(); !pinItr.End() && !processedInstances[instance = pinItr->GetInstance()]; ++pinItr) {
    processedInstances += instance;

    // A lot of these are just to support print statements.
    SITE s = pinItr->GetSite();
    int instance = pinItr->GetInstance();
    int channel = pinItr->GetBoardChannel();
    int slot (pinItr->GetBoardSlot());
    int  pin_index = pinItr->GetPinIndex();
    int rsrcNum(pinItr->GetResource());
    std::string rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(rsrcNum));
    unsigned int sduSegment = 1;
    DMM_CONNECT_ID connectionId = static_cast<DMM_CONNECT_ID>(val.ConnectionID[s][pin_index]);
    if (isVTAP && slot == _dmmThctlSlot) // On VTMC SDU and THC, the register addresses are the same, but on segment 2
      sduSegment = 2;

#ifdef SYSTEM_PHX_DEBUG_FLAG
    printf("SYSTEM_PR_ABUS_CONNECT_SETUP_PHX pin loop.  Instance = %d, channel = %d, slot = %d,  site = %d, pin_index = %d\n", instance, channel, slot, s, pin_index);
#endif
    const unsigned int segment = 2;  // THC FPGA is in bus seg 2
    unsigned int data = 0;

    if (val.Task == UTL_ABUS_CONNECT_TASK) {
      DMM_MEASURE_MODE mMode;
      switch(val.Mode) {
      case SYS_DMM_MODE_MEASURE_V:
    	  if (SduCalPinMask[pin_index])
    	  {
	    // All these registers are the same between THCTL and VTMC.
    		  prevDelay = sysReadReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment);
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_CSR_NSDEL_WE | THCTL::SEG2::THC::TH_DC_CSR_NSDEL); //setting maximum delay value

    		  data  = (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_WE;
    		  data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_WE;
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, data);

    		  status = check_thctl_busy(_dmmThctlSlot);
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_CSR_NSDEL_WE | (prevDelay & THCTL::SEG2::THC::TH_DC_CSR_NSDEL)); //restoring previous delay value
    		  if (status)
                	continue; //check_thctl_busy will log the error
    		  else
    			  SduCalPinMask -= pin_index;
    	  }
          // the code is almost from the if-block for SDU.
          // FIXME: 1. investigate if it's necessary to change and restore TH_DC_CSR_NSDEL
          //        2. investigate if  "status = check_thctl_busy(_dmmThctlSlot);" is necessary.
          else if (connectionId == DMM_CONNECT_ID_CALBUS_SENSE)
          {
              // All these registers are the same between THCTL and VTMC.
    		  prevDelay = sysReadReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment);
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_CSR_NSDEL_WE | THCTL::SEG2::THC::TH_DC_CSR_NSDEL); //setting maximum delay value

    		  data  = (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_WE;
    		  data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_WE;
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, data);

              // status = check_thctl_busy(_dmmThctlSlot);
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_CSR_NSDEL_WE | (prevDelay & THCTL::SEG2::THC::TH_DC_CSR_NSDEL)); //restoring previous delay value
          }
    	  else
    	  {
    		  // THCTL: close DMM HF and DMM LF (k42 k43) and also Guard (K1). BHF_DHF + BLF_DLF + BHG_DHG
    		  //David Leip 03/07/11. For voltage measurement, connect only optical (don't want the thermal voltage offset from reed relay)
    		  data  = (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BHF_DHF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BHF_DHF_WE;
    		  data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BLF_DLF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BLF_DLF_WE;
    		  data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE;// Guard (K1)
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, data);
    	  }
        //SysWrite(hwc, THCTL::SEG2::THC::TH_DC_DMM, data);
        //SysDmmConnectState->SetCache(instance, CONNECT_ON);
        mMode = DMM_MODE_MEASURE_V;
        break;

      case SYS_DMM_MODE_MEASURE_I:
    	  if (SduCalPinMask[pin_index])
    	  {
    		  prevDelay = sysReadReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment);
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_CSR_NSDEL_WE | THCTL::SEG2::THC::TH_DC_CSR_NSDEL); //setting maximum delay value

    		  data  = (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_WE;
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, data);

    		  data  = (1 << THCTL::SEG2::THC::TH_DC_GLBL_R_BHS_BHF_OFFSET) | THCTL::SEG2::THC::TH_DC_GLBL_R_BHS_BHF_WE;
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_GLBL, _dmmThctlSlot, segment, data);

    		  data  = (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_WE;
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, data);

    		  status = check_thctl_busy(_dmmThctlSlot);
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_CSR_NSDEL_WE | (prevDelay & THCTL::SEG2::THC::TH_DC_CSR_NSDEL)); //restoring previous delay value
    		  if (status)
                	continue; //check_thctl_busy will log the error
    		  else
    			  SduCalPinMask -= pin_index;
    	  }
    	  else
    	  {
    		  // THCTL: close DMM HI and DMM LF (k4, k2) and also Guard (K1). BHF_DHI + BLF_DLF + BHG_DHG
    		  //David Leip 03/07/11.For current measurement, connect only reed (don't want leakage of optical, although small)
    		  data =  (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_WE;
    		  data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_WE;
    		  data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE;// Guard (K1)
    		  sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, data);
    	  }
        //SysWrite(hwc, THCTL::SEG2::THC::TH_DC_DMM, data);
        //SysDmmConnectState->SetCache(instance, CONNECT_ON);
        mMode = DMM_MODE_MEASURE_I;
        break;

      case SYS_DMM_MODE_MEASURE_R2W: // THCTL: close DMM HF and DMM LF (k3, k2) and also Guard (K1). BHF_DHF + BLF_DLF + BHG_DHG
        //David Leip 03/07/11.For resistance measurement, connect only reed
        //(for force-sense is only optical - don't want leakage of optical, although small)
        data =  (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_WE;
        data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_WE;
        data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE;// Guard (K1)
        sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, data);
        //SysWrite(hwc, THCTL::SEG2::THC::TH_DC_DMM, data);
        //SysDmmConnectState->SetCache(instance, CONNECT_ON);
        mMode = DMM_MODE_MEASURE_R2W;
        break;

      case SYS_DMM_MODE_MEASURE_R4W: // THCTL: close DMM HF, DMM HS, DMM LF and DMM LS (k3,k46,k2,k45) and also Guard (K1). BHF_DHF + BHS_DHS + BLF_DLF + BLS_DLS + BHG_DHG
        //David Leip 03/07/11.For resistance measurement, connect only reed
        //(for force-sense is only optical - don't want leakage of optical, although small)
        data =  (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_WE;
        data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_WE;
        data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_WE;
        data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_WE;
        data |= (1 << THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_OFFSET) | THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE;// Guard (K1)
        sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, data);
        //SysWrite(hwc, THCTL::SEG2::THC::TH_DC_DMM, data);
        //SysDmmConnectState->SetCache(instance, CONNECT_ON);
        mMode = DMM_MODE_MEASURE_R4W;
        break;

      case SYS_MODE_ABUS: // connect the Analog bus to the DUT. This should go through the SDU
        // TODO: If the DMM is being connected to the DUT then we need to close the appropriate CalBus to Abus relay lines.
        // We need to keep track of which connections (Abus or CalBus) needs to be connected to the DUT.
        // The SDU can do CalBus to Dut or ABus to Dut connections.
        data=0;

#ifdef SYSTEM_PHX_DEBUG_FLAG
        cout <<"rsrcName = "<<rsrcName<<endl;
        cout <<"rsrcName1 = "<<rsrcName.c_str()<<endl;
#endif
        if (strstr( rsrcName.c_str(), "CAL_") != NULL) { // Cal bus connection. Close Hi/Lo Force and sense and Guard
        	if (isDmmToDut)
        	{
        		// Reset the cal bus
        		sysWriteReg(THCTL::SEG2::THC::TH_MISC, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_MISC_CALBUSRST_WE | THCTL::SEG2::THC::TH_MISC_CALBUSRST);
        		DelayManager->Wait(4.0E-3);
        		sysWriteReg(THCTL::SEG2::THC::TH_MISC, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_MISC_CALBUSRST_WE);

        		prevDelay = sysReadReg(SDU::SEG1::SDU::CAL_TMR, slot, sduSegment);
        		sysWriteReg(SDU::SEG1::SDU::CAL_TMR, slot, sduSegment, 0x1388); //setting default delay value 5msec

        		data  = SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_WE | SDU::SEG1::SDU::DC_CAL_CSR_R_SHG_LHG_WE | SDU::SEG1::SDU::DC_CAL_CSR_R_SLF_LLF_WE
        			  | SDU::SEG1::SDU::DC_CAL_CSR_O_LHG_GND_WE | SDU::SEG1::SDU::DC_CAL_CSR_O_LHS_LLS_WE | SDU::SEG1::SDU::DC_CAL_CSR_O_LHF_LLF_WE;

        		data  |=(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_BHS_SHS_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_BHS_SHS_WE; //backplane to SDU high sense
        		data  |=(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_BLS_SLS_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_BLS_SLS_WE; //backplane to SDU low sense
                data  |=(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_WE; // Sense High
                data  |=(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_WE; // Sense Low
                sysWriteReg(SDU::SEG1::SDU::DC_CAL_CSR, slot, sduSegment, data);

                status = check_sdu_busy(slot);
                sysWriteReg(SDU::SEG1::SDU::CAL_TMR, slot, sduSegment, prevDelay); //restoring previous delay value
                if (status)
                	continue; //check_sdu_busy will log the error
                else
                	SduCalPinMask += pin_index; //not busy case
        	}
        	else
        	{
        		data   =(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_SHG_LHG_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_SHG_LHG_WE; // Guard
        		data  |=(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_WE; // Force Hi
        		data  |=(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_WE; // Sense Hi
        		data  |=(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_SLF_LLF_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_SLF_LLF_WE; // Force Lo
        		data  |=(1 << SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_OFFSET) | SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_WE; // Sense Lo
        		//sysWriteReg(SDU::SEG1::SDU::DC_CAL_CSR, slot, 1, data);
        	}
        }
        else if (sduSegment == 1 && strstr(rsrcName.c_str(), "ABUS_") != NULL)  { // Analog bus connection, but not on VTAP

          switch (pin_index){
          case 0:
            data  =(1 << SDU::SEG1::SDU::ABUS_CSR_R_BAB1_SAB1_OFFSET) | SDU::SEG1::SDU::ABUS_CSR_R_BAB1_SAB1_WE;  // ANA1 to DUT
            break;
          case 1:
            data =(1 << SDU::SEG1::SDU::ABUS_CSR_R_BAB2_SAB2_OFFSET) | SDU::SEG1::SDU::ABUS_CSR_R_BAB2_SAB2_WE;  // ANA2 to DUT
            break;
          case 2:
            data =(1 << SDU::SEG1::SDU::ABUS_CSR_R_BAB3_SAB3_OFFSET) | SDU::SEG1::SDU::ABUS_CSR_R_BAB3_SAB3_WE;  // ANA3 to DUT
            break;
          case 3:
            data =(1 << SDU::SEG1::SDU::ABUS_CSR_R_BAB4_SAB4_OFFSET) | SDU::SEG1::SDU::ABUS_CSR_R_BAB4_SAB4_WE;  // ANA4 to DUT
            break;
          }
          sysWriteReg(SDU::SEG1::SDU::ABUS_CSR, slot, sduSegment, data);
          //SysDmmConnectState->SetCache(instance, CONNECT_ON);
          break;
        }
      }
      if ((val.Mode ==SYS_DMM_MODE_MEASURE_V)||(val.Mode ==SYS_DMM_MODE_MEASURE_I)||
          (val.Mode ==SYS_DMM_MODE_MEASURE_R2W)||(val.Mode ==SYS_DMM_MODE_MEASURE_R4W)){
#ifdef SYSTEM_PHX_DEBUG_FLAG
        cout <<"rsrcName = "<<rsrcName<<endl;
        DMMMeasureModeM1D mode1(pins.GetNumPins());
        sysPropMgr->GetProperty(SYSTEM_PR_DMM_MEASURE_MODE, pins, mode1);
        cout<<"Mode Before = "<<mode1<< " Using "<<sysPropMgr->GetGenericDriverName()<<endl;
#endif
        DMMMeasureModeM1D measureMode(pins.GetNumPins(), mMode);
        dmmPropMgr->WriteProperty(DMM_PR_MEASURE_MODE, filterDmmPins(pins), measureMode);
		ConnectStateM1D connectStateM1D(pins.GetNumPins(), CONNECT_ON);
		dmmPropMgr->WriteProperty(DMM_PR_CONNECT_STATE,  filterDmmPins(pins), connectStateM1D);
      }
    } // if (val.Task ==
    else { //UTL_ABUS_DISCONNECT_TASK

    	// Reset the cal bus
		sysWriteReg(THCTL::SEG2::THC::TH_MISC, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_MISC_CALBUSRST_WE | THCTL::SEG2::THC::TH_MISC_CALBUSRST);
		DelayManager->Wait(4.0E-3);
		sysWriteReg(THCTL::SEG2::THC::TH_MISC, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_MISC_CALBUSRST_WE);

    	if (isDmmToDut && (strstr( rsrcName.c_str(), "CAL_") != NULL))
    	{
    		prevDelay = sysReadReg(SDU::SEG1::SDU::CAL_TMR, slot, sduSegment);
    		sysWriteReg(SDU::SEG1::SDU::CAL_TMR, slot, sduSegment, 0x1388); //setting default delay value 5msec

            sysWriteReg(SDU::SEG1::SDU::DC_CAL_CSR, slot, sduSegment,
						SDU::SEG1::SDU::DC_CAL_CSR_R_BHF_SHF_WE |  // K6
						SDU::SEG1::SDU::DC_CAL_CSR_R_BLS_SLS_WE |  // K10
						SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_WE |  // K11
						SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_WE);  // K15

            status = check_sdu_busy(slot);
            sysWriteReg(SDU::SEG1::SDU::CAL_TMR, slot, sduSegment, prevDelay); //restoring previous delay value
            if (status)
            	continue; //check_sdu_busy will log the error
            else
            	SduCalPinMask += pin_index;
    	}
    	else if (SduCalPinMask[pin_index])
    	{
    		prevDelay = sysReadReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment);
    		sysWriteReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_CSR_NSDEL_WE | THCTL::SEG2::THC::TH_DC_CSR_NSDEL); //setting maximum delay value

    		sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_WE); //K44

    		if (val.Mode == SYS_DMM_MODE_MEASURE_V)
    			sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_WE); //K41
    		else
    		{
    			sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_WE); //K4

    			sysWriteReg(THCTL::SEG2::THC::TH_DC_GLBL, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_GLBL_R_BHS_BHF_WE); //K22
    		}

    		status = check_thctl_busy(_dmmThctlSlot);
    		sysWriteReg(THCTL::SEG2::THC::TH_DC_CSR, _dmmThctlSlot, segment, THCTL::SEG2::THC::TH_DC_CSR_NSDEL_WE | (prevDelay & THCTL::SEG2::THC::TH_DC_CSR_NSDEL)); //restoring previous delay value
    		if (status)
    			continue; //check_thctl_busy will log the error
    		else
    			SduCalPinMask -= pin_index;
    	}
    	else
    	{
    	      // SSBA: open Hi and Low force Cal (K4A, K3A). DMM Imeas, DMM HF and DMM LF (K20A, K18A, K17A)
    	      // THCTL: open  DMM HI, DMM HF and DMM LF (k4, k3, k2) . NEED TO LOOP ON ALL IMA

    		sysWriteReg(THCTL::SEG2::THC::TH_DC_DMM, _dmmThctlSlot, segment,
						THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_WE |  //K4
						THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_WE |  //k3
						THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_WE |  //K2
						THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE |  //Guard (K1)
						THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_WE |  //K46
						THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_WE |  //K45
						THCTL::SEG2::THC::TH_DC_DMM_O_BHF_DHF_WE |  //K42
						THCTL::SEG2::THC::TH_DC_DMM_O_BLF_DLF_WE |  //K43
                        THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_WE |  //K41
                        THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_WE ); //K44

        if (strstr(rsrcName.c_str(), "ABUS_") != NULL)  {
    		//  disconnect ABUS from DUT (on SDU)
	        if (sduSegment == 1) // Not on VTAP
		        sysWriteReg(SDU::SEG1::SDU::ABUS_CSR, slot, sduSegment,
						SDU::SEG1::SDU::ABUS_CSR_R_BAB1_SAB1_WE | // ANA1 to DUT
						SDU::SEG1::SDU::ABUS_CSR_R_BAB2_SAB2_WE | // ANA2 to DUT
						SDU::SEG1::SDU::ABUS_CSR_R_BAB3_SAB3_WE | // ANA3 to DUT
						SDU::SEG1::SDU::ABUS_CSR_R_BAB4_SAB4_WE); // ANA4 to DUT

    		//  disconnect Cal BUS from DUT (on thctl)
    		sysWriteReg(SDU::SEG1::SDU::DC_CAL_CSR, slot, sduSegment,
						SDU::SEG1::SDU::DC_CAL_CSR_R_SHG_LHG_WE | // Guard
						SDU::SEG1::SDU::DC_CAL_CSR_R_SHF_LHF_WE | // Force Hi
						SDU::SEG1::SDU::DC_CAL_CSR_R_SHS_LHS_WE | // Sense Hi
						SDU::SEG1::SDU::DC_CAL_CSR_R_SLF_LLF_WE | // Force Lo
						SDU::SEG1::SDU::DC_CAL_CSR_R_SLS_LLS_WE); // Sense Lo
        }
		}
		//SysDmmConnectState->SetCache(instance, CONNECT_OFF);
		ConnectStateM1D connectStateM1D(pins.GetNumPins(), CONNECT_OFF);
		dmmPropMgr->WriteProperty(DMM_PR_CONNECT_STATE,  filterDmmPins(pins), connectStateM1D);
		DMMMeasureModeM1D measureMode(pins.GetNumPins(), DMM_DISCONNECTED);
		dmmPropMgr->WriteProperty(DMM_PR_MEASURE_MODE, filterDmmPins(pins), measureMode);
	}
  }//for (pinItr = pins.Begin
}


namespace {
  struct configBusSetupStruct{
    float ClockFrequency;
    unsigned int SlaveIDAdj; // shifted left by 1.
    unsigned int AddressLength;
    unsigned int SPIMode;
    unsigned int SPIEnable;
  };

  unsigned int const WR_EN=0xfe;
  unsigned int const RD_EN=0x01;

  unsigned int const MIN_SLAVEID=0;
  unsigned int const MAX_SLAVEID=0x7F;

  unsigned int const MIN_ADD_LENGTH=0x0;
  unsigned int const MAX_ADD_LENGTH=0x4;
  unsigned int const MIN_SPI_INIT=0x0;
  unsigned int const MAX_SPI_INIT=0x1;
  unsigned int const MIN_SPI_MODE=0x0;
  unsigned int const MAX_SPI_MODE=0x3;
  unsigned int const MIN_ADDRESS=0;
  unsigned int const MAX_ADDRESS=0xff;
  unsigned int const MIN_DATA=0;
  unsigned int const MAX_DATA=0xff;
  unsigned int const MIN_BUSINSTANCE=0; // 0 based
  unsigned int const EIGHT_BITMASK=0xff;

  bool _readOnce=false; // we only want to generate the loadBoard interface once
  typedef std::map<int,  CommonSys::LoadBoard::HwInterface*> LbrdIfMap; // int is the slot#
  LbrdIfMap _lbInterfaces;

  typedef std::map<int,  configBusSetupStruct> BusConfigSetupMap; // int is the slot#
  BusConfigSetupMap _BusConfigSetupMap;

  Core::I2C_Bus::Speed  _i2cSpeed = Core::I2C_Bus::S100k;
  int  _i2cDevId =0, _addrLen = 1;

  Core::I2C_Bus::Speed convertI2CBusSpeed(FloatS freq){
    if (freq >= 4000e+3)
      return Core::I2C_Bus::S4M;
    else  if (freq >= 1000e+3)
      return Core::I2C_Bus::S1M;
    else  if (freq >= 400e+3)
      return Core::I2C_Bus::S400k;
    else
      return Core::I2C_Bus::S100k;
  }

 // Loop on all the hwSlots and save the Lbrd HW interface for each SDU slot
  bool getLbrdInterface ( ) {

    if (_readOnce)
      return true;

    bool found(false);
    Core::Resource lbRrc("LoadBoardHandler");
    for(Core::RsrcItemIter busItr(lbRrc); !busItr.atEnd(); ++busItr) {
      CommonSys::LoadBoard::HwInterface &hwIf(static_cast<CommonSys::LoadBoard&>(busItr.getInstrument()).getHwInterface());
      _lbInterfaces[hwIf.getProvider().getSlotId()]= &hwIf;
      found=true;
    }
    if (!found)// at least find one slot.
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "No LoadBoard-handler board (ie: SDU board) found on the tester",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    else
      _readOnce =true;

    return found;
  }

  //read from the selected slot
  bool DutBusIORead ( int slot, int addr, int *data ) {
    getLbrdInterface ( );

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));
    if (loadBrdItr != _lbInterfaces.end()){
      reg.setRegisterBus(loadBrdItr->second->regBus());
      *data = reg.read(addr);
      found = true;
    }
    if (!found) {
      std::cout << "slot = " << slot << std::endl;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return found;
  }

  //read from the selected slot
  bool DutBusIOWrite ( int slot, int addr, int data ) {
    getLbrdInterface ( );

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));
    if (loadBrdItr != _lbInterfaces.end()){
      reg.setRegisterBus(loadBrdItr->second->regBus());
      reg.write(addr, data);
      found = true;
    }
    if (!found){
      std::cout << "slot = " << slot << std::endl;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return found;
  }

  /* Example Read with 7-bit slave ID, Address length 2.
     The Data cycle repeats "dataSize" times.
     The first 4 cycles shown as || contain ACK from the slave to the master;
	 the remaining (Data) cycles contain ACK from the master to the slave,
	 except the last Data cycle, which contains NACK (from master to slave).
       ___________________________________________________________________________________
      |7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||
      | SlaveID{7:1} W||   AddressMSB  ||   AddressLSB  ||    SlaveID   R||   Data        ||
      ----------------||---------------||---------------||---------------||---------------||
      | wcmd [0]           wcmd [1]         wcmd [2]          rcmd            Data

  */

  //read from the selected slot
  bool DutBusI2cRead ( int slot, int addr, int dataSize, unsigned char *dataChar ) {
    unsigned char wcmd[6]; // 2 DevID + upto 4 address bytes.
    unsigned char rcmd; //, dataChar[dataSize];

    getLbrdInterface ( );
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    //Core::Register &reg(hwc.getRegister());
    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));
    if (loadBrdItr != _lbInterfaces.end()){
      Cosmos::Mutex::Lock portLock(loadBrdItr->second->i2cBus().getMutex()); // Get access to port.
      Core::I2C_Bus::Speed  i2cSpeed = convertI2CBusSpeed(_BusConfigSetupMap[slot].ClockFrequency);
      loadBrdItr->second->i2cBus().init(hwc, i2cSpeed);		 		 // Select port and set scan speed.

      int wcSize=_BusConfigSetupMap[slot].AddressLength;

      rcmd    = _BusConfigSetupMap[slot].SlaveIDAdj | RD_EN; // Assure bit0 = 1 for read.
      wcmd[0] = _BusConfigSetupMap[slot].SlaveIDAdj & WR_EN; // Assure bit0 = 0 for write.
      //     stuff bytes in to wcmd.  wcmd[1] == highOrderByte wcmd[n] == LoadOrderByte.
      if (_BusConfigSetupMap[slot].AddressLength > 0){
        for (int idx=1; idx <= wcSize; idx++){
          int shift= (wcSize-idx)<<3; // shift by 0, 8, 16, 24 (depending if the Address length is 1,2,3 or 4), MSB first
          wcmd[idx] = (addr>>shift) & EIGHT_BITMASK;
        }
      }

      loadBrdItr->second->i2cBus().blockRead(hwc, wcmd, wcSize+1, &rcmd, 1, dataChar, dataSize);
      loadBrdItr->second->i2cBus().disable(hwc);		 		 		 // Done, disable access.

      found = true;
    }
    if (!found){
      std::cout << "slot = " << slot << std::endl;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return found;
  }

  /* Example Write with 7-bit slave ID, Address length 2
     The Data cycle repeats "dataSize" times.
     Cycles shown as || contain ACK from the slave
       ___________________________________________________________________
      |7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||
      | SlaveID{7:1} W||   AddressMSB  ||   AddressLSB  ||   Data        ||
      ----------------||---------------||---------------||---------------||
      | wcmd [0]           wcmd [1]         wcmd [2]         Data

  */

  int DutBusI2cWrite ( int slot, int addr, int dataSize, const unsigned char *dataChar) {
    unsigned char wcmd[6]; // 2 DevID + upto 4 address bytes.

    getLbrdInterface ( );

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));

    if ( loadBrdItr!= _lbInterfaces.end()){
      Cosmos::Mutex::Lock portLock(loadBrdItr->second->i2cBus().getMutex()); // Get access to port.
      Core::I2C_Bus::Speed  i2cSpeed = convertI2CBusSpeed(_BusConfigSetupMap[slot].ClockFrequency);
      loadBrdItr->second->i2cBus().init(hwc, i2cSpeed);		 		 // Select port and set scan speed.

      int wcSize=_BusConfigSetupMap[slot].AddressLength;

      wcmd[0] = _BusConfigSetupMap[slot].SlaveIDAdj  & WR_EN; // Assure bit0 = 0 for write.
      //     stuff bytes in to wcmd.  wcmd[1] == highOrderByte wcmd[n] == LoadOrderByte.
      if (_BusConfigSetupMap[slot].AddressLength > 0){
        for (int idx=1; idx <= wcSize; idx++){
          int shift= (wcSize-idx)<<3; // shift by 0, 8, 16, 24 (depending if the Address length is 1,2,3 or 4), MSB first
          wcmd[idx] = (addr>>shift) & EIGHT_BITMASK;
        }
      }
      loadBrdItr->second->i2cBus().blockWrite(hwc, wcmd, wcSize+1, dataChar, dataSize);
      loadBrdItr->second->i2cBus().disable(hwc);		 		 		 // Done, disable access.
      found = true;
    }

    if (!found){
      std::cout << "slot = " << slot << std::endl;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return found;
  }

  /* Example Read with Address length 2.
     The Data cycle repeats "dataSize" times.
     The first 4 cycles shown as || contain ACK from the slave to the master;
	 the remaining (Data) cycles contain ACK from the master to the slave,
	 except the last Data cycle, which contains NACK (from master to slave).
       ___________________________________________________________________________________
      |7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||
      | Read Cmd W 03 ||   AddressMSB  ||   AddressLSB  ||   Data        ||   Data        ||
      ----------------||---------------||---------------||---------------||---------------||
      | wcmd [0]           wcmd [1]         wcmd [2]          Data            Data

  */

  //read from the selected slot
  bool DutBusSPIRead ( int slot, int holdCS, int dataSize, unsigned char *dataChar ) {
    unsigned char wcmd[5]; // Read cmd + upto 4 address bytes.

    getLbrdInterface ( );
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));
    if (loadBrdItr != _lbInterfaces.end()){
      Cosmos::Mutex::Lock portLock(loadBrdItr->second->spiBus().getMutex()); // Get access to port.

      loadBrdItr->second->spiBus().read(hwc, dataChar, dataSize, holdCS);
      found = true;
    }
    if (!found){
      std::cout << "slot = " << slot << std::endl;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return found;
  }

  int DutBusSPIInit (int slot, int speed, int mode, int enable) {
    getLbrdInterface ( );

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));

    if ( loadBrdItr!= _lbInterfaces.end()){
      Cosmos::Mutex::Lock portLock(loadBrdItr->second->spiBus().getMutex()); // Get access to port.
      if (enable)
	loadBrdItr->second->spiBus().init(hwc, speed, (LTXC::Core::SPI_Bus::SpiMode)mode);	 		 // Select port and set scan speed.
      else
	loadBrdItr->second->spiBus().disable(hwc);		 		 // Disable
      found = true;
    }

    if (!found){
      std::cout << "slot = " << slot << std::endl;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return found;
  }

  /* Example Write with Address length 2
     The Data cycle repeats "dataSize" times.
     Cycles shown as || contain ACK from the slave
       ___________________________________________________________________
      |7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||7|6|5|4|3|2|1|0||
      |Write cmd ||   AddressMSB  ||   AddressLSB  ||   Data        ||
      ----------------||---------------||---------------||---------------||
      | wcmd [0]           wcmd [1]         wcmd [2]         Data

  */

  int DutBusSPIWrite ( int slot, int holdCS, int dataSize, const unsigned char *dataChar) {
    unsigned char wcmd[6]; // 2 DevID + upto 4 address bytes.

    getLbrdInterface ( );

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    bool found(false);
    LbrdIfMap::iterator loadBrdItr(_lbInterfaces.find(slot));

    if ( loadBrdItr!= _lbInterfaces.end()){
      Cosmos::Mutex::Lock portLock(loadBrdItr->second->spiBus().getMutex()); // Get access to port.

      loadBrdItr->second->spiBus().write(hwc, dataChar, dataSize, holdCS);
      found = true;
    }

    if (!found){
      std::cout << "slot = " << slot << std::endl;
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                      "No LoadBoardHandler found, in the given pin/instance",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return found;
  }
} // namespace


bool SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_PHX::Validate(const UTL_GENERIC_STRUCT &value) const
{
  SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT const &val(static_cast<SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT const &>(value));
  bool isValid(true);

  // only supports bus type SPI and I2c for now
  if (val.BusType != SYSBusTypeS(SYS_BUS_I2C) && val.BusType != SYSBusTypeS(SYS_BUS_SPI)) {
          isValid = false;
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid bus type; DMDx only supports SYS_BUS_SPI and SYS_BUS_I2C.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Bus Type", val.BusType,
                      __FILE__, __LINE__);
    }

  // Address Length is 0 to 4.
  if (val.BusType == SYSBusTypeS(SYS_BUS_I2C) && (val.AddressLength < MIN_ADD_LENGTH || val.AddressLength > MAX_ADD_LENGTH)) {
    isValid=false;

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Invalid Address length.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Address Length", val.AddressLength,
                    "Min", (UnsignedS)MIN_ADD_LENGTH,
                    "Max", (UnsignedS)MAX_ADD_LENGTH,
                    __FILE__, __LINE__);
  }

  // SPI Init 0 or 1
  if (val.BusType == SYSBusTypeS(SYS_BUS_SPI) && (val.AddressLength < MIN_SPI_INIT || val.AddressLength > MAX_SPI_INIT)) {
    isValid=false;

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Invalid Address length.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SPI Enable", (UnsignedS)val.SPIEnable,
                    "Min", (UnsignedS)MIN_SPI_INIT,
                    "Max", (UnsignedS)MAX_SPI_INIT,
                    __FILE__, __LINE__);
  }

  // Only SlaveID of 7 bits is supported for I2C.
  if (val.BusType == SYSBusTypeS(SYS_BUS_I2C) && (val.SlaveID < MIN_SLAVEID || val.SlaveID > MAX_SLAVEID)) {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SlaveID.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SlaveID", (UnsignedS)val.SlaveID,
                    "Min", (UnsignedS)MIN_SLAVEID,
                    "Max", (UnsignedS)MAX_SLAVEID,
                    __FILE__, __LINE__);
  }

  // SPI mode for SPI bus, 0-3
  if (val.BusType == SYSBusTypeS(SYS_BUS_SPI) && (val.SPIMode < MIN_SPI_MODE || val.SPIMode > MAX_SPI_MODE)) {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SPI mode.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SPI Mode", (UnsignedS)val.SPIMode,
                    "Min", (UnsignedS)MIN_SPI_MODE,
                    "Max", (UnsignedS)MAX_SPI_MODE,
                    __FILE__, __LINE__);
  }

  // only supports instances 0 - 39
  if ( (val.BusInstance < MIN_BUSINSTANCE) || (val.BusInstance > MAX_BUSINSTANCE)) {
      isValid = false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "InValid bus instance.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Bus Instance", val.BusInstance,
                      "Min", (UnsignedS)MIN_BUSINSTANCE,
                      "Max", (UnsignedS)MAX_BUSINSTANCE,
                      __FILE__, __LINE__);
  }

  return isValid;

}


void SYSTEM_PR_NO_PIN_CONFIG_BUS_SETUP_PHX::Write(UTL_GENERIC_STRUCT const &value)
{
  SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT& val= (SYSTEM_NO_PIN_CONFIG_BUS_SETUP_STRUCT&)value;
  std::string sduRsrcName(RSC_GRP_SDUI2C);
  // instances are 0 ..39. SDUIO1, SDUIO2,...,SDUIO40. SDUI2C1, SDUI2C2,...,SDUI2C40.
  std::stringstream rsrcNum;
  int num(1+val.BusInstance);
  rsrcNum << sduRsrcName << num;
  Core::Resource sduRsrc(rsrcNum.str());
  int slot(sduRsrc.getSlotId()); // slots are 0..19, 32..51.

  _BusConfigSetupMap[slot].ClockFrequency= val.ClockFrequency;
  _BusConfigSetupMap[slot].SlaveIDAdj= (val.SlaveID << 1);
  _BusConfigSetupMap[slot].AddressLength= val.AddressLength;
  _BusConfigSetupMap[slot].ClockFrequency= val.ClockFrequency;
  _BusConfigSetupMap[slot].SPIMode= val.SPIMode;
  _BusConfigSetupMap[slot].SPIEnable= val.SPIEnable;
  if (val.BusType == SYSBusTypeS(SYS_BUS_SPI)){ // SPR191526
    Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
    DutBusSPIInit (slot, val.ClockFrequency, val.SPIMode, val.SPIEnable);
  }
}




bool SYSTEM_PHX_PR_BUS_NO_PIN_IO_SETUP::Validate(const UTL_GENERIC_STRUCT& value) const {
    SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT& busSetup = (SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT&)value;
    bool valid = true;

    // only supports instances 0 - 39
    if ( (busSetup.BusInstance < MIN_BUSINSTANCE) || (busSetup.BusInstance > MAX_BUSINSTANCE)) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "InValid bus instance.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Bus Instance", busSetup.BusInstance,
                      "Min", (UnsignedS)MIN_BUSINSTANCE,
                      "Max", (UnsignedS)MAX_BUSINSTANCE,
                      __FILE__, __LINE__);
    }

    // only supports bus type parallel, SPI and I2c for now
    if ((busSetup.BusType != SYSBusTypeS(SYS_BUS_PARALLEL))
         &&(busSetup.BusType != SYSBusTypeS(SYS_BUS_I2C))
         &&(busSetup.BusType != SYSBusTypeS(SYS_BUS_SPI))) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Invalid bus type; DMDx only supports SYS_BUS_PARALLEL, SYS_BUS_SPI and SYS_BUS_I2C.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Bus Type", busSetup.BusType,
                      __FILE__, __LINE__);
    }

    SiteIter       siter = ActiveSites.Begin();
    // instances are 0 ..39. SDUIO1, SDUIO2,...,SDUIO40. SDUI2C1, SDUI2C2,...,SDUI2C40.
    std::stringstream rsrcNum;
    std::string sduRsrcName(RSC_GRP_SDUI2C);
    int num(1+busSetup.BusInstance);
    rsrcNum << sduRsrcName << num;
    Core::Resource sduRsrc(rsrcNum.str());
    int slot(sduRsrc.getSlotId()); // slots are 0..19, 32..51.
    unsigned int maxAddress(255);

    if (_BusConfigSetupMap[slot].AddressLength > 1)
      maxAddress = (0x1l << (_BusConfigSetupMap[slot].AddressLength * 8)) - 1; // the value shifted can be 33 bits length before subtracting 1.
    // valid Address range is 0 thru 2^(8*AddressLength)-1
    if (busSetup.BusType == SYSBusTypeS(SYS_BUS_I2C) && (busSetup.Address < MIN_ADDRESS || busSetup.Address > maxAddress)) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "InValid Address range.",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Address", busSetup.Address,
                      "Min", (UnsignedS)MIN_ADDRESS,
                      "Max", (UnsignedS)maxAddress,
                      __FILE__, __LINE__);
    }

    if (busSetup.BusType == SYSBusTypeS(SYS_BUS_SPI) && (busSetup.Address < 0 || busSetup.Address > 1)) {
	    valid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "InValid CS Hold",
                       UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "CS Hold", busSetup.Address,
                      "Min", (UnsignedS)0,
                      "Max", (UnsignedS)1,
                      __FILE__, __LINE__);
    }


   // valid Data range is 0 thru 0xff.
     // There is nothing to check for Read.
    if (busSetup.Task == SYSTEM_BUS_WRITE_WORD_TASK || busSetup.Task == SYSTEM_BUS_WRITE_ARRAY_TASK){
      unsigned int count = (int)unsigned(busSetup.Count);
      for (int idx=0; (idx<count) && (idx<busSetup.Data.GetSize()); idx++)
        {
          unsigned int dataUInt = (unsigned int)busSetup.Data[idx];
          if (dataUInt < MIN_DATA  || dataUInt > MAX_DATA ) {
            valid = false;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "InValid Data range.",
                            UTL_VOID, NO_SITES,
                            "Property", this->GetName(),
                            "Data", (UnsignedS)dataUInt,
                            "Min", (UnsignedS)MIN_DATA,
                            "Max", (UnsignedS)MAX_DATA,
                            __FILE__, __LINE__);
          }
        }
    }

    return valid;
  }

  // write
void SYSTEM_PHX_PR_BUS_NO_PIN_IO_SETUP::Write(const UTL_GENERIC_STRUCT& value) {
    SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT& busSetup = (SYSTEM_BUS_NO_PIN_IO_SETUP_STRUCT&)value;

    Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
    switch (busSetup.Task) {
    case SYSTEM_BUS_WRITE_WORD_TASK:
    case SYSTEM_BUS_WRITE_ARRAY_TASK: {
      SiteIter       siter = ActiveSites.Begin();
      // instances are 0 ..39. SDUIO1, SDUIO2,...,SDUIO40. SDUI2C1, SDUI2C2,...,SDUI2C40.
      std::stringstream rsrcNum;
      std::string sduRsrcName(RSC_GRP_SDUI2C);
      int num(1+busSetup.BusInstance);
      rsrcNum << sduRsrcName << num;
      Core::Resource sduRsrc(rsrcNum.str());
      int slot(sduRsrc.getSlotId()); // slots are 0..19, 32..51.
      int regAddr (busSetup.Address);

      if (busSetup.BusType == SYSBusTypeS(SYS_BUS_PARALLEL)){
        int data ((int)busSetup.Data[0]);
        DutBusIOWrite (  slot, regAddr , data);
      }
      else if (busSetup.BusType == SYSBusTypeS(SYS_BUS_I2C)){
        int asize = busSetup.Data.GetSize();
        unsigned char *buffer = new unsigned char[asize];
        for (int iloop = 0; iloop < asize; iloop++)
          {
            buffer[iloop] = (unsigned char) busSetup.Data[iloop];
          }
        DutBusI2cWrite (  slot,  regAddr, asize, buffer);
        delete[] buffer;
      }
      else if (busSetup.BusType == SYSBusTypeS(SYS_BUS_SPI)){
        int asize = busSetup.Data.GetSize();
        unsigned char *buffer = new unsigned char[asize];
        for (int iloop = 0; iloop < asize; iloop++)
          {
            buffer[iloop] = (unsigned char) busSetup.Data[iloop];
          }
        DutBusSPIWrite (  slot,  regAddr, asize, buffer);
        delete[] buffer;
      }
    }
      break;

    case SYSTEM_BUS_READ_WORD_TASK:
     case SYSTEM_BUS_READ_ARRAY_TASK: {
     // save the setup to global variable 'noPinBusReadSetup'
      // 'noPinBusReadSetup' is used in SYSTEM_PR_BUS_NO_PIN_READ_DATA property
      noPinBusReadSetup = &busSetup;

      // SYSTEM_PHX_PR_BUS_NO_PIN_READ_DATA property is called
      // from generic driver to finish reading data
    }
      break;

    } //switch (busSetup.Task)
}


void SYSTEM_PHX_PR_BUS_NO_PIN_READ_DATA::Read (UnsignedS1D& data) {

  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  std::stringstream rsrcNum;
  std::string sduRsrcName(RSC_GRP_SDUI2C);
  int num(1+noPinBusReadSetup->BusInstance);
  rsrcNum << sduRsrcName << num;
  Core::Resource sduRsrc(rsrcNum.str());
  int regAddr  = (unsigned short)(noPinBusReadSetup->Address);
  int value = 0;
  int slot( sduRsrc.getSlotId()); // slots are 0..19, 32..51.
  if (noPinBusReadSetup->BusType == SYSBusTypeS(SYS_BUS_PARALLEL)){
    DutBusIORead ( slot, regAddr, &value );
    data[0]= (UnsignedS) (value);
  }
  else if (noPinBusReadSetup->BusType == SYSBusTypeS(SYS_BUS_I2C)){
    int asize (noPinBusReadSetup->Count);
    unsigned char *buffer = new unsigned char[asize];
    DutBusI2cRead (slot, regAddr, asize, buffer);
    for (int iloop = 0; iloop < asize; iloop++)
      {
           data[iloop] = buffer[iloop];
       }

    delete[] buffer;
  }
  else if (noPinBusReadSetup->BusType == SYSBusTypeS(SYS_BUS_SPI)){
    int asize (noPinBusReadSetup->Count);
    unsigned char *buffer = new unsigned char[asize];
    DutBusSPIRead (slot, regAddr, asize, buffer);
    for (int iloop = 0; iloop < asize; iloop++)
      {
           data[iloop] = buffer[iloop];
       }

    delete[] buffer;
  }

}

bool SYSTEM_PR_CONFIG_BUS_SETUP_PHX::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  SYSTEM_CONFIG_BUS_SETUP_STRUCT const &val(static_cast<SYSTEM_CONFIG_BUS_SETUP_STRUCT const &>(value));
  bool isValid(true);

  utl_IPinMLIter pinItr(pins.Begin());
  int const hwType(pinItr->GetHardwareType());
  // Address Length is 0 to 4.
  if (SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType && (val.AddressLength < MIN_ADD_LENGTH || val.AddressLength > MAX_ADD_LENGTH)) {
    isValid=false;

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Invalid Address length.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Address Length", val.AddressLength,
                    "Min", (UnsignedS)MIN_ADD_LENGTH,
                    "Max", (UnsignedS)MAX_ADD_LENGTH,
                    __FILE__, __LINE__);
  }

  // SPI Init from AddressLength 0 or 1
  if (SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType && (val.SPIEnable < MIN_SPI_INIT || val.SPIEnable > MAX_SPI_INIT)) {
    isValid=false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Invalid Address length.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SPI Enable", val.SPIEnable,
                    "Min", (UnsignedS)MIN_SPI_INIT,
                    "Max", (UnsignedS)MAX_SPI_INIT,
                    __FILE__, __LINE__);
  }

  // Only SlaveID of 7 bits is supported.
  if (SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType && (val.SlaveID < MIN_SLAVEID || val.SlaveID > MAX_SLAVEID))
    {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SlaveID.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SlaveID", (UnsignedS)val.SlaveID,
                    "Min", (UnsignedS)MIN_SLAVEID,
                    "Max", (UnsignedS)MAX_SLAVEID,
                    __FILE__, __LINE__);
  }

  // SPI mode for SPI bus, 0-3
  if (SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType && (val.SPIMode < MIN_SPI_MODE || val.SPIMode > MAX_SPI_MODE)) {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SPIMode.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SPI Mode", (UnsignedS)val.SPIMode,
                    "Min", (UnsignedS)MIN_SPI_MODE,
                    "Max", (UnsignedS)MAX_SPI_MODE,
                    __FILE__, __LINE__);
  }

  return isValid;
}

bool SYSTEM_PR_CONFIG_BUS_SETUP_PHX::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  SYSTEM_CONFIG_BUS_SETUP_STRUCT const &val(static_cast<SYSTEM_CONFIG_BUS_SETUP_STRUCT const &>(value));
  bool isValid(true);

  isValid = SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType || SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType; // only supports SPI and I2C not DUTIO
  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                    hwType,
                    "Property", GetName(),
                    __FILE__, __LINE__);

  // Address Length is 0 to 4.
  if (SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType && (val.AddressLength<MIN_ADD_LENGTH || val.AddressLength>MAX_ADD_LENGTH)) {
    isValid=false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Invalid Address length.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Address Length", val.AddressLength,
                    "Min", (UnsignedS)MIN_ADD_LENGTH,
                    "Max", (UnsignedS)MAX_ADD_LENGTH,
                    __FILE__, __LINE__);
  }

  // SPI Init from AddressLength 0 or 1
  if (SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType && (val.SPIEnable < MIN_SPI_INIT || val.SPIEnable > MAX_SPI_INIT)) {
    isValid=false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Invalid SPI Enable.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SPI Enable", val.SPIEnable,
                    "Min", (UnsignedS)MIN_SPI_INIT,
                    "Max", (UnsignedS)MAX_SPI_INIT,
                    __FILE__, __LINE__);
  }

  // Only SlaveID of 7 bits is supported.
  if (SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType && (val.SlaveID < MIN_SLAVEID || val.SlaveID > MAX_SLAVEID)) {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SlaveID.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SlaveID", (UnsignedS)val.SlaveID,
                    "Min", (UnsignedS)MIN_SLAVEID,
                    "Max", (UnsignedS)MAX_SLAVEID,
                    __FILE__, __LINE__);
  }

  // SPI mode for SPI bus, 0-3
  if (SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType && (val.SPIMode < MIN_SPI_MODE || val.SPIMode > MAX_SPI_MODE)) {
      isValid=false;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid SPIMode.",
                   UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "SPI Mode", (UnsignedS)val.SPIMode,
                    "Min", (UnsignedS)MIN_SPI_MODE,
                    "Max", (UnsignedS)MAX_SPI_MODE,
                    __FILE__, __LINE__);
  }

  return isValid;
}

void SYSTEM_PR_CONFIG_BUS_SETUP_PHX::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  SYSTEM_CONFIG_BUS_SETUP_STRUCT& val= (SYSTEM_CONFIG_BUS_SETUP_STRUCT&)value;
  // Save the configurations/setings per slot
  for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
    int slot (pinItr->GetBoardSlot());
    int const hwType(pinItr->GetHardwareType());
    _BusConfigSetupMap[slot].ClockFrequency= val.ClockFrequency;
    _BusConfigSetupMap[slot].SlaveIDAdj= (val.SlaveID << 1);
    _BusConfigSetupMap[slot].AddressLength= val.AddressLength;
    _BusConfigSetupMap[slot].SPIMode= val.SPIMode;
    _BusConfigSetupMap[slot].SPIEnable= val.SPIEnable;
    if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeSPI()){
      DutBusSPIInit (slot, val.ClockFrequency, val.SPIMode, val.SPIEnable);
    }
  }
}

bool SYSTEM_PR_BUS_IO_SETUP_PHX::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  SYSTEM_BUS_IO_SETUP_STRUCT const &val(static_cast<SYSTEM_BUS_IO_SETUP_STRUCT const &>(value));
  bool isValid(true);

  for (utl_IPinMLIter pinItr(pins.Begin()); isValid && !pinItr.End(); ++pinItr) {
    int const hwType(pinItr->GetHardwareType());
    isValid = (SYSTEM_PHX_DRIVER::GetHWTypeIO() == hwType ) ||
      (SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType ) ||
      (SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType );

    if (!isValid){
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin type, Valid pins are SDUIO1..40, SDUI2C1..40 or SDUSPI1..40.",
                      *sysPropMgr->GetCurrentPins(), NO_SITES,
                      "Property", GetName(),
                      __FILE__, __LINE__);
      break;
    }

    if (SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType || SYSTEM_PHX_DRIVER::GetHWTypeIO() == hwType) { // Not on SPI port
    int slot (pinItr->GetBoardSlot());
    unsigned int maxAddress(255);
    if (_BusConfigSetupMap[slot].AddressLength > 1)
      maxAddress = (0x1l << (_BusConfigSetupMap[slot].AddressLength * 8)) - 1; // the value shifted can be 33 bits length before subtracting 1.
    // valid Address range is 0 thru 2^(8*AddressLength)-1
    if ((val.Address < MIN_ADDRESS) || (val.Address > maxAddress)){
      isValid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "InValid Address range.",
                      UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Address", val.Address,
                      "Min", (UnsignedS)MIN_ADDRESS,
                      "Max", (UnsignedS)maxAddress,
                      __FILE__, __LINE__);
    }
    }

    if (SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType) { // SPI port
      if ((val.Address < 0) || (val.Address > 1)){
	isValid = false;
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			"InValid SPI CS Hold.",
			UTL_VOID, NO_SITES,
			"Property", this->GetName(),
			"Address", val.Address,
			"Min", (UnsignedS)0,
			"Max", (UnsignedS)1,
			__FILE__, __LINE__);
      }
    }

    // valid Data range is 0 thru 0xff
    if ((val.Data < MIN_DATA) || (val.Data > MAX_DATA )){
      isValid = false;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "InValid Data range .",
                      UTL_VOID, NO_SITES,
                      "Property", this->GetName(),
                      "Data", val.Data,
                      "Min", (UnsignedS)MIN_DATA,
                      "Max", (UnsignedS)MAX_DATA,
                      __FILE__, __LINE__);
    }
    if (!isValid)
      break;
  }

  return isValid;
}

bool SYSTEM_PR_BUS_IO_SETUP_PHX::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{

  SYSTEM_BUS_IO_SETUP_STRUCT const &val(static_cast<SYSTEM_BUS_IO_SETUP_STRUCT const &>(value));
  bool isValid(true);

  isValid =  (SYSTEM_PHX_DRIVER::GetHWTypeIO() == hwType ) ||
    (SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType ) ||
    (SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType );
  if (!isValid)
    UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid pin",
                    hwType,
                    "Property", GetName(),
                    __FILE__, __LINE__);


  // valid Address range is 0 thru 0xff
  if ((val.Address < MIN_ADDRESS)){
    isValid = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid Address range.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Address", val.Address,
                    "Min", (UnsignedS)MIN_ADDRESS,
                    __FILE__, __LINE__);

  }

  // valid Data range is 0 thru 0xff
  if ((val.Data < MIN_DATA) || (val.Data > MAX_DATA )) {
    isValid = false;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "InValid Data range.",
                    UTL_VOID, NO_SITES,
                    "Property", this->GetName(),
                    "Data", val.Data,
                    "Min", (UnsignedS)MIN_DATA,
                    "Max", (UnsignedS)MAX_DATA,
                    __FILE__, __LINE__);
  }

  return isValid;
}


void SYSTEM_PR_BUS_IO_SETUP_PHX::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  SYSTEM_BUS_IO_SETUP_STRUCT  &val = (SYSTEM_BUS_IO_SETUP_STRUCT &)value;

  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter dataItr(val.Data, pinItr);
// need to save the resources that we already iterated on so we can skip the redundant resources.
  Core::Resource prevProg;

  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  switch (val.Task) {
  case SYSTEM_BUS_WRITE_WORD_TASK:
  case SYSTEM_BUS_WRITE_ARRAY_TASK:{
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      // get HW type from the iterator and check if it's HW types
      int hwType = pinItr->GetHardwareType();
      const Core::ResourceItem &rItem(pinItr->GetTesterBusResourceItem());

	  if (prevProg.hasIntersect(rItem)) 
		  continue; //if the rsrc (or the slot in this case) is redundant then skip to the next one.
	  prevProg += rItem;
      
      int slot (rItem.getSlotId());
      int regAddr  = (val.Address);

      if ((hwType == SYSTEM_PHX_DRIVER::GetHWTypeIO()) && (val.Task == SYSTEM_BUS_WRITE_WORD_TASK)) {// Dut Bus IO only supports Word write or read.
        int data(*dataItr);
        DutBusIOWrite ( slot, regAddr, data );
      }//if hwtype is parallel bus
      else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeI2C()){
        int asize = val.Data.GetSize();
        unsigned char *buffer = new unsigned char[asize];
        for (int iloop = 0; iloop < asize; iloop++)
          {
            buffer[iloop] = (unsigned char) val.Data[pinItr->GetSite()][iloop];
          }
        DutBusI2cWrite (  slot,  regAddr, asize, buffer);
        delete[] buffer;
      }//if hwtype is I2c bus
      else if (hwType == SYSTEM_PHX_DRIVER::GetHWTypeSPI()){
        int asize = val.Data.GetSize();
        unsigned char *buffer = new unsigned char[asize];
        for (int iloop = 0; iloop < asize; iloop++)
          {
            buffer[iloop] = (unsigned char) val.Data[pinItr->GetSite()][iloop];
          }
        DutBusSPIWrite (  slot, regAddr, asize, buffer);
        delete[] buffer;
      }//if hwtype is I2c bus

    }
  }
    break;

  case SYSTEM_BUS_READ_WORD_TASK:
  case SYSTEM_BUS_READ_ARRAY_TASK:{
    // save the setup to global variable 'busReadSetup'
    // 'busReadSetup' is used in SYSTEM_PR_BUS_READ_DATA property
     busReadSetup = &val;
  }
    break;
  } //switch (val.Task) {

}

void SYSTEM_PR_BUS_READ_DATA_PHX::Read(utl_IPinML const &pins, UnsignedM1D &data)
{
  utl_IPinMLIter pinItr;
  // need to save the slots and sites that we already iterated on so we can skip the redundant slots.
  typedef std::map<int, SITE> SlotSiteMap; // slot, site#
  SlotSiteMap slotSiteMap;
  bool foundRedundantRsrc=false;
  SITE savedSite;

  Cosmos::SysMutex::Lock lock(PhxSysRoot::get().mutex());
  utl_IRWUnsignedM1DIter dataItr(data, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const hwType(pinItr->GetHardwareType());
    int slot (pinItr->GetBoardSlot());

    // if the slot is redundant, then copy the saved data to the current site and skip this slot.
    //iterate in the slot list and check if the current slot is in the saved map.
    //The Map will contain the slots that are not redundant.
    foundRedundantRsrc=false;

    for(SlotSiteMap::const_iterator slotSiteItr(slotSiteMap.begin()), 
			etr(slotSiteMap.end()); slotSiteItr != etr; ++slotSiteItr){
	  if (slot == slotSiteItr->first){
        foundRedundantRsrc=true;
        savedSite = slotSiteItr->second;
        break;
      }
    }

    if (!foundRedundantRsrc )
      slotSiteMap[slot]=pinItr->GetSite(); //if not redundant,then save this new slot and site   


    if (SYSTEM_PHX_DRIVER::GetHWTypeIO() == hwType ){
      if (foundRedundantRsrc) {
        data[pinItr->GetSite()] = data[savedSite];
        continue;
      }

	  int value = 0;
      DutBusIORead (slot, busReadSetup->Address, &value );
      *dataItr=value;
    }
    else if(SYSTEM_PHX_DRIVER::GetHWTypeI2C() == hwType) {
    //if the slot is redundant then save the data of current site then skip to the next slot.
      int asize (busReadSetup->Count);
      if (foundRedundantRsrc) {
        for (int iloop1 = 0; iloop1 < asize; iloop1++)
          {
            data[pinItr->GetSite()][iloop1] = data[savedSite][iloop1];
          }
        continue;
      }

      int addrRd =  busReadSetup->Address;
      unsigned char *buffer = new unsigned char[asize];

      DutBusI2cRead (slot, busReadSetup->Address, asize, buffer);
      for (int iloop = 0; iloop < asize; iloop++)
        {
          data[pinItr->GetSite()][iloop] = buffer[iloop];
        }
      delete[] buffer;
    }
    else if(SYSTEM_PHX_DRIVER::GetHWTypeSPI() == hwType ) {
    //if the slot is redundant then save the data of current site then skip to the next slot.
      int asize (busReadSetup->Count);
      if (foundRedundantRsrc) {
        for (int iloop1 = 0; iloop1 < asize; iloop1++)
          {
            data[pinItr->GetSite()][iloop1] = data[savedSite][iloop1];
          }
        continue;
      }

      int addrRd =  busReadSetup->Address;
      unsigned char *buffer = new unsigned char[asize];

      DutBusSPIRead (slot, busReadSetup->Address, asize, buffer);
      for (int iloop = 0; iloop < asize; iloop++)
        {
          data[pinItr->GetSite()][iloop] = buffer[iloop];
        }
      delete[] buffer;
    }
  }
}

// keep instance name below lower case
// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_system_phx_driver_instance()
{
  if (!driverInstance)
    driverInstance = new SYSTEM_PHX_DRIVER();
  sysPropMgr = driverInstance->GetPropertyManager();
  return driverInstance;
}

void XSystemWrapper::startup()
{
  if (isSystemStarted)
    return;

  // TODO cannot be in config/xseries_initMgr as not all info are in itable yet, also have x lib dependencies
  // for now duplicate code in system/system_phx

  // if here we are on a PHX (no need to check for it)
  Core::TesterBusIf testerBusIf;
  Core::TesterBus::InstrumentTable const &itable = Core::TesterBus::InstrumentTable::getInstrumentTable();
  Cosmos::BitMask const &xslots(itable.getLabeledSlots("Xseries"));
  Cosmos::BitMask const &rfeSlots(itable.getLabeledSlots("RFSupp"));
  Cosmos::BitMask phxBigBusSlots;

  // add Phx boards with translated BigBus to SegBus
  phxBigBusSlots = itable.getLabeledSlots("PhxWithBigBus");

  if (xslots.empty() && rfeSlots.empty() && phxBigBusSlots.empty())
    return; // no adapted Xseries boards, nothing to init


  // We are here because there is at least an Xseries board on the system
  // it has to be PHX or Xseries because we are here, otherwise it is a bug
  // TODO all extra entries (.e testhead backplane, rf gen on carte mainframe 100...) should already be in itable
  // so there should be no need to expent board entry array size
  // TODO add backplane (phxslot 31)?
  int const arraySize(xslots.numBits() + rfeSlots.numBits() + phxBigBusSlots.numBits());
  int adx(0);
  EXTM_BOARD_ENTRY *boards = new EXTM_BOARD_ENTRY[arraySize];
  Core::TesterBus::InstrumentTable::InstrBaseList const &instruments(itable.getInstruments());
  for (Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator itr(instruments.begin()), iEnd(instruments.end()); itr != iEnd; ++itr) {
    Core::InstrumentBase *const inst(*itr);
    int slot(inst->getSlotId());
    bool const isRfeSlot(rfeSlots[slot]);
    if (xslots[slot] || isRfeSlot || phxBigBusSlots[slot]) { // if one of the adapted Xseries board
      int crate((isRfeSlot) ? 100 : 101);
      if (isRfeSlot) // hack for RFE
        slot -= 191; // boards on RACK stored in virtual bucket 6; UTL 1 based, TB 0 based

      // get the adapted Xseries board's instrument ID
      Core::InstrumentId const &instID((isRfeSlot) ? inst->getId() : static_cast<Core::Instrument *const>(inst)->listModules(false).front()->getId());
      unsigned short PNprefix(0); // Default to 0 if exception translating part number
      unsigned short PNnumber(0); // Default to 0 if exception translating part number
      try {
          std::string const		&partNumber ( instID.partNum());
          std::string::size_type sz;
          PNprefix = std::stoi (partNumber,&sz);
          PNnumber = std::stoi(partNumber.substr(sz+1,std::string::npos));
      }
      catch (...) {}

      unsigned short const PNvariation(atoi(instID.variationId().c_str()));
      std::string const& revision(instID.revisionId());
      char revNum[3] = {'\0', '\0', '\0' };
      strncpy(revNum, revision.c_str(), 2);
      unsigned short const	PNrevision(((revNum[0] << 8) & 0xFF00) + (revNum[1] & 0x00FF));

      boards[adx].crate = crate;
      boards[adx].slot = slot;
      boards[adx].pfx = PNprefix;
      boards[adx].id = PNnumber;
      boards[adx].var = PNvariation;
      boards[adx].rev = PNrevision;
      boards[adx].bank = 0;
      boards[adx].spare = 0;
      boards[adx].snum = 0xffffffff;
      boards[adx].hssptr = NULL;
      boards[adx].hss_offset = 0;
      ++adx;
    }
  }
  ::PHX_XSystemStartup(testerBusIf.isSimMode(), adx, boards);
  // TODO process return value of PHX_XSystemStartup?
  if ( boards != NULL )
  {
	  delete[] boards;
  }
  isSystemStarted = true;
}

void SYSTEM_PHX_IO_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel(SYSTEM_PHX_NAME, IO_GDT_PANEL, new UTL_GDT_PANEL("GDT_IO_Link", "system_io.xml", hwtypeName, GetHardwareType()));
}

void SYSTEM_PHX_I2C_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel(SYSTEM_PHX_NAME, I2C_GDT_PANEL, new UTL_GDT_PANEL("GDT_I2C_Link", "system_i2c.xml", hwtypeName, GetHardwareType()));
}

void SYSTEM_PHX_SPI_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel(SYSTEM_PHX_NAME, SPI_GDT_PANEL, new UTL_GDT_PANEL("GDT_SPI_Link", "system_spi.xml", hwtypeName, GetHardwareType()));
  LoadEnum( SYS_GDT_PR_SPI_MODE, 	0, "CPOL0_CPHA0",   SYS_SPI_CPOL0_CPHA0);	
  LoadEnum( SYS_GDT_PR_SPI_MODE, 	1, "CPOL0_CPHA1",   SYS_SPI_CPOL0_CPHA1);		
  LoadEnum( SYS_GDT_PR_SPI_MODE, 	2, "CPOL1_CPHA0",   SYS_SPI_CPOL1_CPHA0);		
  LoadEnum( SYS_GDT_PR_SPI_MODE, 	3, "CPOL1_CPHA1",   SYS_SPI_CPOL1_CPHA1);	
  SetPropertyValueIntS(SYS_GDT_PR_SPI_MODE, 0, -1, 0);
}

void SYSTEM_PHX_PWR_GDT_Instrument::InitializeSpecific()
{
  // register the GDT panel for the hardware type
  RegisterPanel(SYSTEM_PHX_NAME, SYS_GDT_PANEL, new UTL_GDT_PANEL("GDT_PWR_Link", "system_pwr.xml", hwtypeName, GetHardwareType()));
}
