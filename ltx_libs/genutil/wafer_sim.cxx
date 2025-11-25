/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2005 ALL RIGHTS RESERVED

Module : wafer_sim.cxx
Purpose: Wafer simulation for prober/handler emulator.

History:
	2000.03.26 - Michael Holman
		-Original
	2001.08.13 - Michael Holman
		-Added load of dummy wafer if nothing loaded. This provides a simple way to allow
		 the various queries to return default values w/o the need of a test before/in each
		 inspector function. Even with the dummy loaded, however, wafer_count() returns 0,
		 is_wafer() returns false, as does is_valid(). This is the desired behaviour since
		 no actual wafer is loaded; the dummy wafer is only a simple way of avoiding SEGV
		 and/or a lot of extra code.
	2001.12.10 - Michael Holman
		-Added private load_dummy() to load a dummy wafer. The dummy is so that wafer()
		 calls don't crash with no wafer loaded. This was happening after a call to
		 delete_list() see below:
		-Made the delete_list() function private _delete_list() to perform the delete and
		 now public delete_list() calls _delete_list and then load_dummy().
	2005.01.04 - Michael Holman
		-Modify for new C++ headers.
	2006.05.19 - Michael Holman
		-Fixed early-end-of-string checks in wafer_sim::site_info_record::make.
	2008.02.26 - Michael Holman
		-Allow for negative site map offsets.

Limitations:
		-Should move message strings into const char definitions at top of file.

*****************************************************************************************/


#include "wafer_sim.hxx"
#	include <limits.h>  // climits fails to compile under SC6.2
#include <cctype>
#ifndef STD_STREAMS_INCLUDED
#	include <fstream>
#endif
using namespace std;



const size_t RECORD_BUF_SIZE = 4096;
const char COMMENT_INTRO = '#';



/*****************************************************************************
* *** binning alias functions ***

	STANDARD BIN ALIASES
	--------------------
	.	= place holder for outside of wafer
	' ' = space between aliases
	*	= any bin
	&	= any passing bin
	-	= non dice (not passing)
	+	= short (not passing)
	=	= open (not passing)
	!	= no bin is OK
	%   = reset bin
	/   = stop
	0-9 = explicit bins 0-9
	A-Z = explicit bins 10-35
	a-j = range - any bins in the respective ranges: 0-9,10-19...90-99
	k   = range - bins >= 100
	l-z = reserved for various special actions (jams etc)
		l = jam 1
		m = jam 2
		n = jam 3
		o = jam 4
		p = jam 5
		q = rand delay 0 to 1 * timeout
		r = rand delay 0 to 2 * timeout
		s = rand delay 0 to 5 * timeout
		t = delay 1 * timeout
		u = delay 2 * timeout
		v = delay 5 * timeout
		w = comms error 1
		x = comms error 2
		y = reserved
		z = reserved
	all others reserved
*****************************************************************************/

bool is_action_bin_alias(char alias)
{
	return (bool)((islower(alias) && alias > 'k') || alias == '/');
}


// get the action enum & associated value specified by an alias char (see table)
int get_bin_alias_action(char alias, int& value_rtn)
{
	if (!is_action_bin_alias(alias))
	{	return ALIAS_ACT_NONE;
	}
	switch (alias)
	{
		case 'l': value_rtn = ALIAS_ACT_VAL_JAM1;	return ALIAS_ACT_JAM;
		case 'm': value_rtn = ALIAS_ACT_VAL_JAM2;	return ALIAS_ACT_JAM;
		case 'n': value_rtn = ALIAS_ACT_VAL_JAM3;	return ALIAS_ACT_JAM;
		case 'o': value_rtn = ALIAS_ACT_VAL_JAM4;	return ALIAS_ACT_JAM;
		case 'p': value_rtn = ALIAS_ACT_VAL_JAM5;	return ALIAS_ACT_JAM;
		case 'q': value_rtn = ALIAS_ACT_VAL_DELAY1;	return ALIAS_ACT_RDELAY;
		case 'r': value_rtn = ALIAS_ACT_VAL_DELAY2;	return ALIAS_ACT_RDELAY;
		case 's': value_rtn = ALIAS_ACT_VAL_DELAY5;	return ALIAS_ACT_RDELAY;
		case 't': value_rtn = ALIAS_ACT_VAL_DELAY1;	return ALIAS_ACT_DELAY;
		case 'u': value_rtn = ALIAS_ACT_VAL_DELAY2;	return ALIAS_ACT_DELAY;
		case 'v': value_rtn = ALIAS_ACT_VAL_DELAY5;	return ALIAS_ACT_DELAY;
		case 'w': value_rtn = ALIAS_ACT_VAL_ERR1;	return ALIAS_ACT_ERR;
		case 'x': value_rtn = ALIAS_ACT_VAL_ERR2;	return ALIAS_ACT_ERR;
		case 'y': value_rtn = 0;	return ALIAS_ACT_NONE;
		case 'z': value_rtn = 0;	return ALIAS_ACT_NONE;
		case '/': value_rtn = 0;	return ALIAS_ACT_STOP;
		default:  value_rtn = 0;	return ALIAS_ACT_NONE;
	}
}


/*****************************************************************************
* *** wafer_sim ***

	Simulates a wafer probing operation.
*****************************************************************************/
wafer_sim::wafer_sim(ostream& ost)
{
	out(ost);
	pass_bin_list = new int[NUM_OF_BINS+1];
	init();
	load_dummy();
}

wafer_sim::wafer_sim(const char* file_name, ostream& ost)
{
	out(ost);
	pass_bin_list = new int[NUM_OF_BINS+1];
	init();
	if (load_list(file_name) == 0)
	{	load_dummy(); // load a dummy if the load fails
	}
}

wafer_sim::~wafer_sim()
{
	_delete_list();
	delete[] pass_bin_list;
}

void wafer_sim::init()
{
	state = NO_WAFERS;
	prev_state = NO_WAFERS;
	times_to_loop = 0;
	loop_count = 0;
	verbose_flag = FALSE;
	dummy_flag = FALSE;
	DBG( verbose(TRUE) );
	set_pass_bin_list(default_passing_bin_list);
	wafer_index = 0;
	wafer_list_size = 0;
	wafer_list_head = 0;
	wafer_list_tail = 0;
	wafer_list_curr = 0;
}

void wafer_sim::load_dummy()
{
	ASSERT(wafer_list_size == 0);
	new_wafer("dummy");
	dummy_flag = TRUE;
}

int wafer_sim::load_list(const char* file_name)
{
	ASSERT(file_name != NULL);
	if (*file_name == '\0') { return 0; }
	ifstream infile(file_name);
	if (!infile.rdbuf()->is_open())
	{	outmsg() << "Cannot open file: \"" << file_name << "\"\n";
		return 0;
	}
	if (dummy_flag)
	{	_delete_list();
		dummy_flag = FALSE;
	}
	if (verbose()) { outmsg() << "Loading file: \"" << file_name << "\"\n"; }

	char *line = new char[RECORD_BUF_SIZE];
	int count = 0;
	wafer_map *pwafer = 0;

	while (infile.getline(line, RECORD_BUF_SIZE))
	{
		const char *pch = line;
		while (isspace(*pch)) { ++pch; }
		if (*pch == COMMENT_INTRO || *pch == '\n' || *pch == '\0') { continue; } // skip comment/blank lines

		// look for directives
		if (strmatchi(pch, "wafer:"))
		{	if (pwafer && !pwafer->is_valid()) { --count; break; }
			char *cpch = const_cast<char *>(pch);
			strcat(cpch, ";");
			strcat(cpch, lot_id_str);
			pwafer = new_wafer(skip_directive(pch));
			++count;
			continue;
		}
		else if (strmatchi(pch, "lot:"))
		{	lot_id_str = skip_directive(pch);
			DBG_VAL(lot_id_str);
			continue;
		}
		else if (strmatchi(pch, "site_map:"))
		{	set_site_map(skip_directive(pch));
			continue;
		}
		else if (strmatchi(pch, "pass_bins:"))
		{	set_pass_bin_list(skip_directive(pch));
			continue;
		}
		else if (strmatchi(pch, "loop:"))
		{	times_to_loop = atoi(skip_directive(pch));
			DBG_VAL(times_to_loop);
			continue;
		}
		else if (strchr(pch, ':')) { continue; } // skip unrecognized directives
		pwafer->add_row(pch);
	}
	state = WAFER_LOAD;
	if (!pwafer)
	{	if (verbose()) { error() << "No wafer maps found" << endl; }
		if (wafer_count() == 0) { state = NO_WAFERS; }
	}
	else if (!pwafer->is_valid())
	{	if (verbose()) { error() << "Invalid wafer map" << endl; }
		delete_last_wafer();
	}
	if (verbose()) { outmsg() << "Loaded " << count << " wafer(s) from: \"" << file_name << "\"\n"; }

	delete[] line;
	return count; // return the number of wafers added
}

// Start probing (must be done after all load_list() calls & prior to calling index()).
bool wafer_sim::start_lot()
{
	DBGV_FUNC("wafer_sim::start_lot");
	if (!is_wafer())
	{	error() << "Start lot: No wafers loaded" << endl;
		return FALSE;
	}
	if (state != WAFER_LOAD)
	{	if (state != END_OF_LOT)
		{	if (verbose()) { outmsg() << "Restarting lot before completion!\n"; }
		}
		else if (verbose()) { outmsg() << "Restarting lot " << lot_id() << endl; }
		select_wafer(1);
	}
	else if (verbose()) { outmsg() << "Starting lot " << lot_id() << endl; }
	state = START_OF_LOT;
	return TRUE;
}

bool wafer_sim::end_lot()
{
	DBGV_FUNC("wafer_sim::end_lot");
	if (!is_wafer() ||
	    state == NO_WAFERS ||
	    state == END_OF_LOT ||
	    state == STOP_PROBING) { return FALSE; }
	if (verbose()) { outmsg() << "Ending lot " << lot_id() << endl; }
	state = END_OF_LOT;
	return TRUE;
}

bool wafer_sim::stop()
{
	DBGV_FUNC("wafer_sim::stop");
	if (!is_wafer() ||
	    state == NO_WAFERS ||
	    state == END_OF_LOT ||
	    state == STOP_PROBING) { return FALSE; }
	if (verbose()) { outmsg() << "Stopping probing in lot " << lot_id() << endl; }
	prev_state = state;
	state = STOP_PROBING;
	return TRUE;
}

bool wafer_sim::resume()
{
	DBGV_FUNC("wafer_sim::resume");
	if (!is_wafer())
	{	if (verbose()) { error() << "Resume: No wafers loaded" << endl; }
		return FALSE;
	}
	if (state == NO_WAFERS ||
	    state == END_OF_LOT ||
	    state != STOP_PROBING)
	{	if (verbose()) { error() << "Cannot resume from state: " << lot_state_str() << endl; }
		return FALSE;
	}
	if (verbose()) { outmsg() << "Resuming probing in lot " << lot_id() << endl; }
	state = prev_state;
	return TRUE;
}

bool wafer_sim::start_wafer()
{
	DBGV_FUNC("wafer_sim::start_wafer");
	ASSERT(wafer_list_size > 0);
	if (state == START_OF_LOT)
	{	wafer_index = 1;
		select_wafer(wafer_index);
		if (!wafer().is_valid())
		{	if (verbose()) { outmsg() << "Invalid wafer " << wafer_number() << " " << wafer_id() << endl; }
			return FALSE;
		}
	}
	else if (state == END_OF_WAFER)
	{	if (wafer_index < wafer_list_size)
		{	select_wafer(++wafer_index);
		}
		else
		{	state = END_OF_LOT;
			if (verbose()) { outmsg() << "End of lot.\n"; }
			if (times_to_loop > 0)
			{	++loop_count;
				if (verbose()) { outmsg() << "Completed " << loop_count << " of " << times_to_loop <<  " loops" <<".\n"; }
				if (loop_count < times_to_loop)
				{	return start_lot();
				}
			}
			return FALSE;
		}
	}
	else if (state == PROBING)
	{	if (verbose()) { outmsg() << "Restarting wafer.\n"; }
	}
	else
	{	error() << "Cannot start wafer from state: " << lot_state_str() << endl;
		return FALSE;
	}
	state = PROBING;
	wafer().home();
	if (verbose()) { outmsg() << "Starting wafer " << wafer_number() << " " << wafer_id() << endl; }
	return TRUE;
}

bool wafer_sim::index()
{
	if (state != PROBING)
	{	error() << "Cannot index wafer from state: " << lot_state_str() << endl;
		return FALSE;
	}
	if (!wafer().index())
	{	state = END_OF_WAFER;
		return FALSE;
	}
	return TRUE;
}

bool wafer_sim::go_coord(int x, int y)
{
	DBG_MSG4("wafer_sim::go_coord: ", x, ",", y);
	if (is_wafer() && x >= -get_site_info().x_step && y >= 0 && x <= wafer().x_dim && y <= wafer().y_dim)
	{	wafer().x_pos = x; wafer().y_pos = y;
		return TRUE;
	}
	return FALSE;
}

wafer_sim::wafer_map* wafer_sim::new_wafer(const char* id)
{
	DBG_MSG2("wafer_sim::new_wafer: ", id);
	wafer_map *wafer_list_new = new wafer_map(this, id);

	if (!wafer_list_head)
	{	wafer_list_head = wafer_list_new;
		wafer_list_curr = wafer_list_head;
	}
	else
	{	wafer_list_tail->next = wafer_list_new;
	}
	wafer_list_tail = wafer_list_new;
	++wafer_list_size;
	return wafer_list_new;
}

void wafer_sim::select_wafer(unsigned n)
{
	ASSERT(n > 0);
	ASSERT(wafer_list_size > 0);
	--n;
	if (n >= wafer_list_size) { n = wafer_list_size-1; }
	// walk through the linked list to find the nth wafer
	for (wafer_map *p = wafer_list_head; p != 0; p = p->next, --n)
	{	if (!n)
		{	wafer_list_curr = p;
			return;
		}
	}
}

void wafer_sim::_delete_list()
{
	DBG_FUNC("wafer_sim::delete_list");
	for (wafer_map *p = wafer_list_head; p != 0; p = wafer_list_head)
	{	wafer_list_head = p->next;
		delete p;
	}
	wafer_list_curr = 0;
	wafer_list_size = 0;
	state = NO_WAFERS;
	return;
}

void wafer_sim::delete_last_wafer()
{
	DBG_FUNC("wafer_sim::delete_last_wafer");
	for (wafer_map *p = wafer_list_head, *prev = 0; p != 0; prev = p, p = p->next)
	{	if (!p->next)
		{	delete p;
			if (prev) { prev->next = 0; }
			--wafer_list_size;
			break;
		}
	}
	return;
}

const char* wafer_sim::dice_aliases()
{
	DBGV_FUNC("wafer_sim::dice_aliases");
	all_sites_alias_buf.reset();
	for (int site = 1; site <= site_info.max_site; ++site)
	{	all_sites_alias_buf << die_alias(site);
	}
	return all_sites_alias_buf;
}

bool wafer_sim::is_wafer() const
{
	return (wafer_list_size > 0 && wafer_list_curr && !dummy_flag) ? TRUE : FALSE;
}

void wafer_sim::set_pass_bin_list(const int* list)
{
	ASSERT(list != NULL);
	int i = 0;
	for (; i < NUM_OF_BINS && *list != NOT_A_BIN; ++list, ++i)
	{	pass_bin_list[i] = *list;
	}
	pass_bin_list[i] = NOT_A_BIN; // mark end of list
}

// format: "<bin>|<fr bin>-[<to bin>],..." ex: "1,2,3-6,9,30-"
void wafer_sim::set_pass_bin_list(const char* list_str)
{
	ASSERT(list_str != NULL);
	const char*& str = list_str; // alias for brevity
	int i = 0;
	for (; i < NUM_OF_BINS && *str != '\0'; /* no ++i here! */)
	{
		while (isspace(*str)) { ++str; }
		int bin = atoi(str);
		int max_range_bin = bin;

		// look for bin range indicator
		if (*str == '-')      { ++str; } // skip neg sign (not range indicator!)
		while (isdigit(*str)) { ++str; } // 1st skip digits
		while (isspace(*str)) { ++str; } // ...and only then, skip space
		if (*str == '-')
		{	max_range_bin = isdigit(*(++str)) ? atoi(str) : MAX_BIN;
		}
		for (; bin <= max_range_bin; ++bin)
		{	pass_bin_list[i] = bin;
			++i; // index increment here because this definition is done (important for end marker)
		}
		if (max_range_bin == MAX_BIN) { break; } // quit if an open-ended range ("<bin>-") specified
		str = strchr(str, ','); // look for entry separator
		if (!str || *(++str) == '\0') { break; }
	}
	pass_bin_list[i] = NOT_A_BIN; // mark end of list
}

const char* wafer_sim::lot_state_str() const
{
	const char* strings[] =
	{
		"NO_WAFERS",
		"WAFER_LOAD",
		"START_OF_LOT",
		"PROBING",
		"END_OF_WAFER",
		"END_OF_LOT",
		"STOP_PROBING",
		""
	};
	if (!VERIFY(state >= 0 && state < END_OF_STATE_LIST)) { return "???"; }
	return strings[state];
}

void wafer_sim::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "wafer_sim");
	DUMP(pout);
	DUMP(state);
	DUMP(prev_state);
	DUMP(times_to_loop);
	DUMP(loop_count);
	DUMP_BOOL(verbose_flag);
	DUMP_BOOL(dummy_flag);
	DUMP_OBJ(site_info);
	DUMP(lot_id_str);
	DUMP(all_sites_alias_buf);
	DUMP_ARRAYT(pass_bin_list, MAX_SITE_NUM+1, NOT_A_BIN);
	DUMP(wafer_index);
	DUMP(wafer_list_size);
	DUMP(wafer_list_head);
	DUMP(wafer_list_tail);
	DUMP(wafer_list_curr);
	for (wafer_map *p = wafer_list_head; p != 0; p = p->next)
	{	p->dump(ost, indent+1);
	}
	DUMP_END();
}

// skips over directive name in wafer map file to look for argument
const char* wafer_sim::skip_directive(const char* str)
{
	if (!VERIFY(str != NULL)) { return ""; }
	str = strchr(str, ':');
	if (str)
	{	++str;	// skip colon
		while (isspace(*str)) { ++str; }
	}
	else { str = ""; }
	return str;
}


/////////////////////////////////////////////////////////////////////////////////
// --- wafer_sim::wafer_map ---
/////////////////////////////////////////////////////////////////////////////////

wafer_sim::wafer_map::wafer_map(wafer_sim* ws, const char* id)
{
	if (!id) { id = ""; }
	const char* str = strchr(id, ':');
	if (str)
	{	++str;	// skip colon
		while (isspace(*str)) { ++str; }
	}
	else { str = id; }

	// For lot_id_str 
	const char* str1 = strchr(str, ';');
	if (str1)
	{	++str1;	// skip semi-colon
		while (isspace(*str1)) { ++str1; }
	}
	else { str1 = id; }

	char *str2 = strdup(str);
	lot_id_str = str1;
	id_str = strtok(str2,";");
	x_pos = 0;
	y_pos = 0;
	x_dim = 0;
	y_dim = 0;
	dice_count = 0;
	wsim = ws;
	next = 0;
}

bool wafer_sim::wafer_map::add_row(const char* line)
{
	ASSERT(line != NULL);
	while (isspace(*line)) { ++line; }
	if (*line == COMMENT_INTRO) { return FALSE; } // skip comment lines
	DBGV_MSG2("Adding wafer row: ", line);

	// blank line terminates the definition
	int x = 0;
	for (const char* pch = line; *pch != '\n' && *pch != '\0'; ++pch)
	{	if (isspace(*pch) || iscntrl(*pch)) { continue; }
		if (*pch == COMMENT_INTRO) { break; } // skip trailing comments
		// its a valid alias char
		dice << *pch;
		if (is_valid_die(*pch)) { ++dice_count; }
		++x;
	}
	if (x != x_dim)
	{	if (x_dim != 0)
		{	out() << "ERROR: wafer_sim::wafer_map: X coord mismatch on row " << y_dim << ": X=" << x << ", established X size=" << x_dim << endl;
			return FALSE;
		}
		x_dim = x; // first row determines max x dimension
	}
	++y_dim;
	return TRUE;
}

char wafer_sim::wafer_map::die_alias(int site) const
{
	if (site <= 0 || site > get_site_info().max_site) { return PLACE_HOLDER_ALIAS; }
	return die_alias(site_x_pos(site), site_y_pos(site));
}

bool wafer_sim::wafer_map::on_wafer(int site) const
{
	//DBGV_FUNC1("wafer_sim::wafer_map::on_wafer", site);
	ASSERT(site > 0 && site <= MAX_SITE_NUM);
	return (site <= get_site_info().max_site && is_valid_die(die_alias(site))) ? TRUE : FALSE;
}

bool wafer_sim::wafer_map::on_wafer() const
{
	//DBGV_FUNC("wafer_sim::wafer_map::on_wafer()");
	for (int site = 1; site <= get_site_info().max_site; ++site)
	{	if (on_wafer(site)) { return TRUE; }
	}
	return FALSE;
}

int wafer_sim::wafer_map::sites_on_wafer() const
{
	//DBGV_FUNC("wafer_sim::wafer_map::sites_on_wafer");
	int count = 0;
	for (int site = 1; site <= get_site_info().max_site; ++site)
	{	if (on_wafer(site)) { ++count; }
	}
	return count;
}

unsigned int wafer_sim::wafer_map::binary_map_sites_on_wafer() const
{
	unsigned int map = 0, bit = 0x1;
	for (int site = 1; site <= get_site_info().max_site; ++site)
	{	if (on_wafer(site)) { map |= bit; }
		bit <<= 1;
	}
	return map;
}

int wafer_sim::wafer_map::die_location(int site) const
{
	ASSERT(site > 0 && site <= get_site_info().max_site);
	return site_x_pos(site) + site_y_pos(site)*x_dim;
}

void wafer_sim::wafer_map::map_dice_being_probed(int* map, size_t mapsize) const
{
	ASSERT(static_cast<int>(mapsize) >= get_site_info().max_site);
	for (int site = 1; site <= get_site_info().max_site; ++site)
	{	map[site] = on_wafer(site) ? die_location(site) : -1;
	}
}

// returns <0 if newmap is missing dice that refmap had, 0 if newmap has all the same dice or more than refmap
int wafer_sim::wafer_map::compare_dicemaps(int* refmap, int* newmap, size_t mapsize) const
{
	ASSERT(static_cast<int>(mapsize) >= get_site_info().max_site);
	for (int r_site = 1; r_site <= get_site_info().max_site; ++r_site)
	{	if (refmap[r_site] < 0) { continue; }
		bool found = FALSE;
		for (int n_site = 1; n_site <= get_site_info().max_site; ++n_site)
		{	if (refmap[r_site] == newmap[n_site]) { found = TRUE; break; }
		}
		if (!found) { return -1; }
	}
	return 0;
}

void wafer_sim::wafer_map::home()
{
	DBG_FUNC("wafer_sim::wafer_map::home");
	x_step =   get_site_info().x_step;
	y_pos  = - get_site_info().y_min;
	find_left_edge();
	x_first = x_pos;
	y_first = y_pos;
}

bool wafer_sim::wafer_map::find_left_edge()
{
	DBG_FUNC("wafer_sim::wafer_map::find_left_edge");
	// nudge the "chuck" until some "probes" are "on wafer"
	int x_end = x_dim + get_site_info().x_size;
	for (x_pos = - get_site_info().x_max; x_pos < x_end; ++x_pos)
	{	if (on_wafer()) { break; }
		DBGV_MSG4("Nudge x+ ", x_pos, ",", y_pos);
	}
	if (x_pos >= x_end) { return FALSE; }
	if (get_site_info().x_step <= 1) { return TRUE; }

	// probe pattern is more than 1 in x dimension so attempt to maximize dice.
	// nudge the "chuck" until max number of "probes" are "on wafer" w/o missing
	// any dice currently being "probed".
	int *refmap, *newmap, *tmpmap, map1[MAX_SITE_NUM+1], map2[MAX_SITE_NUM+1];
	refmap = map1; newmap = map2; // refmap and newmap will alternate between map1 & map2
	map_dice_being_probed(refmap);
	for (++x_pos; x_pos < x_end; ++x_pos)
	{	map_dice_being_probed(newmap);
		// check if any of the previously mapped dice are now not being probed
		if (compare_dicemaps(refmap, newmap) < 0)
		{	--x_pos;	// went too far, go back one and quit
			DBGV_MSG4("Backup x- ", x_pos, ",", y_pos);
			return TRUE;
		}
		// swap the pointer around so that the newmap becomes the refmap
		// this avoids another call to map_dice_being_probed(refmap)
		tmpmap = refmap; refmap = newmap; newmap = tmpmap;
		DBGV_MSG4("Nudge x+ ", x_pos, ",", y_pos);
	}
	ASSERT(x_pos < x_end); // this assertion will always fail if reached
	return FALSE;
}

bool wafer_sim::wafer_map::find_right_edge()
{
	DBG_FUNC("wafer_sim::wafer_map::find_right_edge");
	// nudge the "chuck" until some "probes" are "on wafer"
	for (x_pos = x_dim + get_site_info().x_min; x_pos >= 0; --x_pos)
	{	if (on_wafer()) { break; }
		DBGV_MSG4("Nudge x- ", x_pos, ",", y_pos);
	}
	if (x_pos <= 0) { return FALSE; }
	if (get_site_info().x_step <= 1) { return TRUE; }

	// probe pattern is more than 1 in x dimension so attempt to maximize dice.
	// nudge the "chuck" until max number of "probes" are "on wafer" w/o missing
	// any dice currently being "probed".
	int *refmap, *newmap, *tmpmap, map1[MAX_SITE_NUM+1], map2[MAX_SITE_NUM+1];
	refmap = map1; newmap = map2; // refmap and newmap will alternate between map1 & map2
	map_dice_being_probed(refmap);
	for (--x_pos; x_pos >= 0; --x_pos)
	{	map_dice_being_probed(newmap);
		// check if any of the previously mapped dice are now not being probed
		if (compare_dicemaps(refmap, newmap) < 0)
		{	++x_pos;	// went too far, go back one and quit
			DBGV_MSG4("Backup x+ ", x_pos, ",", y_pos);
			return TRUE;
		}
		// swap the pointer around so that the newmap becomes the refmap
		// this avoids another call to map_dice_being_probed(refmap)
		tmpmap = refmap; refmap = newmap; newmap = tmpmap;
		DBGV_MSG4("Nudge x- ", x_pos, ",", y_pos);
	}
	ASSERT(x_pos <= x_dim); // this assertion will always fail if reached
	return FALSE;
}

bool wafer_sim::wafer_map::index()
{
	DBGV_FUNC("wafer_sim::wafer_map::index");
	x_pos += x_step;
	if (on_wafer()) { return TRUE; }
	if (!index_y()) { x_pos -= x_step; return FALSE; }
	x_step = -x_step;
	if (x_step < 0) { return find_right_edge(); }
	else            { return find_left_edge(); }
}

bool wafer_sim::wafer_map::index_y()
{
	DBGV_FUNC("wafer_sim::wafer_map::index_y");
	y_pos += get_site_info().y_step;
	if (y_pos < y_dim) { return TRUE; }
	y_pos -= get_site_info().y_step; // undo change (faster this way for normal case)
	return FALSE;
}

void wafer_sim::wafer_map::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "wafer_sim::wafer_map");
	DUMP(lot_id_str);
	DUMP(id_str);
	DUMP_OBJ(dice);
	DUMP(dice_count);
	DUMP(x_pos);
	DUMP(y_pos);
	DUMP(x_dim);
	DUMP(y_dim);
	// don't dump site_info since it just points to the wafer_sim class variable
	DUMP_END();
}


/////////////////////////////////////////////////////////////////////////////////
// --- wafer_sim::site_info_record ---
/////////////////////////////////////////////////////////////////////////////////

wafer_sim::site_info_record::site_info_record()
{
	x_step = 1;
	y_step = 1;
	max_site = 1;
	site_map[1].x_offset = 0;
	site_map[1].y_offset = 0;
}

// format: "<site>:<x offset>,<y offset>[;<site>:<x offset>,<y offset>...]"
int wafer_sim::site_info_record::make(const char* map_str)
{
	DBG_MSG2("wafer_sim::site_info_record::make: ", map_str);
	site_map_record map[MAX_SITE_NUM+1];
	int loc_max_site = 0;
	zstr site_str, loc_map_str = map_str;
	loc_map_str.nowhite(); // get rid of spaces

	for (int site = 1; site <= MAX_SITE_NUM; ++site)
	{
		site_str.reset() << site << ":"; // look for "<site>:" i.e. "1:"
		const char* s = strstr(loc_map_str, site_str);
		if (!s) { break; }
		// move past "<site>:"
		while(isdigit(*s)) { ++s; } // move past site number digits
		if (*s++ != ':') { break; } // quit if no colon after site number
		// now parse x,y following the site number

		if (*s == '\0') { break; }
		map[site].x_offset = atoi(s);
		s = strchr(s, ','); // move past "<site>:<x offset>,"
		if (!s++) { break; }
		if (*s == '\0') { break; }
		map[site].y_offset = atoi(s);
		// this site's offsets were parsed ok
		if (site > loc_max_site) { loc_max_site = site; }
	}
	return make(loc_max_site, map) ? max_site : 0;
}

// all offsets should be based on 0,0 being the upper left increasing down and right
bool wafer_sim::site_info_record::make(int num_sites, const site_map_record* psm)
{
	ASSERT(num_sites <= MAX_SITE_NUM);
	ASSERT(num_sites >= 0);
	ASSERT(psm != NULL);
	max_site = num_sites;
	if (num_sites <= 0) { return FALSE; }

	// note that the opposite extreme starting values ensure these will be oeveridden
	x_min = INT_MAX; // min offset w/ respect to ref in x dimension
	y_min = INT_MAX; // min offset w/ respect to ref in x dimension
	x_max = INT_MIN; // min offset w/ respect to ref in x dimension
	y_max = INT_MIN; // min offset w/ respect to ref in x dimension
	int row_x_min = INT_MAX, row_x_max = INT_MIN;

	// copy the site offsets and find the xy step sizes
	++psm; // skip [0] since min site is 1
	for (int site = 1; site <= max_site; ++site, ++psm)
	{
		site_map[site].x_offset = psm->x_offset;
		site_map[site].y_offset = psm->y_offset;
		if (psm->x_offset > x_max) { x_max = psm->x_offset; }
		if (psm->x_offset < x_min) { x_min = psm->x_offset; }
		if (psm->y_offset > y_max) { y_max = psm->y_offset; }
		if (psm->y_offset < y_min) { y_min = psm->y_offset; }
		// Check one row for width in x dimension. This added complexity handles diagonals.
		if (psm->y_offset == 0)
		{	if (psm->x_offset < row_x_min) { row_x_min = psm->x_offset; }
			if (psm->x_offset > row_x_max) { row_x_max = psm->x_offset; }
		}
	}
	x_size = x_max - x_min + 1; // size of site block in x dimension
	y_size = y_max - y_min + 1; // size of site block in y dimension

	// make sure there was a y==0 row.
	if (!VERIFY(row_x_min <= row_x_max && row_x_max >= 0))
	{	max_site = 0; // mark the object as invalid
		return FALSE;
	}
	// ex: 2x2 box xy step sizes are 2,2: xy offsets could be 0,0 0,1 1,0 1,1
	// ex: 4 site diagonal step xy sizes are 1,4 (not 4,4!): xy offsets could be 0,0 1,1 2,2 3,3
	y_step = y_size;
	x_step = row_x_max - row_x_min + 1;	// width of actual dice locations in x dimension
	return TRUE;
}



// adds to zstr arg, format: "<site>:<x offset>,<y offset>;..."
void wafer_sim::site_info_record::get_site_map(zstr& map_str) const
{
	for (int site = 1; site <= max_site; ++site)
	{	map_str << (site > 1 ? ";" : "") << site << ":"
		        << site_map[site].x_offset << "," << site_map[site].y_offset;
	}
}

void wafer_sim::site_info_record::dump(ostream& ost, int indent)
{
	DUMP_BEGIN(ost, indent, "wafer_sim::site_info_record");
	DUMP(x_step);
	DUMP(y_step);
	DUMP(max_site);
	for (int site = 1; site <= max_site && site <= MAX_SITE_NUM; ++site)
	{	++indent;
		DUMP(site);
		DUMP(site_map[site].x_offset);
		DUMP(site_map[site].y_offset);
		--indent;
	}
	DUMP_END();
}




