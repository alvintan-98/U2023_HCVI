#include "cmos_curi_platform.h"
#include "cmos_curi_types.h"

#include "cmos_curi_communications.h"
#include "cmos_curi_equipment.h"
#include "cmos_curi_settings_libraries.h"


#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define

#define _TEST_FILE_EXIST_(f, b) { DWORD dwAttrib = GetFileAttributes(f); b = (((dwAttrib != FILE_ATTRIBUTE_DIRECTORY) && (dwAttrib != 0xffffffff)) ? true : false); }

#define _LOAD_DYNAMIC_LIBRARY_		LoadLibrary
#define _GET_DYNAMIC_LIB_FUNCTION_	GetProcAddress
#define _UNLOAD_DYNAMIC_LIBRARY_	FreeLibrary

#else

#include <dlfcn.h>
#include <sys/stat.h>
#define _TEST_FILE_EXIST_(f, b) { struct stat lbuf;  b = (stat(f, &lbuf) ? false : true); } 

#define _LOAD_DYNAMIC_LIBRARY_(n)	dlopen(n, RTLD_LOCAL | RTLD_LAZY)
// #define _LOAD_DYNAMIC_LIBRARY_(n)	dlopen(n, RTLD_LOCAL | RTLD_NOW | RTLD_DEEPBIND)
#define _GET_DYNAMIC_LIB_FUNCTION_	dlsym
#define _UNLOAD_DYNAMIC_LIBRARY_	dlclose


#endif

#include <iostream>

using namespace curi::settings;


bool libraries::checker::testFileExist(const std::string& fileName)
{
	bool exists = false;
	_TEST_FILE_EXIST_(fileName.c_str(), exists);
	return exists;
}

bool libraries::checker::validateFile(const std::string& testFile, const std::string& defaultPath, const std::string& fileExt, std::string& validatedFile)
{

	// First just check the name incase it is already a fully qualified file name.
	if (testFileExist(testFile)) {
		validatedFile = testFile;
		return true;
	}

	// Now try <defaultPath><testFile>
	validatedFile = defaultPath;
	validatedFile += std::string("/");
	validatedFile += testFile;
	if (testFileExist(validatedFile)) {
		return true;
	}
	

	// Now try <defaultPath><testFile><fileExt>
	validatedFile += fileExt;
	if (testFileExist(validatedFile)) {
		return true;
	}

	// Now try <testFile><fileExt>
	validatedFile = testFile;
	validatedFile += fileExt;
	if (testFileExist(validatedFile)) {
		return true;
	}

	// Nothing found, return false

	return false;
}


////////////////////////////////////////////////////////////////////////////////////////

libraries::commonLibrary::commonLibrary()
{
	m_LibPtr = NULL;
}

libraries::commonLibrary::~commonLibrary()
{
	if (m_LibPtr) {
		_UNLOAD_DYNAMIC_LIBRARY_(m_LibPtr);
		m_LibPtr = NULL;
	}
}

bool libraries::commonLibrary::attach(const std::string& libraryName)
{
// std::cerr << "Common attach1: \"" << libraryName << "\" - " << m_LibPtr << std::endl;
	if (m_LibPtr == NULL) m_LibPtr = _LOAD_DYNAMIC_LIBRARY_(libraryName.c_str());
// std::cerr << "Common attach2: \"" << libraryName << "\" - " << ((m_LibPtr == NULL) ? dlerror() : m_LibPtr) << std::endl;


	if(m_LibPtr) return true;

	return false;
}

bool libraries::commonLibrary::detach(void)
{
	if (!m_LibPtr) return true;

	_UNLOAD_DYNAMIC_LIBRARY_(m_LibPtr);

    m_LibPtr = NULL;

	return true;
}
//--------------------------------------------------

libraries::equipmentLibrary::equipmentLibrary()
{
	m_equipmentPtr = NULL;
	m_clearEquipmentPtr = NULL;
}

libraries::equipmentLibrary::~equipmentLibrary()
{
	m_clearEquipmentPtr = NULL;
	m_equipmentPtr = NULL;
}


curi::plugins::equipment* libraries::equipmentLibrary::attach(const std::string& libraryName, curi::plugins::equipment_controller& ctrl)
{
	bool ok = true;
	if (!getLibrary()) ok = commonLibrary::attach(libraryName);

// std::cerr << "attach: \"" << libraryName << "\" - " << (ok ? "OK" : "FAILED") << std::endl;

	if (!ok) return NULL;

	if (m_equipmentPtr == NULL) {
		try {
			m_equipmentPtr = (REGISTER_EQUIPMENT_FUNC) _GET_DYNAMIC_LIB_FUNCTION_(getLibrary(), "curi_register_equipment");
		} catch (...) { // This is fatal.
// std::cerr << "attach: exception find curi_register_equipment" << std::endl;
			m_equipmentPtr = NULL;
			commonLibrary::detach();
			return NULL;
		}
	}

	if (!m_equipmentPtr) {
		commonLibrary::detach();
		return NULL;
	}

	try {
		if (!m_clearEquipmentPtr) m_clearEquipmentPtr = (CLEAR_EQUIPMENT_FUNC) _GET_DYNAMIC_LIB_FUNCTION_(getLibrary(), "curi_clear_equipment");
	} catch (...) { m_clearEquipmentPtr = NULL; } // This is not fatal.

	curi::plugins::equipment* ePtr = NULL;

	try {
		ePtr = m_equipmentPtr(ctrl);
	} catch (...) { 
// std::cerr << "attach: exception call curi_register_equipment" << std::endl;
		ePtr = NULL;
		m_equipmentPtr = NULL;
		m_clearEquipmentPtr = NULL;
		commonLibrary::detach();
	}

	return ePtr;
}

bool libraries::equipmentLibrary::detach(curi::plugins::equipment* whichEquipment)
{
	bool ok = true;
	try {
		if (m_clearEquipmentPtr && whichEquipment) ok = m_clearEquipmentPtr(whichEquipment);
	} catch (...) { ok = false; }

	m_clearEquipmentPtr = NULL;
	m_equipmentPtr = NULL;

	if (!commonLibrary::detach()) { // Then the library no longer is loaded
		ok = false;
	}

	return ok;
}

//--------------------------------------------------

libraries::communicationLibrary::communicationLibrary()
{
	m_commsPtr = NULL;
	m_clearCommsPtr = NULL;
}

libraries::communicationLibrary::~communicationLibrary()
{
	m_clearCommsPtr = NULL;
	m_commsPtr = NULL;
}

curi::plugins::comms* libraries::communicationLibrary::attach(const std::string& libraryName, curi::plugins::comms_controller& ctrl)
{
	bool ok = true;

	if (!getLibrary()) ok = commonLibrary::attach(libraryName);
// std::cerr << "attach: \"" << libraryName << "\" - " << (ok ? "OK" : "FAILED") << std::endl;

	if (!ok) return NULL;

	if (m_commsPtr == NULL) {
		try {
			m_commsPtr = (REGISTER_COMMUNICATIONS_FUNC) _GET_DYNAMIC_LIB_FUNCTION_(getLibrary(), "curi_register_communications");
		} catch (...) { // This is fatal.
// std::cerr << "attach: exception find curi_register_communications" << std::endl;
			m_commsPtr = NULL;
			commonLibrary::detach();
			return NULL;
		}
	}

	if (!m_commsPtr) {
		commonLibrary::detach();
		return NULL;
	}

	try {
		if (!m_clearCommsPtr) m_clearCommsPtr = (CLEAR_COMMUNICATIONS_FUNC) _GET_DYNAMIC_LIB_FUNCTION_(getLibrary(), "curi_clear_communications");
	} catch (...) { m_clearCommsPtr = NULL; } // This is not fatal.

	curi::plugins::comms* cPtr = NULL;

	try {
		cPtr = m_commsPtr(ctrl);
	} catch (...) { 
// std::cerr << "attach: exception call curi_register_communications" << std::endl;
		cPtr = NULL;
		m_commsPtr = NULL;
		m_clearCommsPtr = NULL;
		commonLibrary::detach();
	}

	return cPtr;
}

bool libraries::communicationLibrary::detach(curi::plugins::comms* whichInterface)
{
	bool ok = true;
	try {
		if (m_clearCommsPtr && whichInterface) ok = m_clearCommsPtr(whichInterface);
		whichInterface = NULL; // Was deleted by clear.
	} catch (...) { ok = false; }

	m_clearCommsPtr = NULL;
	m_commsPtr = NULL;

	if (!commonLibrary::detach()) { // Then the library no longer is loaded
		ok = false;
	}

	return ok;

}

