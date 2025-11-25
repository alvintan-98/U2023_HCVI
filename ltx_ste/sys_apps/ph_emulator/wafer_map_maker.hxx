/*****************************************************************************************

  Module : wafer_map_maker.hxx
  Purpose: Wafer map file creation tool for wafer_sim class.

  History:
	2000.05.10 - Michael Holman
		-Original

Limitations:
	Uses fixed bin mapping scheme.
*****************************************************************************************/

#include <stdlib.h>
#include <math.h>
#include <time.h>		// for time() used as seed for rand
#include "std_globs.hxx"
#include "debug_goodies.hxx"


enum
{
	GOOD_EXIT_STATUS = 0,
	FAIL_EXIT_STATUS = 1,
	DFLT_WAFER_SIZE = 41
};



/*****************************************************************************
* *** circle drawing functions ***

	Circle formula is r^2 = x^2 + y^2 --> r = sqrt(x^2 + y^2)
*****************************************************************************/
// returns a - value if in circle or + if outside
inline double circle_r_diff(double x, double y, double r)
{
	double calc_r = sqrt(x*x + y*y);
	return calc_r - r;
}

inline double circle_r_diff(int x, int y, double r)
{
	return circle_r_diff(static_cast<double>(x), static_cast<double>(y), r);
}

inline bool is_in_circle(double x, double y, double r)
{
	double calc_r = sqrt(x*x + y*y);
	return (calc_r < r);
}

inline bool is_in_circle(int x, int y, double r)
{
	return is_in_circle(static_cast<double>(x), static_cast<double>(y), r);
}

inline char circle_chr(int x, int y, double r, char inside, char outside)
{
	return is_in_circle(x,y,r) ? inside : outside;
}



/*****************************************************************************
* *** random number generation ***
*
*****************************************************************************/
// Test to see if a random operation should take place. The parameter pct is the rate of occurance
// percentage. Returns TRUE if the event should happen, FALSE otherwise.
inline bool chk_rand_percent(double pct, drand48_data& rand48Data)
{
	double result;
    drand48_r(&rand48Data, &result);

	return (pct == 100.0 || (pct > 0.0 && result*100.0 <= pct)) ? TRUE : FALSE;	// MAGIC!! 100%
}
inline double	limit_percent(double percent)
{	if (percent < 0.0)   { percent = 0.0; }
	if (percent > 100.0) { percent = 100.0; }	// MAGIC!! 100%
	return percent;
}
inline void	seed_rand(drand48_data& rand48Data)
{	srand48_r(static_cast<signed int>(time(0)), &rand48Data);
}
int rand_val(int min_val, int max_val);
//!!! rand_val is not working when min is negative



/*****************************************************************************
* *** toalpha ***
*
*  DESCRIPTION:
*	Converts integer (0-25) to an alpha char (A-Z).
*
*  PARAMETERS:
*	digit		- integer 0-25
*	error_char	- char to return if input is out of range
*
*  RETURNS:
*	char A-Z or error_char if input is <0 or >25
*****************************************************************************/
inline char toalpha(int digit, char error_char = '?')
{
	return (digit >= 0 && digit <= 'Z'-'A') ? 'A'+digit : error_char;
}



/*****************************************************************************
* *** toalphanum ***
*
*  DESCRIPTION:
*	Converts integer (0-35) to an alpha-numeric char (0-9A-Z).
*
*  PARAMETERS:
*	digit		- integer 0-35
*	error_char	- char to return if input is out of range
*
*  RETURNS:
*	char 0-9,A-Z or error_char if input is <0 or >35
*****************************************************************************/
inline char toalphanum(int digit, char error_char = '?')
{
	const char table[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	return (digit >= 0 && static_cast<size_t>(digit) < sizeof(table)-1) ? table[digit] : error_char;
}



/*****************************************************************************
* *** bin_aliases ***

	STANDARD BIN ALIASES
	--------------------
	0-9 = bins 0-9
	A-Z = bins 10-35
	a-j = bins 0-9,10-19...90-99
	k   = bins >= 100
	l-z = reserved for various special operations (jams etc)
	*	= any bin
	&	= any passing bin
	!	= no bin is OK
	.	= place holder for outside of wafer
	' ' = space between aliases
	-	= non dice (not bin 1)
	+	= short (not bin 1)
	=	= open (not bin 1)
	all others reserved
*****************************************************************************/
// format: "<bin>:<pct>,<bin-bin>:<pct>,<bin->:<pct>..."
const char	DFLT_PASS_BIN_FREQ_DEF[] = "1:80, 2:10, 3:5, 4:2.5, 5:2.5";
const char	DFLT_FAIL_BIN_FREQ_DEF[] = "0:20, 6:20, 7:20, 8-30:20, 31-:100";
const char	DFLT_EDGE_BIN_FREQ_DEF[] = "0:75, 8:25";
double		DFLT_EDGE_PROX = 0.1;
double		DFLT_EDGE_FAIL_PCT = 90.0;
double		DFLT_PASS_PCT = 80.0;

class bin_aliases
{
public:
	enum
	{
		NOT_A_BIN		= -99,
		RESET_BIN		= -1,
		OPEN_BIN		= -2,
		SHORT_BIN		= -3,
		NON_DICE_BIN	= -4,
		ANY_BIN 		= -5,
		MIN_BIN 		= -5,
		MAX_EXPLICIT_BIN= 35,
		BIN_RANGE_SIZE = 10,
		NUM_BIN_RANGES = 10,
		MAX_BIN = BIN_RANGE_SIZE*NUM_BIN_RANGES,
		NUM_OF_BINS 	= MAX_BIN - MIN_BIN
	};
	bin_aliases();
	~bin_aliases();
	static char get_range_alias(int bin);
	static char get_alias(int bin);
	int 		get_pass_bin(drand48_data& rand48Data);
	int 		get_fail_bin(drand48_data& rand48Data);
	int 		get_edge_bin(drand48_data& rand48Data);
	double 		get_pass_pct()		const { return pass_pct; }
	double 		get_edge_prox()		const { return edge_prox; }
	double 		get_edge_fail_pct()	const { return edge_fail_pct; }
	char		wafer_chr(int x, int y, double r, drand48_data& rand48Data);
	void		set_pass_bin_freq(const char* defn_str);
	void		set_fail_bin_freq(const char* defn_str);
	void		set_edge_bin_freq(const char* defn_str);
	void		set_pass_pct(double pct) { pass_pct = limit_percent(pct); }
	void		set_edge_fail_pct(double pct) { edge_fail_pct = limit_percent(pct); }
	void		set_edge_prox(double prox);
	bool		is_pass_bin(int bin);
	bool		is_fail_bin(int bin);
	bool		is_edge_bin(int bin);
	bool		is_true_pass_bin(int bin);   // TRUE if no conflict with fail bins
	bool		is_pass_fail_bin_conflict(); // TRUE if there is a pass/fail bin conflict
	void		print_pass_bin_list(ostream& ost);
	void		print_fail_bin_list(ostream& ost);
	void		print_edge_bin_list(ostream& ost);
	void		print_pass_bin_freq(ostream& ost);
	void		print_fail_bin_freq(ostream& ost);
	void		print_edge_bin_freq(ostream& ost);

	struct bin_freq_entry
	{
		int		bin;
		int		bin_range;
		double	freq_min;
		double	freq_max;
	};

private:
	bin_freq_entry* new_bin_freq(const char* defn_str);
	void			print_bins(bin_freq_entry*& bf, ostream& ost, boolean show_pct);
	int 			get_bin(bin_freq_entry*& bf, drand48_data& rand48Data);
	bool			is_bin(bin_freq_entry*& bf, int bin);
	double			pass_pct;
	double			edge_prox;
	double			edge_fail_pct;
	bin_freq_entry	*pass;
	bin_freq_entry	*fail;
	bin_freq_entry	*edge;
}; // bin_aliases


inline void bin_aliases::print_pass_bin_list(ostream& ost)
{
	print_bins(pass, ost, FALSE);
}

inline void bin_aliases::print_fail_bin_list(ostream& ost)
{
	print_bins(fail, ost, FALSE);
}

inline void bin_aliases::print_edge_bin_list(ostream& ost)
{
	print_bins(edge, ost, FALSE);
}

inline void bin_aliases::print_pass_bin_freq(ostream& ost)
{
	print_bins(pass, ost, TRUE);
}

inline void bin_aliases::print_fail_bin_freq(ostream& ost)
{
	print_bins(fail, ost, TRUE);
}

inline void bin_aliases::print_edge_bin_freq(ostream& ost)
{
	print_bins(edge, ost, TRUE);
}

inline bool bin_aliases::is_true_pass_bin(int bin)
{
	return (is_bin(pass, bin) && !is_bin(fail, bin)); // no conflict
}

inline bool bin_aliases::is_pass_bin(int bin)
{
	return is_bin(pass, bin);
}

inline bool bin_aliases::is_fail_bin(int bin)
{
	return is_bin(fail, bin);
}

inline bool bin_aliases::is_edge_bin(int bin)
{
	return is_bin(edge, bin);
}

