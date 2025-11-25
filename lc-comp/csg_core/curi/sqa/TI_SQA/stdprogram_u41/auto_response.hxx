 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : auto_response.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 05/04/06 12:28:11
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.auto_response.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  auto_response.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     02/26/04    First TI release of auto_response    ***/
/***  dvo   1.2     05/04/06    Linux compile updates                ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Copyright (C) LTX Corp. 2001 ALL RIGHTS RESERVED

  Module : auto_response.hxx
  Purpose: Utilities for simulating/generating message responses.

  Tabs: set at 4 places.

  History:
	2001.05.14 - Michael Holman
		-Moved from sim_util.hxx.
	2001.08.03 - Michael Holman
		-Added prev_mtch_str.
		-Added C escape sequence expansion to match and response strings.
		-Added get_response(char, const char*).
		-Fixed some comments.
	2001.09.18 - Michael Holman
		-Added functions set_protocol, set_suffix, get_suffix and support for P849
		 slave protocol, as well as appending or stripping a definable EOS character
		 or CR/LF pair.
		-Implemented get_response(char, const char*) as part of P849 protocol.
		-Improved setting of default response via access functions.
	2003.11.18 - Michael Holman
		-Fixup includes.

*****************************************************************************************/


#ifndef _AUTO_RESPONSE_HXX_ 
#define _AUTO_RESPONSE_HXX_ 

#include <mtplib/ev_iostream.hxx>	// for ostream
#include <stdio.h>		// for FILE in DebugDump
#include "std_globs.hxx"
#include "debug_goodies.hxx"
#include "zstr.hxx"
#include "randomizer.hxx"



/*****************************************************************************
* *** auto_response ***

    Uses a linked list table to associate mtch strings with simulated responses.
    The table can be initialized by a text file or a string. The format is the
    same in either case. Each entry is separated by a newline.
    The table can also be built up or added to by using add_response(..).
    Entry format:
         syntax:  "<mtch_str>", "<resp_str>", "actn_str", fixed_num, rand_rate, state, next_state, delay\n
             where:
                 mtch_str   = The string to match against. The match is case
                              insensitive and continues only up to the length
                              of mtch_str.
                 resp_str   = The string to return when a match is made.
                 actn_str   = String to be used to specify application-specific actions.
                 fixed_num  = The number of consecutive times to return the
                              entry's response. 0=dont care (always active).
                              If >0 mode=FIXED_TRIES; if <0 mode=FIXED_HITS.
                 rand_rate  = The random percentage rate that the entry will be
                              used (contingent on fixed_num). 0=100%.
                 state      = The state the list must be in for the entry to be
                              used (0 means ignore list state).
                 next_state = The state the list will go to when the entry is used.
				 delay		= The time in seconds before an initial get_response call (with
				 			  lookup) returns. get_response() does not have this delay.
            Comment lines are indicated by a '#' as the first non-whitespace character.
        Example: "YOUOK?", "IMOK", 0, 100.0, 0, 0, 0\n
        Only mtch_str and resp_str are required; the others default to: 0,100,0,0,0.

    A match is made by going through the list and comparing the specified string
    to the mtch_str of the list entries. The string comparison is case-insensitive
    and supports wild card characters. This is so that messages that vary can be
	matched. For example, a list entry with a mtch_str of "BIN*" will match both
    messages "BIN 5,3" and "BIN 2,6". If the strings match the current list state
    is checked against the required state for the entry. If the list entry state
    is not the same or 0 then the entry does not match and the search continues.
    If it does match the list state is set to the next_state specified in the
    entry. In this way the mechanism provides a way of changing as various
    matches are made. Multiple entries can exist using the same mtch_str, but
    with different state requirements. By setting the number of consecutive
    responses and by using the random rate complex sequences can be developed.
	If echo_mode is true (set_echo(TRUE)) then get_response(mtch_str) will
	return mtch_str as the response.
	The mtch_str uses wildcards '?' and '*'. These must be escaped with the '\'
	character to match literals (also use "\\" for "\").

	Protocols:
	A message with P849, EOS and CRLF would be framed like this:
		handshake+<STX>message<CR><LF><eos><ETX>

	Limitiations:
*****************************************************************************/
class auto_response
{
public:
					auto_response();
					auto_response(ostream& ost);
					auto_response(const zstr& file_name, ostream& ost = cerr);
					auto_response(const char* file_name, ostream& ost = cerr);
					auto_response(const auto_response&);	// copy constructor
	auto_response&	operator=(const auto_response&); 		// copy assignment
	virtual			~auto_response()
					{	delete_list();
					}
	void			copy(const auto_response& ar);
	
	// random number generator
	randomizer&		get_randomizer()			{ return random; }

	enum
	{
		// FIXED_TRIES & FIXED_HITS operate the same if the rand_rate is 100
		FIXED_TRIES, 	// do a fixed number of attempts which may match depending on rand
		FIXED_HITS,		// do a fixed number of hits which may miss before the count is full depending on rand
		NOT_SPECIAL 	= 0,	// normal fixed text response
		SPECIAL 		= 1,	// built-in special response
		EXTRA_SPECIAL 	= 2,	// had special response intro char but not locally recognized
		SPECIAL_RESPONSE_INTRO_CHAR = '@',
		DFLT_NEXT_STATE = 0,	// don't care, cannot change to this state using table
		RECORD_BUF_SIZE = 256
	};

	enum
	{
		PROT_NONE 		= 0,
		PROT_REOS 		= 0x01, 	// strip terminating eos char from match string
		PROT_AEOS 		= 0x02, 	// append eos char to response
		PROT_EOS 		= PROT_REOS | PROT_AEOS,
		PROT_RCRLF 		= 0x10, 	// strip terminating CR/LF
		PROT_ACRLF 		= 0x20, 	// append terminating CR/LF
		PROT_P849 		= 0x100,	// P849 protocol: handshake+<STX>message<ETX>
		DFLT_PROTOCOL 	= PROT_NONE,
		DFLT_EOS 		= '\n',
		ENQ 			= 0x05,
		ACK 			= 0x06,
		NAK 			= 0x15,
		STX 			= 0x02,
		ETX 			= 0x03
	};
	// linked list structure for auto response
	// mtch_str is the data sent out and is used as the key to look up a matching entry.
	// resp_str sets the response to be used when there is a match.
	// fixed_num sets the number of consecutive times to return the entry's response.
	// rand_rate sets the random percentage of times the entry will be used (contingent on fixed_num).
	// state sets the state the list must be in for the entry to be used (0 means ignore list state).
	// next_state sets the state the list will go to when the entry is used.
	// delay is the time to sleep before returning
	struct response_list_entry
	{
							response_list_entry();
							response_list_entry(const char* line);
		virtual 			~response_list_entry() {}
		void				init();
		void				fixup();
		bool				verify() const;
		bool				is_valid() const;
		ostream&			print(ostream& ost = cerr) const;
		virtual void		dump(ostream& ost = cerr, int indent = 0) const;

		zstr				mtch_str;	// match against this
		zstr				resp_str;	// response string
		zstr				actn_str;	// action
		int					mode;
		int					count;
		int					fixed_num;
		double				rand_rate;
		int					state;
		int					next_state;
		float				delay;
		response_list_entry *next;
	};

	// Reads a file of entries separated by newlines and adds them to the auto-response list.
	// See entry format example.
	// Returns the number of entries added (0 if the file failed to open).
	int				load_list(const char* file_name);
	int				load_list(const zstr& file_name)
	{	return load_list(file_name.c_str());
	}
	// Takes a string of entries separated by newlines and builds the auto-response list.
	// See entry format example.
	// Returns the number of entries added.
	int				add_list(const char* cfg_str);
	int				add_list(const zstr& cfg_str)
	{	return add_list(cfg_str.c_str());
	}
	// Parses line & calls add_response(const response_list_entry&).
	// See entry format example.
	// Returns TRUE if line was successfully parsed & entry added (FALSE if error or comment line).
	bool			add_response(const char* line);
	bool			add_response(const zstr& line) { return add_response(line.c_str()); }
	// Adds a default entry (except for mtch_str & resp_str all values are defaulted).
	bool			add_response(const char* mtch_str, const char* resp_str);
	bool			add_response(const zstr& mtch_str, const zstr& resp_str)
	{	return add_response(mtch_str.c_str(), resp_str.c_str());
	}
	// Adds a response based on definition in the structure
	void			add_response(const response_list_entry& entry);
	// Return response based on mtch_str. Returns dflt_val if the list does not exist or the mtch string
	// does not match any in the list.
	// A match is made only up to the shorter of the mtch_str and the stored mtch_str in the entry.
	const char*		get_response(const char* mtch_str, size_t data_len, const char* dflt_val);
	const char*		get_response(const zstr& mtch_str, const char* dflt_val)
	{	return get_response(mtch_str, mtch_str.size(), dflt_val);
	}
	const char*		get_response(const char* mtch_str, const char* dflt_val)
	{	return get_response(mtch_str, strlen(mtch_str), dflt_val);
	}
	// Get response for single char. In P849 protocol it will return the appropriate responses
	// for the special characters ENQ->ACK etc.
	const char*		get_response(char mtch_chr, const char* dflt_val);
	// Use these after already finding a response
	boolean 		is_response()				const { return is_response_found(); } // alias
	boolean 		is_response_found() 		const { return response_list_find && !is_default_response() ? TRUE : FALSE; }
	bool			is_special()                const { return special_flag == SPECIAL ? TRUE : FALSE; }
	bool			is_extra_special()          const { return special_flag == EXTRA_SPECIAL ? TRUE : FALSE; }
	const char*		get_response(const char* dflt_val); // default if nothing has been found
	size_t			get_response_len();
	const zstr&		get_response_str()			const { return get_response().resp_str; }
	const zstr&		get_action_str()			const { return get_response().actn_str; }
	// current response only updated after successful find
	const response_list_entry&	get_response()  const { return *response_list_find; }
	// returns TRUE if found, else returns FALSE & get_response() will return the dummy
	boolean 		find_response(const char* mtch_str, size_t data_len);
	boolean 		find_response(const zstr& mtch_str)
	{	return find_response(mtch_str, mtch_str.size());
	}
	boolean 		find_response(const char* mtch_str)
	{	return find_response(mtch_str, strlen(mtch_str));
	}
	// force the response (uses the default response (dummy))
	void			set_response(const char* s)       { set_default_response(s); use_default_response(); }
	void			set_response(const zstr& s)       { set_default_response(s); use_default_response(); }
	void			set_response(char c)			  { set_default_response(c); use_default_response(); }
	// The head of the linked list is always present and is used as the default (dummy)
	// response. It is set to the dflt_val string when a get_response call fails to find
	// the match string. In such cases the response_list_find pointer is set to point to
	// the default response (response_list_head).
	boolean 		is_default_response()		const { return response_list_find && response_list_find == response_list_head ? TRUE : FALSE; }
	const response_list_entry& get_default_response()  const { return *response_list_head; }
	response_list_entry& get_default_response()       { return *response_list_head; }
	void			set_default_response(const char* s) { response_list_head->resp_str = s ? s : "???"; }
	void			set_default_response(const zstr& s) { response_list_head->resp_str = s; }
	void			set_default_response(char c)	  { response_list_head->resp_str = c; }
	void			use_default_response()       	  { response_list_find = response_list_head; }

	const response_list_entry*	get_list()      const { return response_list_head; }
	int 			get_state()	                const { return response_list_state; }
	void 			set_state(int state)	          { response_list_state = state; }
	bool			is_loaded()                 const { return get_count() > 0 ? TRUE : FALSE; }
	int				get_count()                 const { return response_count-1; } // don't count default
	bool			is_echo()                   const { return echo_mode; }
	void			echo(bool b)                      { echo_mode = b; if (!b) { set_default_response("???"); }}
	bool			is_verbose()               	const { return verbose_flag; }
	void			verbose(bool b)               	  { verbose_flag = b; }
	size_t			get_match_len() 				  { return get_response().mtch_str.size(); }
	void			reset();
	void			delete_list();
	// Accepts a string containing one or more of: "P849", "ACRLF", "RCRLF", "AEOS", "REOS"
	void			set_protocol(const char* prot_str);
	void			set_suffix(char c)	{ suffix = c; } // EOS char appended to end of messages
	char			get_suffix() const	{ return suffix; }
	// convert special response strings
	const char* 	cvt_special(const char* mtch_str, const char* resp_str);

	void			init(); // sets out stream to cerr if it is not already set
	void			init(ostream& ost);
	void			out(ostream& ost) { pout = &ost; } // sets the message output stream
	ostream&		out() { return *pout; }
	virtual void	dump(ostream& ost = cerr, int indent = 0);
	virtual void	DebugDump(FILE *fout = stderr, int indent = 0) { dump( cerr, indent); }

private:
	response_list_entry*	get_default_response_ptr()	{ return response_list_head; }

	int					response_count;
	bool				echo_mode;	// if true, simply echo back the match string
	bool				verbose_flag;
	int 				special_flag;
	unsigned			protocol;
	char 				suffix;
	zstr				special_resp_str;
	zstr				prev_mtch_str;
	randomizer			random;
	response_list_entry *response_list_head;
	response_list_entry *response_list_tail;
	response_list_entry *response_list_find;
	int 				response_list_state;
	ostream*			pout;
}; // auto_response


inline ostream& operator << (ostream& ost, const auto_response& ar)
{	return ar.get_response().print(ost);
}


#endif // _AUTO_RESPONSE_HXX_
