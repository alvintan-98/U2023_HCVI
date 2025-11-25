#include <sys/stat.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <exception>
#include <string>                      // for std::string
//#include <cstdlib>
#include <errno.h>

#include "time.h"
#include "dirent.h"
#include "RavenGlobals.h"
#include <DiagCommonSupport.h>
#include "RavenGlobals.h"

#define GEN_8GHZ_GPIB_ADDR_1 "1449"    // For labbrick use, these are actually serial numbers
#define GEN_8GHZ_GPIB_ADDR_2 "1500"    // For labbrick use, these are actually serial numbers
using namespace std;

static UnsignedS 	_RF32_ModTest_GlobalsDebug = 0;

static const StringS PATH = "/RF_DATA/temp_data/";                  /* Default Starting Path For Saving Data */

static const UnsignedS BRICK = 3, MODULE = 1, CAGE = 7;         /* Default Values For Brick / Module / Cage */

static const UnsignedS aJ1ToJ8[8] = {1, 5, 7, 3, 8, 6, 2, 4};   /* Default Cable Configuration For Muxes / Port Modules */

static RFModTestModuleTypeS    _ModuleUnderTest = RF_MODTEST_SRC_MODULE;
static RFModTestFixtureTypeS    _FixtureType = RF_MODTEST_DIRECT_CABLES;

static UnsignedS    _Brick = BRICK,                             /* Private Variables */
                    _Module = MODULE,
                    _Cage = CAGE,
                    _Slot = (_Cage * 32) + _Brick + 3,
                    _Offset = 0xf + _Module;
            
            
static map <StringS, RF_PORT> _Ports;   
static vector <UnsignedS>       _J1ToJ8 (aJ1ToJ8, aJ1ToJ8 + sizeof(aJ1ToJ8) / sizeof(UnsignedS));

static StringS _PortsJ1ToJ8[8] = {"J1", "J2", "J3", "J4", "J5", "J6", "J7", "J8"}; // Must Be Upper Case

static StringS _SerialNum;
static StringS _PartNum;
static StringS _BoardVer;
static StringS _BoardRev;

// These names are used only to represent the address when programming the eeprom,
// the actual module does not need to match these names.
static std::string _moduleNames[0xf+7+1] = {
        "","","","","","","","","","","","","","","","", // [0-15]
        "",    // [16]
        "",
        "Port2",
        "LOMux",
        "Port3",
        "Port4",
        "SrcMux"     // [22]
};
		
static StringS _RF23_Modtest_Data_Path = PATH;

//static FloatS2D _RF32_ModTest_Source_CalFactors(9,1,0.0);
static FloatS1D _RF32_ModTest_Source_CalFactors(9,0.0);

static StringS1D _RF23_Modtest_CalFactor_Names(9,"");

//     PORT Mapping constant format:
//		TESTER_PORT(PIN),   Fixture_PORT,  QP_CONN,   MUX_CONN
//      Note:  In Cal Factor Array, Column index is equal to (row index of this array)+1
//      Cal Factor Column #0 is Freq Information
// 
static 	const 	UnsignedS		_RF32_Mapping_Col_Index_TesterPortNum 	= 0,
								_RF32_Mapping_Col_Index_6_8GHZGenAddr	= 1,
								_RF32_Mapping_Col_Index_FixturePortNum	= 2,
								_RF32_Mapping_Col_Index_QP   			= 3,
								_RF32_Mapping_Col_Index_MUX				= 4;

//     PORT Mapping constant format:
//TESTER_PORT(PIN),	6-8GHz Gen Addr,			Fixture_PORT,		QP_CONN,	MUX_CONN
const char* direct_cable_portmap[8][5] = 
	{   {"1",		GEN_8GHZ_GPIB_ADDR_1,		"F1",			"J1",		"J5"},     // Cal Factor Column 1
		{"5",		GEN_8GHZ_GPIB_ADDR_1,		"F2",			"J2",		"J6"},     // Cal Factor Column 2
		{"7",		GEN_8GHZ_GPIB_ADDR_1,		"F3",			"J3",		"J7"},     // Cal Factor Column 3
		{"3",		GEN_8GHZ_GPIB_ADDR_1,		"F4",			"J4",		"J8"},     // Cal Factor Column 4
		{"2",		GEN_8GHZ_GPIB_ADDR_2,		"F5",			"J5",		"J1"},     // Cal Factor Column 5
		{"4",		GEN_8GHZ_GPIB_ADDR_2,		"F6",			"J6",		"J2"},     // Cal Factor Column 6
		{"10",		GEN_8GHZ_GPIB_ADDR_2,		"F7",			"J7",		"J3"},     // Cal Factor Column 7
		{"18",		GEN_8GHZ_GPIB_ADDR_2,		"F8",			"J8",		"J4"} };   // Cal Factor Column 8

const char* coax_switch_fixture_portmap[8][5] = 
	{   {"1",		GEN_8GHZ_GPIB_ADDR_1,		"F1",			"J1",		"J5"},     // Cal Factor Column 1
		{"1",		GEN_8GHZ_GPIB_ADDR_1,		"F2",			"J2",		"J6"},     // Cal Factor Column 2
		{"1",		GEN_8GHZ_GPIB_ADDR_1,		"F3",			"J3",		"J7"},     // Cal Factor Column 3
		{"1",		GEN_8GHZ_GPIB_ADDR_1,		"F4",			"J4",		"J8"},     // Cal Factor Column 4
		{"3",		GEN_8GHZ_GPIB_ADDR_2,		"F5",			"J5",		"J1"},     // Cal Factor Column 5
		{"3",		GEN_8GHZ_GPIB_ADDR_2,		"F6",			"J6",		"J2"},     // Cal Factor Column 6
		{"3",		GEN_8GHZ_GPIB_ADDR_2,		"F7",			"J7",		"J3"},     // Cal Factor Column 7
		{"3",		GEN_8GHZ_GPIB_ADDR_2,		"F8",			"J8",		"J4"} };   // Cal Factor Column 8


static StringS2D _RF32ModTest_PortMapping(direct_cable_portmap);

// For direct eeprom read/write
#include "array/ArrayDefinitions.h"
#include "exception/Exceptions.h"
#include "generic/IdEeprom.h"
#include "generic/Instrument.h"
#include "generic/InstrumentModule.h"
#include "instrument/InstrumentConfig.h"
#include "manager/TesterBusIf.h"
#include "manager/InstrumentTable.h"
#include "hwaccess/HWContext.h"

using namespace LTXC;

Core::InstrumentId _instId;

#include "cap/area/CapCommunicator.h"            // For CapArea::Pointer

// Each array element contains one string similar to "NAME=VALUE"
// This function returns VALUE for the requested NAME
std::string getInstrField(LTXC::Cosmos::ArrayOfString instrInfo, std::string name)
{
    for (int i = 0; i < instrInfo.size(); i++)
    {
        std::string thisLine = instrInfo[i];
        size_t pos_equal = thisLine.find_first_of('=');
        std::string thisName = thisLine.substr(0,pos_equal);
        if (!strcasecmp(thisName.c_str(), name.c_str())) {
            return thisLine.substr(pos_equal+1);
        }
    }
    return "";
}

// Read the RF module eeprom using CAP.
// Equivalent of CapConfig -s=slot, -m=module
// Re-reading is mandatory because the module was not powered-up at job load.
// Plus, the hardware (module) may have been replaced since the program was loaded.
// Outputs are in global variables: _PartNum, _BoardVer, _BoardRev, _SerialNum

// Get the old eeprom information
void readEeprom()
{

  RF.SetQuietMode(false);
  std::string _moduleName = _moduleNames[_Offset];

  LTXC::Cosmos::CapArea::Pointer cmi = LTXC::Cosmos::CapArea::rootArea("InstrGeneric.IdUpdater");
  
  LTXC::Cosmos::ArrayOfString instrInfo;
  //TODO: Hardcoded SL813
  cmi->setI("slot", 230);
  cmi->setS("module", "Port1");
  //cmi->setS("module", "SrcMux");
  std::cout << _moduleName << std::endl;
  cmi->getSarray("info", instrInfo, 0, 0);
#if 0 /* for debug */
  int numElements = instrInfo.size();
  for (int i = 0; i < numElements; i++) {
    std::cout << "[" << i << "] = " << '"' << instrInfo[i] << '"' << std::endl;
  }
#endif /* 0 */

  _PartNum    = StringS(getInstrField(instrInfo, "PartNum"   ).substr(0,8).c_str()); // 974-1234
  _BoardVer   = StringS(getInstrField(instrInfo, "Variation" ).c_str()); // 01
  _BoardRev   = StringS(getInstrField(instrInfo, "Revision"  ).c_str()); // AA
  _SerialNum  = StringS(getInstrField(instrInfo, "Serialnum" ).c_str());
  std::cout << "Eeprom: " << _PartNum << "-" << _BoardVer << "-" << _BoardRev << " " << _SerialNum << std::endl;
} // end readEeprom()

void readEepromMux()
{

  RF.SetQuietMode(false);
  std::string _moduleName = _moduleNames[_Offset];

  LTXC::Cosmos::CapArea::Pointer cmi = LTXC::Cosmos::CapArea::rootArea("InstrGeneric.IdUpdater");
  
  LTXC::Cosmos::ArrayOfString instrInfo;
  //TODO: Hardcoded SL813
  cmi->setI("slot", 230);
  //cmi->setS("module", "Port1");
  cmi->setS("module", "SrcMux");
  std::cout << _moduleName << std::endl;
  cmi->getSarray("info", instrInfo, 0, 0);
#if 0 /* for debug */
  int numElements = instrInfo.size();
  for (int i = 0; i < numElements; i++) {
    std::cout << "[" << i << "] = " << '"' << instrInfo[i] << '"' << std::endl;
  }
#endif /* 0 */

  _PartNum    = StringS(getInstrField(instrInfo, "PartNum"   ).substr(0,8).c_str()); // 974-1234
  _BoardVer   = StringS(getInstrField(instrInfo, "Variation" ).c_str()); // 01
  _BoardRev   = StringS(getInstrField(instrInfo, "Revision"  ).c_str()); // AA
  _SerialNum  = StringS(getInstrField(instrInfo, "Serialnum" ).c_str());
  std::cout << "Eeprom: " << _PartNum << "-" << _BoardVer << "-" << _BoardRev << " " << _SerialNum << std::endl;
} // end readEeprom()


void readEepromPort()
{

  RF.SetQuietMode(false);
  std::string _moduleName = _moduleNames[_Offset];

  LTXC::Cosmos::CapArea::Pointer cmi = LTXC::Cosmos::CapArea::rootArea("InstrGeneric.IdUpdater");
  
  LTXC::Cosmos::ArrayOfString instrInfo;
  //TODO: Hardcoded SL813
  cmi->setI("slot", 230);
  cmi->setS("module", "Port1");
  //cmi->setS("module", "SrcMux");
  std::cout << _moduleName << std::endl;
  cmi->getSarray("info", instrInfo, 0, 0);
#if 0 /* for debug */
  int numElements = instrInfo.size();
  for (int i = 0; i < numElements; i++) {
    std::cout << "[" << i << "] = " << '"' << instrInfo[i] << '"' << std::endl;
  }
#endif /* 0 */

  _PartNum    = StringS(getInstrField(instrInfo, "PartNum"   ).substr(0,8).c_str()); // 974-1234
  _BoardVer   = StringS(getInstrField(instrInfo, "Variation" ).c_str()); // 01
  _BoardRev   = StringS(getInstrField(instrInfo, "Revision"  ).c_str()); // AA
  _SerialNum  = StringS(getInstrField(instrInfo, "Serialnum" ).c_str());
  std::cout << "Eeprom: " << _PartNum << "-" << _BoardVer << "-" << _BoardRev << " " << _SerialNum << std::endl;
} // end readEeprom()

// Forcibly re-write the RF module eeprom using CAP.
// Equivalent of CapConfig -s=slot, -m=module -p=974-1058-11 -r=AC -i=12345678
// Slot selection is _Slot, Module is _Module
// Inputs are in global variables: _PartNum, _BoardVer, _BoardRev, _SerialNum
// Program the ID EEPROM in the working slot with the current working info
void writeEeprom()
{
  RF.SetQuietMode(false);
  std::string _moduleName = _moduleNames[_Offset];

  LTXC::Cosmos::CapArea::Pointer cmi = LTXC::Cosmos::CapArea::rootArea("InstrGeneric.IdUpdater");
  
  cmi->setI("slot", _Slot);
  cmi->setS("module", _moduleName);

  LTXC::Cosmos::ArrayOfString instrInfo(4);
  std::string part("PartNum=");
  std::string vers("Variation="); // 5/23/2012
  std::string revi("Revision=");
  std::string serl("SerialNum=");
  part += (const std::string) _PartNum;
  vers += (const std::string) _BoardVer;
  revi += (const std::string) _BoardRev;
  serl += (const std::string) _SerialNum;
  instrInfo[0] = part; // "Partnum=974-1234"
  instrInfo[1] = vers; // "Variation=01"
  instrInfo[2] = revi; // "Revision=AA"
  instrInfo[3] = serl; // "Serialnum=12345678"
    
  cmi->setSarray("info", 0, instrInfo);
  // cmi->destroy();
  
} // end writeEeprom()

TMResultS Globals::SetEepromId(StringS ModulePartNum, StringS ModuleVariantNum, StringS ModuleBoardRev, StringS ModuleSerialNum)
{
	_PartNum   = ModulePartNum;
	_BoardVer  = ModuleVariantNum;
	_BoardRev  = ModuleBoardRev;
	_SerialNum = ModuleSerialNum;
	writeEeprom();
	return TM_PASS;
}

TMResultS Globals::GetEepromId(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum)
{

	readEeprom();
	ModulePartNum    = _PartNum;
	ModuleVariantNum = _BoardVer;
	ModuleBoardRev   = _BoardRev;
	ModuleSerialNum  = _SerialNum;
	return TM_PASS;
}

TMResultS Globals::GetEepromIdMux(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum)
{

	readEepromMux();
	ModulePartNum    = _PartNum;
	ModuleVariantNum = _BoardVer;
	ModuleBoardRev   = _BoardRev;
	ModuleSerialNum  = _SerialNum;
	return TM_PASS;
}

TMResultS Globals::GetEepromIdPort(StringS& ModulePartNum, StringS& ModuleVariantNum, StringS& ModuleBoardRev, StringS& ModuleSerialNum)
{

	readEepromPort();
	ModulePartNum    = _PartNum;
	ModuleVariantNum = _BoardVer;
	ModuleBoardRev   = _BoardRev;
	ModuleSerialNum  = _SerialNum;
	return TM_PASS;
}

void Globals::SetFixture(RFModTestFixtureTypeS FixtureType)
{
	BoolS MappingLoaded = false;
	_FixtureType = FixtureType;
	if(_RF32_ModTest_GlobalsDebug)
	{
		cout << endl;
		cout << "Loading Port Mapping Array for Fixture Type: [" << _FixtureType << "]" << endl;
	}

	if (_FixtureType == RF_MODTEST_DIRECT_CABLES)
	{
		_RF32ModTest_PortMapping = StringS2D(direct_cable_portmap);
		MappingLoaded = true;
	}
	if (_FixtureType == RF_MODTEST_COAX_FIXTURE_1)
	{
		_RF32ModTest_PortMapping = StringS2D(coax_switch_fixture_portmap);
		MappingLoaded = true;
	}

	if(MappingLoaded)
	{
		if(_RF32_ModTest_GlobalsDebug)
		{
			cout << "Loaded Port Mapping Array" << endl  << endl;
		}
	}
	else
	{
		cout << "*********NO PORT MAPPING ARRAY LOADED********" << endl << endl;
	}

	return;
}

static StringS FindFreqUnits(StringS Header)
{
    /* Find The Frequency Units In A String */
    string header = static_cast<string>(Header);
    transform(header.begin(), header.end(), header.begin(), ::tolower);
    string possible_units[] = { "ghz", "mhz", "khz", "hz", "dsa_setting" };
    for (int count = 0; count < 5; ++count)
        if (header.find(possible_units[count]) != string::npos)
            return static_cast<StringS>(possible_units[count].c_str());
        		
    cout << "Invalid Frequency Units: " << Header << endl;
    return static_cast<StringS>("");
}

static double FreqMultiplier(StringS FreqUnit)
{
    /* Returns The Frequency Multiplier For Unit Conversions */
    string freq_unit = static_cast<string>(FreqUnit);
    transform(freq_unit.begin(), freq_unit.end(), freq_unit.begin(), ::tolower);
    if (freq_unit == "ghz")
        return 1e9;
    else if (freq_unit == "mhz")
        return 1e6;
    else if (freq_unit == "khz")
        return 1e3;
    else if (freq_unit == "hz")
        return 1;
    else if (freq_unit == "dsa_setting")
        return 1;

    cout << "Invalid Frequency Units" << endl;
    return 0;
}

static void RefreshMembers(bool slot, bool offset)
{
    /* Updates Private Variables If Needed */
    if (slot)
        _Slot = (_Cage * 32) + _Brick + 3;

    if (slot || offset)
    {
		readEeprom();
#if 0
        _SerialNum = SYSTEMDIAG.ReadSerialNumber(_Slot, _Offset);
        _PartNum = SYSTEMDIAG.ReadPartNumber(_Slot, _Offset);
        _BoardVer = SYSTEMDIAG.ReadBoardVersion(_Slot, _Offset);
        _BoardRev = SYSTEMDIAG.ReadBoardRevision(_Slot, _Offset);
#endif /* - */
    }
	return;
}

static void BuildPorts()
{
    /* Updates Internal Port Information */
    for (int i = 0; i < 8; ++i)
    {
		_Ports[_PortsJ1ToJ8[i]] = (RF_PORT)(unsigned)(_J1ToJ8[i]-1);
    }
	return;
}

static StringS SplitJ1ToJ8(int start_index, int stop_index)
{
    /* Formats J1ToJ8 */
    stringstream temp;
    string output = "";
    for (int i = start_index; i < stop_index; ++i)
    {
        temp << aJ1ToJ8[i];
        output += temp.str();
        if (i < stop_index - 1)
            output += ",";
        temp.str("");
    }

    return static_cast<StringS>(output.c_str());
}

void Globals::SetModule(UnsignedS Brick, UnsignedS ModuleNum, UnsignedS Cage, UnsignedS MSBOffset)
{
    /* Sets Module Information */
    bool slot = true, offset = true;
    
    if (Cage != UTL_VOID && Cage != _Cage)
    {   
        slot = true; 
        
        _Cage = Cage; 
        cout << "New Cage:\t" << _Cage << endl;
    }
    else if (Cage == UTL_VOID)
        _Cage = CAGE;
        
    if (Brick != UTL_VOID && Brick != _Brick)
    {
        slot = true;
        
        _Brick = Brick;
        cout << "New Brick:\t" << _Brick << endl;
    }
    else if (Brick == UTL_VOID)
        _Brick = BRICK;
        
    if (ModuleNum != UTL_VOID && ModuleNum != _Module)
    {  
        offset = true;
        
        _Module = ModuleNum;
        cout << "New Module:\t" << _Module << endl;
    }
    else if (ModuleNum == UTL_VOID)
        _Module = MODULE;

    _Offset = 0xf + MSBOffset;
    cout << "New MSB Offset:\t" << _Offset << endl;

    if (slot || offset)
    {
        RefreshMembers(slot, _Module);
        cout << endl;
    }
	return;
}

void SetGlobals(RFModTestModuleTypeS ModuleType,RFModTestFixtureTypeS FixtureType,UnsignedS Brick,UnsignedS ModuleNum,UnsignedS Cage, UnsignedS MSBOffset, StringS Path)
{
  //RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
	Globals::SetModule(Brick, ModuleNum, Cage, MSBOffset);
	Globals::SetModuleType(ModuleType);
	Globals::SetFixture(FixtureType);
	Globals::SetSavePath(Path);
        
	return;
}

void Globals::SetDebugMode(UnsignedS DebugLevel)
{
    _RF32_ModTest_GlobalsDebug = DebugLevel;
	if(_RF32_ModTest_GlobalsDebug)
	{
		cout << "Setting Debug Level to " << _RF32_ModTest_GlobalsDebug << endl;
	}
	return;
}


void Globals::SetPorts(StringS J1ToJ4, StringS J5ToJ8)
{
    /* Sets Port Configuration Info */
    bool change;
    size_t position, offset, size;
    string tempJ1ToJ8;
    unsigned int temp, count;
    vector<UnsignedS> tJ1ToJ8 (aJ1ToJ8, aJ1ToJ8 + sizeof(aJ1ToJ8) / sizeof(UnsignedS));
    
    if (J1ToJ4.Length() == 0 && J5ToJ8.Length() == 0)
        tempJ1ToJ8 = SplitJ1ToJ8(0, 8);
    else if (J1ToJ4.Length() == 0)
        tempJ1ToJ8 = SplitJ1ToJ8(0, 4) + "," + J5ToJ8;
    else if (J5ToJ8.Length() == 0)
        tempJ1ToJ8 = J1ToJ4 + "," + SplitJ1ToJ8(4, 8);
    else
        tempJ1ToJ8 = J1ToJ4 + "," + J5ToJ8;
        
    if (tempJ1ToJ8[tempJ1ToJ8.length() - 1] == ',')
    {
        cout << "\nSetPorts: Invalid J-Input\n" << endl;
        return;
    }

    // Check If Input Is Valid    
    count = 1;
    change = false;
    size = tempJ1ToJ8.length();
    while (position != string::npos && tempJ1ToJ8.length() > 0)
    {
        position = tempJ1ToJ8.find(',');
        offset = size - tempJ1ToJ8.length();
        if (offset > J1ToJ4.Length() && count <= 4 && J1ToJ4.Length() > 0)
        {
            if (_J1ToJ8[count - 1] != tJ1ToJ8[count - 1] && !change)
                change = true;
                
            ++count;
            continue;
        }   
        if (count > 8)
        {
            cout << "\nSetPorts: Invalid J-Input\n" << endl;
            return;
        } 
        if (position != string::npos)
        {
            istringstream myStream(tempJ1ToJ8.substr(0, position));
            if (!(myStream >> temp && temp > 0 && temp <= 32))
            {   
                if (myStream.str().length() > 0)
                    cout << "\nSetPorts: Invalid J-Input -> Port: " << myStream.str() << endl << endl;
                else
                    cout << "\nSetPorts: Invalid J-Input -> Port: <Empty>" << endl << endl;                    
                return;
            }
            tempJ1ToJ8 = tempJ1ToJ8.substr(position + 1);
        }
        else if (tempJ1ToJ8.length() > 0)
        {
            istringstream myStream(tempJ1ToJ8);
            if (!(myStream >> temp && temp > 0 && temp <= 32))
            {    
                if (myStream.str().length() > 0)
                    cout << "\nSetPorts: Invalid J-Input -> Port: " << myStream.str() << endl << endl;
                else
                    cout << "\nSetPorts: Invalid J-Input -> Port: <Empty>" << endl << endl;                    
                return;
            }
            tempJ1ToJ8 = "";
        }
        if (tJ1ToJ8[count - 1] != temp)
            tJ1ToJ8[count - 1] = temp;
            
        if (_J1ToJ8[count - 1] != temp && !change)
            change = true;
            
        ++count;
    }
    if (change)
    {
        for (int i = 0; i < count - 1; ++i)
            _J1ToJ8[i] = tJ1ToJ8[i];
            
        cout << "New RF Ports:\n";
        for (int k = 1; k <= 4; ++k)    
        {
            cout << "J" << k << " -> Port" << _J1ToJ8[k - 1];
            cout << "\tJ" << (k + 4) << " -> Port" << _J1ToJ8[k + 4 - 1] << endl;            
        }
        cout << endl;  
        
        BuildPorts();
    }    
	return;
}

void Globals::PrintGlobals()
{
    /* Prints Useful Global Information */
	cout << endl;
	cout << endl;
	cout << "Global ModTest Settings:" << endl;
	cout << endl;
    cout << "Save Path  :\t" << _RF23_Modtest_Data_Path << endl;

    cout << "Brick      :\t" << _Brick << endl;
    cout << "Module     :\t" << _Module << endl;
    cout << "Cage       :\t" << _Cage << endl;
	cout << "Module Type:\t" << _ModuleUnderTest << endl;
	cout << "Fixture Type:\t" << _FixtureType << endl;

    cout << "\nRFPorts:\n";    
    for (int count = 1; count <= 4; ++count)    
    {
        cout << "J" << count << " -> Port" << _J1ToJ8[count - 1];
        cout << "\tJ" << (count + 4) << " -> Port" << _J1ToJ8[count + 4 - 1] << endl;        
    }
	if(_RF32_ModTest_GlobalsDebug)  // Print Entire Table for Debug
	{
		for(RWStringS2DIter mapping_row_ptr = _RF32ModTest_PortMapping.Begin(); !mapping_row_ptr.End(); ++mapping_row_ptr)
		{
			(*mapping_row_ptr).Print();
		}
	}
	cout << endl;
	cout << endl;
	cout << "Port Mapping:" << endl;
	cout << endl;
	cout << "     " << GetTesterPort("J5") + 1 << " <-> J5 -------- J1 <-> " << GetTesterPort("J1") + 1 << endl;
	cout << "     " << GetTesterPort("J6") + 1 << " <-> J6 |      | J2 <-> " << GetTesterPort("J2") + 1 << endl;
	cout << "     " << GetTesterPort("J7") + 1 << " <-> J7 |      | J3 <-> " << GetTesterPort("J3") + 1 << endl;
	cout << "     " << GetTesterPort("J8") + 1 << " <-> J8 -------- J4 <-> " << GetTesterPort("J4") + 1 << endl;
	cout << endl;
	cout << endl;
	return;
}

/* Get Data */
UnsignedS Globals::GetBrick() { return _Brick; }
UnsignedS Globals::GetModule() { return _Module; }
UnsignedS Globals::GetCage() { return _Cage; }
UnsignedS Globals::GetSlot() { return _Slot; }
UnsignedS Globals::GetOffset() { return _Offset; }

RFModTestModuleTypeS Globals::GetModuleType() { return _ModuleUnderTest; }


StringS Globals::GetSerialNum() { return StringS(_SerialNum); }
StringS Globals::GetBoardRev()  { return StringS(_BoardRev); }
StringS Globals::GetPartNum()   { return StringS(_PartNum); }
// Example: 012-4567-92 // _BoardVer = "92";
StringS Globals::GetBoardVer()  { return StringS(_BoardVer); }

StringS Globals::GetSavePath() { return _RF23_Modtest_Data_Path; }

map<StringS, RF_PORT> Globals::GetPorts()
{
    if (_Ports.empty())
        BuildPorts();
    return _Ports;
}



RF_PORT Globals::GetPort(StringS Port)
{
    RF_PORT test;   
    string tempPort = static_cast<string>(Port);
    transform(tempPort.begin(), tempPort.end(), tempPort.begin(), ::toupper);
    
    if (_Ports.empty())
        BuildPorts();
    if (_Ports.count(static_cast<StringS>(tempPort.c_str())) > 0)
        return _Ports[Port];
    else
    {
        cout << "Invalid Port: " << Port << endl;
        return test;
    }
	return test;
}

RF_PORT Globals::GetTesterPort(StringS ModulePort)
{
     RF_PORT TesterPort;
	UnsignedS Module_Mapping_Col_Index = -1;
	if(_ModuleUnderTest == RF_MODTEST_NO_MODULE) Module_Mapping_Col_Index = _RF32_Mapping_Col_Index_FixturePortNum;

	for (RWStringS2DIter it2 = _RF32ModTest_PortMapping.Begin(); !it2.End(); ++it2)
	{
		if((*it2)[Module_Mapping_Col_Index] == ModulePort)
		{
			
      TesterPort = (RF_PORT)((unsigned)CONV.StringToUnsigned((*it2)[_RF32_Mapping_Col_Index_TesterPortNum]) - 1);      
		}
	}
	//cout << TesterPort << endl;
	return TesterPort;
}

PinM Globals::GetTesterPortPin(StringS ModulePort)
{
    UnsignedS TesterPortIndex;
	UnsignedS Module_Mapping_Col_Index = -1;
	if(_ModuleUnderTest == RF_MODTEST_NO_MODULE) Module_Mapping_Col_Index = _RF32_Mapping_Col_Index_FixturePortNum;

	for (RWStringS2DIter it2 = _RF32ModTest_PortMapping.Begin(); !it2.End(); ++it2)
	{
		if((*it2)[Module_Mapping_Col_Index] == ModulePort)
		{
			TesterPortIndex = (unsigned)CONV.StringToUnsigned((*it2)[_RF32_Mapping_Col_Index_TesterPortNum]);
		}
	}
	//cout << TesterPort << endl;
	PinM TesterPort;
	TesterPort = PinM("RF32_" + TesterPortIndex.GetText());
	return TesterPort;
}

UnsignedS Globals::GetGPIBAddr_6_to_8GHz_Generator(StringS ModulePort)
{
    UnsignedS 	GPIB_Addr = 0;
	UnsignedS Module_Mapping_Col_Index = -1;
	if(_ModuleUnderTest == RF_MODTEST_NO_MODULE) Module_Mapping_Col_Index = _RF32_Mapping_Col_Index_FixturePortNum;

	for (RWStringS2DIter it2 = _RF32ModTest_PortMapping.Begin(); !it2.End(); ++it2)
	{
		if((*it2)[Module_Mapping_Col_Index] == ModulePort)
		{
			GPIB_Addr = CONV.StringToUnsigned((*it2)[_RF32_Mapping_Col_Index_6_8GHZGenAddr]);
		}
	}
	//cout << TesterPort << endl;
	return GPIB_Addr;
}

StringS2D Globals::GetCalibrationPortList()
{
	StringS2D CalibrationPortsList(8,3,"");
	for (UnsignedS ColIndex = 0; ColIndex <8; ++ColIndex)
	{
		CalibrationPortsList[ColIndex][0] = _RF32ModTest_PortMapping[ColIndex][_RF32_Mapping_Col_Index_TesterPortNum];
		CalibrationPortsList[ColIndex][1] = _RF32ModTest_PortMapping[ColIndex][_RF32_Mapping_Col_Index_6_8GHZGenAddr];
		CalibrationPortsList[ColIndex][2] = _RF32ModTest_PortMapping[ColIndex][_RF32_Mapping_Col_Index_FixturePortNum];
	}
	
	_RF23_Modtest_CalFactor_Names[0] = "Freq";
	for (UnsignedS ColIndex = 0; ColIndex <8; ++ColIndex)
	{
		_RF23_Modtest_CalFactor_Names[ColIndex+1] = "RF16Port" + 
			_RF32ModTest_PortMapping[ColIndex][_RF32_Mapping_Col_Index_TesterPortNum] +
			"_" + _RF32ModTest_PortMapping[ColIndex][_RF32_Mapping_Col_Index_FixturePortNum];
	}

	return CalibrationPortsList;
}



RF_PORT Globals::GetPort(UnsignedS Port)
{
    return GetPort("J" + Port.GetText());
}

#if 0
void Globals::SaveSourceCalFactors(FloatS2D CalFactors, StringS CalFileName)
{
	if(_RF23_Modtest_CalFactor_Names[0].Length() == 0)
	{
		cout << endl;
		cout << "*************RF32 MODTEST SOURCE CAL FACTORS NOT SAVED*************" << endl;
		cout << "Globals::GetCalibrationPortList() must be called prior to saving " << endl;
		cout << "CalFactors in order to build file header information" << endl;
		cout << endl;
		return;
	}
	else
	{
        cout << endl;
		StringS FullCalFileName = GetSavePath() + CalFileName + GetDateTimeString() + ".txt";
		cout << "Saving RF32 ModTest Source Cal Factors to [" << FullCalFileName << "]" << endl;
		WriteSVArray(CalFactors, _RF23_Modtest_CalFactor_Names, FullCalFileName);
        cout << endl;
		cout << "Cal RF32 ModTest Source Factors Written, plot: " << endl;
		cout << "/ltx/python/plot_tabular_data.py " << FullCalFileName << endl;
       cout << endl;
		_RF32_ModTest_Source_CalFactors = CalFactors;
		return;
	}
	return;
}
#endif

void Globals::ReadSourceCalFactors(StringS CalFileName)
{
	cout << "Reading RF32 ModTest Source Cal Factors from [" << CalFileName << "]" << endl;
//	_RF32_ModTest_Source_CalFactors = S2D_Transpose(ReadSVArray(CalFileName));
	/*
		TODO: Read in headers and compare to existing headers to see if file is valid for 
				current configuration
    */
	cout << "Cal Factors Read from [" << CalFileName << "]" << endl;
	return;
}

FloatS Globals::Get_Modtest_SourceCalFactor(FloatS Freq, StringS TestModulePort)
{
	//RF_PORT RFTesterPort = GetTesterPort(TestModulePort);

	BoolS CalFreqFound;
	BoolS CalColumnFound;

	CalFreqFound = false;
	CalColumnFound = false;

	FloatS SourceCalFactor = -300;

	UnsignedS Module_Mapping_Col_Index = 999;
	if(_ModuleUnderTest == RF_MODTEST_NO_MODULE) Module_Mapping_Col_Index = _RF32_Mapping_Col_Index_FixturePortNum;

	// Search through Mapping Array Rows to Find Cal Factor Column#
	UnsignedS CalFactorCol = -1;
    for (UnsignedS MappingArrayRow = 0; MappingArrayRow < 8; ++MappingArrayRow)
	{
		if(_RF32ModTest_PortMapping[MappingArrayRow][Module_Mapping_Col_Index] == TestModulePort)
		{
			CalColumnFound = true;
			CalFactorCol = MappingArrayRow;
		}
	}


//	FloatS1D CalFactorFreqs = _RF32_ModTest_Source_CalFactors[0];
	FloatS1D CalFactorFreqs = _RF32_ModTest_Source_CalFactors;
    for (UnsignedS FreqIndex = 0; FreqIndex <  CalFactorFreqs.GetSize() ; ++FreqIndex)
    {
        if( (CalFactorFreqs[FreqIndex] > (Freq*0.9999)) && (CalFactorFreqs[FreqIndex] < (Freq*1.0001)) )
        {
                CalFreqFound = true;
//                SourceCalFactor = _RF32_ModTest_Source_CalFactors[CalFactorCol+1][FreqIndex];
        }
    }
    if(!CalFreqFound || !CalFreqFound )
    
	{
		cout << "******WARNING RF32 MODTEST FIXTURE CAL FACTOR NOT FOUND*******" << endl;
		cout << "  CalFreqFound = [" << CalFreqFound   << "]" << "      Freq = " << Freq << endl;
		cout << "CalColumnFound = [" << CalColumnFound << "]" << "      TestModulePort = " << TestModulePort << endl;
		cout << endl;
		cout << "******Setting Cal Factor to 0.0dB********" << endl;
		cout << endl;
		cout << endl;
		SourceCalFactor = 0.0;
	}
   
	if(_RF32_ModTest_GlobalsDebug)
	{
		cout << "RF32 ModTest Source Calfactor = " << SourceCalFactor << 
			"     Module Port = [" << TestModulePort << 
			"],    Freq = " << Freq/1e6 << "MHz" << endl; 
	}
	TIME.Wait(0.0);
	return SourceCalFactor;
}

vector<RF_PORT> Globals::GetPorts(StringS Ports)
{
    size_t position;
    string tempPorts, port;
    vector<RF_PORT> outputPorts;

    if (_Ports.empty())
        BuildPorts();
    
    tempPorts = static_cast<string>(Ports);
    transform(tempPorts.begin(), tempPorts.end(), tempPorts.begin(), ::toupper);
    while (position != string::npos && tempPorts.length() > 0)
    {
        position = tempPorts.find(',');
        if (position != string::npos)
        {
            port = tempPorts.substr(0, position);
            if (_Ports.count(static_cast<StringS>(port.c_str())) == 0)
            {    
                cout << "\nGetPorts: Invalid J-Input: " << port << endl;
                outputPorts.clear();
                return outputPorts;
            }
            tempPorts = tempPorts.substr(position + 1);
        }
        else if (tempPorts.length() > 0)
        {
            port = tempPorts;
            if (_Ports.count(static_cast<StringS>(port.c_str())) == 0)
            {    
                cout << "\nGetPorts: Invalid J-Input: " << port << endl;
                outputPorts.clear();
                return outputPorts;
            }
            tempPorts = "";
        }
        outputPorts.push_back(_Ports[static_cast<StringS>(port.c_str())]);
    }
    
    return outputPorts;
}

PinML Globals::GetTesterPortPins(StringS Ports)
{
    size_t position;
    string tempPorts, port;
    vector<RF_PORT> outputPorts;
    PinML OutputPins;
    OutputPins.Clear();

    if (_Ports.empty())
        BuildPorts();
            
    tempPorts = static_cast<string>(Ports);
    transform(tempPorts.begin(), tempPorts.end(), tempPorts.begin(), ::toupper);
    while (position != string::npos && tempPorts.length() > 0)
    {
        position = tempPorts.find(',');
        if (position != string::npos)
        {
            port = tempPorts.substr(0, position);
            if (_Ports.count(static_cast<StringS>(port.c_str())) == 0)
            {    
                cout << "\nGetPorts: Invalid J-Input: " << port << endl;
                outputPorts.clear();
                OutputPins.Clear();
                return OutputPins;
            }
            tempPorts = tempPorts.substr(position + 1);
        }
        else if (tempPorts.length() > 0)
        {
            port = tempPorts;
            if (_Ports.count(static_cast<StringS>(port.c_str())) == 0)
            {    
                cout << "\nGetPorts: Invalid J-Input: " << port << endl;
                outputPorts.clear();
                OutputPins.Clear();
                return OutputPins;
            }
            tempPorts = "";
        }
        //outputPorts.push_back(_Ports[static_cast<StringS>(port.c_str())]);
        //StringS PortNumString = _Ports[static_cast<StringS>(port.c_str())]
        PinM  OutputPin = GetTesterPortPin(port.c_str());
        OutputPins += OutputPin;
        TIME.Wait(0.0);
    }

    TIME.Wait(0.0);
    //OutputPins.Print();
    //cout << OutputPins[0] << endl;
   // cout << OutputPins[1] << endl;
    //cout << OutputPins[2] << endl;
    return OutputPins;
}

void Globals::SetSavePath(StringS Path)
{    
    /* Sets The Output Data Path */
    struct stat st;
	//cout << "user input path [" <<Path << "]" << endl; 
    if (stat(Path, &st) == 0)
    {
        if (Path[Path.Length() - 1] != '/')
            Path += "/";
		cout << "Path [" <<Path << "]" << endl; 
        if (_RF23_Modtest_Data_Path != Path)
        {
            _RF23_Modtest_Data_Path = Path;
            cout << "New Path: " << _RF23_Modtest_Data_Path << endl;
        }
    }
    else
    	   cout << "Invalid Path: " << Path << endl;
           
    //cout << "New Path: " << _RF23_Modtest_Data_Path << endl;
    TIME.Wait(0.0);
	return;
}

void Globals::SetModuleType(RFModTestModuleTypeS RF_ModTest_ModuleType)
{    
	//RF_ModTest_ModuleType.Print();
	if(_RF32_ModTest_GlobalsDebug)
	{
		cout << "Setting Module Type to [" << RF_ModTest_ModuleType << "]" << endl;
	}
	_ModuleUnderTest = RF_ModTest_ModuleType;
	if(_RF32_ModTest_GlobalsDebug)
	{
		cout << "Finished Setting Module Type to [" << GetModuleType() << "]" << endl;
	}
	TIME.Wait(0.0);
	return;
}

#if 1
FloatS2D Globals::ReadSrcFile(StringS File, StringS NewUnits)
{
    /* Parses In Test Data Including Limits */
    StringS freq_units; 
    string line, string_data;    
    string::size_type delimiter;
    double data, freq_multiplier;
    int count, row, column, columns;
    
    

    FloatS1D line_data(0);
    FloatS2D output_data(0, 0);

    ifstream myFile;

    myFile.open(File);
    if (!myFile.is_open())
    {
        cout << "Cannot Open File: " << File << endl;
        return output_data;
    }
    row = 0;
    columns = 0;
    while (!myFile.eof())
    {
        column = 0;
        getline(myFile, line);
        if (line == "")
            break;
        while (line.length() > 0)
        {
            delimiter = line.find(' ');
            if (delimiter == string::npos)
                delimiter = line.find('\t');

            if (delimiter != string::npos)
            {
                count = delimiter;
                while (line[count] == ' ' || line[count] == '\t')
                    ++count;
                if (count != delimiter)
                    delimiter = count;
                string_data = line.substr(0, delimiter - 1);
                line = line.substr(delimiter);
            }
            else
            {
                string_data = line;
                line = "";
            }
            if (row == 0)
            {
                freq_units = FindFreqUnits(static_cast<StringS>(string_data.c_str()));
                freq_multiplier = FreqMultiplier(freq_units) / FreqMultiplier(NewUnits);
                break;
            }
            istringstream linestream(string_data);
            if (!(linestream >> data))
            {
                cout << "Invalid Data" << endl;
                output_data.Clear();
                return output_data;
            }
            if (column >= columns)
                line_data.Resize(column + 1);
            if (column == 0)
                data = data * freq_multiplier;
            line_data[column++] = data;
        }
        if (row == 0)
        {
            ++row;
            continue;
        }
        if (columns == 0)
            columns = line_data.GetSize();
        else if (column != columns)
        {
            cout << "Column Length Mismatch" <<endl;
            output_data.Clear();
            return output_data;
        }
        output_data.Resize(row, columns);
        output_data[row - 1] = line_data;
        ++row;
    }
    return output_data;
}
#endif

StringS1D Globals::SearchSrcFiles(StringS1D Headers, StringS Directory)
{
    /* Looks For Files That Contain Any Of The Headers In The Specified Directory */
    int i;
    DIR *dir;
    string fname, header;
    struct dirent *ent;
    dir = opendir(Directory); // launch tester from Directory containing una file and source code
    StringS1D outputFiles(Headers.GetSize(), "");

    struct stat file_1, file_2;
    
    if (dir == NULL)
    {
        cout << "Invalid Directory" << endl;
        cout << "launch tester from Directory containing una file and source code" << endl;
        outputFiles.Clear();
    }
    while (true)
    {
        ent = readdir(dir);
        if (ent == NULL || errno != 0)
            break;
        for (i = 0; i < Headers.GetSize(); ++i)
        {
            fname = static_cast<string>(ent->d_name);
            header = static_cast<string>(Headers[i]);

            if (fname.find(".xls") != string::npos)
                break;

            transform(fname.begin(), fname.end(), fname.begin(), ::tolower);
            transform(header.begin(), header.end(), header.begin(), ::tolower);
            //if (outputFiles[i] != "")
                //continue;
            if (fname.find(header) != string::npos)
            {
                if (outputFiles[i] == "")
                    outputFiles[i] = Directory + ent->d_name;
                else
                {
                    if (!stat(outputFiles[i], &file_1) && !stat(Directory + ent->d_name, &file_2))
                    {
                        if (difftime(file_1.st_mtime, file_2.st_mtime) < 0)
                            /* File_2 Was Modified More Recently */
                            outputFiles[i] = Directory + ent->d_name;
                    }
                    else
                    {
                        cout << "File Doesn't Exist" << endl;
                        outputFiles.Clear();
                        return outputFiles;
                    }
                }
                break;
            }
        } 
    }
/*	if (errno != 0)
	{
		char szError[1024];
		strerror_r(errno, szError, 1024);
		fprintf(stderr, "Globals::SearchSrcFiles() : readdir_r error: errno #%d, %s\n", errno, szError);
    }
*/
    for (i = 0; i < Headers.GetSize(); ++i)
        if (outputFiles[i] == "")
          {
              cout << "Error: Not All Files Where Found" << endl;
              cout << "File Not Found: " << Headers[i] << endl;
              outputFiles.Clear();
              break;
          }
    closedir(dir);
    return outputFiles;
}

StringS Globals::SearchSrcFile(StringS FileName, StringS Directory)
{
    StringS1D tempfname(1), tempoutput(1);
    tempfname[0] = FileName;

    tempoutput = Globals::SearchSrcFiles(tempfname, Directory);

    return tempoutput[0];
}

//===========================================================================
StringS DateTimeStamp()
{
  StringS TimeStamp = "";
  UnsignedS Month; 
  UnsignedS Day; 
  UnsignedS Year;
  UnsignedS Hour;
  UnsignedS Minute; 
  UnsignedS Second; 
  TIME.GetDate (Month, Day, Year );
  TIME.GetTime (Hour, Minute, Second );
  TimeStamp = Year.GetText() + "-"+ Month.GetText() + "-" + Day.GetText()+ "_" + Hour.GetText() + "-"+ Minute.GetText() + "-"+ Second.GetText(); 
  return TimeStamp;
 }
 //===============================================================================
IntS PromptUserForOk(std::string message)
{

    int returnval = 0;

    StringS stringval;
    IO.Print(IO.Stdout, "\n");
    IO.Print(IO.Stdout, "***********************************\n");
    IO.Print(IO.Stdout, StringS(message.c_str()));
    IO.Print(IO.Stdout, "***********************************\n");
    while(!(stringval=="ok" || stringval == "OK" || stringval == "q" || stringval == "Q"))
    {
        IO.Print(IO.Stdout, "Type \"OK\"  and hit ENTER to continue or \"Q\" to Quit\n");
        IO.Print(IO.Stdout, "");
        returnval = IO.Scan(IO.Stdin, "%s", stringval);
        if(stringval == "q" || stringval == "Q"){
        returnval = 0;}
     
        
    }
     
    return(returnval);
    
    
    
}
 
BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit)
{
	StringS 	MyReturnString;
	BoolS 		ContinueStatus = true;

	if(PreviousQuit)    /// NO NEED to Ask again if already quit
	{
		ContinueStatus = false;
		return ContinueStatus;
	}

	if (NoNeedToPromptUser)
	{
		ContinueStatus = true;
		return ContinueStatus;
	}

	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	DLOG.Text("\n");
	DLOG.Text(OperatorString);

	IO.Flush(IO.Stdout);
	
	IO.Scan(IO.Stdin, "%s",MyReturnString);
	
	if(MyReturnString == "q" || MyReturnString == "Q")
	{
		IO.Print(IO.Stdout, "Program Quit by Operator");
		ContinueStatus = false;
		PreviousQuit = true;
	}

	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);
	
	return ContinueStatus;
}


UnsignedS GetUserInputPowerdown(StringS OperatorString)
// Returns 0 when Continue with Power On
// Returns 1 when Power Off & Quit
// Returns 2 when Quit & Leave Power On
{
	StringS 	MyReturnString;
	UnsignedS	ContinueStatus = 0;
        
	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	cout << endl << OperatorString << endl;
	
	IO.Scan(IO.Stdin, "%s",MyReturnString);
	
	if(MyReturnString == "q" || MyReturnString == "Q")
	{
		cout<<"Program Quit by Operator";
		ContinueStatus = 1;
	}
	
	if(MyReturnString == "c" || MyReturnString == "C")
	{
		ContinueStatus = 2;
	}
   	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	return ContinueStatus;
}


//TMResultS ContinueTests_or_PowerDown()
TMResultS ContinueTests()
{
	TMResultS Test_Result = TM_FAIL;

	StringS CommandString = "Hit Enter to Continue with ModTest Program \n or,\nHit 'Q' To Exit";
	TMResultS           tst_rslt        = TM_FAIL;

	UnsignedS PowerDownUserInput = GetUserInputPowerdown(CommandString);
	if (!PowerDownUserInput)
	{
		tst_rslt = TM_PASS;
		cout << endl;
		cout << "Continuing with DUT Power ON", cout << endl;
		cout << endl;
	}
	if(PowerDownUserInput == 1)
	{
		tst_rslt = TM_FAIL;
		
	}
	if(PowerDownUserInput == 2)
	{
		tst_rslt = TM_FAIL;
//		cout << endl;
//		cout << "Return Fail & Leaving Power On", cout << endl;
//		cout << endl;
	}
                        
	TIME.Wait(100msec);  
	return tst_rslt;              
}


static BoolS  PowerOn = false;

static BoolS  QP_Receive_Tests_Debug = false;

TMResultS powerUpDUT(BoolS ForcePowerUp, BoolS PauseForCPLD, IntS Brick)
{
    TMResultS       TestResult        = TM_PASS;
    
        //PinM spins;
        //spins = "Slot228_RF_1";
        //RF.SendGeneratorCommand(spins,":SOUR:ROSC:EXT:FREQ 2");
        //RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
        //RFGeneratorS DRFGeneratorID = RF_GENERATOR_1; 
        //StringS command = ":SOUR:ROSC:EXT:FREQ 1e9";
        //RFDIAG.SendGeneratorCommand(RF_GENERATOR_1, command);
        
        RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
       // RFDIAG.ProbeTestModule();
        

        
        if(!PowerOn  || ForcePowerUp)
        {
                RFDIAG.SetIFMatrix	(Brick,1,1,0,1);     //Power for +11.5V, +5V, & -7.5V
                RFDIAG.SetIFMatrix	(Brick,2,2,0,1);    // 
                RFDIAG.SetIFMatrix	(Brick,3,3,0,1);   //
                TIME.Wait(1sec);
                //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                if(PauseForCPLD)
                {
                        cout << "Power Turned on to Allow Programming of CPLD and ewrite" << endl;
                        StringS OperatorString = "Please Program The Module CPLD\n -- When Programming is Complete, Hit Enter to Continue";
                        BoolS PrevQuit = false;
                        if(ContinueMessagePrompt(OperatorString, false, PrevQuit))
                        {
                                cout << "Powering Down to Hardware Reset CPLD" << endl;
                                RFDIAG.DisconnectIFMatrixOutput (Brick, 1);   //Power Down MSB Fixture
                                RFDIAG.DisconnectIFMatrixOutput (Brick, 2);
                                RFDIAG.DisconnectIFMatrixOutput (Brick, 3);  
                              
                                TIME.Wait(1sec);
                                cout << "Powering Up to Hardware Reset CPLD" << endl;
                                RFDIAG.SetIFMatrix	(Brick,1,1,0,1);     //Power for +11.5V, +5V, & -7.5V
                                RFDIAG.SetIFMatrix	(Brick,2,2,0,1);    // 
                                RFDIAG.SetIFMatrix	(Brick,3,3,0,1);   //
                                TIME.Wait(1sec);
                        }
                }
               // RFDIAG.SetDebug((RF_DEBUG)(RF_DEBUG_REGISTERS|RF_DEBUG_TRACE|RF_DEBUG_INFO));
                UnsignedS BrickNum = RFDIAG.ProbeTestModule ();  // Is module present?
                RFDIAG.SetDebug(RF_DEBUG_OFF);
                
                if (BrickNum != 0)
                        {
                        
                        cout << "DUT Power turned ON ", cout << endl;
                        PowerOn = true;
                        
                       if (PauseForCPLD) {
                        // cout << "Enabling DUT Power --  Wait 30 seconds for Warmup", cout << endl;

                        TIME.Wait(1.0sec); }
		 				     else {
                        cout << "Enabling DUT Power --  Waiting 30 seconds for Warmup", cout << endl;
                        TIME.Wait(30.0sec);}
                        }
                
                else {
                        RFDIAG.DisconnectIFMatrixOutput (Brick, 1);   //Power Down MSB Fixture
                        RFDIAG.DisconnectIFMatrixOutput (Brick, 2);
                        RFDIAG.DisconnectIFMatrixOutput (Brick, 3); 
                        cout << "RF Module Not Found", cout << endl;
                        cout << "DUT Power turned OFF ( from powerUp function)", cout << endl;
                        TestResult        = TM_FAIL;
                        }
         }
         else
         {
                       cout << "DUT Power Already ON", cout << endl;
         }
 return TestResult;              
}


TMResultS ContinueTests_or_PowerDown(IntS Brick)
{
	TMResultS Test_Result = TM_FAIL;
    
   RFDIAG.SetRFSystem(RF_SYSTEM_RAVEN);
	StringS CommandString = "Hit Enter to Continue with ModTest Program \nHit 'C' to Leave Power ON and Exit Program or,\nHit 'Q' To Turn off Power and Exit";
	TMResultS           tst_rslt        = TM_FAIL;

	UnsignedS PowerDownUserInput = GetUserInputPowerdown(CommandString);
	if (!PowerDownUserInput)
	{
		tst_rslt = TM_PASS;
		cout << endl;
		cout << "Continuing with DUT Power ON", cout << endl;
		cout << endl;
	}
	if(PowerDownUserInput == 1)
	{
		tst_rslt = TM_FAIL;
		RFDIAG.DisconnectIFMatrixOutput (Brick, 1);   //Power Down MSB Fixture
		RFDIAG.DisconnectIFMatrixOutput (Brick, 2);
		RFDIAG.DisconnectIFMatrixOutput (Brick, 3);  
		PowerOn = false;
		cout << endl;
		cout << "DUT Power turned OFF", cout << endl;
		cout << endl;
	}
	if(PowerDownUserInput == 2)
	{
		tst_rslt = TM_FAIL;
		cout << endl;
		cout << "Return Fail & Leaving Power On", cout << endl;
		cout << endl;
	}
                        
	TIME.Wait(100msec);  
	return tst_rslt;              
}


