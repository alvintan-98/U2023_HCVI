/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2004 ALL RIGHTS RESERVED

Module : auto_response.cxx
Purpose: Utilities for simulating/generating message responses.

Tabs: set at 4 places.

History:
	2001.05.14 - Michael Holman
		-Moved from sim_util.cxx.
	2001.08.03 - Michael Holman
		-Added prev_mtch_str and %P (previous match string) to cvt_special.
		-Added C escape sequence expansion to match and response strings.
		-Moved message string definitions to top of file.
	2001.11.02 - Michael Holman
		-Fixed add_response print-out. Was not necessarily printing everything to the
		 same stream (most was fixed on cerr instread of out()).
	2004.12.16 - Michael Holman
		-Change "boolean" to "bool". Redundant conditionals may remain.
	2007.03.16 - Michael Holman
		-Add case sensitivity option to get/find response functions
	2008.12.09 - Michael Holman
		-Strip end-line comments, wasn't doing this, but many response files have them.
		 So some responses were being parsed incorrectly (getting extra parameters if
		 comments contained commas)

*****************************************************************************************/


#include "auto_response.hxx"
#include "event_timeout.hxx"
#include "debug_goodies.hxx"
#ifndef STD_STREAMS_INCLUDED
#	include <fstream>
#endif
using namespace std;



const char STR_COULD_NOT_OPEN_FILE[]	= "auto_response: Could not open file: ";
const char STR_LOADING_FILE[]			= "auto_response: Loading file: ";
const char STR_ADDING_LIST[]			= "auto_response: Adding list";
const char STR_ADDING_RESPONSE[]		= "\tAdding response: ";



/*****************************************************************************
* *** auto_response ***

    Uses a linked list table to associate send strings with simulated responses.
    The table can be initialized by a text file or a string. The format is the
    same in either case. Each entry is separated by a newline.
    The table can also be built up or added to by using add_response(..).
*****************************************************************************/
auto_response::auto_response()
{
	DBGV_MSG("auto_response::auto_response()");
	init(cerr);
}

auto_response::auto_response(ostream& ost)
{
	DBGV_MSG("auto_response::auto_response(ostream&)");
	init(ost);
}

auto_response::auto_response(const zstr& file_name, ostream& ost)
{
	DBGV_MSG3("auto_response::auto_response(\"", file_name, "\", ostream&)");
	init(ost);
	load_list(file_name);
}

auto_response::auto_response(const char* file_name, ostream& ost)
{
	DBGV_MSG3("auto_response::auto_response(\"", file_name, "\", ostream&)");
	init(ost);
	load_list(file_name);
}

auto_response::auto_response(const auto_response& ar)	// copy constructor
{
	DBGV_MSG("auto_response::auto_response(const auto_response& ar)");
	copy(ar);
}

auto_response& auto_response::operator=(const auto_response& ar) // copy assignment
{
	DBGV_MSG("auto_response::operator=");
	if (this != &ar) // beware of self assignment
	{	delete_list();
		copy(ar);
	}
	return *this;
}

void auto_response::init()
{
	if (!out()) { out(cerr); }
	verbose_flag = false;
	DBG( verbose(true) );
	random.seed_time();
	response_count = 0;
	echo_mode = true;
	special_flag = NOT_SPECIAL;
	protocol = PROT_NONE;
	suffix = '\0';
	response_list_head = 0;
	response_list_tail = 0;
	response_list_find = 0;
	response_list_state = 0;
	add_response("???", "???");	// 1st entry is dummy
	ignore_case_ = true;
	DBGV( dump() );
}

void auto_response::init(ostream& ost)
{
	out(ost);
	init();
}

void auto_response::copy(const auto_response& ar)
{
	response_list_find = ar.response_list_find;
	response_list_state = ar.response_list_state;
	if (!ar.response_list_head) { return; }
	for (response_list_entry *p = ar.response_list_head; p != 0; p = p->next)
	{	add_response(*p);
	}
	DBGV_MSG("auto_response::copy complete");
}

int auto_response::load_list(const char* file_name)
{
	ASSERT(file_name != NULL);
	std::string line;
    ifstream infile(file_name);
	if (!infile.rdbuf()->is_open())
	{	if (is_verbose()) { out() << STR_COULD_NOT_OPEN_FILE << '\"' << file_name << "\"\n"; }
		return 0;
	}
	if (is_verbose()) { out() << STR_LOADING_FILE << '\"' << file_name << "\"\n"; }
	int 	count = 0;
	while (std::getline(infile, line))
	{
        if (add_response(line.c_str())) { ++count; }
    }
	DBG_VAL(count);
	if (count > 0) { echo_mode = false; }
	return count;
}


bool auto_response::add_response(const char* line)
{
	response_list_entry entry(line);
	if (!entry.is_valid()) { return false; } // skip empty/invalid line
	add_response(entry);
	return true;
}

bool auto_response::add_response(const char* mtch_str, const char* resp_str)
{
	response_list_entry entry;
	entry.mtch_str = mtch_str;
	entry.resp_str = resp_str;
	if (!entry.is_valid()) { return false; }
	DBG_MSG4("Adding default entry: mtch_str=", mtch_str, ", resp_str=", resp_str);
	add_response(entry);
	return true;
}

void auto_response::add_response(const response_list_entry& entry)
{
	ASSERT(entry.is_valid());
	if (is_verbose()) {  out() << STR_ADDING_RESPONSE; entry.print(out()) << endl; }
	// add the new entry to the list
	response_list_entry *response_list_new = new response_list_entry;
	*response_list_new = entry;
	response_list_new->next = 0;	// make sure of end-of-list marker

	// convert C escape sequences to chars (i.e. \t to tab)
	response_list_new->mtch_str.compressctl(); // note: /?, /* keep the assoicated '/' character
	response_list_new->resp_str.compressctl();

	if (!response_list_head)
	{	// case where this is the first entry
		response_list_head = response_list_new;
		response_list_find = response_list_head;
	}
	else
	{	response_list_tail->next = response_list_new;
	}
	response_list_tail = response_list_new;
	++response_count;
}

bool auto_response::find_response(const char* mtch_str, size_t data_len)
{
	ASSERT(mtch_str != NULL);
	if (protocol & PROT_REOS && data_len >= 1)
	{	if (mtch_str[data_len-1] == suffix) { --data_len; }
	}
	const size_t CRLF_LEN = 2;
	if (protocol & PROT_RCRLF && data_len >= CRLF_LEN)
	{	if (mtch_str[data_len-1] == '\r' || mtch_str[data_len-1] == '\n') { --data_len; }
		if (mtch_str[data_len-1] == '\r' || mtch_str[data_len-1] == '\n') { --data_len; }
	}
	if (*mtch_str != '\0' && get_count() > 0)
	{
		ASSERT(data_len > 0);
		for (response_list_entry *p = response_list_head->next; p != 0; p = p->next)
		{	if (strequwild(mtch_str, p->mtch_str, data_len, ignore_case()))
			{	// the send string matches. now check if the state is a don't care or match with current state
				if (p->state == 0 || p->state == response_list_state)
				{	DBGV_MSG8("response_list_entry: mtch_str=", mtch_str, ", data_len=", data_len, ", p->mtch_str=", p->mtch_str, ", p->resp_str=", p->resp_str);
					if (p->fixed_num == 0 || p->count < p->fixed_num)
					{
						if (p->mode == FIXED_TRIES) { ++p->count; } // bump the fixed rate counter
						if (random.chk_rand_percent(p->rand_rate))
						{	// its a hit
							if (p->next_state != DFLT_NEXT_STATE)
							{	response_list_state = p->next_state; // set the state for the next lookup
							}
							response_list_find = p;
							if (p->mode == FIXED_HITS) { ++p->count; } // bump the fixed rate counter
							return true;
						}
					}
					p->count = 0;	// reset the fixed rate counter
				}
			}
		} // for
	} // if *mtch_str
	response_list_find = get_default_response_ptr(); // the default (dummy)
	DBG_MSG5("Entry \"", mtch_str, "\" not found. State=", response_list_state, ". Returning default.");
	return false;
}

const char*	auto_response::get_response(const char* mtch_str, size_t data_len, const char* dflt_val)
{
	ASSERT(mtch_str != NULL);
	const char* str;
	if (echo_mode)
	{	set_response(mtch_str);
		str = mtch_str;
	}
	else
	{
		if (data_len == 0 || data_len == NPOS) { data_len = strlen(mtch_str); }
		if (!find_response(mtch_str, data_len))
		{	DBGV_MSG("Not found");
			DBG_ASSERT(is_default_response());
			if (dflt_val) { set_default_response(dflt_val); }	// overwrite the dummy resp_str value
		}
		s_sleep(response_list_find->delay);
		str = cvt_special(mtch_str, response_list_find->resp_str.c_str());
	}
	if (!strstri(response_list_find->actn_str, "invisible"))
	{	prev_mtch_str = mtch_str;
	}
	DBGV_VAL(str);
	return str;
}

void auto_response::set_protocol(const char* prot_str)
{
	protocol = PROT_NONE;
	if (strstri(prot_str, "P849"))     { protocol |= PROT_P849; }
	if (strstri(prot_str, "REOS"))     { protocol |= PROT_REOS; }
	if (strstri(prot_str, "AEOS"))     { protocol |= PROT_AEOS; }
	if (!(protocol & (PROT_REOS | PROT_AEOS)))
	{	if (strstri(prot_str, "EOS"))  { protocol |= (PROT_REOS | PROT_AEOS); }
	}
	if (strstri(prot_str, "RCRLF"))    { protocol |= PROT_RCRLF; }
	if (strstri(prot_str, "ACRLF"))    { protocol |= PROT_ACRLF; }
	if (!(protocol & (PROT_RCRLF | PROT_ACRLF)))
	{	if (strstri(prot_str, "CRLF")) { protocol |= (PROT_RCRLF | PROT_ACRLF); }
	}
	DBG_VALX(protocol);
}


void auto_response::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, "auto_response");
	DUMP(response_count);
	DUMP_BOOL(echo_mode);
	DUMP_BOOL(verbose_flag);
	DUMP(special_flag);
	DUMP_HEX(protocol);
	DUMP(suffix);
	DUMP_STR(special_resp_str.c_str());
	DUMP_STR(prev_mtch_str.c_str());
	DUMP(response_list_head);
	DUMP(response_list_tail);
	DUMP(response_list_find);
	DUMP(response_list_state);
	for (response_list_entry *p = response_list_head; p != 0; p = p->next)
	{	p->dump(ost, indent+1);
	}
	DUMP_END();
}

void auto_response::delete_list()
{
	for (response_list_entry *p = response_list_head; p != 0; p = response_list_head)
	{	response_list_head = p->next;
		delete p;
	}
	response_list_find = 0;
	response_list_state = 0;
	response_count = 0;
	return;
}

const char* auto_response::cvt_special(const char* mtch_str, const char* resp_str)
{
	if (*resp_str != SPECIAL_RESPONSE_INTRO_CHAR)
	{	// its not a special command
		if (*resp_str == '\0') { return resp_str; } // empty string

		if (!(protocol & (PROT_P849 | PROT_ACRLF | PROT_AEOS)))
		{
			special_flag = NOT_SPECIAL;
			return resp_str;
		}

		special_resp_str.erase();
		special_flag = SPECIAL;
		// prefix
		if (protocol & PROT_P849)
		{	special_resp_str << (char)ENQ << (char)STX;
		}
		// body
		special_resp_str << resp_str;
		// suffixes
		if (protocol & PROT_ACRLF)
		{	special_resp_str << resp_str << "\r\n";
		}
		if (protocol & PROT_AEOS)
		{	special_resp_str << suffix;
		}
		if (protocol & PROT_P849)
		{	special_resp_str << (char)ETX;
		}
		return special_resp_str.c_str();
	}

	special_flag = SPECIAL;
	++resp_str;	// move past the introducer character
	const char* str = resp_str;
	DBGV_MSG3("Found a special command: \"", str, "\"");
	if (strmatchi(str, "ECHO"))
	{	// echo back the current command recieved
		special_resp_str.reset();
		while (*str != '\0' && *str != ':') { ++str; }
		if (*str == ':')
		{	for (++str ; *str != '\0'; ++str)
			{
				if (*str != '%' || *(++str) == '%') // copy plain chars, "%%"='%' depends on short circuit eval
				{	special_resp_str << *str;
				}
				else
				{	// there was a format specifier '%'
					switch (*str)
					{
						case 'r':	// remaining (non-matching) portion of received str
							special_resp_str << (mtch_str + get_match_len());
							break;
						case 'm':	// matching portion of received str
							special_resp_str.put(mtch_str, get_match_len());
							break;
						case 'R':	// entire received str
							special_resp_str << mtch_str;
							break;
						case 'P':	// entire previous received str
							special_resp_str << prev_mtch_str;
							break;
						default:
							break;
					}
				}
			}
		}
	} // if strmatchi
	else
	{	// no match locally, its an extra-special response
		// ...locally unsupported special operations.
		DBGV_MSG("Its extra-special!");
		special_flag = EXTRA_SPECIAL;
		return resp_str;
	}
	return special_resp_str.c_str();
}


// --- auto_response::response_list_entry ---

auto_response::response_list_entry::response_list_entry()
{
	init();
}

auto_response::response_list_entry::response_list_entry(const char* line)
{
	ASSERT(line != NULL);
	if (*line == '#') { return; } // skip comment lines
	zstr buf = line;

	buf.skiptoken('"');
	buf.parse(mtch_str, '"');
	buf.skiptoken(',');

	buf.skiptoken('"');
	buf.parse(resp_str, '"');
	buf.skiptoken(',');

	size_t posq = buf.find('"');
	size_t posh = buf.find('#');
	if (posh < posq)
	{	// remove end-line comment (which may contain quotes)
		buf.truncate(posh);
	}

	buf.skiptoken('"');
	buf.parse(actn_str, '"');

	// strip end-line comments
	buf.truncate(buf.find('#'));

	actn_str.prunews();
	buf.skiptoken(',');

	// parse the remaining values
	zstr str;

	buf.parse(str, ',');
	fixed_num = atoi(str);
	mode = fixed_num >= 0 ? FIXED_TRIES : FIXED_HITS;
	fixed_num = abs(fixed_num);
	count = 0;

	buf.parse(str, ',');
	rand_rate = atof(str);
	if (rand_rate <= 0 || rand_rate > 100.0) { rand_rate = 100.0; }

	buf.parse(str, ',');
	state = atoi(str);

	buf.parse(str, ',');
	next_state = atoi(str);

	buf.parse(str, ',');
	delay = atof(str);
	if (delay < 0.0) { delay = 0.0; }
}

void auto_response::response_list_entry::init()
{
	mtch_str.reset();
	resp_str.reset();
	actn_str.reset();
	mode		 = FIXED_TRIES;
	count		 = 0;
	fixed_num	 = 0;
	rand_rate	 = 100.0;
	state		 = 0;
	next_state   = 0;
	delay		 = 0.0;
	next		 = 0;
}

void auto_response::response_list_entry::fixup()
{
	ASSERT(delay > 0);
	mode = fixed_num >= 0 ? FIXED_TRIES : FIXED_HITS;
	count = 0;
	fixed_num = abs(fixed_num);
	if (rand_rate == 0) { rand_rate = 100.0; }
	next = 0;
}

bool auto_response::response_list_entry::verify() const
{
	if (mtch_str.empty()) { return false; }
	if (mode != FIXED_TRIES || mode != FIXED_HITS) { return false; }
	if (fixed_num < 0) { return false; }
	if (rand_rate < 0.0 || rand_rate > 100.0) { return false; }
	if (delay < 0) { return false; }
	return true;
}

bool auto_response::response_list_entry::is_valid() const
{	return (!mtch_str.empty()) ? true : false;
}

ostream& auto_response::response_list_entry::print(ostream& ost) const
{
	ost << "\"" << mtch_str << "\", \"" << resp_str << "\", \"" << actn_str << "\", "
	    << fixed_num << ", " << rand_rate << ", " << state << ", " << next_state << ", " << delay
		<< " - FIXED_" << (mode == FIXED_TRIES ? "TRIES" : "HITS");
	return ost;
}

void auto_response::response_list_entry::dump(ostream& ost, int indent) const
{
	DUMP_BEGIN(ost, indent, "response_list_entry");
	DUMP_STR(mtch_str.c_str());
	DUMP_STR(resp_str.c_str());
	DUMP_STR(actn_str);
	DUMP(mode);
	DUMP(count);
	DUMP(fixed_num);
	DUMP(rand_rate);
	DUMP(state);
	DUMP(next_state);
	DUMP(delay);
	DUMP(next);
	DUMP_END();
}


