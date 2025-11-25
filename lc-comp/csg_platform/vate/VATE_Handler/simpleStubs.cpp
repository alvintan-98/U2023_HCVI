/*---------------------------------------------------------------------------------------------------
HISTORY

10/01/10  rmkrtchy  ERT 131442: Suppress OnNewLot Dialog Box works incorrect.
08/30/11  rmkrtchy  ERT 137319: Number of wafers per Lot should be the same in VATE and CURI.
09/28/11  rmkrtchy  ERT 137897: Manual handlers allows using max 4 sites
01/20/12  rmkrtchy  ERT 140500: VATE should work correct with different CURI versions.(synchronized with Andrew)
----------------------------------------------------------------------------------------------------*/

#define CURI_PLATFORM_USE_WINDOWS_H
#include <cmos_curi_platform.h>

#include "asl_headers.h"

// Get the virutal interface
#include "vate_user_production_interface.h"

#include "aslCallbacks.h"
#include "asl2Curi.h"

#ifdef DEBUG
// #define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifndef HANDLER_REV_UPDATE
#ifdef HANDLER_H_FREmn11812
#define HANDLER_REV_UPDATE 99
#else 
#define HANDLER_REV_UPDATE 50
#endif
#endif


unsigned long getSiteBufferSize(void);
bool siteCountRealloc(unsigned long currentSiteCount);

unsigned long g_siteBufferSize = 32;

unsigned long getSiteBufferSize(void)
{
	sendToDebugStream("unsigned long getSiteBufferSize(void)", FUNCTION_TRACE);
	return g_siteBufferSize; 
}

bool siteCountRealloc(unsigned long currentSiteCount) {
	sendToDebugStream("bool siteCountRealloc(unsigned long currentSiteCount)", FUNCTION_TRACE);
	if (currentSiteCount > g_siteBufferSize) {
		g_siteBufferSize = currentSiteCount;
		return true;
	}
	return false;
}

// --------------------------------------------------------
//
// CHandler

CHandler::CHandler(void) {
	sendToDebugStream("CHandler::CHandler(void)", FUNCTION_TRACE);

	int i = 0;
	i++;
}


// --------------------------------------------------------
//
// Handler_virtual

Handler_virtual::Handler_virtual(void *asl_ui)
{
	sendToDebugStream("Handler_virtual::Handler_virtual(void *asl_ui)", FUNCTION_TRACE);
	active_sites    = NULL;
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
	active_sites_ui = NULL;
#endif

	info = &hdlr_info;

	retest_active   = NULL;

	x_coord			= NULL;
	y_coord			= NULL;

	initial_setup(NULL);
}

Handler_virtual::~Handler_virtual()
{
	sendToDebugStream("Handler_virtual::~Handler_virtual()", FUNCTION_TRACE);

	if (active_sites)    delete active_sites;    active_sites    = NULL;
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
	if (active_sites_ui) delete active_sites_ui; active_sites_ui = NULL;
#endif
	if (retest_active)   delete retest_active;   retest_active   = NULL;
	if (x_coord)         delete x_coord;         x_coord         = NULL;
	if (y_coord)         delete y_coord;         y_coord         = NULL;
}

#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
Operator_override Handler_virtual::check_operator_override(void)
{
	sendToDebugStream("Operator_override Handler_virtual::check_operator_override(void)", FUNCTION_TRACE);

	return m_op_override;
}
#endif

short Handler_virtual::check_force_sot(BOOL& force_sot)
{
	sendToDebugStream("short Handler_virtual::check_force_sot(BOOL& force_sot)", FUNCTION_TRACE);
	return TRUE;
}

short Handler_virtual::check_for_next_die(void)
{
	sendToDebugStream("short Handler_virtual::check_for_next_die(void)", FUNCTION_TRACE);
	return step_to_next_die;
}

short Handler_virtual::get_lot_id(char *str)
{
	sendToDebugStream("short Handler_virtual::get_lot_id(char *str)", FUNCTION_TRACE);
	try {
		const std::string& l_lotID = getCtrl().get("Lot ID");
		strcpy(str, l_lotID.c_str());
	} catch (...) {}
	return TRUE;
}

short Handler_virtual::load_handler_program(char old_load)
{
	sendToDebugStream("short Handler_virtual::load_handler_program(char old_load)", FUNCTION_TRACE);

	return FALSE;
}

void Handler_virtual::teardown(void)
{
	sendToDebugStream("void Handler_virtual::teardown(void)", FUNCTION_TRACE);

}

short Handler_virtual::setup(void)
{
	sendToDebugStream("short Handler_virtual::setup(void)", FUNCTION_TRACE);

	return TRUE;
}

short Handler_virtual::remote_lot_id(char& hit)
{
	sendToDebugStream("short Handler_virtual::remote_lot_id(char& hit)", FUNCTION_TRACE);

	return TRUE;
}

short Handler_virtual::initial_setup(char *handler_name)
{
	sendToDebugStream("short Handler_virtual::initial_setup(char *handler_name)", FUNCTION_TRACE);
	hdlr_category = 0;
	hdlr_cat_index = 0;
	hdlr_type = 0;
	
	if (active_sites) {
		delete [] active_sites;
		active_sites = NULL;
	}

#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	if (active_sites_ui) {
		delete [] active_sites_ui;
		active_sites_ui = NULL;
	}

#endif

	handler_op[0] = 0;
	handler_op[1] = 0;

	hdlr_info = CAslHandler(); // Clear out the settings using the assignment operator.

	if (retest_active) {
		delete [] retest_active;
		retest_active = NULL;
	}


	sot_hit         = FALSE;
	eow_hit         = FALSE;
	sync_sot_hit    = FALSE;
	eow_set         = FALSE;

#ifndef _IGNORE_DBG_HMGR_SWITCH_
	DebugUsingHandlerMgr = false;
#endif

#ifndef _IGNORE_SUPPRESS_LOT_ID_BOX_SWITCH_
	SuppressLotIDBox = FALSE;
#endif

	reset_translation_table();

	start_of_run       = FALSE;
	eow                = FALSE;
	eol                = FALSE;
	setup_sites        = FALSE;
	first_test         = FALSE;
	step_to_next_die   = FALSE;
	display_status     = FALSE;
	this_site          = 0;
	min_bin            = MIN_SW_BINS;
    max_bin            = MAX_SW_BINS;

	memset(bin_result, 0, sizeof(bin_result));

	wafer_no           = 0;
	wafer_no_passed    = FALSE;

	avg_power          = 0.0;
	AutoLoading        = 0;
	
	memset(hits, 0, sizeof(hits));

	device_test_time   = 0;
	handler_down_time  = 0;

	ui_force_sot_timeout = 5;
	ui_force_sot_display_up = FALSE;

	memset(hdlr_port_address, 0, sizeof(hdlr_port_address));

	hdlr_start_pulse   = ' ';
	hdlr_stop_pulse    = ' ';

	x_pos = UNUSED_COORDINATE; // Default NOT VALID for STDF;
	x_pos = UNUSED_COORDINATE; // Default NOT VALID for STDF;

	if (x_coord) {
		delete [] x_coord;
		x_coord = NULL;
	}

	if (y_coord) {
		delete [] y_coord;
		y_coord = NULL;
	}


#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
	m_op_override = NO_OVERRIDE;
#endif	

	// We are just getting the internal size at this point in time.
	unsigned long siteBufSize =	getSiteBufferSize();
	active_sites    = new unsigned char[siteBufSize];
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
	active_sites_ui = new unsigned char[siteBufSize];
#endif
	retest_active   = new unsigned char[siteBufSize];
	x_coord         = new short[siteBufSize];
	y_coord         = new short[siteBufSize];
	for (unsigned idx = 0; idx < siteBufSize; idx++) {
		active_sites[idx] = FALSE;
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
		active_sites_ui[idx] = FALSE;
#endif
		retest_active[idx] = FALSE;
		x_coord[idx] = UNUSED_COORDINATE;
		y_coord[idx] = UNUSED_COORDINATE;
	}


	return TRUE;
}

// Function never called in this code, see Casl2curi overloaded version in asl2curi.cpp instead.
short Handler_virtual::wait_sot (char query_new_wafer)
{
	sendToDebugStream("short Handler_virtual::wait_sot (char query_new_wafer)", FUNCTION_TRACE);
	return TRUE;
}

// Function never called in this code, see Casl2curi overloaded version in asl2curi.cpp instead.
short Handler_virtual::bin_device (unsigned short bin_num)
{
	sendToDebugStream("short Handler_virtual::bin_device (unsigned short bin_num)", FUNCTION_TRACE);

	return TRUE;
}

short Handler_virtual::get_eow (void)
{
	sendToDebugStream("short Handler_virtual::get_eow (void)", FUNCTION_TRACE);

	return eow;
}

void Handler_virtual::reset_translation_table (void)
{
	sendToDebugStream("void Handler_virtual::reset_translation_table (void)", FUNCTION_TRACE);
 // GIL GIL : Check how the translation should be set, to class init (SW) or HW/SW bin set.
#if 1
	memset(&contents, MAX_SW_BINS, sizeof(standard_file));
#else
	memset(&contents, MAX_HW_BINS, sizeof(standard_file));

	for (i = 0; i < MAX_PASS_BINS; i++) contents.translation[i] = i+1;
#endif
}

short Handler_virtual::initialize_on_load (void)
{
	sendToDebugStream("short Handler_virtual::initialize_on_load (void)", FUNCTION_TRACE);

	return TRUE;
}

void Handler_virtual::get_default_handler_info(CAslHandler *handler_defaults)
{
	sendToDebugStream("void Handler_virtual::get_default_handler_info(CAslHandler *handler_defaults)", FUNCTION_TRACE);

	bool tryPointer = false;
	try {
		(*handler_defaults) = hdlr_info;
	} catch (...) {
		tryPointer = true;
	}
	if (tryPointer) {
		try {
			handler_defaults = &hdlr_info;
		} catch (...) {}
	}
}

BOOL Handler_virtual::update_site_info(unsigned int sites_n)
{
	sendToDebugStream("BOOL Handler_virtual::update_site_info(unsigned int sites_n)", FUNCTION_TRACE);
	if(hdlr_info.SetNumSites(sites_n))
	{
		if (siteCountRealloc(sites_n)) {
			if(active_sites) {
				delete [] active_sites;
				active_sites = NULL;
			}
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
			if(active_sites_ui) {
				delete [] active_sites_ui;
				active_sites_ui = NULL;
			}
#endif
			if(retest_active) {
				delete [] retest_active;
				retest_active = NULL;
			}
			if(x_coord) {
				delete [] x_coord;
				x_coord = NULL;
			}
			if(y_coord) {
				delete [] y_coord;
				y_coord = NULL;
			}

			active_sites = new unsigned char[sites_n];
			retest_active = new unsigned char[sites_n];
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
			active_sites_ui = new unsigned char[sites_n]; //GUI
#endif
			x_coord = new short[sites_n];
			y_coord = new short[sites_n];

		}
		
		unsigned int i = 0, sbs = getSiteBufferSize();


		// Two loops, one for clearing the internal buffer, and one to
		// set the info as per the asl.

		// Internal Buffer
		for (i=0;i< sbs; i++) 
		{
			active_sites[i] = FALSE;		// all sites NOT active
			retest_active[i] = FALSE;	// retest NOT active
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
			active_sites_ui[i] = FALSE;  // all sites NOT active in main internal buffer
#endif
			// Initialize x/y coordinates STDF missing value
			x_coord[i] = UNUSED_COORDINATE;
			y_coord[i] = UNUSED_COORDINATE;
		}


		// Vate Section
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
		for (i=0;i< sites_n; i++) 
		{
			active_sites_ui[i] = TRUE;  // all sites active in UI
		}
#endif

	// Tell CURI how many sites the tester wants now.
		if (!getCtrl().manualMode()) getCtrl().setNumTesterSites(sites_n);
	}
	else
		return FALSE;

	return TRUE;
}

// These are not in asl 4.72.15
#ifndef _HANDLER_PRE_482_SUPPORT_
// Function never called in this code, see Casl2curi overloaded version in asl2curi.cpp instead.
short Handler_virtual::stop(void)
{
	sendToDebugStream("short Handler_virtual::stop(void)", FUNCTION_TRACE);

	return TRUE;
}

// Function never called in this code, see Casl2curi overloaded version in asl2curi.cpp instead.
short Handler_virtual::start(void)
{
	sendToDebugStream("short Handler_virtual::start(void)", FUNCTION_TRACE);

	return TRUE;
}
#endif


BOOL Handler_virtual::enable_site(unsigned site_no)
{
	sendToDebugStream("BOOL Handler_virtual::enable_site(unsigned site_no)", FUNCTION_TRACE);

	BOOL ok = TRUE;
	try {
		active_sites[site_no] = TRUE;
	} catch (...) {
		ok = FALSE;
	}
	return ok;
}

BOOL Handler_virtual::disable_site(unsigned site_no)
{
	sendToDebugStream("BOOL Handler_virtual::disable_site(unsigned site_no)", FUNCTION_TRACE);
	BOOL ok = TRUE;
	try {
		active_sites[site_no] = FALSE;
	} catch (...) {
		ok = FALSE;
	}
	return ok;
}

BOOL Handler_virtual::setxy (short site_number, short xpos, short ypos)
{
	sendToDebugStream("BOOL Handler_virtual::setxy (short site_number, short xpos, short ypos)", FUNCTION_TRACE);

	return (getCtrl().indexTo((long)xpos, (long) ypos, (long) site_number) ? TRUE : FALSE);
}

BOOL Handler_virtual::getxy (short site_number, short *xpos, short *ypos)
{
	sendToDebugStream("BOOL Handler_virtual::getxy (short site_number, short *xpos, short *ypos)", FUNCTION_TRACE);
	BOOL ok = TRUE;
	try {
		*xpos = x_coord[site_number];
		*ypos = y_coord[site_number];
	} catch (...) { ok = FALSE; }

	return ok;
}

BOOL Handler_virtual::ui_display_force_sot (unsigned long force_sot_timeout, unsigned char *p_active_sites, unsigned long no_of_sites)
{
	sendToDebugStream("BOOL Handler_virtual::ui_display_force_sot (unsigned long force_sot_timeout, unsigned char *p_active_sites, unsigned long no_of_sites)", FUNCTION_TRACE);

	return ui_force_sot_display_up;
}

BOOL Handler_virtual::ui_check_force_sot (Operator_override *operator_action, unsigned char *p_active_sites, unsigned long no_of_sites)
{
	sendToDebugStream("BOOL Handler_virtual::ui_check_force_sot (Operator_override *operator_action, unsigned char *p_active_sites, unsigned long no_of_sites)", FUNCTION_TRACE);

	return FALSE;  // Must fix this later.
}

void Handler_virtual::ui_display_ui_waitbox (long timeout, const char * display_string)
{
	sendToDebugStream("void Handler_virtual::ui_display_ui_waitbox (long timeout, const char * display_string)", FUNCTION_TRACE);

}

#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
void Handler_virtual::ui_display_ui_info_waitbox (long action, const char * info_string, int CurPos, int StartRange, int EndRange)
{
	sendToDebugStream("void Handler_virtual::ui_display_ui_info_waitbox (long action, const char * info_string, int CurPos, int StartRange, int EndRange)", FUNCTION_TRACE);

}

bool Handler_virtual::ui_check_user_override(void)
{
	sendToDebugStream("bool Handler_virtual::ui_check_user_override(void)", FUNCTION_TRACE);

	return ((m_op_override == FORCE_SOT) ? true : false);
}

#endif


// --------------------------------------------------------
//
// Handler_actual



// The constructor calls the parameter handler_category, this is bad as we hace a private member
// class that is also this name!
Handler_actual::Handler_actual(void *asl_ui, unsigned long handler_categoryParam, char *handler_name)
{
	sendToDebugStream("Handler_actual::Handler_actual(void *asl_ui, unsigned long handler_categoryParam, char *handler_name)", FUNCTION_TRACE);

	handler_category = 0;
	handler_cat_index = 0;
	handler_type = 0;

	BOOL ok = (((current = getCtrl().getVirtualHandler(asl_ui, (NULL == handler_name) ? "" :  std::string(handler_name))) == NULL) ? FALSE : TRUE);
// GIL GIL    if(ok) ok = current->reset_handler_setup(handler_name); // We only have one, so just reset everything.

	if (ok) {
		handler_cat_index = current->hdlr_cat_index;
		handler_type      = current->hdlr_type;
		handler_category  = current->hdlr_category;
	}
}


Handler_actual::~Handler_actual()
{
	sendToDebugStream("Handler_actual::~Handler_actual()", FUNCTION_TRACE);

	getCtrl().disableVirtualHandler();
}

short Handler_actual::binning (unsigned char bin_num)
{
	sendToDebugStream("short Handler_actual::binning (unsigned char bin_num)", FUNCTION_TRACE);

	return current->bin_device(bin_num);
}


#ifdef _HANDLER_PRE_50_HEADER_SWITCH_
BOOL Handler_actual::set_site_info (unsigned char max_sites, unsigned char *active_sites)
#else
BOOL Handler_actual::set_site_info (unsigned char max_sites, unsigned char *active_sites, unsigned char *active_sites_ui)
#endif
{
	sendToDebugStream("BOOL Handler_actual::set_site_info (unsigned char max_sites, unsigned char *active_sites, unsigned char *active_sites_ui)", FUNCTION_TRACE);

	// This function is always called after p_load.cpp in test.exe calls update_site_info(),
	// So, just update the active_sites_ui array.
	// We do not update active_sites array as this is the list of sites to auto test, a production issue.

	if (max_sites != current->hdlr_info.GetNumSites()) return FALSE;


	siteInfoArray info;
	int i = 0;


	unsigned char *whichSites = active_sites;
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
	whichSites = active_sites_ui;
#endif

	for (i = 0; i < max_sites; i++) {
		if (whichSites[i]) {
			siteInfo si(i, 0, i, 0);
			info.push_back(si);
		}
	}

	if (getCtrl().manualMode()) {
		// In manual mode, the program may be setting the active sites for later use.
		memmove (current->active_sites, active_sites, max_sites);
		return TRUE;
	}
	else getCtrl().setTesterSiteInfo(info);

	return TRUE;
}

#if (HANDLER_REV_UPDATE > 98)

void Handler_actual::set_bin_table (standard_file *temp_xlate_table, bool ForQARetest)
{
	sendToDebugStream("void Handler_actual::set_bin_table (standard_file *temp_xlate_table, bool ForQARetest)", FUNCTION_TRACE);
    if(ForQARetest)
		memmove (current->contents_qa.translation, temp_xlate_table, sizeof(standard_file));
	else
		memmove (current->contents.translation, temp_xlate_table, sizeof(standard_file));
}

#else

void Handler_actual::set_bin_table (standard_file *bin_xlate_table)
{
	sendToDebugStream("void Handler_actual::set_bin_table (standard_file *bin_xlate_table)", FUNCTION_TRACE);

	memmove(&current->contents.translation, bin_xlate_table, sizeof(standard_file));
}

#endif

void Handler_actual::set_timeout (long force_sot_timeout)
{
	sendToDebugStream("void Handler_actual::set_timeout (long force_sot_timeout)", FUNCTION_TRACE);

	current->ui_force_sot_timeout = force_sot_timeout;
}

BOOL Handler_actual::load_handler(CHandlerLibExport *handler_lib_export)
{
	sendToDebugStream("BOOL Handler_actual::load_handler(CHandlerLibExport *handler_lib_export)", FUNCTION_TRACE);

	return TRUE;
}

// --------------------------------------------------------
//
// CHandlerLibExport

// Private functions
BOOL CHandlerLibExport::CheckParameters (long category, long cat_index)
{
	sendToDebugStream("BOOL CHandlerLibExport::CheckParameters (long category, long cat_index)", FUNCTION_TRACE);

	return TRUE;
}

Handler_virtual *CHandlerLibExport::CreateHandler (char handler_type)
{
	sendToDebugStream("Handler_virtual *CHandlerLibExport::CreateHandler (char handler_type)", FUNCTION_TRACE);

	return (Handler_virtual *) NULL;
}


bool setupHandlerStructures(Casl2curi& robot, const std::string& fullHandlerName, core_handler_def& handler_def, CAslHandler& handler_info)
{
	if (NULL == handler_def.handler_name) return false;
	bool ok = true;
	try {
			handler_def.handler_type = robot.getHandlerType(handler_def.handler_name);

			handler_info.SetHandlerName(handler_def.handler_name);
			if ((_strIcmp_("Manual", handler_def.handler_name) == 0) || (_strIcmp_("Manual Cont.", handler_def.handler_name) == 0)) {
				handler_info.SetWafer(FALSE);
				handler_info.SetNumSites(((robot.getVersionInfo()[0] >= 7) ? 128 : 4)); // GILGIL: Fix this back to 128, need check for 7.x release though.
			}
			else {
				std::string l_settingToken = fullHandlerName + std::string(":MappingEquipment");
				const std::string& l_value = getCtrl().get(l_settingToken);
				BOOL l_wafer = FALSE;
				if (l_value.compare("true") == 0) {
					l_wafer = TRUE;
					// Need to check here, l_wafer is BOOL, so setting it to a value can cause issues...
					if ((robot.getVersionInfo()[0] >= 7) && (robot.getVersionInfo()[1] > 0)) {
						//ERT 137319 Number of wafers per Lot should be the same in VATE and CURI.
						// GILGIL: This Wafers Per Lot is only used by Simulate Probe, so not sure what effect this has.
						l_settingToken = fullHandlerName + std::string(":Wafers Per Lot");	//ERT 137
						const std::string& val = getCtrl().get(l_settingToken);
						// GILGIL, setting the wafer count to 25 could have an effect on end lot logic on older ASL
						// releases, review.
						int nWafers = 25;	//Default value
						if (sscanf(val.c_str(), "%d", &nWafers) != 1) nWafers = 25;
						l_wafer = nWafers;
					}
				}
				handler_info.SetWafer(l_wafer);

#if (CURRENT_VERSION > 12)
				l_settingToken = fullHandlerName + std::string(":Equipment Sets Lot ID");
				const std::string& l_set_lot_id = getCtrl().get(l_settingToken);
				BOOL b_set_lot_id = FALSE;
				if (l_set_lot_id.compare("true") == 0) b_set_lot_id = TRUE;
				handler_info.SetEqupSetLotID(b_set_lot_id);
#endif

				l_settingToken = fullHandlerName + std::string(":Sites Supported");
				const std::string& l_siteValue = robot.get(l_settingToken);

				unsigned int nSites = 1;
				if (sscanf(l_siteValue.c_str(), "%ud", &nSites) != 1) {
					nSites = 1;
					robot.set(l_settingToken, "1");
				}
				handler_info.SetNumSites(nSites);
			}

	} catch (...) { ok = false; }

	return ok;
}


// Public functions
CHandlerLibExport::CHandlerLibExport ()
{
	sendToDebugStream("CHandlerLibExport::CHandlerLibExport ()", FUNCTION_TRACE);

	m_num_core_handlers   = 0;
	m_num_custom_handlers = 0;

	m_core_handlers       = (core_handler_def *) NULL;
	m_custom_handlers     = (core_handler_def *) NULL;
	m_core_handler_info   = (CAslHandler *) NULL;
	m_custom_handler_info = (CAslHandler *) NULL;

	// Lets use the built index's to set the above values.
	m_num_core_handlers = getCtrl().getEquipmentTableSize(CORE_HANDLER);
	m_num_custom_handlers = getCtrl().getEquipmentTableSize(CUSTOM_HANDLER);

	if (m_num_core_handlers) {
		m_core_handlers = new core_handler_def [m_num_core_handlers];
		m_core_handler_info = new CAslHandler [m_num_core_handlers];
		for (int idx = 0; idx < m_num_core_handlers; idx++) {
			m_core_handlers[idx].handler_type = 0; // Just to have some valid number, will be overloaded shortly.
			getCtrl().index2Name(CORE_HANDLER, idx, m_core_handlers[idx].handler_name, MAX_PATH);
			setupHandlerStructures(getCtrl(), getCtrl().index2Name(CORE_HANDLER, idx), m_core_handlers[idx], m_core_handler_info[idx]);
		}
	}
	if (m_num_custom_handlers) {
		m_custom_handlers = new core_handler_def [m_num_custom_handlers];
		m_custom_handler_info = new CAslHandler [m_num_custom_handlers];
		for (int idx = 0; idx < m_num_custom_handlers; idx++) {
			m_custom_handlers[idx].handler_type = 0; // Just to have some valid number, will be overloaded shortly.
			getCtrl().index2Name(CUSTOM_HANDLER, idx, m_custom_handlers[idx].handler_name, MAX_PATH);
			setupHandlerStructures(getCtrl(), getCtrl().index2Name(CUSTOM_HANDLER, idx), m_custom_handlers[idx], m_custom_handler_info[idx]);
		}
	}
}

CHandlerLibExport::~CHandlerLibExport ()
{
	sendToDebugStream("CHandlerLibExport::~CHandlerLibExport ()", FUNCTION_TRACE);

	if (NULL != m_core_handlers) {
		delete [] m_core_handlers;
		m_core_handlers = NULL;
	}
	if (NULL != m_custom_handlers) {
		delete [] m_custom_handlers;
		m_custom_handlers = NULL;
	}
	if (NULL != m_core_handler_info) {
		delete [] m_core_handler_info;
		m_core_handler_info = NULL;
	}
	if (NULL != m_custom_handler_info) {
		delete [] m_custom_handler_info;
		m_custom_handler_info = NULL;
	}

	m_num_core_handlers = 0;
	m_num_custom_handlers = 0;

}

BOOL CHandlerLibExport::GetNumOfHandlers(long category, long& num_handlers)
{
	sendToDebugStream("BOOL CHandlerLibExport::GetNumOfHandlers(long category, long& num_handlers)", FUNCTION_TRACE);

	BOOL ok = TRUE;

	if (CORE_HANDLER == category) {
		num_handlers = m_num_core_handlers;
	}
	else if (CUSTOM_HANDLER == category) {
		num_handlers = m_num_custom_handlers;
	}
	else ok = FALSE;

	return ok;
}

BOOL CHandlerLibExport::GetHandlerCatIndex(long category, char *handler_name, long& cat_index)
{
	sendToDebugStream("BOOL CHandlerLibExport::GetHandlerCatIndex(long category, char *handler_name, long& cat_index)", FUNCTION_TRACE);

	cat_index = getCtrl().getHandlerCatIndex(handler_name);

	return ((cat_index < 0) ? FALSE : TRUE);
}

BOOL CHandlerLibExport::GetHandlerName(long category, long cat_index, char *handler_name, long sizeHandlerName)
{
	sendToDebugStream("BOOL CHandlerLibExport::GetHandlerName(long category, long cat_index, char *handler_name, long sizeHandlerName)", FUNCTION_TRACE);

	BOOL ok = TRUE;

	if (CORE_HANDLER == category) {
		try {
			strncpy(handler_name, m_core_handlers[cat_index].handler_name, sizeHandlerName);
		} catch (...) { ok = FALSE; }
	}
	else if (CUSTOM_HANDLER == category) {
		try {
			strncpy(handler_name, m_custom_handlers[cat_index].handler_name, sizeHandlerName);
		} catch (...) { ok = FALSE; }
	}
	else ok = FALSE;

	return ok;
}

BOOL CHandlerLibExport::GetHandlerType(long category, long cat_index, char& handler_type)
{
	sendToDebugStream("BOOL CHandlerLibExport::GetHandlerType(long category, long cat_index, char& handler_type)", FUNCTION_TRACE);

	BOOL ok = TRUE;

	if (CORE_HANDLER == category) {
		try {
			handler_type = m_core_handlers[cat_index].handler_type;
		} catch (...) { ok = FALSE; }
	}
	else if (CUSTOM_HANDLER == category) {
		try {
			handler_type = m_custom_handlers[cat_index].handler_type;
		} catch (...) { ok = FALSE; }
	}
	else ok = FALSE;

	return ok;
}

BOOL CHandlerLibExport::GetHandlerInfo(long category, long cat_index, CAslHandler& handler_def)
{
	sendToDebugStream("BOOL CHandlerLibExport::GetHandlerInfo(long category, long cat_index, CAslHandler& handler_def)", FUNCTION_TRACE);

	BOOL ok = TRUE;

	if (CORE_HANDLER == category) {
		try {
			handler_def = m_core_handler_info[cat_index];
		} catch (...) { ok = FALSE; }
	}
	else if (CUSTOM_HANDLER == category) {
		try {
			handler_def = m_custom_handler_info[cat_index];
		} catch (...) { ok = FALSE; }
	}
	else ok = FALSE;

	return ok;
}



BOOL CHandlerLibExport::SetHandlerInfo(long category, long cat_index, CAslHandler& handler_def)
{
	sendToDebugStream("BOOL CHandlerLibExport::SetHandlerInfo(long category, long cat_index, CAslHandler& handler_def)", FUNCTION_TRACE);

	// Review if this is ever set.
	return FALSE;
}


#if (HANDLER_REV_UPDATE > 98)
BOOL CHandlerLibExport::GetBinXlationTable (long category, long cat_index, standard_file& bin_xlation_table, bool ForQARetest)
#else
BOOL CHandlerLibExport::GetBinXlationTable (long category, long cat_index, standard_file& bin_xlation_table)
#endif
{
	sendToDebugStream("BOOL CHandlerLibExport::GetBinXlationTable (long category, long cat_index, standard_file& bin_xlation_table, bool ForQARetest)", FUNCTION_TRACE);

// Just make it linear for the moment, will fix later

	unsigned int idx;
	for (idx = 0; idx < MAX_SW_BINS; idx++) bin_xlation_table.translation[idx] = idx & 0x0FF;
	return TRUE;
}

#if (HANDLER_REV_UPDATE > 98)
BOOL CHandlerLibExport::SetBinXlationTable (long category, long cat_index, standard_file& bin_xlation_table, bool ForQARetest)
#else
BOOL CHandlerLibExport::SetBinXlationTable (long category, long cat_index, standard_file& bin_xlation_table)
#endif
{
	sendToDebugStream("BOOL CHandlerLibExport::SetBinXlationTable (long category, long cat_index, standard_file& bin_xlation_table, bool ForQARetest)", FUNCTION_TRACE);

	return FALSE;
}


BOOL CHandlerLibExport::GetForceSOTTimeout (long category, long cat_index, long& force_sot_timeout)
{
	sendToDebugStream("BOOL CHandlerLibExport::GetForceSOTTimeout (long category, long cat_index, long& force_sot_timeout)", FUNCTION_TRACE);

	force_sot_timeout = 5;
	return TRUE;
}

BOOL CHandlerLibExport::SetForceSOTTimeout (long category, long cat_index, long& force_sot_timeout)
{
	sendToDebugStream("BOOL CHandlerLibExport::SetForceSOTTimeout (long category, long cat_index, long& force_sot_timeout)", FUNCTION_TRACE);

	return FALSE;
}

#if (HANDLER_REV_UPDATE > 98)

BOOL CHandlerLibExport::FindHandler (long category, char *handler_name,
									 long& cat_index, char& handler_type, CAslHandler& handler_info_data,
									 standard_file& bin_xlation_table, long& force_sot_timeout,
									 standard_file& bin_xlation_table_qa)

#else

									 BOOL CHandlerLibExport::FindHandler (long category, char *handler_name,
									 long& cat_index, char& handler_type, CAslHandler& handler_info_data,
									 standard_file& bin_xlation_table, long& force_sot_timeout)

#endif
{ // Setting handler type and cat index to the same value, if cat_index > 254. handler type always 255.
	// Initialize everything to invalid to start with
	sendToDebugStream("BOOL CHandlerLibExport::FindHandler (long category, char *handler_name, long& cat_index, char& handler_type, CAslHandler& handler_info_data, standard_file& bin_xlation_table, long& force_sot_timeout, standard_file& bin_xlation_table_qa)", FUNCTION_TRACE);
	cat_index = INFO_NOT_VALID;
	handler_type = INFO_NOT_VALID;
	memset (&handler_info_data, 0, sizeof(handler_info));
	memset (&bin_xlation_table, 0, sizeof(standard_file));

#if (HANDLER_REV_UPDATE > 98)
	memset (&bin_xlation_table_qa, 0, sizeof(standard_file));
#endif

	force_sot_timeout = 0;



	if ((category == CORE_HANDLER) || (category == CUSTOM_HANDLER))
	{
		if (GetHandlerCatIndex (category, handler_name, cat_index))
		{
			// Found a match!
			if (!GetHandlerType (category, cat_index, handler_type))
				return FALSE;
			if (!GetHandlerInfo (category, cat_index, handler_info_data))
				return FALSE;
#if (HANDLER_REV_UPDATE > 98)
			if (!GetBinXlationTable (category, cat_index, bin_xlation_table, false))
				return FALSE;
			if (!GetBinXlationTable (category, cat_index, bin_xlation_table_qa, true))
				return FALSE;
#else
			if (!GetBinXlationTable (category, cat_index, bin_xlation_table))
				return FALSE;
#endif
			if (!GetForceSOTTimeout (category, cat_index, force_sot_timeout))
				return FALSE;
			return TRUE;
		}
	}

	// Not a valid handler category or error returned from GetHandlerCatIndex()
	return FALSE;
}

// --------------------------------------------------------
//
// Fico


class HANDLER_CLASS Fico : public Handler_virtual {
public:
	Fico(void *asl_ui) : Handler_virtual(asl_ui) {
	sendToDebugStream("Fico(void *asl_ui) : Handler_virtual(asl_ui)", FUNCTION_TRACE);
	}
	short initialize_param(void) {
	sendToDebugStream("short fico::initialize_param(void)", FUNCTION_TRACE);
		return TRUE;
	}
	short wait_sot(char query_new_wafer) {
		sendToDebugStream("short fico::wait_sot(char query_new_wafer)", FUNCTION_TRACE);
	return TRUE;
	}
	short update_bin(unsigned short site, unsigned short bin_num) {
		sendToDebugStream("short fico::update_bin(unsigned short site, unsigned short bin_num)", FUNCTION_TRACE);
	return TRUE;
	}
	short bin_device(unsigned short bin_no) {
		sendToDebugStream("short fico::bin_device(unsigned short bin_no)", FUNCTION_TRACE);
	return TRUE;
	}
	void get_default_handler_info(CAslHandler *handler_defaults) {
	sendToDebugStream("void fico::get_default_handler_info(CAslHandler *handler_defaults)", FUNCTION_TRACE);
	}
};


// --------------------------------------------------------
//
// Parallel_handler


class HANDLER_CLASS Parallel_handler : public Handler_virtual {
public:
	Parallel_handler(void *asl_ui) : Handler_virtual(asl_ui) {
	sendToDebugStream("Parallel_handler(void *asl_ui) : Handler_virtual(asl_ui)", FUNCTION_TRACE);
	}
	void get_default_handler_info(CAslHandler *handler_defaults) {
	sendToDebugStream("void Parallel_handler::get_default_handler_info(CAslHandler *handler_defaults)", FUNCTION_TRACE);
	}
	void reset_translation_table(void) {
	sendToDebugStream("void Parallel_handler::reset_translation_table(void)", FUNCTION_TRACE);
	}
	short get_eow(void) {
	sendToDebugStream("short Parallel_handler::get_eow(void)", FUNCTION_TRACE);
		return FALSE;
	}
	short bin_device(unsigned short bin_no) {
	sendToDebugStream("short Parallel_handler::bin_device(unsigned short bin_no)", FUNCTION_TRACE);
		return TRUE;
	}

	short wait_sot(char query_new_wafer) {
	sendToDebugStream("short Parallel_handler::wait_sot(char query_new_wafer)", FUNCTION_TRACE);
		return TRUE;
	}

	void teardown(void) {
	sendToDebugStream("void Parallel_handler::teardown(void)", FUNCTION_TRACE);
	}
};


