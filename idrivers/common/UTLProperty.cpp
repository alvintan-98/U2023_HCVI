//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLProperty.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2007-02-20 jvf   SPR 112576 - created 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "dev/UTLStoredStatesManager.h"

namespace {
	class DefaultPinIndexer : public UTL_PROPERTY_PINBASE_INDEXER {
	public:
		DefaultPinIndexer()  {}
		~DefaultPinIndexer() {}

		int GetPinInstance(const utl_PinSRec &ps) const {
			return ps.GetInstance();
		}
		
		int GetNumInstances(int numInstances) const {
			return numInstances; 
		}
		
	private: // Disallow copies of any kind;
		DefaultPinIndexer(const DefaultPinIndexer&);
		DefaultPinIndexer &operator=(const DefaultPinIndexer&);
	};
	const DefaultPinIndexer defaultIndexer;
}

// Return the default PinIndexer.
const UTL_PROPERTY_PINBASE_INDEXER &UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer() {
	return defaultIndexer;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS UTL_PROPERTY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_PROPERTY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Static members initialization
int UTL_PROPERTY::SectionNumber = -1;
std::vector<UTL_PROPERTY *> UTL_PROPERTY::ConcurrentCachedProperties;
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

UTL_PROPERTY::UTL_PROPERTY (int property_id, UTL_PROPERTY_VALUE_TYPE value_type, UTL_PROPERTY_DESCRIPTION description) : ID(property_id), ValueType(value_type), Description(description)
{
  // Initializes driver pointer
  SetDriver(NULL);
  if (HasConcurrentCache())
  {
    RegisterConcurrentCachedProperty();
  }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Virtual destructor
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_PROPERTY::~UTL_PROPERTY ()
{
  if (HasConcurrentCache())
  {
    UnregisterConcurrentCachedProperty();
  }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetName
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const StringS& UTL_PROPERTY::GetName() const
{ 
  return GetDriver()->GetPropertyManager()->GetPropertyName(GetID()); 
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GetUnits
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const StringS& UTL_PROPERTY::GetUnits() const
{ 
  return GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()); 
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NeedImplementation
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_PROPERTY::NeedImplementation(const char* method) const
{
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Method needs to be implemented", UTL_VOID, NO_SITES, "Property", GetName(), "Method", StringS(method), 
                  "Driver", StringS(GetDriver()->GetDriverName()), __FILE__, __LINE__);
  return false;
}

void UTL_PROPERTY::SetSectionNum(int sectionNum)
{
  if ((-1 > sectionNum) ||
      (UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS <= sectionNum))
  {
    UTL::IntS valuesv = sectionNum;
    UTL::IntS minisv = -1;
    UTL::IntS maxisv = (UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS - 1);
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Section number out of range", UTL::UTL_VOID, UTL::NO_SITES, "UTL_PROPERTY::SetSectionNum()", UTL::UTL_VOID, "Value", valuesv, "Min", minisv, "Max", maxisv, __FILE__, __LINE__);
  }
  else
  {
    UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
    if ( ssm != 0 ) 
    {
      if ((-1 != sectionNum) && (ssm->GetOpenStoredStateID() != UTL_INVALID_STORED_STATE))
      {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Section number change with opened stored state not permitted.", UTL::UTL_VOID, UTL::NO_SITES, "Property", (UTL::StringS) "UTL_PROPERTY::SetSectionNum()", __FILE__, __LINE__);
        return;
      }
    }
    UTL_PROPERTY::SectionNumber = sectionNum;
  }
}

