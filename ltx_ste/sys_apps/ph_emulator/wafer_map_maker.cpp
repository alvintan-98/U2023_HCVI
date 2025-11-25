/*****************************************************************************************

  Module : wafer_map_maker.cxx
  Purpose: Wafer map file creation tool for wafer_sim class.

  History:
	2000.05.10 - Michael Holman
		-Original
	2007.04.19 - Michael Holman
		-Minor tweaks for Linux (header inclusion etc.)

Limitations:
	Uses fixed bin mapping scheme.
*****************************************************************************************/

#include "wafer_map_maker.hxx"
#include <unistd.h> // for getopt
#include <fstream>
#include <assert.h>
#include "cosmlib/numeric/Random.h"

using namespace std;


const char	MSG_USAGE[] =
	"wafer_map_maker 1.00 (c) 2001 LTX Corp.\n"
	"usage: wafer_map_maker [options]\n"
	"option switches:\n"
	"-b = print bin frequencies info\n"
	"-g = print pass bins\n"
	"-h = help (print this message)\n"
	"-i = print dice count & wafer info\n"
	"-Q = quit without generating any wafer maps\n"
	"-v = verbose (use with help for more information)\n"
	"options with parameters:\n"
	"-d <int>  = size of round wafer (x = y = value); default=41\n"
	"-e <str>  = edge bin frequencies\n"
	"-E <real> = edge fail percent; default=90\n"
	"-f <str>  = fail bin frequencies\n"
	"-l <str>  = lot id; default=none\n"
	"-m <str>  = map of sites; default=none\n"
	"-n <int>  = number of wafers to generate; default=1\n"
	"-o <file> = output file; default=stdout\n"
	"-p <str>  = pass bin frequencies\n"
	"-P <real> = pass percent; default=80\n"
	"-r <long> = random seed value; default uses time()\n"
	"-s <int>  = size of round wafer (x = y = value); default=41\n"
	"-w <str>  = wafer id; default=none, may contain %d or %02d for wafer number\n"
	"-x <int>  = x size of wafer (0 <= x <= value); default=41\n"
	"-X <real> = edge proximity factor 0.0-1.0; default=0.1\n"
	"-y <int>  = y size of wafer (0 <= y <= value); default=41\n"
	"bin frequencies format: <bin>:<pct>|<fr bin>-<to bin>:<pct>|<fr bin>-:<pct>,...\n"
	"site map format: <site>:<x offset>,<y offset>;... example: '1:0,0;2:0,-1'\n"
	"";

const char	MSG_USAGE_VERBOSE[] =
	"Usage Examples:\n"
	"--------------\n"
	"Get wafer info for default wafer (X & Y dim., radius, dice count, matrix size):\n"
	"\twafer_map_maker -iQ\n"
	"Get wafer info for a wafer with a diameter of 91 dice:\n"
	"\twafer_map_maker -iQ -s 91\n"
	"Specify: print bin freq. & pass bins, lot, wafer, 5 wafers, site map, dia. of 17 dice:\n"
	"\twafer_map_maker -bg -l MyLot -w MyWafer_%02d -n 5 -m '1:0,0;2:0,1' -s 17\n"
	"Make a wafer with all '1' alias (2 ways):\n"
	"\twafer_map_maker -P 100 -p 1:100 -E 0\n"
	"\twafer_map_maker -P 100 -p 1:100 -X 0\n"
	"\n"
	"Bin Frequency Examples:\n"
	"----------------------\n"
	"\twafer_map_maker -p 1:80,2:10,3:5,4:2.5,5:2.5\n"
	"\twafer_map_maker -f '0:20, 6:20, 7:20, 8-30:20, 31-:100'\n"
	"";



/*****************************************************************************
* *** random number generation ***
*****************************************************************************/
int rand_val(int min_val, int max_val)
{	if (min_val == max_val) { return min_val; }

	long result;
        LTXC::Cosmos::lrand48_r(&result);

	return (static_cast<int>(result) % (max_val - min_val)) + min_val;
}



/*****************************************************************************
* *** bin_aliases ***
*****************************************************************************/
bin_aliases::bin_aliases()
{
	pass_pct = DFLT_PASS_PCT;
	edge_prox = DFLT_EDGE_PROX;
	edge_fail_pct = DFLT_EDGE_FAIL_PCT;
	pass = new_bin_freq(DFLT_PASS_BIN_FREQ_DEF);
	fail = new_bin_freq(DFLT_FAIL_BIN_FREQ_DEF);
	edge = new_bin_freq(DFLT_EDGE_BIN_FREQ_DEF);
}

bin_aliases::~bin_aliases()
{
	delete[] pass;
	delete[] fail;
	delete[] edge;
}

// format: "<bin>:<pct>,<bin-bin>:<pct>..."
bin_aliases::bin_freq_entry* bin_aliases::new_bin_freq(const char* defn_str)
{
	assert(defn_str != NULL);
	bin_freq_entry* pbf = new bin_freq_entry[NUM_OF_BINS+1];
	double freq_pct, freq_base = 0.0;
	int i = 0;
	for (; i < NUM_OF_BINS && *defn_str != '\0'; /* no ++i here! */)
	{
		while (isspace(*defn_str)) { ++defn_str; }
		pbf[i].bin = atoi(defn_str);

		// look for bin range indicator
		if (*defn_str == '-') { ++defn_str; } // skip neg sign (not range indicator!)
		while (isdigit(*defn_str) || *defn_str == '.') { ++defn_str; }
		while (isspace(*defn_str)) { ++defn_str; }
		if (*defn_str == '-')
		{	pbf[i].bin_range = isdigit(*(++defn_str)) ? atoi(defn_str) : MAX_BIN;
		}
		else
		{	pbf[i].bin_range = pbf[i].bin;
		}

		pbf[i].freq_min = freq_base;

		defn_str = strchr(defn_str, ':'); // look for frequency percent separator
		if (!defn_str || *(++defn_str) == '\0') { break; }
		freq_pct = limit_percent(atof(defn_str));
		freq_base += freq_pct / 100.0; // store as a value between 0.0 and 1.0
		if (freq_base > 1.0) { freq_base = 1.0; }
		pbf[i].freq_max = freq_base;

		++i; // index increment here because this definition is done (important for end marker)
		if (freq_base >= 1.0) { break; } // quit at 100%
		defn_str = strchr(defn_str, ','); // look for entry separator
		if (!defn_str || *(++defn_str) == '\0') { break; }
	}
	pbf[i].bin = NOT_A_BIN; // mark end of list
	return pbf;
}

inline void bin_aliases::set_pass_bin_freq(const char* defn_str)
{
	delete[] pass;
	pass = new_bin_freq(defn_str);
}

inline void bin_aliases::set_fail_bin_freq(const char* defn_str)
{
	delete[] fail;
	fail = new_bin_freq(defn_str);
}

inline void bin_aliases::set_edge_bin_freq(const char* defn_str)
{
	delete[] edge;
	edge = new_bin_freq(defn_str);
}

inline int bin_aliases::get_pass_bin(drand48_data& rand48Data)
{	return get_bin(pass, rand48Data);
}

inline int bin_aliases::get_fail_bin(drand48_data& rand48Data)
{	return get_bin(fail, rand48Data);
}

inline int bin_aliases::get_edge_bin(drand48_data& rand48Data)
{	return get_bin(edge, rand48Data);
}

void bin_aliases::set_edge_prox(double prox)
{
	if (prox < 0.0 || prox > 1.0) { return; }
	edge_prox = prox;
}

int bin_aliases::get_bin(bin_freq_entry*& bf, drand48_data& rand48Data)
{
	double freq_val;
	drand48_r(&rand48Data, &freq_val);
	for (int i = 0; i < NUM_OF_BINS; ++i)
	{	if (bf[i].bin == NOT_A_BIN) { break; } // end of list marker
		if (freq_val >= bf[i].freq_min && freq_val <= bf[i].freq_max)
		{	return rand_val(bf[i].bin, bf[i].bin_range);
		}
	}
	return ANY_BIN; // "any bin" alias
}

void bin_aliases::print_bins(bin_freq_entry*& bf, ostream& ost, boolean show_pct)
{
	for (int i = 0; i < NUM_OF_BINS; ++i)
	{	if (bf[i].bin == NOT_A_BIN) { break; } // end of list marker
		if (i > 0)
		{	ost << ','; if (show_pct) { ost << ' '; } // add a space between when showing percent
		}
		ost << bf[i].bin;
		if (bf[i].bin != bf[i].bin_range) { ost << "-" << bf[i].bin_range; }
		if (show_pct) { ost << ":" << (bf[i].freq_max - bf[i].freq_min)*100.0 << "%"; }
	}
}

bool bin_aliases::is_bin(bin_freq_entry*& bf, int bin)
{
	for (int i = 0; i < NUM_OF_BINS; ++i)
	{	if (bf[i].bin == NOT_A_BIN) { break; } // end of list marker
		if (bin >= bf[i].bin && bin <= bf[i].bin_range) { return TRUE; }
	}
	return FALSE;
}

bool bin_aliases::is_pass_fail_bin_conflict()
{
	for (int bin = 0; bin <= MAX_BIN; ++bin)
	{	if (is_pass_bin(bin) && is_fail_bin(bin)) { return TRUE; }
	}
	return FALSE;
}

char bin_aliases::get_range_alias(int bin)
{
	if (bin >= MAX_BIN) { bin = MAX_BIN; }
	bin /= BIN_RANGE_SIZE;
	return tolower(toalpha(bin));
}

char bin_aliases::get_alias(int bin)
{
	if (bin <  NON_DICE_BIN) { return '?'; }
	if (bin == NON_DICE_BIN) { return '-'; }
	if (bin == SHORT_BIN)    { return '+'; }
	if (bin == OPEN_BIN)     { return '='; }
	if (bin == RESET_BIN)    { return '%'; }
	if (bin == ANY_BIN)      { return '*'; }
	char alias = toalphanum(bin);
	if (alias == '?') { alias = get_range_alias(bin); }
	assert(alias > '\0');
	return alias;
}

char bin_aliases::wafer_chr(int x, int y, double r, drand48_data& rand48Data)
{
	double rdiff = circle_r_diff(x,y,r);
	if (rdiff > 0.0) { return '.'; }
	if (-rdiff < (r * edge_prox) && chk_rand_percent(edge_fail_pct, rand48Data))
	{	return get_alias(get_edge_bin(rand48Data));
	}
	if (chk_rand_percent(pass_pct, rand48Data))
	{	return get_alias(get_pass_bin(rand48Data));
	}
	return get_alias(get_fail_bin(rand48Data));
}



/////////////////////////////////////////////////////////////////////////////////
//									main
/////////////////////////////////////////////////////////////////////////////////

extern char *optarg;				// set by getopt
extern int optind, opterr, optopt;	// set by getopt

int main(int argc, char** argv)
{
	// parse command line arguments
	const char *output_file = 0;
	const char *lot_name = 0;
	const char *wafer_name = 0;
	const char *site_map = 0;
	const char *pass_bin_freq = 0;
	const char *fail_bin_freq = 0;
	const char *edge_bin_freq = 0;
	double pass_pct = DFLT_PASS_PCT;
	double edge_fail_pct = DFLT_EDGE_FAIL_PCT;
	double edge_prox = DFLT_EDGE_PROX;
	int wafer_xsize = DFLT_WAFER_SIZE;
	int wafer_ysize = DFLT_WAFER_SIZE;
	int wafer_count = 1;
	signed int rand_seed = static_cast<signed int>(time(0));
	bool do_dice_count = FALSE, print_bin_info = FALSE, print_pass_bins = FALSE;
	bool verbose_flag = FALSE, quit_flag = FALSE;

	int c, errflg = 0;

	while ((c = getopt(argc, argv, "bghiQvd:e:E:f:l:m:n:o:p:P:r:s:w:x:X:y:")) != EOF)
	{	switch (c)
		{
			case 'b': print_bin_info = TRUE; break;
			case 'i': do_dice_count = TRUE; break;
			case 'd': wafer_xsize = atoi(optarg); wafer_ysize = wafer_xsize; break;
			case 'e': edge_bin_freq = optarg; break;
			case 'E': edge_fail_pct = atof(optarg); break;
			case 'f': fail_bin_freq = optarg; break;
			case 'g': print_pass_bins = TRUE; break;
			case 'l': lot_name = optarg; break;
			case 'm': site_map = optarg; break;
			case 'n': wafer_count = atoi(optarg); break;
			case 'o': output_file = optarg; break;
			case 'p': pass_bin_freq = optarg; break;
			case 'P': pass_pct = atof(optarg); break;
			case 'Q': quit_flag = TRUE; break;
			case 'r': rand_seed = atol(optarg); break;
			case 's': wafer_xsize = atoi(optarg); wafer_ysize = wafer_xsize; break;
			case 'v': verbose_flag = TRUE; break; 			// enable verbose mode
			case 'w': wafer_name = optarg; break;
			case 'x': wafer_xsize = atoi(optarg); break;
			case 'X': edge_prox = atof(optarg); break;
			case 'y': wafer_ysize = atoi(optarg); break;
			case 'h':										// help
			case '?':										// bad option
			default : ++errflg; break;
		}
	}
	if (errflg)
	{	cerr << MSG_USAGE;
		if (verbose_flag) { cerr << endl << MSG_USAGE_VERBOSE; }
		exit(FAIL_EXIT_STATUS);
	}

	drand48_data rand48Data;
	srand48_r(rand_seed, &rand48Data);
	ofstream outfile;
	ostream *pfout;
	if (output_file)
	{	outfile.open(output_file);
		if (!outfile.rdbuf()->is_open())
		{	cerr << "Error opening output file: \"" << output_file << "\"\n";
			exit(FAIL_EXIT_STATUS);
		}
		pfout = &outfile;
	}
	else
	{	pfout = &cout;
	}
	ostream &fout = *pfout; // alias for nicer syntax

	// init bin aliases class
	bin_aliases aliases;
	if (pass_bin_freq) { aliases.set_pass_bin_freq(pass_bin_freq); }
	if (fail_bin_freq) { aliases.set_fail_bin_freq(fail_bin_freq); }
	if (edge_bin_freq) { aliases.set_edge_bin_freq(edge_bin_freq); }
	aliases.set_pass_pct(pass_pct);
	aliases.set_edge_fail_pct(edge_fail_pct);
	aliases.set_edge_prox(edge_prox);
	if (print_bin_info)
	{
		fout << "pass_pct: " << aliases.get_pass_pct() << "%\n";
		fout << "edge_prox: " << aliases.get_edge_prox() << endl;
		fout << "edge_fail_pct: " << aliases.get_edge_fail_pct() << "%\n";
		fout << "pass_bin_freq: "; aliases.print_pass_bin_freq(fout); fout << endl;
		fout << "fail_bin_freq: "; aliases.print_fail_bin_freq(fout); fout << endl;
		fout << "edge_bin_freq: "; aliases.print_edge_bin_freq(fout); fout << endl;
	}
	if (print_pass_bins)
	{	fout << "pass_bins: "; aliases.print_pass_bin_list(fout);
		if (aliases.is_pass_fail_bin_conflict()) { fout << " # CONFLICTS with fail bins!"; }
		fout << endl;
	}
	if (aliases.is_pass_fail_bin_conflict())
	{	cerr << "WARNING: pass and fail bin definitions conflict!" << endl;
	}
	if (lot_name)
	{	fout << "lot: " << lot_name << endl;
	}
	if (site_map)
	{	fout << "site_map: " << site_map << endl;
	}
	if (wafer_name && strchr(wafer_name, '%') &&
	    !(strstr(wafer_name, "%d") || strstr(wafer_name, "%02d")))
	{
		cerr << "Bad wafer id string: must have no % or %d or %02d.\n";
		exit(FAIL_EXIT_STATUS);
	}

	// init the wafer parameters (note: casts are actually implicit casts)
	double r = static_cast<double>(wafer_xsize > wafer_ysize ? wafer_xsize : wafer_ysize) / 2.0;
	int x_max =  wafer_xsize / 2;
	int x_min = -wafer_xsize / 2;
	int y_max =  wafer_ysize / 2;
	int y_min = -wafer_ysize / 2;
	int x_dim = x_max - x_min + 1;
	int y_dim = y_max - y_min + 1;

	// for dice count only
	if (do_dice_count)
	{	int count = 0;
		for (int y = y_min; y <= y_max; ++y)
		{	for (int x = x_min; x <= x_max; ++x)
			{	if (is_in_circle(x, y, r)) { ++count; }
			}
		}
		fout << "info: x-dim=" << wafer_xsize << ", y-dim=" << wafer_ysize << ", dice radius=" << r;
		if (x_dim != wafer_xsize || y_dim != wafer_ysize)
		{	fout << " effective x-dim=" << x_dim << ", effective y-dim=" << y_dim;
		}
		fout << ", dice count=" << count << ", matrix count=" << x_dim*y_dim << endl;
	}

	if (quit_flag)
	{	return GOOD_EXIT_STATUS;
	}

	// loop for the number of wafers desired
	for (int wafer_num = 1; wafer_num <= wafer_count; ++wafer_num)
	{
		if (wafer_num > 1 || lot_name || site_map || print_bin_info)
		{	fout << endl;	// add blank line to separate wafers or info at top
		}
		if (wafer_name)
		{	char buf[BUFSIZ];
			snprintf(buf, sizeof(buf), wafer_name, wafer_num);
			fout << "wafer: " << buf << endl;
		}
		// draw the wafer map
		for (int y = y_min; y <= y_max; ++y)
		{
			for (int x = x_min;; ++x)
			{	fout << aliases.wafer_chr(x, y, r, rand48Data);
				if (x < x_max) { fout << ' '; continue; } // avoid trailing ' ' & eliminate double test
				break;
			}
			fout << '\n';
		}
	}

	return GOOD_EXIT_STATUS;
}




#ifdef NEVER
Makefile bewteen dashed lines
-----------------------------------------
# General flags
CCXX = /opt/SUNWspro/bin/CC
CC = $(CCXX)
INCLUDE_FLAGS = $(LOCAL_INCLUDE_FLAGS) -I.
CFLAGS  = $(LOCAL_CFLAGS) -w -DSTAND_ALONE
LIBRARIES = 

LOCAL_CXX_FILES = \
	wafer_map_maker.cxx

LOCAL_HXX_FILES = $(LOCAL_CXX_FILES:.cxx=.hxx)
LOCAL_OBJ_FILES = $(LOCAL_CXX_FILES:.cxx=.o)
LOCAL_EXE_FILES = wafer_map_maker

# Targets
$(LOCAL_EXE_FILES) : $(LOCAL_OBJ_FILES)
	$(CC) -o $@ $(LOCAL_OBJ_FILES) $(LIBRARIES)

$(LOCAL_OBJ_FILES) : $$(@:.o=.cxx) $$(@:.o=.hxx)
	$(CC)  $(CFLAGS) $(INCLUDE_FLAGS) -c $(@:.o=.cxx)
-----------------------------------------
#endif


