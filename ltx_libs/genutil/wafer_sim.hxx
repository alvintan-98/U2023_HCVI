/*****************************************************************************************

Copyright (C) LTX Corp. 2001-2005 ALL RIGHTS RESERVED

Module : wafer_sim.hxx
Purpose: Wafer probing simulation code.

History:
	2001.03.26 - Michael Holman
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

Limitations:

******************************************************************************************
Sample wafer map file for wafer_sim class:

lot: LotIdString
loop: <loop count>
site_map: <site>:<x offset>,<y offset>;...
wafer: WaferIdString
# top-left x,y is 0,0
. . . . . . 0 0 0 0 0 0 0 0 0 . . . . . .
. . . . 0 0 0 3 3 2 2 3 3 0 0 0 0 . . . .
. . . 0 0 3 3 3 3 3 3 1 1 1 1 0 0 0 . . .
. . 0 1 3 2 1 1 1 1 1 2 2 2 2 2 0 0 0 . .
. 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 0 0 0 .
. 0 3 2 1 1 1 1 1 1 1 1 1 1 1 1 1 2 3 0 .
0 2 1 1 1 1 9 9 1 1 1 1 1 1 1 1 1 1 1 3 0
0 1 2 2 1 1 1 1 1 1 1 1 1 1 1 1 1 1 3 1 0
0 3 2 2 1 1 8 1 1 1 1 1 1 1 1 1 1 1 1 1 0
0 2 1 1 1 1 1 1 1 - - - 1 1 1 5 1 2 1 3 0
0 2 1 2 1 1 1 1 1 - - - 1 1 1 1 1 2 1 3 0
0 3 1 3 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 0
0 3 1 1 1 s 1 1 1 S 1 1 1 F 1 1 1 1 3 1 0
0 3 1 1 1 s 1 1 1 1 1 1 1 1 1 1 1 a 4 0 0
. 0 2 1 1 1 1 1 1 1 1 1 1 1 1 1 1 J 0 0 .
. 0 0 3 1 1 1 1 1 1 1 1 1 1 1 1 1 7 0 0 .
. . 0 3 3 1 6 1 1 1 1 1 1 1 2 1 0 0 0 . .
. . . 0 3 3 1 . 1 1 1 1 3 3 2 0 0 0 . . .
. . . . 0 0 7 1 1 7 6 1 1 1 0 0 0 . . . .
. . . . . . 0 0 0 0 0 0 0 0 0 . . . . . .
# bottom-right x,y is x_dim-1,y_dim-1

*****************************************************************************************/


#ifndef WAFER_SIM_HXX
#define WAFER_SIM_HXX

#ifndef STD_STREAMS_INCLUDED
#	include <iostream>
	using std::cerr;
	using std::ostream;
#endif
#include "zstr.hxx"
#include "include/debug_goodies.hxx"



/*****************************************************************************
* *** binning aliases ***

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

enum // bin numbers
{
	NOT_A_BIN		= -99,
	RESET_BIN		= -1,
	OPEN_BIN		= -2,
	SHORT_BIN		= -3,
	NON_DICE_BIN	= -4,
	ANY_BIN 		= -5,
	MIN_BIN 		= -5,
	MAX_EXPLICIT_BIN= 35,
	BIN_RANGE_SIZE	= 10,
	NUM_BIN_RANGES	= 10,
	MAX_BIN = BIN_RANGE_SIZE*NUM_BIN_RANGES,
	NUM_OF_BINS 	= MAX_BIN - MIN_BIN,

	// alias specified actions
	ALIAS_ACT_NONE	= 0,
	ALIAS_ACT_STOP	= 1,
	ALIAS_ACT_JAM	= 2,
	ALIAS_ACT_ERR	= 3,
	ALIAS_ACT_DELAY = 4,
	ALIAS_ACT_RDELAY= 5,
	ALIAS_ACT_VAL_JAM1 = 1,
	ALIAS_ACT_VAL_JAM2 = 2,
	ALIAS_ACT_VAL_JAM3 = 3,
	ALIAS_ACT_VAL_JAM4 = 4,
	ALIAS_ACT_VAL_JAM5 = 5,
	ALIAS_ACT_VAL_ERR1 = 1,
	ALIAS_ACT_VAL_ERR2 = 2,
	ALIAS_ACT_VAL_DELAY1 = 1,
	ALIAS_ACT_VAL_DELAY2 = 2,
	ALIAS_ACT_VAL_DELAY5 = 5
};


const char PLACE_HOLDER_ALIAS = '.';


const int default_passing_bin_list[] = { 1, 2, 3, 4, 5, NOT_A_BIN };


// TRUE if it is an action alias rather than a bin number alias
bool is_action_bin_alias(char alias);

// get the action enum & associated value specified by an alias char (see table)
int get_bin_alias_action(char alias, int& value_rtn);



/*****************************************************************************
* *** wafer_sim ***

	Simulates a wafer probing operation by reading a wafer map consisting of
	bin alias characters. These bin aliases relate to bin numbers.
	The probing simulation keeps track of the reference X and Y coordinates.
	From the reference coordinates, the indidual site coordinates can be
	determined using the X and Y offsets defined for each site. The site
	offsets are defined in a site map. Any type of site map may be defined
	as long as the sites are contiguous in some way. Examples are horizontal,
	vertical, or diagonal lines (of 1 or more dice in depth), and rectangles.
	The set_site_map accepts a string to define the site map. The index function
	is used to move the reference coordinate. This is done via an intelligent
	algorithm so that the wafer edges are located and the maximum number of
	sites are placed on wafer without missing any dice locations.

	When reading the wafer map file, several directives are supported.
	They are followed by a colon (:) and are not case sensitive. Unrecognized
	directives are ignored.
		wafer: <wafer id string>
			Stores the id string; query: wafer_id()
		lot: <lot id string>
			Stores the id string; query: lot_id()
		site_map: <site>:<x offset>,<y offset>;... example: 1:0,0;2:0,-1
			Builds the site map by calling set_site_map()
		pass_bins: <bin>|<fr bin>-[<to bin>],... example: 1,2,3-6,9,30-
			Builds the passing bin list
		loop: <count>
			Sets the lot loop count. The lot will be processed this number of times.
*****************************************************************************/
class wafer_sim
{
public:
				wafer_sim(ostream& ost = cerr);
				wafer_sim(const char* file_name, ostream& ost = cerr);
	virtual 	~wafer_sim();

	enum
	{
		FIXED_BIN,
		RAND_BIN,
		MAX_SITE_NUM = 255
	};
	enum // wafer state
	{	// do not change w/o also changing lot_state_str
		// lot_state_str returns exact string representations of these enums
		NO_WAFERS,
		WAFER_LOAD,
		START_OF_LOT,
		PROBING,
		END_OF_WAFER,
		END_OF_LOT,
		STOP_PROBING,
		END_OF_STATE_LIST	// add nothing after this
	};	// do not change w/o also changing lot_state_str


	struct site_map_record
	{
		int					x_offset;
		int					y_offset;
	};

	struct site_info_record
	{
		// yes you really need all of these to allow for things like negative offsets,
		// diagonals, sampling, or the reference location being in places other than a corner
		int					x_step; // size of index step (site map) in x dimension
		int					y_step; // size of index step (site map) in y dimension
		int					x_size; // size of site block in x dimension
		int					y_size; // size of site block in y dimension
		int					x_min;  // min offset w/ respect to ref in x dimension
		int					y_min;  // min offset w/ respect to ref in y dimension
		int					x_max;  // max offset w/ respect to ref in x dimension
		int					y_max;  // max offset w/ respect to ref in y dimension
		int 				max_site;
		site_map_record 	site_map[MAX_SITE_NUM+1];

		site_info_record();
		int 				x_offset(int site)	const	{ return (site > 0 && site <= max_site) ? site_map[site].x_offset : 0; }
		int 				y_offset(int site)	const	{ return (site > 0 && site <= max_site) ? site_map[site].y_offset : 0; }
		int					make(const char* map_str); // returns number of sites defined
		bool				make(int num_sites, const site_map_record* psm);
		void				get_site_map(zstr& map_str) const;
		int 				block_sites()		const	{ return x_size * y_size; } // possible max sites given size of block
		virtual void		dump(ostream& ost = cerr, int indent = 0);
	};

	// linked list structure for wafer
	struct wafer_map
	{
		zstr				lot_id_str;
		zstr				id_str;
		zstr				dice;	// wafer alias char buffer (linear but accessed as 2-D array)
		int 				dice_count;
		int					x_pos;	// current (reference) x position
		int					y_pos;	// current (reference) y position
		int					x_dim;	// absolute overall dimension including spacer chars '.'
		int					y_dim;	// absolute overall dimension including spacer chars '.'
		int					x_first;// first (reference) x position
		int					y_first;// first (reference) y position
		int					x_step;	// current step size and direction (signed)
		wafer_sim			*wsim;
		wafer_map*			next;

							wafer_map(wafer_sim* ws, const char* id = "");
		virtual 			~wafer_map() {}
		bool				add_row(const char* line);

		const site_info_record&	get_site_info() 	const	{ return wsim->get_site_info(); }
		int 				site_x_pos(int site)	const 	{ return x_pos+get_site_info().x_offset(site); }
		int 				site_y_pos(int site) 	const	{ return y_pos+get_site_info().y_offset(site); }
		char				die_alias(int x, int y) const	{ return (x >= 0 && x < x_dim && y >= 0 && y < y_dim) ? dice.at(x + y*x_dim) : PLACE_HOLDER_ALIAS; }
		char				die_alias(int site) 	const;
		bool				on_wafer(int site)  	const;
		bool				on_wafer()  			const;
		int 				sites_on_wafer()		const;
		unsigned int		binary_map_sites_on_wafer() const; // bitmap of sites; 1=on wafer; LSB=site 1
		int 				die_location(int site) const; // x+y*x_dim
		void				map_dice_being_probed(int* map, size_t mapsize = MAX_SITE_NUM+1) const;
		void				home(); // goto home position
		bool				find_left_edge();  // search for edge of wafer from current position; TRUE if found
		bool				find_right_edge(); // search for edge of wafer from current position; TRUE if found
		bool				index();	// move the probing location one step
		bool				index_y();	// move the y position (called by index())
		bool				is_valid()				const	{ return (bool)(x_dim > 0 && y_dim > 0); }
		bool				is_valid_die(char alias)const	{ return (bool)(alias != PLACE_HOLDER_ALIAS); }
		ostream&			out() { return wsim->out(); }
		virtual void		dump(ostream& ost = cerr, int indent = 0);
	private:
		int 				compare_dicemaps(int* refmap, int* newmap, size_t mapsize = MAX_SITE_NUM+1) const;
		wafer_map() {} // no default instance
	};

	// Returns the number of wafers added (0 if the file failed to open).
	int				load_list(const char* file_name);
	// Select a wafer by index from the list of loaded wafers
	void			select_wafer(unsigned n);
	// Start lot (do after all load_list() calls & prior to calling start_wafer()).
	// Returns FALSE if no wafers.
	bool	 		start_lot();
	// Start wafer probing (do after start_lot() & prior to calling index()).
	// At then end of wafer the state will be END_OF_WAFER. If there are no more
	// wafers in the lot start_wafer will set the state to END_OF_LOT and return FALSE.
	// Also returns FALSE if the wafer cannot be started from the current state; that
	// is anything other than: START_OF_LOT, END_OF_WAFER, or PROBING.
	bool	 		start_wafer();
	// Step to the next location on the wafer. If at end of wafer, returns FALSE and
	// sets the state to END_OF_WAFER.
	bool	 		index();
	// End lot. Returns FALSE if no wafers, already at end of lot or stopped. Otherwise,
	// sets the state to END_OF_LOT.
	bool	 		end_lot();
	// Stop probing. Returns FALSE if no wafers, at end of lot or stopped. Otherwise,
	// sets the state to STOP_PROBING.
	bool	 		stop();
	// Resume probing. Returns FALSE if no wafers, at end of lot or not stopped. Otherwise,
	// sets the state to the previous state when a stop occured.
	bool	 		resume();

	bool	 		is_valid()          const	{ return (is_wafer() && wafer().is_valid() && site_info.max_site > 0) ? TRUE : FALSE; }
	bool	 		is_done()           const	{ return (is_end_of_lot() && lot_loop_count() == lot_loop_total()) ? TRUE : FALSE; }
	int 			lot_loop_total() 	const	{ return times_to_loop; }	// times to loop through the lot
	int 			lot_loop_count() 	const	{ return loop_count; }	// current interation of loop through the lot
	int 			lot_state() 		const	{ return state; } // see enum (NO_WAFERS etc.)
	const char*		lot_state_str() 	const;
	unsigned 	 	wafer_count()   	const	{ return !dummy_flag ? wafer_list_size : 0; } // count of wafers in lot
	unsigned 	 	wafer_number()  	const	{ return wafer_index; } 	// wafer number being probed in lot
	bool 			is_end_of_wafer() 	const	{ return (bool)(state == END_OF_WAFER); }
	bool 			is_end_of_lot() 	const	{ return (bool)(state == END_OF_LOT); }
	bool 			is_probing() 		const	{ return (bool)(state == PROBING); }
	bool	 		is_wafer()          const;	// is a wafer loaded (other than dummy)
	// lot id string specified by "lot:" directive
	const zstr&	 	lot_id()			const	{ return wafer().lot_id_str; }
	// wafer id string specified by "wafer:" directive
	const zstr&	 	wafer_id()			const	{ return wafer().id_str; }
	bool	 		on_wafer()			const	{ return is_probing() ? wafer().on_wafer() : FALSE; }		// TRUE if any sites on wafer
	bool	 		on_wafer(int site)	const	{ return is_probing() ? wafer().on_wafer(site) : FALSE; }	// TRUE if specified site on wafer
	int	 			sites_on_wafer()	const	{ return is_probing() ? wafer().sites_on_wafer() : 0; } 	// number of sites on wafer
	// bitmap of sites; 1=on wafer; LSB=site 1
	unsigned int	binary_map_sites_on_wafer() const	{ return is_probing() ? wafer().binary_map_sites_on_wafer() : 0L; }
	int 	 		sites_count()	    const	{ return site_info.max_site; }	// total number of sites
	int 			dice_count() 		const	{ return wafer().dice_count; }	// number of valid dice on wafer
	int 			die_location(int site) const{ return wafer().die_location(site); } // x+y*x_dim
	int 			x_dim() 			const	{ return wafer().x_dim; } // X dimension of wafer
	int 			y_dim() 			const	{ return wafer().y_dim; } // Y dimension of wafer
	int 			x_pos() 			const	{ return wafer().x_pos; } // reference X probe position
	int 			y_pos() 			const	{ return wafer().y_pos; } // reference Y probe position
	int 			x_first() 			const	{ return wafer().x_first; } // first X position on wafer with a die
	int 			y_first() 			const	{ return wafer().y_first; } // first Y position on wafer with a die
	int 	 		x_offset(int site) 	const	{ return site_info.x_offset(site); }	// site X offset from reference position
	int 	 		y_offset(int site) 	const	{ return site_info.y_offset(site); }	// site Y offset from reference position
	int 			x_pos(int site) 	const   { return wafer().site_x_pos(site); }	// site X position (reference + offset)
	int 			y_pos(int site) 	const   { return wafer().site_y_pos(site); }	// site Y position (reference + offset)
	char			die_alias(int x, int y) const	{ return wafer().die_alias(x, y); } // bin alias for this coord
	char			die_alias(int site) const	{ return wafer().die_alias(site); } // bin alias for site at current coords
	const char*		dice_aliases(); // all sites in numerical order from current location
	// get_site_map format: "<site>:<x offset>,<y offset>;..." no spaces
	void			get_site_map(zstr& map_str) const { site_info.get_site_map(map_str); }
	const site_info_record&	get_site_info() const { return site_info; }
	const wafer_sim::wafer_map& wafer()	const	{ DBG_ASSERT(wafer_list_curr != NULL); return *wafer_list_curr; }
	wafer_sim::wafer_map&	 	wafer()         { DBG_ASSERT(wafer_list_curr != NULL); return *wafer_list_curr; }
	const int*		get_pass_bin_list() const	{ return pass_bin_list; } // int list of passing bins terminated by NOT_A_BIN
	bool			verify_binning(int site, int bin); // verify that site,bin args match with bin alias in wafer map
	bool			verbose()           const	{ return verbose_flag; }
	void			verbose(bool b)             { verbose_flag = b; }	// enable/disable messages

	zstr&	 		lot_id()					{ return wafer().lot_id_str; } // non const access
	zstr&	 		wafer_id()					{ return wafer().id_str; } // non const access
	void 			lot_loop_total(int n) 		{ times_to_loop = n; loop_count = 0; }
	void 			lot_loop_count(int n) 		{ loop_count = n; }
	void 			reset_lot_loop_count() 		{ lot_loop_count(0); }
	bool 			go_coord(int x, int y);
	// set_site_map format: "<site>:<x offset>,<y offset>;..."
	int				set_site_map(const char* map_str)	{ return site_info.make(map_str); }
	bool			set_site_map(int num_sites, const site_map_record* psm)	{ return site_info.make(num_sites, psm); }
	//  set_pass_bin_list(const int*): int list of passing bins terminated by NOT_A_BIN
	void			set_pass_bin_list(const int* list);
	// set_pass_bin_list format: "<bin>|<fr bin>-[<to bin>],..." ex: "1,2,3-6,9,30-"
	void			set_pass_bin_list(const char* list_str);

	void			delete_list()				{ _delete_list(); load_dummy(); }

	void			out(ostream& ost) { pout = &ost; } // sets the message output stream
	ostream&		out() { return *pout; }
	virtual void	dump(ostream& ost = cerr, int indent = 0);

private:
					wafer_sim(const wafer_sim&) {}	// copy constructor
	wafer_sim&		operator=(const wafer_sim&) { return *this; } 	// copy assignment
	wafer_map*		new_wafer(const char* id = "");
	void			init(); // does not delete list. don't call with wafers loaded
	void			_delete_list();
	void			load_dummy();
	const char* 	skip_directive(const char* str);
	void			delete_last_wafer();
	ostream&		error()  { out() << "ERROR: "; return outmsg(); }
	ostream&		outmsg() { out() << "wafer_sim: "; return out(); }

	ostream 		*pout;
	int 			state;
	int 			prev_state; // save state for stop
	int 			times_to_loop;
	int 			loop_count;
	bool			verbose_flag;
	bool			dummy_flag;
	site_info_record	site_info;
	zstr			lot_id_str;
	zstr			all_sites_alias_buf;
	int 			*pass_bin_list;
	unsigned 		wafer_index;
	unsigned		wafer_list_size;
	wafer_map 		*wafer_list_head;
	wafer_map 		*wafer_list_tail;
	wafer_map 		*wafer_list_curr;
}; // wafer_sim


inline ostream& operator<<(ostream& ost, const wafer_sim& obj)
{	return ost << "wafer_sim: " << obj.wafer_id() << "; " << (obj.on_wafer() ? "" : "not ") << "on wafer";
}


#endif // WAFER_SIM_HXX


