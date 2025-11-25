//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLPropertyManager.cpp
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2007-02-20 jvf   SPR 112576 - created 
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "dev/UTLPropertyS.h"
#include "dev/UTLPropertyM.h"
#include "dev/UTLPropertyPM1D.h"
#include "dev/UTLPropertyPM2D.h"
#include "utl_PinML.h"
#include "comm_utils/TraceLog.h"
#include "cosmlib/string_util/EnvAccess.h"
#include <sys/time.h>
#include <math.h>

using namespace LTXC;
//-------------------------------------------------------------------------------
namespace {
	//-------------------------------------------------------------------------
	// Thread support object, moving dynamic data out of PropertyManager for threading support.
	class PropMem : public Core::HWContext::Memory { 
        UTL_PROPERTY_MANAGER::ContextData _data;
		~PropMem() {} // Only deletable by baseclass managed object destroy method
		PropMem() { }
	public:
        void   setData(const UTL_PROPERTY_MANAGER::ContextData &d) { _data = d; }
		void                          setPins(const UTL::PinML *p) { _data.pins   = p; }
		void                              setDriver(UTL_DRIVER *d) { _data.driver = d; }
		void setScope(UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE *s) { _data.scope  = s; }
		const UTL::PinML                          *getPins() const { return _data.pins; }
		UTL_DRIVER                              *getDriver() const { return _data.driver; }
		UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE *getScope() const { return _data.scope; }
        const UTL_PROPERTY_MANAGER::ContextData   &getData() const { return _data; }

		static PropMem *find(const UTL_PROPERTY_MANAGER *pm, Core::HWContext &hwc=Core::HWContext::getCurrentThreadHWContext()) {
			return static_cast<PropMem*>(hwc.getContextMemory(pm)); 
		}
		static PropMem *get(const UTL_PROPERTY_MANAGER *pm, Core::HWContext &hwc=Core::HWContext::getCurrentThreadHWContext()) {
			PropMem *pmem(find(pm, hwc));
			if (!pmem) hwc.setContextMemory(pm, (pmem = new PropMem));
			return pmem;
		}

	private: // Disallow copies of any kind.
		PropMem(const PropMem&);
		PropMem &operator=(const PropMem&);
	};
	//-------------------------------------------------------------------------
	// Static private flags moved to private namespace.
	//---------------------------------------------------------
	Cosmos::Mutex _globalMutex(__FILE__);
	// DEFINITIONS (These may need to move to PropMem if they are not truly global.
	//---------------------------------------------------------
	bool DriverCallRedundancyCheck = true;
	bool ExtendedValidation = false;
	bool ProgramRunning = true;
	bool QuickSimulation = false;
	bool PropertyValidation = true;
	bool Simulation = true;
	bool UserFunctionRunning = false;

    const UTL::StringS _nullStrS = "";
	const std::vector<UTL_DRIVER*> _nullDriverList;
}

//--------------------------------------------------------------------------------------------------
//---PropMem access interfaces from propertyManager-


UTL_DRIVER* UTL_PROPERTY_MANAGER::GetDriver(Core::HWContext &hwc) const {
	PropMem *pmem(PropMem::find(this, hwc));
	return !pmem ? 0 : pmem->getDriver();
}

const UTL::PinML* UTL_PROPERTY_MANAGER::GetCurrentPins() const { 
	return GetCurrentPins(Core::HWContext::getCurrentThreadHWContext()); 
}

const UTL::PinML* UTL_PROPERTY_MANAGER::GetCurrentPins(Core::HWContext &hwc) const {
	PropMem *pmem(PropMem::find(this, hwc));
	return !pmem ? 0 : pmem->getPins();
}

UTL_PROPERTY_MANAGER::ContextData::ContextData():
    pins(0), driver(0), scope(0) 
{
}

UTL_PROPERTY_MANAGER::StuffContext::~StuffContext()
{
	static_cast<PropMem*>(_restore.get())->setData(_priorData);
}

UTL_PROPERTY_MANAGER::StuffContext::StuffContext(Core::HWContext &hwc, const UTL_PROPERTY_MANAGER *mgr, 
												 UTL_DRIVER *d, const UTL::PinML *p,
                                                 UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE *s, bool doit):
	_restore(PropMem::get(mgr, hwc)),
	_priorData(static_cast<PropMem*>(_restore.get())->getData())
{
    if (!doit) return;
	PropMem *pmem(static_cast<PropMem*>(_restore.get()));
	if (d) pmem->setDriver(d);
	if (p) pmem->setPins(p);
	if (s) pmem->setScope(s);
}

UTL_PROPERTY_MANAGER::StuffContext::StuffContext(const UTL_PROPERTY_MANAGER *mgr, 
												 UTL_DRIVER *d, const UTL::PinML *p):
	_restore(PropMem::get(mgr)),
	_priorData(static_cast<PropMem*>(_restore.get())->getData())
{
	PropMem *pmem(static_cast<PropMem*>(_restore.get()));
	if (d) pmem->setDriver(d);
	if (p) pmem->setPins(p);
}

UTL_PROPERTY_MANAGER::StuffContext::StuffContext(const UTL_PROPERTY_MANAGER *mgr, const UTL::PinML &p):
	_restore(PropMem::get(mgr)),
	_priorData(static_cast<PropMem*>(_restore.get())->getData())
{
	static_cast<PropMem*>(_restore.get())->setPins(&p);
}

UTL_PROPERTY_MANAGER::StuffContext::StuffContext(const UTL_PROPERTY_MANAGER *mgr, int property_id, 
												 int hardware_type, const UTL::PinML *p):
	_restore(PropMem::get(mgr)),
	_priorData(static_cast<PropMem*>(_restore.get())->getData())
{
	PropMem *pmem(static_cast<PropMem*>(_restore.get()));
	if (p) pmem->setPins(p);

	if (hardware_type >= mgr->getNumHwTypes())
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid hardware type", 
						UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	else {
		const DriverList &drivers(mgr->hwtypeDrivers(hardware_type));
		if (drivers.size() > 1) {
			for(DriverList::const_iterator idriver(drivers.begin()),
					etr(drivers.end()); idriver != etr ; ++idriver)
				if ((*idriver)->GetProperty(property_id)) {
					pmem->setDriver(*idriver);
					return;
				}
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid property ID",
							UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		}
		else if (!drivers.empty())
			pmem->setDriver(drivers[0]);
	}
}

void UTL_PROPERTY_MANAGER::StuffContext::updateDriver(UTL_DRIVER *d)
{
	static_cast<PropMem*>(_restore.get())->setDriver(d);
}

//-------------------------------------------------------------------------------
utl_HWAttr UTL_PROPERTY_MANAGER::AccessedHWTypes;
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_PROPERTY_MANAGER public methods
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_PROPERTY_MANAGER
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_PROPERTY_MANAGER::UTL_PROPERTY_MANAGER (int property_manager_id, UTL_DRIVER* generic_driver) : 
	_pmId(property_manager_id), _genericDriver(*generic_driver), VTDriver(NULL)
{
	isVirtualTestEnabled = UTL_DRIVER_MANAGER::GetDriverManager()->isVirtualTest();
	
	if (!generic_driver)
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Null GenericDriver for PropertyManager", UTL_VOID, NO_SITES,
						"PropertyManagerId", IntS(property_manager_id), __FILE__, __LINE__);
}
  
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ~UTL_PROPERTY_MANAGER
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_PROPERTY_MANAGER::~UTL_PROPERTY_MANAGER ()
{
}
	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DumpProperty
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
	struct DUMP_INFO {
		int Property;
		UTL_PROPERTY_DESCRIPTION Description;
		UTL::StringS Driver;
		UTL::StringS Value;
	};
}
void UTL_PROPERTY_MANAGER::DumpProperty (ostream& stream, UTL_PROPERTY_DUMP_TYPE dump_type, const PinML& pins, int start, int end) const
{
  std::vector<DUMP_INFO> dump;
  DUMP_INFO dump_data;

  // loop properties
  for (int property_id = 0 ; property_id < getNumProperties(); ++property_id) {
    // dump if correct type
    if ((dump_type == UTL_PROPERTY_DUMP_INTERNAL &&  GetPropertyType(property_id) == UTL_PROPERTY_TYPE_INTERNAL) ||
        (dump_type == UTL_PROPERTY_DUMP_EXTERNAL && (GetPropertyType(property_id) == UTL_PROPERTY_TYPE_EXTERNAL ||
													 GetPropertyType(property_id) == UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL)) ||
        dump_type == UTL_PROPERTY_DUMP_ALL)
    {
      // save property id
      dump_data.Property = property_id;

      // non pin based property
      if (GetPropertyValueType(property_id) & 0x3F)
      {
		const DriverList &drivers(GetRegisteredDrivers());
		for(DriverList::const_iterator idriver(drivers.begin()),
				etr(drivers.end()); idriver != etr ; ++idriver) {
		  UTL_DRIVER *currDriver(*idriver);

          // save driver
          dump_data.Driver = currDriver->GetDriverName();

          // get property object
          UTL_PROPERTY* property = currDriver->GetProperty(property_id);

          // save property description
          dump_data.Description = (UTL_PROPERTY_DESCRIPTION)0;
          if (property)
            dump_data.Description = property->GetDescription();

          // save data
          dump_data.Value = "<not applicable>";
          if (property && (property->HasRead() || property->HasCache()))
            dump_data.Value = property->GetText();

          // add line
          dump.push_back(dump_data);
        }
      }

      // pin based property
      else if (GetPropertyValueType(property_id) & 0xC0)
      {
        UTL_PROPERTY_MANAGER::StuffContext stuffer(this, pins);
		const UTL_PIN2DRIVER_LIST &drivers(GetDriverList(pins));
		for(UTL_PIN2DRIVER_LIST::const_iterator idriver(drivers.begin()),
				etr(drivers.end()); idriver != etr ; ++idriver) {

		  UTL_DRIVER *currDriver(idriver->Driver);

          // save driver
          dump_data.Driver = currDriver->GetDriverName();

          // get property object
          UTL_PROPERTY* property(currDriver->GetProperty(property_id));

          // save property description
          dump_data.Description = (UTL_PROPERTY_DESCRIPTION)0;
          if (property)
            dump_data.Description = property->GetDescription();

          // save data
          dump_data.Value = "<not applicable>";
          if (property && (property->HasRead() || property->HasCache()))
			dump_data.Value = property->GetText(idriver->Pins);

          // add line
          dump.push_back(dump_data);
        }
      }

      // anything else
      else
      {
        dump_data.Description = (UTL_PROPERTY_DESCRIPTION)0;
        dump_data.Driver = "<not applicable>";
        dump_data.Value = "<not applicable>";
        dump.push_back(dump_data);
      }
    }
  }

  using namespace std;
  // display header
  const char* types[] = {"Internal", "External", "All     " };
  stream << "+" << setfill('-') << setw(156) << "+" << endl;
  stream << "| Generic Driver: " << setiosflags(ios::left) << setfill(' ') << setw(24) << GetGenericDriverName() << "Pins: " << setw(15) << pins.GetName() << "Type: " << types[dump_type] << setw(79) << " " << "|" << endl;
  stream << setfill('-') << setw(39) << "+" << setw(23) << "+" << setw(11) << "+" << setw(83) << "+" << "+" << endl;
  stream << "| Property                             | Physical Driver      | RCVWRCGL | Value                                                                            |\n";
  stream << setfill('-') << setw(39) << "+" << setw(23) << "+" << setw(11) << "+" << setw(83) << "+" << "+" << endl;

  // display properties
  int last_property = -1;
  for(std::vector<DUMP_INFO>::iterator idump(dump.begin()),
		  edr(dump.end()); idump != edr ; ++idump)
  {
    // display property ID and name
    if (idump->Property != last_property)
    {
      stream << "| " << setiosflags(ios::right) << setw(4) << setfill('0') << idump->Property;
      stream << " " << resetiosflags(ios::right) << setiosflags(ios::left) << setw(32) << setfill(' ') << GetPropertyName(idump->Property);
    }
    else
      stream << "|" << setw(38) << " ";
    last_property = idump->Property;

    // display driver name
    stream << "| " << setw(20) << idump->Driver << " ";

    // display property flags
    stream << "| ";
    for (short i = 0 ; i < 8 ; i++)
      stream << (idump->Description & (UTL_PROPERTY_DESCRIPTION)(1 << i) ? "x" : ".");
    stream << " ";

    // format data
    if (idump->Value.Length() == 0 || idump->Value == "UTL_VOID"  || idump->Value == "empty PinML")
		idump->Value = "<void>";
    stream << "| " << setw(80) << idump->Value << " |" << endl;
  }

  // display footer
  stream << setfill('-') << setw(39) << "+" << setw(23) << "+" << setw(11) << "+" << setw(83) << "+" << "+" << endl;

  // clear vector
  dump.clear();
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetDriverCallRedundancyCheck
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if has driver call redundancy flag
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::GetDriverCallRedundancyCheck (void)
{
  return DriverCallRedundancyCheck;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetDriverList
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const UTL_PIN2DRIVER_LIST& UTL_PROPERTY_MANAGER::GetDriverList (const PinML& pins, Core::HWContext &hwc) const 
{
  PropMem &pmem(*PropMem::get(this, hwc));

  if (pmem.getScope()) // check if we are forcing scope.  If so let it determine drivers.
	return pmem.getScope()->GetDriverList(pins);

  // check if list is up to date
  if (UTL_CheckDriverPinCache(pins, _pmId, getDriverLookupTable(), GetGenericDriverName()) == 0)
	return utl_PinDriverCache::getEmptyP2DList();

  // return driver list
  return UTL_GetDriverList(pins, _pmId);
}

void UTL_PROPERTY_MANAGER::GetDrivers (int property_id, std::vector <UTL_DRIVER*>& drivers) const
{
    drivers.clear();
    drivers.reserve(10);
	const DriverList &dlist(GetRegisteredDrivers());
	for(DriverList::const_iterator idriver(dlist.begin()),
				etr(dlist.end()); idriver != etr ; ++idriver) {
	  UTL_DRIVER *currDriver(*idriver);
	  if (currDriver && currDriver->GetProperty(property_id))
		  drivers.push_back(currDriver);
	}
}

void UTL_PROPERTY_MANAGER::GetDrivers (int property_id, const UTL::PinML& pins, UTL_PIN2DRIVER_LIST& drivers) const
{
    drivers.clear();
    drivers.reserve(10);

    // check if list is up to date
    if (UTL_CheckDriverPinCache(pins, _pmId, getDriverLookupTable(), GetGenericDriverName()) == 0)
        return;

    // go through the list and copy only the drivers that have the property:
    const UTL_PIN2DRIVER_LIST &driver_list(UTL_GetDriverList(pins, _pmId));
    for(UTL_PIN2DRIVER_LIST::const_iterator idriver(driver_list.begin()),
			etr(driver_list.end()); idriver != etr ; ++idriver)
        if (idriver->Driver->GetProperty(property_id))
            drivers.push_back(*idriver);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetExtendedValidation
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if it has extended validation
bool UTL_PROPERTY_MANAGER::GetExtendedValidation (void)
{
  return ExtendedValidation;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetGenericDriverName
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if it has extended validation
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const char* UTL_PROPERTY_MANAGER::GetGenericDriverName (void) const
{
  return _genericDriver.GetDriverName();
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetID
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the property manager ID
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int UTL_PROPERTY_MANAGER::GetID() const
{
  return _pmId;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetProgramRunning
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if programm running
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::GetProgramRunning (void)
{
  return ProgramRunning;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if there is a registered virtual test driver, it's enabled, and
// not suspended.
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::IsVirtualTestDriverActive() const
{
    return isVirtualTestEnabled && VTDriver && ProgramRunning &&
        !UTL_DRIVER_MANAGER::GetDriverManager()->isVirtualTestSuspended();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the pointer to the property of current driver.
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_PROPERTY* UTL_PROPERTY_MANAGER::GetPropertyInstance(int property_id) const
{
  PropMem *pmem(PropMem::find(this));
  if (!pmem) return 0;
  if (!pmem->getDriver()) return 0;
  return pmem->getDriver()->GetProperty(property_id);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyName, nullInfo value is "<empty>" so must handle invalid specially
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const StringS& UTL_PROPERTY_MANAGER::GetPropertyName(int property_id) const
{
  // check property property_id
  if (InvalidPropertyID(property_id))
    return _nullStrS;

  // return property name
  return getPropertyInfo(property_id).Name;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyUnits, nullInfo value is " " so must handle invalid specially
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const StringS& UTL_PROPERTY_MANAGER::GetPropertyUnits(int property_id) const
{
  // check property property_id
  if (InvalidPropertyID(property_id))
    return _nullStrS;

  // return property units
  return getPropertyInfo(property_id).Units;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyType
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_PROPERTY_TYPE UTL_PROPERTY_MANAGER::GetPropertyType(int property_id) const
{
  return getPropertyInfo(property_id).Type;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyType
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
PINTYPE_CONSTRAINT_TYPE UTL_PROPERTY_MANAGER::GetPropertyConstraintType(int property_id) const
{
  return getPropertyInfo(property_id).CSType;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyValueType
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_PROPERTY_VALUE_TYPE UTL_PROPERTY_MANAGER::GetPropertyValueType(int property_id) const
{
  return getPropertyInfo(property_id).ValueType;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyValidation
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if any property should be validated
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::GetPropertyValidation (void)
{
  return PropertyValidation;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if a specific property should be validated
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::GetPropertyValidation (UTL_PROPERTY* property)
{
  return PropertyValidation && property->HasValidate() &&
  		(ProgramRunning || property->HasParamCheckSupport());
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetSimulation
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if in simulation mode
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::GetSimulation (void)
{
  return Simulation;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetValueTypeText
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const char* UTL_PROPERTY_MANAGER::GetValueTypeText(int value_type) const
{
  // property value types
  const char* type[10][10] =
  {
    "IntS",      "IntS1D",      "IntS2D",      "IntM",      "IntM1D",      "IntM2D",      "IntM1D",      "IntM2D",      "int",    "int PinML",
    "UnsignedS", "UnsignedS1D", "UnsignedS2D", "UnsignedM", "UnsignedM1D", "UnsignedM2D", "UnsignedM1D", "UnsignedM2D", "",       "",
    "FloatS",    "FloatS1D",    "FloatS2D",    "FloatM",    "FloatM1D",    "FloatM2D",    "FloatM1D",    "FloatM2D",    "",       "",
    "BoolS",     "BoolS1D",     "BoolS2D",     "BoolM",     "BoolM1D",     "BoolM2D",     "BoolM1D",     "BoolM2D",     "",       "",
    "StringS",   "StringS1D",   "StringS2D",   "StringM",   "StringM1D",   "StringM2D",   "StringM1D",   "StringM2D",   "",       "",
    "EnumS",     "EnumS1D",     "EnumS2D",     "EnumM",     "EnumM1D",     "EnumM2D",     "EnumM1D",     "EnumM2D",     "",       "",
    "",          "",            "",            "",          "",            "",            "",            "",            "Struct", "StructPinML",
    "PinM",      "",            "",            "",          "",            "",            "",            "",            "",       "",
    "PinML",     "",            "",            "",          "",            "",            "",            "",            "",       "",
    "BasicVarS", "",            "",            "",          "",            "",            "",            "",            "",       "",
  };

  // Returns the value type
  return type[(short)(log((double)(value_type >> 16))/log(2.0)) + 1][(short)(log((double)(value_type & 0xFFFF))/log(2.0))];
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// InconsistentDataSize
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::InconsistentDataSize(int property_id, int value_size, int pin_size) const
{
  // check data sizes
  if (value_size >= pin_size)
    return false;

  // report error
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Inconsistent pin and data sizes", UTL_VOID, NO_SITES,
				  "Property", GetPropertyName(property_id), "Pin Size", IntS(pin_size), 
				  "Data Size", IntS(value_size), __FILE__, __LINE__);

  return true;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// InconsistentDataSize
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::InconsistentDataSize(int property_id, int value_size, int pin_size, const PinML& pins) const
{
  // check data sizes
  if (value_size >= pin_size)
    return false;

  // report error
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Inconsistent pin and data sizes", pins, NO_SITES, 
				  "Property", GetPropertyName(property_id), "Pin Size", IntS(pin_size), 
				  "Data Size", IntS(value_size), __FILE__, __LINE__);

  return true;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// InconsistentDataType
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::InconsistentDataType(int property_id, int property_type, int value_type) const
{
  // check data types
  if (property_type == value_type)
    return false;

  // report error
  char sd[100]; sprintf(sd, "%X", value_type);
  char sp[100]; sprintf(sp, "%X", property_type);
  UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Inconsistent property and data types", UTL_VOID, NO_SITES, 
				  "Property", GetPropertyName(property_id), 
				  "Property Type Value", StringS(sp), 
				  "Data Type Value", StringS(sd), 
				  __FILE__, __LINE__);
  //"Property Type", (BasicVar)StringS(GetValueTypeText(property_type)), "Data Type", (BasicVar)StringS(GetValueTypeText(value_type)), 

  return true;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// InconsistentDataTypeButBasicVarS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::InconsistentDataTypeButBasicVarS(int property_id, int property_type, int value_type) const
{
  // check data types
  if ((property_type == value_type) || (property_type & UTL_PROPERTY_VALUE_BASICVAR))
    return false;

  // report error
  UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Inconsistent property and data types", UTL_VOID, NO_SITES, 
				  "Property", GetPropertyName(property_id), 
				  "Property Type", StringS(GetValueTypeText(property_type)), 
				  "Data Type", StringS(GetValueTypeText(value_type)),
                  __FILE__, __LINE__);

  return true;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Initialize:  Build hwType table for registered drivers.
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::Initialize ()
{
  // get and check driver manager pointer
  UTL_DRIVER_MANAGER 	*driver_manager 	= UTL_DRIVER_MANAGER::GetDriverManager();
  if (!driver_manager) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid property manager", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }
  UTL_RESOURCE_MANAGER 	*resource_manager 	= UTL_RESOURCE_MANAGER::instance();

  // clear list of hardware types
  _hwType2DriverLUT.clear();

  // loop for each hardware type in the list
  for (int index = 0 ; index < driver_manager->GetHardwareTypeNum() ; index++) {

    // get and check hardware type structure pointer
    UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE* hw_type = driver_manager->GetHardwareType(index);
    if (!hw_type) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid hardware type", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      continue;
    }

    // add new elements to the list to fit new index
    for (int i = _hwType2DriverLUT.size() ; i <= hw_type->hardware_type_id ; i++)
	  _hwType2DriverLUT.push_back(_nullDriverList);

#if 0
	fprintf( stderr, "\t ######  (I) HWType = %10d  type %-20s pinless %d :: driver %-20s : %-10p\n", 
			hw_type->hardware_type_id,  hw_type->hardware_type.c_str(), 
			resource_manager->IsPinless( hw_type->hardware_type_id ),
			hw_type->driver_name.c_str(), hw_type->driver );
#endif

	if (resource_manager->IsPinless( hw_type->hardware_type_id ))
	{
		continue;			//	pinless types do not have have a property manager
	}

    // update list if valid driver
    UTL_DRIVER* driver = hw_type->driver;
    if (driver)
	{
      if (driver->GetPropertyManager() == this)
	  {
		_hwType2DriverLUT[hw_type->hardware_type_id].push_back(driver);
	  }
	}
  }

  // update simulation flag
  Simulation = using_sim;
}

// Internal access to hwtype table.
int UTL_PROPERTY_MANAGER::getNumHwTypes() const
{
	return _hwType2DriverLUT.size();
}

const UTL_DRIVER_LOOKUP &UTL_PROPERTY_MANAGER::getDriverLookupTable() const
{
	return _hwType2DriverLUT;
}

const UTL_PROPERTY_MANAGER::DriverList &UTL_PROPERTY_MANAGER::hwtypeDrivers(int hwtype) const 
{
  if ((hwtype < 0) || (hwtype >= getNumHwTypes())) 
	return _nullDriverList;

	return _hwType2DriverLUT[hwtype];
}

void UTL_PROPERTY_MANAGER::UninitializeDriver( UTL_DRIVER *pDrvr )
{
	UTL_DRIVER_MANAGER 		*driver_manager 	= UTL_DRIVER_MANAGER::GetDriverManager();
	UTL_RESOURCE_MANAGER 	*resource_manager 	= UTL_RESOURCE_MANAGER::instance();
	std::string				driverName( pDrvr->GetDriverName() );
	for (int index = 0 ; index < driver_manager->GetHardwareTypeNum() ; index++)
	{
		UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE 	*hw_type = driver_manager->GetHardwareType(index);
		if ( pDrvr && (driverName.compare( hw_type->driver_name ) == 0) )
		{
//	#define	SHOW_UNINIT
#ifdef	SHOW_UNINIT
			fprintf( stderr, "\t ######  (U) HWType = %10d  type %-20s pinless %d :: driver %-20s : %-10p  :: gdt %-10p\n", 
				hw_type->hardware_type_id,  hw_type->hardware_type.c_str(), 
				resource_manager->IsPinless( hw_type->hardware_type_id ),
				hw_type->driver_name.c_str(), hw_type->driver, hw_type->PtrGDTInstrument );
#endif

			hw_type->driver = NULL;		//	cleanup 

			if ( hw_type->PtrGDTInstrument != NULL )
			{
#ifdef	SHOW_UNINIT
				fprintf( stderr, "\t\t\t Remove gdt %-10p\n", hw_type->PtrGDTInstrument );
#endif
				delete hw_type->PtrGDTInstrument;
				hw_type->PtrGDTInstrument = NULL;
			}
			hw_type->GDTPanels.clear();	//	panels are cleared by GDT core
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// InvalidPropertyID
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::InvalidPropertyID(int property_id) const
{
  // check property id
  if (property_id >= 0 && property_id < getNumProperties())
    return false;

  // report error
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid property ID", UTL_VOID, NO_SITES,
				  "Driver", StringS(GetGenericDriverName()),
				  "Property ID", IntS(property_id), __FILE__, __LINE__);
  return true;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// InvalidUserFunctionCall
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::InvalidUserFunctionCall(int property_id) const
{
  // check property id
  if (!UserFunctionRunning)
    return false;

  // report error
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid call from user function", UTL_VOID, NO_SITES,
				  "Property ID", IntS(property_id), __FILE__, __LINE__);

  return true;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// InvalidContext
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::InvalidContext(const UTL_PROPERTY* property) const
{
  UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
  switch (ssm->GetOpenStoredStateType())
  {
    case UTL_STORED_STATE_GLOBAL:
      if (!property->HasGlobalStoredStateSupport()) 
      {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Property not supported in bus sequences", UTL_VOID, NO_SITES,
						"Property", property->GetName(), __FILE__, __LINE__);
    	return true;
      }
      break;
    case UTL_STORED_STATE_LOCAL:
      if (!(property->HasLocalStoredStateSupport() && ssm->IsDriverValid(property->GetDriver())))
      {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Property not supported in instrument stored states", UTL_VOID, NO_SITES,
						"Property", property->GetName(), __FILE__, __LINE__);
    	return true;
      }
      break;
  }
  return false;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PropertyNotFound
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::PropertyNotFound(int property_id, UTL_DRIVER* driver) const
{
  if (!driver) { // report error
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "No Driver for Property", UTL_VOID, NO_SITES, 
					"Property", GetPropertyName(property_id), __FILE__, __LINE__);
	return;
  }
  // get property type
  UTL_PROPERTY_TYPE property_type(getPropertyInfo(property_id).Type);
  if (!((driver->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL) ? property_type == UTL_PROPERTY_TYPE_GLOBAL_EXTERNAL : property_type == UTL_PROPERTY_TYPE_EXTERNAL))
    return;

  // report error
  UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Property not found", UTL_VOID, NO_SITES, 
				  "Property", GetPropertyName(property_id), 
				  "Driver", StringS(driver->GetDriverName()), __FILE__, __LINE__);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PropertyNotFoundInGlobalDriver (based on PropertyNotFound() API, but unconditionally skipps giving error for GLOBAL_PHYSICAL drivers
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::PropertyNotFoundNoErrorInGlobalDriver(int property_id, UTL_DRIVER* driver) const
{
  // get property type
  UTL_PROPERTY_TYPE property_type(getPropertyInfo(property_id).Type);
  if (!((driver->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL) ? false : property_type == UTL_PROPERTY_TYPE_EXTERNAL))
    return;

  // report error
  UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Property not found", UTL_VOID, NO_SITES,
				  "Property", GetPropertyName(property_id), 
				  "Driver", StringS(driver->GetDriverName()), __FILE__, __LINE__);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RegisterDriver
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::RegisterDriver(UTL_DRIVER* driver)
{
  if (!driver) return;

  if (driver->GetDriverType() == UTL_DRIVER_TYPE_VIRTUAL_TEST)
  {
    if (VTDriver)
      UTL_ReportError(UTL_ERR_INVALID_NAME, "Virtual driver already loaded", UTL_VOID, NO_SITES, 
		      "Driver", StringS(driver->GetDriverName()), __FILE__, __LINE__);
    else
      VTDriver = driver;
  }
  else
  {
  // check if driver already registered and fault
  const DriverList &drivers(GetRegisteredDrivers());
  for(DriverList::const_iterator idriver(drivers.begin()),
		  etr(drivers.end()); idriver != etr ; ++idriver)
	if (!strcmp(driver->GetDriverName(), (*idriver)->GetDriverName()))
		UTL_ReportError(UTL_ERR_INVALID_NAME, "Driver already loaded", UTL_VOID, NO_SITES, 
						"Driver", StringS(driver->GetDriverName()), __FILE__, __LINE__);

  // add to list
  _driverTable.push_back(driver);
}
}
	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UnregisterDriver
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::UnregisterDriver (UTL_DRIVER* driver)
{
#if 0
	fprintf( stderr, "\t  #####  Unregister : %-20s\n", driver->GetDriverName() );
#endif

  if (driver->GetDriverType() == UTL_DRIVER_TYPE_VIRTUAL_TEST)
  {
    VTDriver = NULL;
    return;
  }
  else
  {
  // check if driver is registered
  for(DriverList::iterator idriver(_driverTable.begin()),
		  etr(_driverTable.end()); idriver != etr ; ++idriver) 
	if (!strcmp(driver->GetDriverName(), (*idriver)->GetDriverName())) {
	  _driverTable.erase(idriver);
      return;
  	}
  }
  // if driver not found report error
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid driver", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
}


// Internal access to the driverTable.
const UTL_PROPERTY_MANAGER::DriverList &UTL_PROPERTY_MANAGER::GetRegisteredDrivers() const 
{
	return _driverTable;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RegisterProperty
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const UTL_PROPERTY_MANAGER::lcl_PropInfo &UTL_PROPERTY_MANAGER::nullPropInfo() const
{
	static lcl_PropInfo _nullInfo = {"<empty>", " ", UTL_PROPERTY_TYPE_INVALID, 
									 UTL_PROPERTY_VALUE_INVALID, (PINTYPE_CONSTRAINT_TYPE)(-1)};
	return _nullInfo;
}

void UTL_PROPERTY_MANAGER::RegisterProperty(int property_id, const char* name, const char *units, 
											UTL_PROPERTY_TYPE type, UTL_PROPERTY_VALUE_TYPE value_type, 
											PINTYPE_CONSTRAINT_TYPE cs_type)
{
  if (property_id < 0)
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid PropertyId", UTL_VOID, NO_SITES,
					  "ID", IntS(property_id), __FILE__, __LINE__);

  if ((property_id < getNumProperties()) && 
	  (_propertyTable[property_id].Name != nullPropInfo().Name))
      UTL_ReportError(UTL_ERR_INVALID_NAME, "Property already registered", UTL_VOID, NO_SITES,
					  "ID", IntS(property_id), "Driver", StringS(GetGenericDriverName()), 
					  "Property", StringS(name), __FILE__, __LINE__);

  // Grow table to contain new item
  while(_propertyTable.size() <= property_id)
	_propertyTable.push_back(nullPropInfo());

  lcl_PropInfo &property(_propertyTable[property_id]);
  property.Name = name;
  property.Units = units;
  property.Type	= type;
  property.ValueType = value_type;
  property.CSType = cs_type;
}
	
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetDriver
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_DRIVER* UTL_PROPERTY_MANAGER::GetDriver (int property_id, int hardware_type) const
{
  if (hardware_type >= getNumHwTypes())
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid hardware type", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
  else {
	const DriverList &drivers(hwtypeDrivers(hardware_type));
    if (drivers.size() > 1) {
	  for(DriverList::const_iterator idriver(drivers.begin()),
			  etr(drivers.end()); idriver != etr ; ++idriver)
        if ((*idriver)->GetProperty(property_id))
          return *idriver;

      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid property ID", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    else if (!drivers.empty())
      return drivers[0];
  }
  return NULL;
}
	
std::string UTL_PROPERTY_MANAGER::GetAccessedHWTypes () 
{
    std::string rval;
    UTL_RESOURCE_MANAGER *rMgr(UTL_RESOURCE_MANAGER::instance());
    int numDesc  = rMgr ? rMgr->GetDescriptorNum() : 0;
    for (int hwType = 0; hwType < 128; hwType++)
    {
        if (AccessedHWTypes.Contains(hwType))
        {
            for(int i(0); i < numDesc; ++i) {
                UTL_RESOURCE_DESCRIPTOR *dsc(rMgr->GetDescriptorByIndex(i));
                int numHWType = dsc ? dsc->GetAssociatedHardwareTypeNum() : 0;
                for (int hwTypeIndex = 0; hwTypeIndex < numHWType; hwTypeIndex++)
                {
                    if (dsc->GetHardwareID(hwTypeIndex) == hwType)
                    {
                        if (!rval.empty())
                            rval += ",";
                        rval += dsc->GetHardwareBoardInfo(hwTypeIndex).BoardName;
                    }
                }
            }
        }
    }
    return rval; 
}
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetDriverCallRedundancyCheck
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Sets driver call redundancy flag
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::SetDriverCallRedundancyCheck (bool status)
{
  DriverCallRedundancyCheck = status;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetExtendedValidation
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Sets the extended validation flag
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::SetExtendedValidation (bool status)
{
  ExtendedValidation = status;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetProgramRunning
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::SetProgramRunning (bool status)
{
  // If there is a stored state open at this point, we should close and delete 
  // it. The close will restore the cache.
  UTL_STORED_STATES_MANAGER* pssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
  int ssid = pssm->GetOpenStoredStateID();
  if (ssid != UTL_INVALID_STORED_STATE)
  {
    pssm->CloseStoredState();
    pssm->DeleteStoredState(ssid);
  }  

  // If we are switching to data-entry mode, open up a stored state to record 
  // the cache changes so that we can restore the cache when the mode is switched
  // back to run-time:	
  if (!status)	
  	pssm->OpenStoredState(pssm->CreateStoredState(UTL_STORED_STATE_ORIGINAL));
  ProgramRunning = status;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetPropertyValidation
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Sets the property validation flag
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::SetPropertyValidation (bool status)
{
  PropertyValidation = status;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetSimulation
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Sets the simulation flag
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::SetSimulation (bool status)
{
  Simulation = status;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetVirtualTest
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Sets the Virtual Test flag
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::SetVirtualTest (bool status)
{
  isVirtualTestEnabled = status;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetUserFunctionRunning
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Sets the user function running flag
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::SetUserFunctionRunning (bool status)
{
  UserFunctionRunning = status;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyCacheDirty (S version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetPropertyCacheDirty(int property_id, BoolS& value) const
{
  // check property type (property_id also checked)
  if ((GetPropertyValueType(property_id) & UTL_PROPERTY_VALUE_PM1D) || (GetPropertyValueType(property_id) & UTL_PROPERTY_VALUE_PM2D))
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid property type", UTL_VOID, NO_SITES, 
					"Property ID", IntS(property_id), "Property Type", IntS(GetPropertyValueType(property_id)), __FILE__, __LINE__);
    return;
  }

  value = false; // loop all drivers
  const DriverList &drivers(GetRegisteredDrivers());
  for(DriverList::const_iterator idriver(drivers.begin()),
		  etr(drivers.end()); idriver != etr ; ++idriver) {
	UTL_DRIVER *currDriver(*idriver);

    // check driver mode and skip it if validation
    if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
      continue;

    // get property
    UTL_PROPERTY* property(currDriver->GetProperty(property_id));

    // check property
    if (!property) {
      PropertyNotFound (property_id, currDriver);
      continue;
    }

    // combine value
    BoolS each_value;
    property->GetCacheDirty(each_value);
    value |= each_value;
  }
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyCacheDirty (M version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetPropertyCacheDirty(int property_id, BoolM& value) const
{
  // check property type (property_id also checked)
  if ((GetPropertyValueType(property_id) & UTL_PROPERTY_VALUE_PM1D) || (GetPropertyValueType(property_id) & UTL_PROPERTY_VALUE_PM2D))
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid property type", UTL_VOID, NO_SITES, 
					"Property ID", IntS(property_id), "Property Type", 
					IntS(GetPropertyValueType(property_id)), __FILE__, __LINE__);
    return;
  }

  value = false; // for all drivers
  const DriverList &drivers(GetRegisteredDrivers());
  for(DriverList::const_iterator idriver(drivers.begin()),
		  etr(drivers.end()); idriver != etr ; ++idriver) {
	UTL_DRIVER *currDriver(*idriver);

    // check driver mode and skip it if validation
    if (currDriver->GetDriverMode() == UTL_DRIVER_MODE_VALIDATION)
      continue;

    // get property
    UTL_PROPERTY* property(currDriver->GetProperty(property_id));

    // check property
    if (!property) {
      PropertyNotFound (property_id, currDriver);
      continue;
    }

    // combine value
    BoolM each_value;
    property->GetCacheDirty(each_value);
    value |= (each_value == true);
  }
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WriteProperty
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const IntS&        value) const { Write <UTL_PROPERTY_INT_S,IntS>                (property_id, UTL_PROPERTY_VALUE_INT_S,        value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const IntS1D&      value) const { Write <UTL_PROPERTY_INT_S1D,IntS1D>            (property_id, UTL_PROPERTY_VALUE_INT_S1D,      value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const IntS2D&      value) const { Write <UTL_PROPERTY_INT_S2D,IntS2D>            (property_id, UTL_PROPERTY_VALUE_INT_S2D,      value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const IntM&        value) const { Write <UTL_PROPERTY_INT_M,IntM>                (property_id, UTL_PROPERTY_VALUE_INT_M,        value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const IntM1D&      value) const { Write <UTL_PROPERTY_INT_M1D,IntM1D>            (property_id, UTL_PROPERTY_VALUE_INT_M1D,      value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const IntM2D&      value) const { Write <UTL_PROPERTY_INT_M2D,IntM2D>            (property_id, UTL_PROPERTY_VALUE_INT_M2D,      value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const UnsignedM&   value) const { Write <UTL_PROPERTY_UNSIGNED_M,UnsignedM>      (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M,   value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const UnsignedS&   value) const { Write <UTL_PROPERTY_UNSIGNED_S,UnsignedS>      (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S,   value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const UnsignedS1D& value) const { Write <UTL_PROPERTY_UNSIGNED_S1D,UnsignedS1D>  (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S1D, value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const UnsignedS2D& value) const { Write <UTL_PROPERTY_UNSIGNED_S2D,UnsignedS2D>  (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S2D, value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const UnsignedM1D& value) const { Write <UTL_PROPERTY_UNSIGNED_M1D,UnsignedM1D>  (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M1D, value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const UnsignedM2D& value) const { Write <UTL_PROPERTY_UNSIGNED_M2D,UnsignedM2D>  (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M2D, value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const FloatS&      value) const { Write <UTL_PROPERTY_FLOAT_S,FloatS>            (property_id, UTL_PROPERTY_VALUE_FLOAT_S,      value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const FloatS1D&    value) const { Write <UTL_PROPERTY_FLOAT_S1D,FloatS1D>        (property_id, UTL_PROPERTY_VALUE_FLOAT_S1D,    value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const FloatS2D&    value) const { Write <UTL_PROPERTY_FLOAT_S2D,FloatS2D>        (property_id, UTL_PROPERTY_VALUE_FLOAT_S2D,    value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const FloatM&      value) const { Write <UTL_PROPERTY_FLOAT_M,FloatM>            (property_id, UTL_PROPERTY_VALUE_FLOAT_M,      value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const FloatM1D&    value) const { Write <UTL_PROPERTY_FLOAT_M1D,FloatM1D>        (property_id, UTL_PROPERTY_VALUE_FLOAT_M1D,    value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const FloatM2D&    value) const { Write <UTL_PROPERTY_FLOAT_M2D,FloatM2D>        (property_id, UTL_PROPERTY_VALUE_FLOAT_M2D,    value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const BoolS&       value) const { Write <UTL_PROPERTY_BOOL_S,BoolS>              (property_id, UTL_PROPERTY_VALUE_BOOL_S,       value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const BoolS1D&     value) const { Write <UTL_PROPERTY_BOOL_S1D,BoolS1D>          (property_id, UTL_PROPERTY_VALUE_BOOL_S1D,     value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const BoolS2D&     value) const { Write <UTL_PROPERTY_BOOL_S2D,BoolS2D>          (property_id, UTL_PROPERTY_VALUE_BOOL_S2D,     value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const BoolM&       value) const { Write <UTL_PROPERTY_BOOL_M,BoolM>              (property_id, UTL_PROPERTY_VALUE_BOOL_M,       value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const BoolM1D&     value) const { Write <UTL_PROPERTY_BOOL_M1D,BoolM1D>          (property_id, UTL_PROPERTY_VALUE_BOOL_M1D,     value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const BoolM2D&     value) const { Write <UTL_PROPERTY_BOOL_M2D,BoolM2D>          (property_id, UTL_PROPERTY_VALUE_BOOL_M2D,     value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const StringS&     value) const { Write <UTL_PROPERTY_STRING_S,StringS>          (property_id, UTL_PROPERTY_VALUE_STRING_S,     value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const StringS1D&   value) const { Write <UTL_PROPERTY_STRING_S1D,StringS1D>      (property_id, UTL_PROPERTY_VALUE_STRING_S1D,   value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const StringS2D&   value) const { Write <UTL_PROPERTY_STRING_S2D,StringS2D>      (property_id, UTL_PROPERTY_VALUE_STRING_S2D,   value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const StringM&     value) const { Write <UTL_PROPERTY_STRING_M,StringM>          (property_id, UTL_PROPERTY_VALUE_STRING_M,     value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const StringM1D&   value) const { Write <UTL_PROPERTY_STRING_M1D,StringM1D>      (property_id, UTL_PROPERTY_VALUE_STRING_M1D,   value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const StringM2D&   value) const { Write <UTL_PROPERTY_STRING_M2D,StringM2D>      (property_id, UTL_PROPERTY_VALUE_STRING_M2D,   value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinM&        value) const { Write <UTL_PROPERTY_PIN_M,PinM>                (property_id, UTL_PROPERTY_VALUE_PIN_M,        value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML&       value) const { Write <UTL_PROPERTY_PIN_ML,PinML>              (property_id, UTL_PROPERTY_VALUE_PIN_ML,       value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const BasicVar&    value) const { Write <UTL_PROPERTY_BASICVAR_S,BasicVar>       (property_id, UTL_PROPERTY_VALUE_BASICVAR_S,   value); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WriteProperty (PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const IntM1D&      value) const { Write <UTL_PROPERTY_INT_PM1D,IntM1D,IntM>                  (property_id, UTL_PROPERTY_VALUE_INT_PM1D,      value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const IntM2D&      value) const { Write <UTL_PROPERTY_INT_PM2D,IntM2D,IntM1D>                (property_id, UTL_PROPERTY_VALUE_INT_PM2D,      value, value.GetSize(2), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const FloatM1D&    value) const { Write <UTL_PROPERTY_FLOAT_PM1D,FloatM1D,FloatM>            (property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,    value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const FloatM2D&    value) const { Write <UTL_PROPERTY_FLOAT_PM2D,FloatM2D,FloatM1D>          (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D,    value, value.GetSize(2), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const UnsignedM1D& value) const { Write <UTL_PROPERTY_UNSIGNED_PM1D,UnsignedM1D,UnsignedM>   (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const UnsignedM2D& value) const { Write <UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM2D,UnsignedM1D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, value, value.GetSize(2), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const BoolM1D&     value) const { Write <UTL_PROPERTY_BOOL_PM1D,BoolM1D,BoolM>               (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D,     value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const BoolM2D&     value) const { Write <UTL_PROPERTY_BOOL_PM2D,BoolM2D,BoolM1D>             (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D,     value, value.GetSize(2), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const StringM1D&   value) const { Write <UTL_PROPERTY_STRING_PM1D,StringM1D,StringM>         (property_id, UTL_PROPERTY_VALUE_STRING_PM1D,   value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const StringM2D&   value) const { Write <UTL_PROPERTY_STRING_PM2D,StringM2D,StringM1D>       (property_id, UTL_PROPERTY_VALUE_STRING_PM2D,   value, value.GetSize(2), pins); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WriteProperty (utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const IntM1D&      value) const { Write <UTL_PROPERTY_INT_PM1D,IntM1D>           (property_id, UTL_PROPERTY_VALUE_INT_PM1D,      value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const IntM2D&      value) const { Write <UTL_PROPERTY_INT_PM2D,IntM2D>           (property_id, UTL_PROPERTY_VALUE_INT_PM2D,      value, value.GetSize(2), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const UnsignedM1D& value) const { Write <UTL_PROPERTY_UNSIGNED_PM1D,UnsignedM1D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const UnsignedM2D& value) const { Write <UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM2D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, value, value.GetSize(2), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const FloatM1D&    value) const { Write <UTL_PROPERTY_FLOAT_PM1D,FloatM1D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,    value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const FloatM2D&    value) const { Write <UTL_PROPERTY_FLOAT_PM2D,FloatM2D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D,    value, value.GetSize(2), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const BoolM1D&     value) const { Write <UTL_PROPERTY_BOOL_PM1D,BoolM1D>         (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D,     value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const BoolM2D&     value) const { Write <UTL_PROPERTY_BOOL_PM2D,BoolM2D>         (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D,     value, value.GetSize(2), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const StringM1D&   value) const { Write <UTL_PROPERTY_STRING_PM1D,StringM1D>     (property_id, UTL_PROPERTY_VALUE_STRING_PM1D,   value, value.GetSize(1), pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const StringM2D&   value) const { Write <UTL_PROPERTY_STRING_PM2D,StringM2D>     (property_id, UTL_PROPERTY_VALUE_STRING_PM2D,   value, value.GetSize(2), pins); }
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WriteProperty (generic version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const UTL_GENERIC_STRUCT& value) const { WriteGeneric <UTL_PROPERTY_STRUCT,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC, value); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const int&                value) const { WriteGeneric <UTL_PROPERTY_INT,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC,    value); }
void UTL_PROPERTY_MANAGER::WritePropertyPerDriverList(int property_id, const UTL_GENERIC_STRUCT& value, const UTL_PIN2DRIVER_LIST& drivers) const { WriteGenericPerDriverList <UTL_PROPERTY_STRUCT,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC, value, drivers); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WriteProperty (Generic PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const UTL_GENERIC_STRUCT& value) const { WriteGeneric <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML,  value, pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const PinML& pins, const int&                value) const { WriteGeneric <UTL_PROPERTY_INT_PINML,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML,     value, pins); }
void UTL_PROPERTY_MANAGER::WritePropertyPerDriverList(int property_id, const PinML& pins, const UTL_GENERIC_STRUCT& value, const UTL_PIN2DRIVER_LIST& drivers) const { WriteGenericPerDriverList <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, value, pins, drivers); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WriteProperty (Generic utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const { WriteGeneric <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML,  value, pins); }
void UTL_PROPERTY_MANAGER::WriteProperty(int property_id, const utl_IPinML& pins, const int&                value) const { WriteGeneric <UTL_PROPERTY_INT_PINML,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML,     value, pins); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WriteMCLProperty (IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::WriteMCLProperty(UTL_DRIVER* driver, int property_id, const PinML& pins, const UTL_GENERIC_STRUCT& value, bool filter_pins, bool thread_safe_mcl) const { WriteMCL <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (driver, property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, value, pins, filter_pins, thread_safe_mcl); }
void UTL_PROPERTY_MANAGER::WriteMCLProperty(UTL_DRIVER* driver, int property_id, const PinML& pins, const FloatM1D&    		  value, bool filter_pins, bool thread_safe_mcl) const { WriteMCL <UTL_PROPERTY_FLOAT_PM1D,  FloatM1D>           (driver, property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,           value, pins, filter_pins, thread_safe_mcl); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetProperty
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, IntS&        value) const { Get <UTL_PROPERTY_INT_S,IntS,int>                       (property_id, UTL_PROPERTY_VALUE_INT_S,        value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, IntS1D&      value) const { Get <UTL_PROPERTY_INT_S1D,IntS1D,int>                   (property_id, UTL_PROPERTY_VALUE_INT_S1D,      value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, IntS2D&      value) const { Get <UTL_PROPERTY_INT_S2D,IntS2D,int>                   (property_id, UTL_PROPERTY_VALUE_INT_S2D,      value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, IntM&        value) const { Get <UTL_PROPERTY_INT_M,IntM,int>                       (property_id, UTL_PROPERTY_VALUE_INT_M,        value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, IntM1D&      value) const { Get <UTL_PROPERTY_INT_M1D,IntM1D,int>                   (property_id, UTL_PROPERTY_VALUE_INT_M1D,      value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, IntM2D&      value) const { Get <UTL_PROPERTY_INT_M2D,IntM2D,int>                   (property_id, UTL_PROPERTY_VALUE_INT_M2D,      value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, UnsignedS&   value) const { Get <UTL_PROPERTY_UNSIGNED_S,UnsignedS,unsigned>        (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S,   value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, UnsignedS1D& value) const { Get <UTL_PROPERTY_UNSIGNED_S1D,UnsignedS1D,unsigned>    (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S1D, value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, UnsignedS2D& value) const { Get <UTL_PROPERTY_UNSIGNED_S2D,UnsignedS2D,unsigned>    (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S2D, value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, UnsignedM&   value) const { Get <UTL_PROPERTY_UNSIGNED_M,UnsignedM,unsigned>        (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M,   value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, UnsignedM1D& value) const { Get <UTL_PROPERTY_UNSIGNED_M1D,UnsignedM1D,unsigned>    (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M1D, value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, UnsignedM2D& value) const { Get <UTL_PROPERTY_UNSIGNED_M2D,UnsignedM2D,unsigned>    (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M2D, value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, FloatS&      value) const { Get <UTL_PROPERTY_FLOAT_S,FloatS,double>                (property_id, UTL_PROPERTY_VALUE_FLOAT_S,      value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, FloatS1D&    value) const { Get <UTL_PROPERTY_FLOAT_S1D,FloatS1D,double>            (property_id, UTL_PROPERTY_VALUE_FLOAT_S1D,    value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, FloatS2D&    value) const { Get <UTL_PROPERTY_FLOAT_S2D,FloatS2D,double>            (property_id, UTL_PROPERTY_VALUE_FLOAT_S2D,    value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, FloatM&      value) const { Get <UTL_PROPERTY_FLOAT_M,FloatM,double>                (property_id, UTL_PROPERTY_VALUE_FLOAT_M,      value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, FloatM1D&    value) const { Get <UTL_PROPERTY_FLOAT_M1D,FloatM1D,double>            (property_id, UTL_PROPERTY_VALUE_FLOAT_M1D,    value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, FloatM2D&    value) const { Get <UTL_PROPERTY_FLOAT_M2D,FloatM2D,double>            (property_id, UTL_PROPERTY_VALUE_FLOAT_M2D,    value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, BoolS&       value) const { Get <UTL_PROPERTY_BOOL_S,BoolS,int>                     (property_id, UTL_PROPERTY_VALUE_BOOL_S,       value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, BoolS1D&     value) const { Get <UTL_PROPERTY_BOOL_S1D,BoolS1D,int>                 (property_id, UTL_PROPERTY_VALUE_BOOL_S1D,     value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, BoolS2D&     value) const { Get <UTL_PROPERTY_BOOL_S2D,BoolS2D,int>                 (property_id, UTL_PROPERTY_VALUE_BOOL_S2D,     value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, BoolM&       value) const { Get <UTL_PROPERTY_BOOL_M,BoolM,int>                     (property_id, UTL_PROPERTY_VALUE_BOOL_M,       value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, BoolM1D&     value) const { Get <UTL_PROPERTY_BOOL_M1D,BoolM1D,int>                 (property_id, UTL_PROPERTY_VALUE_BOOL_M1D,     value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, BoolM2D&     value) const { Get <UTL_PROPERTY_BOOL_M2D,BoolM2D,int>                 (property_id, UTL_PROPERTY_VALUE_BOOL_M2D,     value, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, StringS&     value) const { Get <UTL_PROPERTY_STRING_S,StringS,const char*>         (property_id, UTL_PROPERTY_VALUE_STRING_S,     value, ""); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, StringS1D&   value) const { Get <UTL_PROPERTY_STRING_S1D,StringS1D,const char*>     (property_id, UTL_PROPERTY_VALUE_STRING_S1D,   value, ""); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, StringS2D&   value) const { Get <UTL_PROPERTY_STRING_S2D,StringS2D,const char*>     (property_id, UTL_PROPERTY_VALUE_STRING_S2D,   value, ""); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, StringM&     value) const { Get <UTL_PROPERTY_STRING_M,StringM,const char*>         (property_id, UTL_PROPERTY_VALUE_STRING_M,     value, ""); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, StringM1D&   value) const { Get <UTL_PROPERTY_STRING_M1D,StringM1D,const char*>     (property_id, UTL_PROPERTY_VALUE_STRING_M1D,   value, ""); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, StringM2D&   value) const { Get <UTL_PROPERTY_STRING_M2D,StringM2D,const char*>     (property_id, UTL_PROPERTY_VALUE_STRING_M2D,   value, ""); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, PinM&        value) const { Get <UTL_PROPERTY_PIN_M,PinM,PinM>                      (property_id, UTL_PROPERTY_VALUE_PIN_M,        value, UTL_VOID); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, PinML&       value) const { Get <UTL_PROPERTY_PIN_ML,PinML,PinML>                   (property_id, UTL_PROPERTY_VALUE_PIN_ML,       value, UTL_VOID); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, BasicVar&    value) const { Get <UTL_PROPERTY_BASICVAR_S,BasicVar,BasicVar>         (property_id, UTL_PROPERTY_VALUE_BASICVAR_S,   value, UTL_VOID); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetProperty (PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, IntM1D&      value) const { Get <UTL_PROPERTY_INT_PM1D,IntM1D,int,utl_IRWDataM1DIter<SV_INT> >                   (property_id, UTL_PROPERTY_VALUE_INT_PM1D,      value, value.GetSize(1), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, IntM2D&      value) const { Get <UTL_PROPERTY_INT_PM2D,IntM2D,int,utl_IRWDataM2DIter<SV_INT> >                   (property_id, UTL_PROPERTY_VALUE_INT_PM2D,      value, value.GetSize(2), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, UnsignedM1D& value) const { Get <UTL_PROPERTY_UNSIGNED_PM1D,UnsignedM1D,unsigned,utl_IRWDataM1DIter<SV_UINT> >   (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, value, value.GetSize(1), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, UnsignedM2D& value) const { Get <UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM2D,unsigned,utl_IRWDataM2DIter<SV_UINT> >   (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, value, value.GetSize(2), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, FloatM1D&    value) const { Get <UTL_PROPERTY_FLOAT_PM1D,FloatM1D,double,utl_IRWDataM1DIter<SV_FLOAT> >          (property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,    value, value.GetSize(1), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, FloatM2D&    value) const { Get <UTL_PROPERTY_FLOAT_PM2D,FloatM2D,double,utl_IRWDataM2DIter<SV_FLOAT> >          (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D,    value, value.GetSize(2), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, BoolM1D&     value) const { Get <UTL_PROPERTY_BOOL_PM1D,BoolM1D,int,utl_IRWDataM1DIter<SV_BOOL> >                (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D,     value, value.GetSize(1), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, BoolM2D&     value) const { Get <UTL_PROPERTY_BOOL_PM2D,BoolM2D,int,utl_IRWDataM2DIter<SV_BOOL> >                (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D,     value, value.GetSize(2), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, StringM1D&   value) const { Get <UTL_PROPERTY_STRING_PM1D,StringM1D,const char*,utl_IRWDataM1DIter<SV_STRING> >  (property_id, UTL_PROPERTY_VALUE_STRING_PM1D,   value, value.GetSize(1), pins, ""); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, StringM2D&   value) const { Get <UTL_PROPERTY_STRING_PM2D,StringM2D,const char*,utl_IRWDataM2DIter<SV_STRING> >  (property_id, UTL_PROPERTY_VALUE_STRING_PM2D,   value, value.GetSize(2), pins, ""); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetProperty (utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, IntM1D&      value) const { Get <UTL_PROPERTY_INT_PM1D,IntM1D,int,utl_IRWDataM1DIter<SV_INT> >                  (property_id, UTL_PROPERTY_VALUE_INT_PM1D,      value, value.GetSize(1), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, IntM2D&      value) const { Get <UTL_PROPERTY_INT_PM2D,IntM2D,int,utl_IRWDataM2DIter<SV_INT> >                  (property_id, UTL_PROPERTY_VALUE_INT_PM2D,      value, value.GetSize(2), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, UnsignedM1D& value) const { Get <UTL_PROPERTY_UNSIGNED_PM1D,UnsignedM1D,unsigned,utl_IRWDataM1DIter<SV_UINT> >  (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, value, value.GetSize(1), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, UnsignedM2D& value) const { Get <UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM2D,unsigned,utl_IRWDataM2DIter<SV_UINT> >  (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, value, value.GetSize(2), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, FloatM1D&    value) const { Get <UTL_PROPERTY_FLOAT_PM1D,FloatM1D,double,utl_IRWDataM1DIter<SV_FLOAT> >         (property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,    value, value.GetSize(1), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, FloatM2D&    value) const { Get <UTL_PROPERTY_FLOAT_PM2D,FloatM2D,double,utl_IRWDataM2DIter<SV_FLOAT> >         (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D,    value, value.GetSize(2), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, BoolM1D&     value) const { Get <UTL_PROPERTY_BOOL_PM1D,BoolM1D,int,utl_IRWDataM1DIter<SV_BOOL> >               (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D,     value, value.GetSize(1), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, BoolM2D&     value) const { Get <UTL_PROPERTY_BOOL_PM2D,BoolM2D,int,utl_IRWDataM2DIter<SV_BOOL> >               (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D,     value, value.GetSize(2), pins, UTL_VOID_VALUE); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, StringM1D&   value) const { Get <UTL_PROPERTY_STRING_PM1D,StringM1D,const char*,utl_IRWDataM1DIter<SV_STRING> > (property_id, UTL_PROPERTY_VALUE_STRING_PM1D,   value, value.GetSize(1), pins, ""); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, StringM2D&   value) const { Get <UTL_PROPERTY_STRING_PM2D,StringM2D,const char*,utl_IRWDataM2DIter<SV_STRING> > (property_id, UTL_PROPERTY_VALUE_STRING_PM2D,   value, value.GetSize(2), pins, ""); }
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetProperty (Generic version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, int&                value) const { ReadGeneric <UTL_PROPERTY_INT,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC,    value); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, UTL_GENERIC_STRUCT& value) const { ReadGeneric <UTL_PROPERTY_STRUCT,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC, value); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetProperty (Generic PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, int&                value) const { ReadGeneric <UTL_PROPERTY_INT_PINML,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML,    value, pins); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const PinML& pins, UTL_GENERIC_STRUCT& value) const { ReadGeneric <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, value, pins); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetProperty (Generic utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, int&                value) const { ReadGeneric <UTL_PROPERTY_INT_PINML,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML,    value, pins); }
void UTL_PROPERTY_MANAGER::GetProperty(int property_id, const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) const { ReadGeneric <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, value, pins); }
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadProperty
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, IntS&        value, const IntS&        sim) const { Read <UTL_PROPERTY_INT_S,IntS,int>                        (property_id, UTL_PROPERTY_VALUE_INT_S,        value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, IntS1D&      value, const IntS1D&      sim) const { Read <UTL_PROPERTY_INT_S1D,IntS1D,int>                    (property_id, UTL_PROPERTY_VALUE_INT_S1D,      value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, IntS2D&      value, const IntS2D&      sim) const { Read <UTL_PROPERTY_INT_S2D,IntS2D,int>                    (property_id, UTL_PROPERTY_VALUE_INT_S2D,      value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, IntM&        value, const IntM&        sim) const { Read <UTL_PROPERTY_INT_M,IntM>                            (property_id, UTL_PROPERTY_VALUE_INT_M,        value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, IntM1D&      value, const IntM1D&      sim) const { Read <UTL_PROPERTY_INT_M1D,IntM1D,int>                    (property_id, UTL_PROPERTY_VALUE_INT_M1D,      value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, IntM2D&      value, const IntM2D&      sim) const { Read <UTL_PROPERTY_INT_M2D,IntM2D,int>                    (property_id, UTL_PROPERTY_VALUE_INT_M2D,      value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, UnsignedS&   value, const UnsignedS&   sim) const { Read <UTL_PROPERTY_UNSIGNED_S,UnsignedS,unsigned int>     (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S,   value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, UnsignedS1D& value, const UnsignedS1D& sim) const { Read <UTL_PROPERTY_UNSIGNED_S1D,UnsignedS1D,unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S1D, value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, UnsignedS2D& value, const UnsignedS2D& sim) const { Read <UTL_PROPERTY_UNSIGNED_S2D,UnsignedS2D,unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S2D, value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, UnsignedM&   value, const UnsignedM&   sim) const { Read <UTL_PROPERTY_UNSIGNED_M,UnsignedM>                  (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M,   value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, UnsignedM1D& value, const UnsignedM1D& sim) const { Read <UTL_PROPERTY_UNSIGNED_M1D,UnsignedM1D,unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M1D, value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, UnsignedM2D& value, const UnsignedM2D& sim) const { Read <UTL_PROPERTY_UNSIGNED_M2D,UnsignedM2D,unsigned int> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M2D, value, 0,          sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, FloatS&      value, const FloatS&      sim) const { Read <UTL_PROPERTY_FLOAT_S,FloatS,double>                 (property_id, UTL_PROPERTY_VALUE_FLOAT_S,      value, 0.0,        sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, FloatS1D&    value, const FloatS1D&    sim) const { Read <UTL_PROPERTY_FLOAT_S1D,FloatS1D,double>             (property_id, UTL_PROPERTY_VALUE_FLOAT_S1D,    value, 0.0,        sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, FloatS2D&    value, const FloatS2D&    sim) const { Read <UTL_PROPERTY_FLOAT_S2D,FloatS2D,double>             (property_id, UTL_PROPERTY_VALUE_FLOAT_S2D,    value, 0.0,        sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, FloatM&      value, const FloatM&      sim) const { Read <UTL_PROPERTY_FLOAT_M,FloatM>                        (property_id, UTL_PROPERTY_VALUE_FLOAT_M,      value, 0.0,        sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, FloatM1D&    value, const FloatM1D&    sim) const { Read <UTL_PROPERTY_FLOAT_M1D,FloatM1D,double>             (property_id, UTL_PROPERTY_VALUE_FLOAT_M1D,    value, 0.0,        sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, FloatM2D&    value, const FloatM2D&    sim) const { Read <UTL_PROPERTY_FLOAT_M2D,FloatM2D,double>             (property_id, UTL_PROPERTY_VALUE_FLOAT_M2D,    value, 0.0,        sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, BoolM&       value, const BoolM&       sim) const { Read <UTL_PROPERTY_BOOL_M,BoolM>                          (property_id, UTL_PROPERTY_VALUE_BOOL_M,       value, false,      sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, BoolM1D&     value, const BoolM1D&     sim) const { Read <UTL_PROPERTY_BOOL_M1D,BoolM1D,bool>                 (property_id, UTL_PROPERTY_VALUE_BOOL_M1D,     value, false,      sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, BoolM2D&     value, const BoolM2D&     sim) const { Read <UTL_PROPERTY_BOOL_M2D,BoolM2D,bool>                 (property_id, UTL_PROPERTY_VALUE_BOOL_M2D,     value, false,      sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, BoolS&       value, const BoolS&       sim) const { Read <UTL_PROPERTY_BOOL_S,BoolS,bool>                     (property_id, UTL_PROPERTY_VALUE_BOOL_S,       value, false,      sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, BoolS1D&     value, const BoolS1D&     sim) const { Read <UTL_PROPERTY_BOOL_S1D,BoolS1D,bool>                 (property_id, UTL_PROPERTY_VALUE_BOOL_S1D,     value, false,      sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, BoolS2D&     value, const BoolS2D&     sim) const { Read <UTL_PROPERTY_BOOL_S2D,BoolS2D,bool>                 (property_id, UTL_PROPERTY_VALUE_BOOL_S2D,     value, false,      sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, StringM&     value, const StringM&     sim) const { Read <UTL_PROPERTY_STRING_M,StringM>                      (property_id, UTL_PROPERTY_VALUE_STRING_M,     value, "",         sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, StringM1D&   value, const StringM1D&   sim) const { Read <UTL_PROPERTY_STRING_M1D,StringM1D,const char*>      (property_id, UTL_PROPERTY_VALUE_STRING_M1D,   value, "",         sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, StringM2D&   value, const StringM2D&   sim) const { Read <UTL_PROPERTY_STRING_M2D,StringM2D,const char*>      (property_id, UTL_PROPERTY_VALUE_STRING_M2D,   value, "",         sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, StringS&     value, const StringS&     sim) const { Read <UTL_PROPERTY_STRING_S,StringS,const char*>          (property_id, UTL_PROPERTY_VALUE_STRING_S,     value, "",         sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, StringS1D&   value, const StringS1D&   sim) const { Read <UTL_PROPERTY_STRING_S1D,StringS1D,const char*>      (property_id, UTL_PROPERTY_VALUE_STRING_S1D,   value, "",         sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, StringS2D&   value, const StringS2D&   sim) const { Read <UTL_PROPERTY_STRING_S2D,StringS2D,const char*>      (property_id, UTL_PROPERTY_VALUE_STRING_S2D,   value, "",         sim);      }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, PinM&        value) const                         { Read <UTL_PROPERTY_PIN_M,PinM>                            (property_id, UTL_PROPERTY_VALUE_PIN_M,        value, "",         "");       }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, PinML&       value) const                         { Read <UTL_PROPERTY_PIN_ML,PinML>                          (property_id, UTL_PROPERTY_VALUE_PIN_ML,       value, "",         "");       }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, BasicVar&    value) const                         { Read <UTL_PROPERTY_BASICVAR_S,BasicVar,SV_TYPE>           (property_id, UTL_PROPERTY_VALUE_BASICVAR_S,   value, (SV_TYPE)0, UTL_VOID); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadProperty (PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, IntM1D&      value, const IntM1D&      sv) const { Read <UTL_PROPERTY_INT_PM1D,IntM1D>           (property_id, UTL_PROPERTY_VALUE_INT_PM1D,      value, value.GetSize(1), pins, 0,     sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, IntM2D&      value, const IntM2D&      sv) const { Read <UTL_PROPERTY_INT_PM2D,IntM2D>           (property_id, UTL_PROPERTY_VALUE_INT_PM2D,      value, value.GetSize(2), pins, 0,     sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, UnsignedM1D& value, const UnsignedM1D& sv) const { Read <UTL_PROPERTY_UNSIGNED_PM1D,UnsignedM1D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, value, value.GetSize(1), pins, 0,     sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, UnsignedM2D& value, const UnsignedM2D& sv) const { Read <UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM2D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, value, value.GetSize(2), pins, 0,     sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, FloatM1D&    value, const FloatM1D&    sv) const { Read <UTL_PROPERTY_FLOAT_PM1D,FloatM1D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,    value, value.GetSize(1), pins, 0.0,   sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, FloatM2D&    value, const FloatM2D&    sv) const { Read <UTL_PROPERTY_FLOAT_PM2D,FloatM2D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D,    value, value.GetSize(2), pins, 0.0,   sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, BoolM1D&     value, const BoolM1D&     sv) const { Read <UTL_PROPERTY_BOOL_PM1D,BoolM1D>         (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D,     value, value.GetSize(1), pins, false, sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, BoolM2D&     value, const BoolM2D&     sv) const { Read <UTL_PROPERTY_BOOL_PM2D,BoolM2D>         (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D,     value, value.GetSize(2), pins, false, sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, StringM1D&   value, const StringM1D&   sv) const { Read <UTL_PROPERTY_STRING_PM1D,StringM1D>     (property_id, UTL_PROPERTY_VALUE_STRING_PM1D,   value, value.GetSize(1), pins, "",    sv); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, StringM2D&   value, const StringM2D&   sv) const { Read <UTL_PROPERTY_STRING_PM2D,StringM2D>     (property_id, UTL_PROPERTY_VALUE_STRING_PM2D,   value, value.GetSize(2), pins, "",    sv); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadProperty (utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, IntM1D&      value) const { Read <UTL_PROPERTY_INT_PM1D,IntM1D>           (property_id, UTL_PROPERTY_VALUE_INT_PM1D,      value, value.GetSize(1), pins, 0);     }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, IntM2D&      value) const { Read <UTL_PROPERTY_INT_PM2D,IntM2D>           (property_id, UTL_PROPERTY_VALUE_INT_PM2D,      value, value.GetSize(2), pins, 0);     }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, UnsignedM1D& value) const { Read <UTL_PROPERTY_UNSIGNED_PM1D,UnsignedM1D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, value, value.GetSize(1), pins, 0);     }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, UnsignedM2D& value) const { Read <UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM2D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, value, value.GetSize(2), pins, 0);     }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, FloatM1D&    value) const { Read <UTL_PROPERTY_FLOAT_PM1D,FloatM1D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,    value, value.GetSize(1), pins, 0.0);   }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, FloatM2D&    value) const { Read <UTL_PROPERTY_FLOAT_PM2D,FloatM2D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D,    value, value.GetSize(2), pins, 0.0);   }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, BoolM1D&     value) const { Read <UTL_PROPERTY_BOOL_PM1D,BoolM1D>         (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D,     value, value.GetSize(1), pins, false); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, BoolM2D&     value) const { Read <UTL_PROPERTY_BOOL_PM2D,BoolM2D>         (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D,     value, value.GetSize(2), pins, false); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, StringM1D&   value) const { Read <UTL_PROPERTY_STRING_PM1D,StringM1D>     (property_id, UTL_PROPERTY_VALUE_STRING_PM1D,   value, value.GetSize(1), pins, "");    }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, StringM2D&   value) const { Read <UTL_PROPERTY_STRING_PM2D,StringM2D>     (property_id, UTL_PROPERTY_VALUE_STRING_PM2D,   value, value.GetSize(2), pins, "");    }
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadProperty (Generic version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, int&                value) const { ReadGeneric <UTL_PROPERTY_INT,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC,    value); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, UTL_GENERIC_STRUCT& value) const { ReadGeneric <UTL_PROPERTY_STRUCT,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC, value); }
void UTL_PROPERTY_MANAGER::ReadPropertyPerDriver(int property_id, UTL_GENERIC_STRUCT& value) const { ReadGenericPerDriver <UTL_PROPERTY_STRUCT,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC, value); }
void UTL_PROPERTY_MANAGER::ReadPropertyPerDriverList(int property_id, UTL_GENERIC_STRUCT& value, const UTL_PIN2DRIVER_LIST& drivers) const { ReadGenericPerDriverList <UTL_PROPERTY_STRUCT,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC, value, drivers); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadProperty (Generic PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, int&                value) const { ReadGeneric <UTL_PROPERTY_INT_PINML,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML,    value, pins); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const PinML& pins, UTL_GENERIC_STRUCT& value) const { ReadGeneric <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, value, pins); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadProperty (Generic utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, int&                value) const { ReadGeneric <UTL_PROPERTY_INT_PINML,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML,    value, pins); }
void UTL_PROPERTY_MANAGER::ReadProperty(int property_id, const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) const { ReadGeneric <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, value, pins); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ValidateProperty
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const IntS&        value) const { return Validate <UTL_PROPERTY_INT_S,IntS>               (property_id, UTL_PROPERTY_VALUE_INT_S,        value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const IntS1D&      value) const { return Validate <UTL_PROPERTY_INT_S1D,IntS1D>           (property_id, UTL_PROPERTY_VALUE_INT_S1D,      value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const IntS2D&      value) const { return Validate <UTL_PROPERTY_INT_S2D,IntS2D>           (property_id, UTL_PROPERTY_VALUE_INT_S2D,      value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const IntM&        value) const { return Validate <UTL_PROPERTY_INT_M,IntM>               (property_id, UTL_PROPERTY_VALUE_INT_M,        value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const IntM1D&      value) const { return Validate <UTL_PROPERTY_INT_M1D,IntM1D>           (property_id, UTL_PROPERTY_VALUE_INT_M1D,      value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const IntM2D&      value) const { return Validate <UTL_PROPERTY_INT_M2D,IntM2D>           (property_id, UTL_PROPERTY_VALUE_INT_M2D,      value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const UnsignedS&   value) const { return Validate <UTL_PROPERTY_UNSIGNED_S,UnsignedS>     (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S,   value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const UnsignedS1D& value) const { return Validate <UTL_PROPERTY_UNSIGNED_S1D,UnsignedS1D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S1D, value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const UnsignedS2D& value) const { return Validate <UTL_PROPERTY_UNSIGNED_S2D,UnsignedS2D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_S2D, value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const UnsignedM&   value) const { return Validate <UTL_PROPERTY_UNSIGNED_M,UnsignedM>     (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M,   value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const UnsignedM1D& value) const { return Validate <UTL_PROPERTY_UNSIGNED_M1D,UnsignedM1D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M1D, value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const UnsignedM2D& value) const { return Validate <UTL_PROPERTY_UNSIGNED_M2D,UnsignedM2D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_M2D, value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const FloatS&      value) const { return Validate <UTL_PROPERTY_FLOAT_S,FloatS>           (property_id, UTL_PROPERTY_VALUE_FLOAT_S,      value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const FloatS1D&    value) const { return Validate <UTL_PROPERTY_FLOAT_S1D,FloatS1D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_S1D,    value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const FloatS2D&    value) const { return Validate <UTL_PROPERTY_FLOAT_S2D,FloatS2D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_S2D,    value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const FloatM&      value) const { return Validate <UTL_PROPERTY_FLOAT_M,FloatM>           (property_id, UTL_PROPERTY_VALUE_FLOAT_M,      value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const FloatM1D&    value) const { return Validate <UTL_PROPERTY_FLOAT_M1D,FloatM1D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_M1D,    value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const FloatM2D&    value) const { return Validate <UTL_PROPERTY_FLOAT_M2D,FloatM2D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_M2D,    value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const BoolS&       value) const { return Validate <UTL_PROPERTY_BOOL_S,BoolS>             (property_id, UTL_PROPERTY_VALUE_BOOL_S,       value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const BoolS1D&     value) const { return Validate <UTL_PROPERTY_BOOL_S1D,BoolS1D>         (property_id, UTL_PROPERTY_VALUE_BOOL_S1D,     value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const BoolS2D&     value) const { return Validate <UTL_PROPERTY_BOOL_S2D,BoolS2D>         (property_id, UTL_PROPERTY_VALUE_BOOL_S2D,     value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const BoolM&       value) const { return Validate <UTL_PROPERTY_BOOL_M,BoolM>             (property_id, UTL_PROPERTY_VALUE_BOOL_M,       value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const BoolM1D&     value) const { return Validate <UTL_PROPERTY_BOOL_M1D,BoolM1D>         (property_id, UTL_PROPERTY_VALUE_BOOL_M1D,     value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const BoolM2D&     value) const { return Validate <UTL_PROPERTY_BOOL_M2D,BoolM2D>         (property_id, UTL_PROPERTY_VALUE_BOOL_M2D,     value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const StringS&     value) const { return Validate <UTL_PROPERTY_STRING_S,StringS>         (property_id, UTL_PROPERTY_VALUE_STRING_S,     value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const StringS1D&   value) const { return Validate <UTL_PROPERTY_STRING_S1D,StringS1D>     (property_id, UTL_PROPERTY_VALUE_STRING_S1D,   value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const StringS2D&   value) const { return Validate <UTL_PROPERTY_STRING_S2D,StringS2D>     (property_id, UTL_PROPERTY_VALUE_STRING_S2D,   value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const StringM&     value) const { return Validate <UTL_PROPERTY_STRING_M,StringM>         (property_id, UTL_PROPERTY_VALUE_STRING_M,     value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const StringM1D&   value) const { return Validate <UTL_PROPERTY_STRING_M1D,StringM1D>     (property_id, UTL_PROPERTY_VALUE_STRING_M1D,   value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const StringM2D&   value) const { return Validate <UTL_PROPERTY_STRING_M2D,StringM2D>     (property_id, UTL_PROPERTY_VALUE_STRING_M2D,   value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinM&        value) const { return Validate <UTL_PROPERTY_PIN_M,PinM>               (property_id, UTL_PROPERTY_VALUE_PIN_M,        value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML&       value) const { return Validate <UTL_PROPERTY_PIN_ML,PinML>             (property_id, UTL_PROPERTY_VALUE_PIN_ML,       value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const BasicVar&    value) const { return Validate <UTL_PROPERTY_BASICVAR_S,BasicVar>      (property_id, UTL_PROPERTY_VALUE_BASICVAR_S,   value); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ValidateProperty (PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const IntM1D&      value) const { return Validate <UTL_PROPERTY_INT_PM1D,IntM1D,IntM>                  (property_id, UTL_PROPERTY_VALUE_INT_PM1D,      value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const IntM2D&      value) const { return Validate <UTL_PROPERTY_INT_PM2D,IntM2D,IntM1D>                (property_id, UTL_PROPERTY_VALUE_INT_PM2D,      value, value.GetSize(2), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const UnsignedM1D& value) const { return Validate <UTL_PROPERTY_UNSIGNED_PM1D,UnsignedM1D,UnsignedM>   (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const UnsignedM2D& value) const { return Validate <UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM2D,UnsignedM1D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, value, value.GetSize(2), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const FloatM1D&    value) const { return Validate <UTL_PROPERTY_FLOAT_PM1D,FloatM1D,FloatM>            (property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,    value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const FloatM2D&    value) const { return Validate <UTL_PROPERTY_FLOAT_PM2D,FloatM2D,FloatM1D>          (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D,    value, value.GetSize(2), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const BoolM1D&     value) const { return Validate <UTL_PROPERTY_BOOL_PM1D,BoolM1D,BoolM>               (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D,     value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const BoolM2D&     value) const { return Validate <UTL_PROPERTY_BOOL_PM2D,BoolM2D,BoolM1D>             (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D,     value, value.GetSize(2), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const StringM1D&   value) const { return Validate <UTL_PROPERTY_STRING_PM1D,StringM1D,StringM>         (property_id, UTL_PROPERTY_VALUE_STRING_PM1D,   value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const StringM2D&   value) const { return Validate <UTL_PROPERTY_STRING_PM2D,StringM2D,StringM1D>       (property_id, UTL_PROPERTY_VALUE_STRING_PM2D,   value, value.GetSize(2), pins); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ValidateProperty (utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const IntM1D&      value) const { return Validate <UTL_PROPERTY_INT_PM1D,IntM1D>           (property_id, UTL_PROPERTY_VALUE_INT_PM1D,      value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const IntM2D&      value) const { return Validate <UTL_PROPERTY_INT_PM2D,IntM2D>           (property_id, UTL_PROPERTY_VALUE_INT_PM2D,      value, value.GetSize(2), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const UnsignedM1D& value) const { return Validate <UTL_PROPERTY_UNSIGNED_PM1D,UnsignedM1D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM1D, value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const UnsignedM2D& value) const { return Validate <UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM2D> (property_id, UTL_PROPERTY_VALUE_UNSIGNED_PM2D, value, value.GetSize(2), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const FloatM1D&    value) const { return Validate <UTL_PROPERTY_FLOAT_PM1D,FloatM1D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_PM1D,    value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const FloatM2D&    value) const { return Validate <UTL_PROPERTY_FLOAT_PM2D,FloatM2D>       (property_id, UTL_PROPERTY_VALUE_FLOAT_PM2D,    value, value.GetSize(2), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const BoolM1D&     value) const { return Validate <UTL_PROPERTY_BOOL_PM1D,BoolM1D>         (property_id, UTL_PROPERTY_VALUE_BOOL_PM1D,     value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const BoolM2D&     value) const { return Validate <UTL_PROPERTY_BOOL_PM2D,BoolM2D>         (property_id, UTL_PROPERTY_VALUE_BOOL_PM2D,     value, value.GetSize(2), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const StringM1D&   value) const { return Validate <UTL_PROPERTY_STRING_PM1D,StringM1D>     (property_id, UTL_PROPERTY_VALUE_STRING_PM1D,   value, value.GetSize(1), pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const StringM2D&   value) const { return Validate <UTL_PROPERTY_STRING_PM2D,StringM2D>     (property_id, UTL_PROPERTY_VALUE_STRING_PM2D,   value, value.GetSize(2), pins); }
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ValidateProperty (generic version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const int&                value) const { return ValidateGeneric <UTL_PROPERTY_INT,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC,    value); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const UTL_GENERIC_STRUCT& value) const { return ValidateGeneric <UTL_PROPERTY_STRUCT,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC, value); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ValidateProperty (generic PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const int&                value) const { return ValidateGeneric <UTL_PROPERTY_INT_PINML,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML,    value, pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const PinML& pins, const UTL_GENERIC_STRUCT& value) const { return ValidateGeneric <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, value, pins); }
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ValidateProperty (generic utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const int&                value) const { return ValidateGeneric <UTL_PROPERTY_INT_PINML,int>                   (property_id, UTL_PROPERTY_VALUE_INT_GENERIC_PINML,    value, pins); }
bool UTL_PROPERTY_MANAGER::ValidateProperty(int property_id, const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const { return ValidateGeneric <UTL_PROPERTY_STRUCT_PINML,UTL_GENERIC_STRUCT> (property_id, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML, value, pins); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyConstraints (Int)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, IntS& mini, IntS& maxi) const
{ 
  // get property object
  UTL_PROPERTY* property = NULL;
  const DriverList &drivers(GetRegisteredDrivers());
  for(DriverList::const_iterator idriver(drivers.begin()),
		  etr(drivers.end()); idriver != etr ; ++idriver) {
    // look for first driver with a valid property
    if (property = (*idriver)->GetProperty(property_id))
      break;
  }

  // report error if no valid property
  if (!property)
  {
    mini = UTL_VOID_VALUE;
    maxi = UTL_VOID_VALUE;
    return;
  }

  // if constant constraints
  if (property->HasConstantConstraints())
  {
    // use fundamental variables
    int fmin, fmax;

    // call fundamental variables based GetConstraints
    switch (property->GetValueType())
    {
      case UTL_PROPERTY_VALUE_INT_S:   ((UTL_PROPERTY_INT_S*)  property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_INT_S1D: ((UTL_PROPERTY_INT_S1D*)property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_INT_S2D: ((UTL_PROPERTY_INT_S2D*)property)->GetConstraints(fmin, fmax); break;

      case UTL_PROPERTY_VALUE_INT_M:   ((UTL_PROPERTY_INT_M*)  property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_INT_M1D: ((UTL_PROPERTY_INT_M1D*)property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_INT_M2D: ((UTL_PROPERTY_INT_M2D*)property)->GetConstraints(fmin, fmax); break;
    }

    // convert back to structured variables
    mini = fmin;
    maxi = fmax;
  }

  // if not constant constraints
  else
  {
    // use structured variables (for M)
    IntM mmini, mmaxi;  

    // call get structured variables based GetConstraints
    switch (property->GetValueType())
    {
      case UTL_PROPERTY_VALUE_INT_S:   ((UTL_PROPERTY_INT_S*)  property)->GetConstraints(mini, maxi); break;
      case UTL_PROPERTY_VALUE_INT_S1D: ((UTL_PROPERTY_INT_S1D*)property)->GetConstraints(mini, maxi); break;
      case UTL_PROPERTY_VALUE_INT_S2D: ((UTL_PROPERTY_INT_S2D*)property)->GetConstraints(mini, maxi); break;

      case UTL_PROPERTY_VALUE_INT_M:   ((UTL_PROPERTY_INT_M*)  property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<IntS, IntM>(mini, maxi, mmini, mmaxi); break;
      case UTL_PROPERTY_VALUE_INT_M1D: ((UTL_PROPERTY_INT_M1D*)property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<IntS, IntM>(mini, maxi, mmini, mmaxi); break;
      case UTL_PROPERTY_VALUE_INT_M2D: ((UTL_PROPERTY_INT_M2D*)property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<IntS, IntM>(mini, maxi, mmini, mmaxi); break;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyConstraints (Unsigned)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, UnsignedS& mini, UnsignedS& maxi) const
{ 
  // get property object
  UTL_PROPERTY* property = NULL;
  const DriverList &drivers(GetRegisteredDrivers());
  for(DriverList::const_iterator idriver(drivers.begin()),
		  etr(drivers.end()); idriver != etr ; ++idriver) {
    // look for first driver with a valid property
    if (property = (*idriver)->GetProperty(property_id))
      break;
  }

  // report error if no valid property
  if (!property)
  {
    mini = UTL_VOID_VALUE;
    maxi = UTL_VOID_VALUE;
    return;
  }

  // if constant constraints
  if (property->HasConstantConstraints())
  {
    // use fundamental variables
    unsigned int fmin, fmax;

    // call fundamental variables based GetConstraints
    switch (property->GetValueType())
    {
      case UTL_PROPERTY_VALUE_UNSIGNED_S:   ((UTL_PROPERTY_UNSIGNED_S*)  property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_UNSIGNED_S1D: ((UTL_PROPERTY_UNSIGNED_S1D*)property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_UNSIGNED_S2D: ((UTL_PROPERTY_UNSIGNED_S2D*)property)->GetConstraints(fmin, fmax); break;

      case UTL_PROPERTY_VALUE_UNSIGNED_M:   ((UTL_PROPERTY_UNSIGNED_M*)  property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_UNSIGNED_M1D: ((UTL_PROPERTY_UNSIGNED_M1D*)property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_UNSIGNED_M2D: ((UTL_PROPERTY_UNSIGNED_M2D*)property)->GetConstraints(fmin, fmax); break;
    }

    // convert back to structured variables
    mini = fmin;
    maxi = fmax;
  }

  // if not constant constraints
  else
  {
    // use structured variables (for M)
    UnsignedM mmini, mmaxi;  

    // call get structured variables based GetConstraints
    switch (property->GetValueType())
    {
      case UTL_PROPERTY_VALUE_UNSIGNED_S:   ((UTL_PROPERTY_UNSIGNED_S*)  property)->GetConstraints(mini, maxi); break;
      case UTL_PROPERTY_VALUE_UNSIGNED_S1D: ((UTL_PROPERTY_UNSIGNED_S1D*)property)->GetConstraints(mini, maxi); break;
      case UTL_PROPERTY_VALUE_UNSIGNED_S2D: ((UTL_PROPERTY_UNSIGNED_S2D*)property)->GetConstraints(mini, maxi); break;

      case UTL_PROPERTY_VALUE_UNSIGNED_M:   ((UTL_PROPERTY_UNSIGNED_M*)  property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<UnsignedS, UnsignedM>(mini, maxi, mmini, mmaxi); break;
      case UTL_PROPERTY_VALUE_UNSIGNED_M1D: ((UTL_PROPERTY_UNSIGNED_M1D*)property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<UnsignedS, UnsignedM>(mini, maxi, mmini, mmaxi); break;
      case UTL_PROPERTY_VALUE_UNSIGNED_M2D: ((UTL_PROPERTY_UNSIGNED_M2D*)property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<UnsignedS, UnsignedM>(mini, maxi, mmini, mmaxi); break;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyConstraints (Float)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, FloatS& mini, FloatS& maxi) const
{
  // get property object
  UTL_PROPERTY* property = NULL;
  const DriverList &drivers(GetRegisteredDrivers());
  for(DriverList::const_iterator idriver(drivers.begin()),
		  etr(drivers.end()); idriver != etr ; ++idriver) {
    // look for first driver with a valid property
    if (property = (*idriver)->GetProperty(property_id))
      break;
  }

  // report error if no valid property
  if (!property)
  {
    mini = UTL_VOID_VALUE;
    maxi = UTL_VOID_VALUE;
    return;
  }

  // if constant constraints
  if (property->HasConstantConstraints())
  {
    // use fundamental variables
    double fmin, fmax;

    // call fundamental variables based GetConstraints
    switch (property->GetValueType())
    {
      case UTL_PROPERTY_VALUE_FLOAT_S:   ((UTL_PROPERTY_FLOAT_S*)  property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_FLOAT_S1D: ((UTL_PROPERTY_FLOAT_S1D*)property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_FLOAT_S2D: ((UTL_PROPERTY_FLOAT_S2D*)property)->GetConstraints(fmin, fmax); break;

      case UTL_PROPERTY_VALUE_FLOAT_M:   ((UTL_PROPERTY_FLOAT_M*)  property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_FLOAT_M1D: ((UTL_PROPERTY_FLOAT_M1D*)property)->GetConstraints(fmin, fmax); break;
      case UTL_PROPERTY_VALUE_FLOAT_M2D: ((UTL_PROPERTY_FLOAT_M2D*)property)->GetConstraints(fmin, fmax); break;
    }

    // convert back to structured variables
    mini = fmin;
    maxi = fmax;
  }

  // if not constant constraints
  else
  {
    // use structured variables (for M)
    FloatM mmini, mmaxi;  

    // call get structured variables based GetConstraints
    switch (property->GetValueType())
    {
      case UTL_PROPERTY_VALUE_FLOAT_S:   ((UTL_PROPERTY_FLOAT_S*)  property)->GetConstraints(mini, maxi); break;
      case UTL_PROPERTY_VALUE_FLOAT_S1D: ((UTL_PROPERTY_FLOAT_S1D*)property)->GetConstraints(mini, maxi); break;
      case UTL_PROPERTY_VALUE_FLOAT_S2D: ((UTL_PROPERTY_FLOAT_S2D*)property)->GetConstraints(mini, maxi); break;

      case UTL_PROPERTY_VALUE_FLOAT_M:   ((UTL_PROPERTY_FLOAT_M*)  property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<FloatS, FloatM>(mini, maxi, mmini, mmaxi); break;
      case UTL_PROPERTY_VALUE_FLOAT_M1D: ((UTL_PROPERTY_FLOAT_M1D*)property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<FloatS, FloatM>(mini, maxi, mmini, mmaxi); break;
      case UTL_PROPERTY_VALUE_FLOAT_M2D: ((UTL_PROPERTY_FLOAT_M2D*)property)->GetConstraints(mmini, mmaxi); ConstraintsMToS<FloatS, FloatM>(mini, maxi, mmini, mmaxi); break;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyConstraints (PinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, const PinML& pins, IntS1D& mini, IntS1D& maxi) const           { Constraints<IntS1D,UTL_PROPERTY_INT_PM1D,UTL_PROPERTY_INT_PM2D,IntM1D, int>(property_id, pins, mini, maxi); }
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, const PinML& pins, UnsignedS1D& mini, UnsignedS1D& maxi) const { Constraints<UnsignedS1D,UTL_PROPERTY_UNSIGNED_PM1D,UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM1D, unsigned int>(property_id, pins, mini, maxi); }
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, const PinML& pins, FloatS1D& mini, FloatS1D& maxi) const       { Constraints<FloatS1D,UTL_PROPERTY_FLOAT_PM1D,UTL_PROPERTY_FLOAT_PM2D,FloatM1D, double>(property_id, pins, mini, maxi); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyConstraints (utl_IPinML version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, const utl_IPinML& pins, IntS1D& mini, IntS1D& maxi) const           { Constraints<IntS1D,UTL_PROPERTY_INT_PM1D,UTL_PROPERTY_INT_PM2D,IntM1D, int>(property_id, pins, mini, maxi); }
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, const utl_IPinML& pins, UnsignedS1D& mini, UnsignedS1D& maxi) const { Constraints<UnsignedS1D,UTL_PROPERTY_UNSIGNED_PM1D,UTL_PROPERTY_UNSIGNED_PM2D,UnsignedM1D, unsigned int>(property_id, pins, mini, maxi); }
void UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, const utl_IPinML& pins, FloatS1D& mini, FloatS1D& maxi) const       { Constraints<FloatS1D,UTL_PROPERTY_FLOAT_PM1D,UTL_PROPERTY_FLOAT_PM2D,FloatM1D, double>(property_id, pins, mini, maxi); }

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetPropertyConstraints (hardware type version)
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

bool UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, int hardware_type_id, int& mini,          int& maxi) const          { return Constraints <UTL_PROPERTY_INT_PM1D,       int>          (property_id, hardware_type_id, mini, maxi); }
bool UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, int hardware_type_id, unsigned int& mini, unsigned int& maxi) const { return Constraints <UTL_PROPERTY_UNSIGNED_PM1D,  unsigned int> (property_id, hardware_type_id, mini, maxi); }
bool UTL_PROPERTY_MANAGER::GetPropertyConstraints(int property_id, int hardware_type_id, double& mini,       double& maxi) const       { return Constraints <UTL_PROPERTY_FLOAT_PM1D,     double>       (property_id, hardware_type_id, mini, maxi); }


void UTL_PROPERTY_MANAGER::GetOverallConstraints (const utl_IPinML& pins, 
	int property_id, PINTYPE_CONSTRAINT_TYPE cs_type,
    FloatM1D& cs_min, FloatM1D& cs_max, FloatM1D& cs_abs) const
// This is the IPinML version of the above function plus an absolute constraint.
{
    // check property id
    if (InvalidPropertyID (property_id))
      return;

    // check user function call
    if (InvalidUserFunctionCall (property_id))
      return;

	UTL_PROPERTY* property;
    
	int num_pins = pins.GetNumPins();
    cs_min.Resize(num_pins);
    cs_max.Resize(num_pins);
    cs_abs.Resize(num_pins);
    
    // Get the pin type constraints:
    bool got_pt_constraints = false;
    static FloatM pt_min, pt_max;
	LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
	const UTL::PinML *currPins(GetCurrentPins(hwc));
	UTL_DRIVER *currDriver(GetDriver(hwc));
	if (!currPins || !currDriver)
	  return;

    if (!LtxSoftwareUnitTest)
    	if (currPins->GetConstraints (cs_type, pt_min, pt_max))
        {
        	got_pt_constraints = true;
            
    		// Return the pin type constraints if the driver constraints are constant:
      		property = currDriver->GetProperty (property_id);
      		if (!property || property->HasConstantConstraints())
   			{
        		cs_min = pt_min;
            	cs_max = pt_max;
                
                // Find the absolute constraint:
                if (pt_max.GetDataConfig() == SV_SCALAR_S &&
            	    pt_min.GetDataConfig() == SV_SCALAR_S)
                	cs_abs = (fabs(pt_max.GetScalarValue()) < 
                     fabs(pt_min.GetScalarValue())) ? pt_min: pt_max;
                else
                {
      				SITE site = UTL_SiteInfo::GetFirstActiveSite();
                    cs_abs = (fabs(pt_max[site]) < fabs(pt_min[site])) ? 
                    		  pt_min: pt_max;
                }    
            	return;
        	}
        }    
    
    // Get the driver constraints
    property = currDriver->GetProperty (property_id);

    // Check property
    if (!property) {	
    	PropertyNotFound (property_id, currDriver);
    	return;
    }

    // If it has constant constraints
    if (property->HasConstantConstraints()) {
    	// get constraint values as fundamental variables
    	double fmin, fmax;
    	((UTL_PROPERTY_FLOAT_PM1D*)property)->GetConstraints (fmin, fmax);
        
        // If we are here, that means we did not find pin type constraints
        // and we can go with these:
    	cs_min = fmin;
    	cs_max = fmax;
        cs_abs = (fabs(fmax) < fabs(fmin)) ? fmin: fmax;
        return;
    }
    else
    	((UTL_PROPERTY_FLOAT_PM1D*)property)->GetConstraints (pins, cs_min, cs_max);
    
    utl_IPinMLIter pin_iter;
    utl_IRWFloatM1DIter min_iter(cs_min, pin_iter);
    utl_IRWFloatM1DIter max_iter(cs_max, pin_iter);

    // We are done here if we didn't get pin type constraints:
    if (!got_pt_constraints)
    {
    	// Find the absolute constraint:
        for (pin_iter = pins.Begin(); !pin_iter.End();)
        {
        	cs_abs = (fabs(*max_iter) < fabs(*min_iter)) ? cs_min: cs_max;
    		break;
        }
        return;    
	}
    
    // We need to apply the pin type constraints over the driver ones and
    // detect scalar constraints:
    int cs_abs_choice = -1;
    bool first_time = true;
    bool min_scalar = true;
    bool max_scalar = true;
    double first_min, first_max;
    for (pin_iter = pins.Begin(); !pin_iter.End(); ++pin_iter)
    {
    	SITE s = (*pin_iter).GetSite();
        double dpt_min = pt_min[s];
        double dpt_max = pt_max[s];
        if (*min_iter < dpt_min)
        	*min_iter = dpt_min;
        if (*max_iter > dpt_max)
          	*max_iter = dpt_max;
        if (cs_abs_choice < 0)
        	cs_abs_choice = (fabs(*max_iter) < fabs(*min_iter)) ? 0: 1;
        if (first_time)
        {
        	first_min = *min_iter;
        	first_max = *max_iter;
            first_time = false;
        }
        else
        {
        	if (first_min != *min_iter)
            	min_scalar = false;
        	if (first_max != *max_iter)
            	max_scalar = false;
        }    
    }
    if (first_time)
    {
    	// We are here because the pin loop has been skipped - 
        // pins have been fileterd out or sites have been disabled and 
        // first_min and first_max have bogus values.
        cs_min = pt_min;
        cs_max = pt_max;

        // Find the absolute constraint:
        if (pt_max.GetDataConfig() == SV_SCALAR_S &&
            pt_min.GetDataConfig() == SV_SCALAR_S)
        	cs_abs = (fabs(pt_max.GetScalarValue()) < 
             fabs(pt_min.GetScalarValue())) ? pt_min: pt_max;
        else
        {
      		SITE site = UTL_SiteInfo::GetFirstActiveSite();
            cs_abs = (fabs(pt_max[site]) < fabs(pt_min[site])) ? 
            		  pt_min: pt_max;
        }    
        return;
    }
	if (min_scalar)
    	cs_min = first_min;
	if (max_scalar)
    	cs_max = first_max;
    cs_abs = (cs_abs_choice == 0) ? cs_min: cs_max;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE class
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE::FORCE_HWTYPE_SCOPE(const UTL_PROPERTY_MANAGER *prop_manager, int hwtype) :
	PM(prop_manager), prevScope(0),
	hwTypeToForce(hwtype)
{
	if (PM != NULL) {
		PropMem &pmem(*PropMem::get(PM));
		prevScope = pmem.getScope(); // Save previous scope.

		bool forceOk((hwtype >= 0) && (hwtype != UTL_INVALID_HARDWARE_TYPE) && ( !(UTL_RESOURCE_MANAGER::instance()->IsPinless(hwtype))) );
		if (forceOk) {
			// check hardware type
			if (hwTypeToForce >= PM->getNumHwTypes()) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid hardware type", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
				forceOk = false;
			}
			// check driver list
			if (PM->hwtypeDrivers(hwTypeToForce).empty()) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Empty drivers list", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
				forceOk = false;
			}
		}
		// Set scope to ourself if we are valid, otherwise clear it.
		pmem.setScope(forceOk ? this : 0);
    }
}

UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE::~FORCE_HWTYPE_SCOPE()
{
	if (PM != NULL) // Restore previous, even if we cleared the prior setting.
		PropMem::get(PM)->setScope(prevScope);
}

const UTL_PIN2DRIVER_LIST &UTL_PROPERTY_MANAGER::FORCE_HWTYPE_SCOPE::GetDriverList(const PinML& pins)
{
    // create pin filtered by hardware type
    utl_IPinML ht_pins = UTL_GetInternalPinML(pins);
    if (UTL_CTestDynamicPinValidatePins(pins, "GetDriverList()", false)==false)
		return utl_PinDriverCache::getEmptyP2DList();

    ht_pins.SetFilter(utl_HWAttr(hwTypeToForce));

    // populate driver list with filtered pins
	const DriverList &drivers(PM->hwtypeDrivers(hwTypeToForce));
	forcedDrivers.resize(drivers.size());
    short idx(0);
    for(std::vector<UTL_DRIVER*>::const_iterator idriver(drivers.begin()),
			etr(drivers.end()); idriver != etr; ++idriver, ++idx) {
		forcedDrivers[idx].Pins   = ht_pins;
		forcedDrivers[idx].Driver = *idriver;
    }
    return forcedDrivers;
}


// Each property method (write, read, etc.)
// has it's own unique autotune data.

UTL_AutoTuneData utlAutoTuneDataWrite;
UTL_AutoTuneData utlAutoTuneDataWrite1;
UTL_AutoTuneData utlAutoTuneDataWrite2;
UTL_AutoTuneData utlAutoTuneDataWrite3;
UTL_AutoTuneData utlAutoTuneDataWrite4;
UTL_AutoTuneData utlAutoTuneDataWrite5;
UTL_AutoTuneData utlAutoTuneDataWrite6;
UTL_AutoTuneData utlAutoTuneDataWrite7;
UTL_AutoTuneData utlAutoTuneDataRead;
UTL_AutoTuneData utlAutoTuneDataRead1;
UTL_AutoTuneData utlAutoTuneDataRead2;
UTL_AutoTuneData utlAutoTuneDataRead3;
UTL_AutoTuneData utlAutoTuneDataRead4;
UTL_AutoTuneData utlAutoTuneDataRead5;

// Default data if we aren't doing autotune for some reason.

static LTXC::Cosmos::AutoTune noAutoTune(false);


//-------------------------------------------------------------------------------------------------------------------------------
// UTL_PROPERTY_MANAGER::ThreadableProperty class
//-------------------------------------------------------------------------------------------------------------------------------
UTL_PROPERTY_MANAGER::ExecHandler::ExecHandler(const UTL_PROPERTY_MANAGER &pm, Core::HWContext &hwc, int id, 
                                               UTL_AutoTuneData *autoTuneData,
											   UTL_PROPERTY_MANAGER::ExecHandler::ValueHandle &val, const UTL::PinML *up):
	_propManager(pm), _parContext(hwc), _propId(id), _vHandle(val), _utlPins(up), _forceScope(0), _cpuBound(0), 
    autoTune(&noAutoTune),	// Default to not record.
    _triggerTime(0), _mergeTime(0)
{
	PropMem *pmem(PropMem::find(&_propManager, _parContext));
	if (pmem) {
		_forceScope = pmem->getScope();
		if (!_utlPins)  // Get pins from context if not passed in.
			_utlPins = pmem->getPins();
	}
    return;

	// Should we record timings?
	if (_utlPins)
	{
		utl_PinML *pins = utl_PinML::GetInternal(*_utlPins);

		if (pins && (pins->IsReadOnlyGroup() || pins->IsSinglePin()))
		{
			// Find the appropriate autotune data.

			autoTune = &(*autoTuneData)[UTL_AutoTuneKey(_propId, pins)];

			// Log what we are doing.

			if (autoTune->isMeasuring() && stgcore::CommUtils::TraceLog::isEnabled("AutoTune"))
			        stgcore::CommUtils::TraceLog::debug("AutoTune", 0x1) << "Property: " << _propManager.GetPropertyName(_propId) << endl;

			// Let's go!

			autoTune->start();
		}
	}
}


UTL_PROPERTY_MANAGER::ExecHandler::~ExecHandler() 
{
    Cosmos::CpuTickTime dtime;
	autoTune->stop();

    static Cosmos::ThreadTagger::TagFile *traceLog(Cosmos::FutureData::ThreadPool::Reference().traceLog());
    if (traceLog) {
        if (!traceLog->isActive(20)) return; // Level20 or less enabled.

        Cosmos::ThreadTagger tagger(*traceLog);
        tagger<<"Property ExecTime:"<<dtime.time(_triggerTime)<<"+"<<_triggerTime.time(_startTime)
              <<" Size:"<<_serialTbl.size()<<","<<_threadTbl.size();
        if (_mergeTime.count()) 
            tagger<<",("<<_cpuBound<<":"<<_mergeTime.time(_triggerTime)<<")";        
        tagger<<"  Id="<<_propManager.GetID()<<"."<<_propId;
        if (_propId < _propManager.getNumProperties()) tagger<<","<<_propManager.GetPropertyName(_propId);
        if (_utlPins) tagger<<", utlPins="<<_utlPins->GetName()<<" ("<<_utlPins->GetNumPins()<<")";

        if (traceLog->isActive(10)) {
        Cosmos::CpuTickTime pTime(_startTime); // Prior create is ExecHandler startup time.
		for(Cosmos::FutureData::Table::const_iterator itr(_serialTbl.begin()), 
				etr(_serialTbl.end()); itr != etr; ++itr) {
            Action *act(static_cast<Action*>(*itr));
            if (!act) continue;
            Cosmos::CpuTickTime sTime(act->getStartTime());
            Cosmos::CpuTickTime eTime(act->getEndTime());
            Cosmos::CpuTickTime cTime(act->getCreateTime());
            tagger<<"\n  Serial-FData:"<<act
                  <<" Drvr="<<act->driver().GetDriverName()
                  <<", execId="<< act->getExecId()
                  <<" numRsrcs=";
            if (act->getIPinML()) 
                tagger<<act->getIPinML()->GetFilteredTesterBusResource().getNumResourceItems();
            else 
                tagger<<"NA";
            tagger<<" Time:"<<eTime.time(sTime)
                  <<" CreateDelta:"<<cTime.time(pTime)
                  <<" Ticks:"<<cTime.count()<<","<<sTime.count()<<","<<eTime.count();
            act->markLogged();
            pTime = cTime;
        }
		for(Cosmos::FutureData::Table::const_iterator itr(_threadTbl.begin()), 
				etr(_threadTbl.end()); itr != etr; ++itr) {
            Action *act(static_cast<Action*>(*itr));
            if (!act) continue;
            Cosmos::CpuTickTime sTime(act->getStartTime());
            Cosmos::CpuTickTime eTime(act->getEndTime());
            Cosmos::CpuTickTime cTime(act->getCreateTime());
            tagger<<"\n  Thread-FData:"<<act
                  <<" Drvr="<<act->driver().GetDriverName()
                  <<", execId="<< act->getExecId()
                  <<" numRsrcs=";
            if (act->getIPinML()) 
                tagger<<act->getIPinML()->GetFilteredTesterBusResource().getNumResourceItems();
            else 
                tagger<<"NA";
            tagger<<" Time:"<<eTime.time(sTime)
                  <<" CreateDelta:"<<cTime.time(pTime)
                  <<" Ticks:"<<cTime.count()<<","<<sTime.count()<<","<<eTime.count();
            act->markLogged();
            pTime = cTime;
        }
        _serialTbl.clear();
        _threadTbl.clear();
        Cosmos::CpuTickTime ctime; // Capture cleanup time with FutureData object deletion.
        tagger<<"\n--ExecHandler TotalTime:"<<ctime.time(_startTime)
              <<" = "<<_triggerTime.time(_startTime)
              <<"+"<<dtime.time(_triggerTime)
              <<"+"<<ctime.time(dtime)
              <<" Ticks:"<<_startTime.count()
              <<","<<_triggerTime.count()
              <<","<<dtime.count()
              <<","<<ctime.count();
        }
        tagger<<std::endl;
    }
}


bool UTL_PROPERTY_MANAGER::ExecHandler::isThreadingEnabled(UTL_PROPERTY *prop, UTL_PROPERTY_MANAGER::ExecHandler::ActionType atype) const
{
	// Should we execute in parallel with multiple threads? It depends on 
	// whether the property is thread-safe or not, and also what the
	// autotuner tells us is the quickest.
    if (!prop->IsThreadSafe() || UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording())
        return false; // Do not enable threading if not thread-safe or sequence recording.
    static int mode(Cosmos::EnvAccess::getInt("UTL_PROPERTY_EXECMODE", 0));
    if (mode == 0) return autoTune->isParallel(); // Default is to use autoTuner.
    return mode == 2; // 1 = serial, 2 = threaded
}


void UTL_PROPERTY_MANAGER::ExecHandler::addAction(bool onThread, UTL_PROPERTY_MANAGER::ExecHandler::ActionPtr action)
{
	if (onThread) {
		_threadTbl.push_back(action); // Execute action on thread.
        if (!action->canBackground()) _cpuBound++;
    }
	else
		_serialTbl.push_back(action); // Execute action on here after we process all items.
}

void UTL_PROPERTY_MANAGER::ExecHandler::waitForDone()
{
    _triggerTime.tag(); // Establish trigger time.

    int actSize(_serialTbl.empty() ? 1 : 0);
	if (_threadTbl.size() > actSize) { // Start threadable actions before processing serial actions.

		//  For read/gets expand our return value in the parent thread.
		if (!_vHandle.expandForReturn()) { // Noop on write/validate.  
			if (_utlPins)
				UTL_ReportError(UTL_ERR_INTERNAL, "Property error expanding variable for return.", *_utlPins, NO_SITES,
								_propManager.GetGenericDriverName(),
								__FILE__, __LINE__);
			else
				UTL_ReportError(UTL_ERR_INTERNAL, "Property error expanding variable for return.", UTL_VOID, NO_SITES,
								_propManager.GetGenericDriverName(),
								__FILE__, __LINE__);
		}
        // Discount # threads by 2 to account for main-thread and other misc needs.
        int shrinkSize(_cpuBound - (Cosmos::ProcCpuInfo::reference().NumProcessors() -2));
        if (shrinkSize > 0) {
            Core::Resource mergeRsrc;
            for(int tcnt(2); --tcnt >= 0 && shrinkSize > 0; ) {
                bool didMerge(false);
                Action *priorAct(0);
                for(int i(0); i < _threadTbl.size(); ++i) {
                    Action *action(static_cast<Action*>(_threadTbl[i]));
                    if ((action != 0) && (action->getIPinML() != 0)) {
                        if (!priorAct || !priorAct->canMerge(*action,true))
                            priorAct = action;
                        else {
                            mergeRsrc =  priorAct->getIPinML()->GetFilteredTesterBusResource();
                            mergeRsrc |= action->getIPinML()->GetFilteredTesterBusResource();
                            priorAct->filterToResource(mergeRsrc);
                            _threadTbl.insert(i,0); // Zero out entry, it was merged.
                            priorAct = 0; // Clear prior to find next merge pair.
                            shrinkSize--; // Reduce our shrink size by 1.
                            _cpuBound--; // Reduce the cpuBound value also.
                            didMerge = true;
                        }
                    }
                }
                if (!didMerge) shrinkSize = 0; // If no merges, nothing to shrink in another loop.
            }
            _mergeTime.tag();
        }

		// Bulk trigger the executable actions.
		Cosmos::FutureData::ThreadPool::TriggerExecution(_threadTbl);
	}
	else  // Move threadable items to serial table.
		for( ; !_threadTbl.empty(); _threadTbl.pop_back())
            _serialTbl.push_back(_threadTbl.back());

	if (!_serialTbl.empty()) // For serial actions, execute them here.
		for(Cosmos::FutureData::Table::const_iterator itr(_serialTbl.begin()), 
				etr(_serialTbl.end()); itr != etr; ++itr)
			static_cast<Action*>(*itr)->doDirect(true);

	if (_threadTbl.empty()) return; // No threadable actions to process.

	// For each threaded action wait for done, indefinitely or first exception just like serial actions.
	Action *exceptionAct(0); // Capture actions with exceptions.
	Cosmos::MicroSecDelay tmpDly; // TmpDly for call usage.
	for(bool done(false); !done; ) {
		tmpDly = 100000;
		done = true; // Default to done.
		for(Cosmos::FutureData::Table::const_iterator itr(_threadTbl.begin()),
				etr(_threadTbl.end()); itr != etr; ++itr) {
            Action *action(static_cast<Action*>(*itr));
            if (!action) continue;
            if (!action->waitForDone(tmpDly))
                    done = false;
                else {
                    _parContext.usDelay() |= action->remainingDly(); // Rollup remaining delays.
                    action->remainingDly().clear(); // Then clear so only handled once.
                    if (!exceptionAct && action->hasException())
                        exceptionAct = action; // Capture first exception thread.
                }
            }
		// Must wait for all threads to complete, even with an exception.
        //  Otherwise we (ExecHandler) can go away on following reThrow and dead-lock the system
	}
	if (exceptionAct) { // Convert exception to a UTLError format and continue error in current call stack.
		Cosmos::BaseException *exc(exceptionAct->getBaseException());
		if (exc) {
			std::stringstream detail;
			detail<<"ThreadedAction Error"
				  <<", Driver:"<<exceptionAct->driver().GetDriverName()
				  <<", Property:"<<exceptionAct->property().GetName();
			if (_utlPins)
				detail<<", Pins:"<<_utlPins->GetName();
			exc->appendDetail(detail.str(), true);
			exc->reThrow();
		}
		else if (!exceptionAct->getStdExceptionString().empty()) {
			std::string serr("Threaded Action error: "+exceptionAct->getStdExceptionString());
			if (_utlPins)
				UTL_ReportError(UTL_ERR_INTERNAL, serr.c_str(), *_utlPins, NO_SITES,
								exceptionAct->driver().GetDriverName(),
								StringS(exceptionAct->property().GetName()),
								__FILE__, __LINE__);
			else
				UTL_ReportError(UTL_ERR_INTERNAL, serr.c_str(), UTL_VOID, NO_SITES,
								exceptionAct->driver().GetDriverName(),
								StringS(exceptionAct->property().GetName()),
								__FILE__, __LINE__);
		}
		else {
			if (_utlPins)
				UTL_ReportError(UTL_ERR_INTERNAL, "Threaded Action unknown exception.", *_utlPins, NO_SITES,
								exceptionAct->driver().GetDriverName(),
								StringS(exceptionAct->property().GetName()),
								__FILE__, __LINE__);
			else
				UTL_ReportError(UTL_ERR_INTERNAL, "Threaded Action unknown exception.", UTL_VOID, NO_SITES,
								exceptionAct->driver().GetDriverName(),
								StringS(exceptionAct->property().GetName()),
								__FILE__, __LINE__);
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------
UTL_PROPERTY_MANAGER::ExecHandler::Action::Action(const UTL_PROPERTY_MANAGER::ExecHandler &h, UTL_DRIVER &d):
	_parent(h), _sites(_parent._parContext.getSites()), _driver(d) {
}

UTL_PROPERTY_MANAGER::ExecHandler::Action::~Action()
{
}

bool UTL_PROPERTY_MANAGER::ExecHandler::Action::canMerge(const Action &rhs, bool mustbgnd)
{ // See if we can merge with another action.
    if (&property() != &rhs.property()) return false; // Properties must match for action to merge.
    if (mustbgnd && canBackground()) return false; // If we can background, do not merge.
    return true;
}

void UTL_PROPERTY_MANAGER::ExecHandler::Action::doDirect(bool setDriver) 
{ // Direct execution in current thread with current SiteMask.
	setStart(); // Set start data.
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    // Running on wait-loop. Stuff driver if needed. 
    StuffContext stuffer(hwc, &_parent._propManager, &_driver, 0, 0, setDriver);
	executeAction(); 
	setDone();  // Set to done.
}

void UTL_PROPERTY_MANAGER::ExecHandler::Action::UserCode() 
{ // Method called by FutureData when assigned an active thread.
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    StuffContext stuffer(hwc, &_parent._propManager, &_driver, _parent._utlPins, _parent._forceScope);
    bool runningInParent(&hwc == &_parent._parContext);
    if (!runningInParent) {
        hwc.usDelay().clear();		// Clear any remnants from threads delay.
        if (_sites != hwc.getSites())
            Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
    }

	// Context set, run action in this thread.
	executeAction();

    if (!runningInParent) {
        // Capture remaining delay for rollup into parent.
        remainingDly() = hwc.usDelay();
        hwc.usDelay().clear(); // Clear thread delay so only referenced once.
    }
}

//========================================================
UTL_PROPERTY_MANAGER::ExecHandler::ValueHandle::ValueHandle()
{
}

UTL_PROPERTY_MANAGER::ExecHandler::ValueHandle::~ValueHandle()
{
}

void UTL_PROPERTY_MANAGER::ExecHandler::ValueHandle::_basicVarExpand(UTL::BasicVar &val)
{
	UTL_SV_Helpers::ClearScalarValue(val);
}

//========================================================
