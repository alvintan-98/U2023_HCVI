#ifndef EVRESOURCE_HXX
#define EVRESOURCE_HXX

#include <stdio.h>

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#ifndef TR_REG_BIT_VALUES_H
#include <tr_reg_bit_values.h>
#endif

#ifndef TESTER_RESOURCE_H
#include <evx_include/tester_resource.h>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#include <stage_dependencies.h>

// Note : EV_STRING_* string constants are used by EVResource.cxx and aio_pin_type.cxx
#define EV_STRING_NoTerm        "NoTerm"
#define EV_STRING_DriveLowPin   "DriveLowPin"
#define EV_STRING_DriverHighPin "DriverHighPin"

#define EV_STRING_NoTermination "NoTermination"
#define EV_STRING_ActiveLoad    "ActiveLoad"

// Move into /vobs/ltx_mtp/mtplib/eVResource_Struct.hxx, needed for cex
#ifndef WIN32 //added for porting to ASLX
#include <mtplib/EVResourceStruct.hxx>

class EVResource {
private:
    EVResource_struct *Resource;
    int NumOfResources;
public:
    enum EVResourceTypes {
	LEVELS_COL_DIGITAL_PINS,	/* Levels Column Digital Pins */
	LEVELS_COL_POWER_PINS,		/* Levels Column Power Pins */
	LEVELS_COL_SEQ_POWER_PINS,	/* Levels Column SEQ Power Pins */
	LEVELS_COL_DC_TEST_PINS,	/* Levels Column DCTest Pins */
	LEVELS_COL_DC_REF_PINS,		/* Levels Column DCRef Pins */
	LEVELS_COL_CALIBRATION_PINS,	/* Levels Column Calibration Pins */
	LEVELS_COL_SERDES_PINS,		/* Levels Column SerDes Pins */
    };
    EVResource(ev_type type);
    EVResource(EVResourceTypes type);
    ~EVResource();

    int GetNumOfResources();
    const char *GetResourceLabel(int which);

    const char *GetResourceType(int which);
    int GetResourceLabelIndex(const char *label);
    ev_param_interchange_t GetResourceReg(int which);

    void Print();
};

boolean ResourceAvailable(int reg, int pin);
                /* Returns an ASCII string representing the resource type (prefix) */
std::string evX_ResourceTypeName (ev_TesterResourceType);
                /* Returns a vector of strings representing all the available resource types */
std::vector< std::string > evX_AllResourceTypeNames ( void );
                /* Returns an ASCII string for resource given resource enum */
std::string evX_ResourceName (ev_TesterResource);
                /* Returns a vector of strings representing all the available resources for a resource type */
std::vector< std::string > evX_AllResourceNames ( ev_TesterResourceType type );
                /* returns resource type given resource */
ev_TesterResourceType evX_ResourceType (ev_TesterResource);
                /* returns resource type given resource */
ev_TesterResourceType evX_GetResourceType (ev_TesterResource);
                /* returns resource type given resource name */
ev_TesterResourceType evX_ResourceType (const char *Res);
                /* returns resource enum given resource string */
ev_TesterResource evX_GetResource (const char * );
                /* returns whether the second instrument is compatible with first instrument	*/
bool evX_CompatibleInstruments ( std::string instr1, std::string instr2 );
bool evX_CompatibleInstruments ( int instr1, int instr2 );
/* returns instance of instrument given resource enum */
int evX_ResourceInstance (int);
		/* returns real identifier. Used to translate psuedo identifiers
		   to their correct identifier. Used by adapterboard resolve. */
int evX_ActualTesterResource (int);
		/* returns the user level identfier. Used to get the psuedo identifier
		   back from translation. */
ev_TesterResource evX_UserTesterResource (int);
int evX_NumHardwareTypes ();
std::string evX_GetHardwareTypeName (int hardwareType);
int evX_GetHardwareType (int resource);
                /* Returns pinless state of the hardware type */
int evX_HardwareTypePinless ( int );               

bool evX_GetConfigInfo(int resource, int &slot, int &channel);
#endif // WIN32 //added for porting to ASLX

#endif
