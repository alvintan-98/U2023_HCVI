#ifndef __CGEM_CNX_H_INCLUDED__

// Header code here
//
// Do not use LPCTSTR typedefs here, this typedef changes between
// unicode (unsigned short) and MCBS (const std::string &).
// As the primary programs that will be using this interface
// are gui applications, they may or may not use unicode, therefore
// declare everything to the correct class (const std::string &) etc.
//
//
// C++ is required for this header, we may use fucntion overloading.

// Define exports and imports for functions

#if defined(CGEM_CNX_DLL_EXPORT)
#define _CGEM_CNX_API_ __declspec(dllexport)
#else 
#define _CGEM_CNX_API_ __declspec(dllimport)
#endif


#pragma warning (disable: 4786) // For Map/string warnings

#include <vector>
#include <utility>
#include <map>
#include <string>

//
// This typdef will be used for the onReset and init functions
// The parameters are 
// int: equip Identifier
// std::string &: Equip name.
// void *: Void pointer to any structure the function calling cgem_init would like
//         to pass onto the CGEM_ATTACH_FUNC callback
// Return: BOOL status
//
typedef bool (*CGEM_ATTACH_FUNC) (const std::string &, bool, unsigned int, const std::string &, void *);
typedef bool (*CGEM_DISPATCH_FUNC) (unsigned int, WPARAM, LPARAM, void *);



typedef std::vector<std::string>	StrVector;
typedef std::map<std::string, std::string, std::less<std::string> >	Str2Str;
typedef std::pair<std::string, std::string>	StrPair;
typedef std::pair<unsigned int, unsigned int >	uIntPair;
typedef std::vector<uIntPair>	uIntPairVector;
typedef std::vector<StrPair>	StrPairVector;

//


enum _CGEM_CNX_MESSAGE_STATES_ {
	CGEM_UPDATE_PROC_STATE = 0,
	CGEM_UPDATE_CTRL_STATE,
	CGEM_UPDATE_LINK_STATE,
	CGEM_UPDATE_CUR_PP_DATA,
	CGEM_UPDATE_PP_LIST,
	CGEM_PRODUCT_DOWNLOAD_STATUS,
	CGEM_EQUIPMENT_CONSTANT_UPDATE,
	CGEM_UPDATE_LOT_INFORMATION,
	CGEM_REPORT_UPDATE,
	_CGEM_LAST_MESSAGE_MARKER_
};

class _CGEM_CNX_API_ cnx_wParam {
private:
	const std::string&   m_equipID;
	const std::string&   m_eventID;
	const StrPairVector& m_ReportData;
    int                  m_gemVal;
	bool                 m_boolean;

public:

	cnx_wParam(const std::string & ID, const std::string & eID, const bool b, const StrPairVector & rData) : m_equipID(ID) , m_eventID(eID), m_ReportData(rData) { m_boolean = b; m_gemVal = 0; }

	const int gemVal(int val) { m_gemVal = val; return m_gemVal; }

	const int            gemVal(void)     const { return m_gemVal;     }
	const std::string&   equipID(void)    const { return m_equipID;    }
	const std::string&   eventID(void)    const { return m_eventID;    }
	const bool           b(void)          const { return m_boolean;    }
	const StrPairVector& reportData(void) const { return m_ReportData; }
};



_CGEM_CNX_API_ bool cgem_cnx_init(const std::string & attachTo, CGEM_ATTACH_FUNC p_attach_func, void *pParam = NULL, const std::string & iniFile = "", const std::string & xmlFile = "");

_CGEM_CNX_API_ void cgem_shutdown(void); 

_CGEM_CNX_API_ bool cgem_connect(const std::string& eqID); 
_CGEM_CNX_API_ bool cgem_disconnect(const std::string& eqID); 

_CGEM_CNX_API_ bool cgem_declare_message_map(uIntPairVector &messageMap, const std::string & equipID = "");

_CGEM_CNX_API_ bool cgem_declare_dispatch_func(CGEM_DISPATCH_FUNC _f_, void *vP = NULL, const std::string & equipID = "");

_CGEM_CNX_API_ bool cgem_release_cxn_wParam(cnx_wParam **wP); // Must be called if postMessage method is used, if function method is called,then does not need to be called.


_CGEM_CNX_API_ bool cgem_remote_control(const std::string & eqID, bool ctrl);
_CGEM_CNX_API_ bool cgem_start_equip(const std::string & eqID);
_CGEM_CNX_API_ bool cgem_pause_equip(const std::string & eqID);
_CGEM_CNX_API_ bool cgem_resume_equip(const std::string & eqID);

_CGEM_CNX_API_ bool cgem_request_process_state(const std::string & eqID);

// These commands will affect the loaded/controllable gem interface/program
_CGEM_CNX_API_ bool cgem_stop_equip(const std::string & eqID);
_CGEM_CNX_API_ bool cgem_startExec_equip(const std::string & eqID);
_CGEM_CNX_API_ bool cgem_stopExec_equip(const std::string & eqID);
_CGEM_CNX_API_ bool cgem_selectHandler(const std::string & eqID, const std::string& handlerName, unsigned long numSites, bool equipSetsLot, const std::vector<unsigned long>& activeSites);

_CGEM_CNX_API_ bool cgem_add_product(const std::string & eqID, const std::string &product, const std::string &loadOptions);
_CGEM_CNX_API_ bool cgem_load_product(const std::string & eqID, const std::string &product);

_CGEM_CNX_API_ bool cgem_set_equipment_constant(const std::string & eqID, const std::string &equipField, const std::string &equipValue);

_CGEM_CNX_API_ bool cgem_request_equipment_constants(const std::string & eqID, StrVector & equipConsts);
_CGEM_CNX_API_ bool cgem_request_product_list(const std::string & eqID, StrVector& productList);

_CGEM_CNX_API_ const std::string &cgem_get_eConst(const std::string & eqID, const std::string &eqConst);

_CGEM_CNX_API_ bool cgem_isLocalTester(const std::string & eqID);

_CGEM_CNX_API_ bool cgem_check_lot_status(const std::string & eqID);
_CGEM_CNX_API_ bool cgem_set_lot_info(const std::string & eqID, bool isWafer, const std::string & lotID, const std::string & waferID, unsigned int waferNum);

#define __CGEM_CNX_H_INCLUDED__
#endif // __CGEM_CNX_H_INCLUDED__
