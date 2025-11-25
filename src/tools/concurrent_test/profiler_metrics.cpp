#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK("Development");

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


/*-------------------------------------------
	Global Data
  -------------------------------------------*/

static const char suffix[] = {
    '<',			       /* e-21 Too small */
    'a',			       /* e-18 Atto */
    'f',			       /* e-15 Femto */
    'p',			       /* e-12 Pico */
    'n',			       /* e-9 Nano */
    'u',			       /* e-6 Micro */
    'm',			       /* e-3 Milli */
    '\0',			       /* e0 No suffix (unity) */
    'K',			       /* e3 Kilo */
    'M',			       /* e6 Mega */
    'G',			       /* e9 Giga */
    'T',			       /* e12 Tera */
    'P',			       /* e15 Peta */
    'E',			       /* e18 Exa */
    '>'				       /* e21 Too big */
};

#define SUFFIX_OFFSET 7		       /* position of e0 in suffix array */
#define MIN_SUFFIX -18		       /* minimum exponent that is in suffix table */
#define MAX_SUFFIX 15
#define OVERWRITE_MESSAGE "feng() buffer overwritten"

#define STR_LNGTH sizeof(OVERWRITE_MESSAGE)	/* maximum length of returned string (do not change below 12) */
#define MIN_VAL	 1e-17		       /* consider values less than this to be 0.0 */
#define NUM_BUFS 512		       /* size of circular buffer */
#define MAX_SIG_DIGITS 20	       /* limit for parameter checking */
#define FALSE 0
#define TRUE 1

//static const int MAX_ROWS = 65536;
static const int MAX_ROWS = 69905  ;


static char buffer[NUM_BUFS][STR_LNGTH];	/* circular buffer */
static int buf_ptr;		       /* current buffer being used */

/*-------------------------------------------
	limit_sig_digits()
  -------------------------------------------*/
/* Modify the str, limit to the specified number of
   significant digits. Performs roundoff if necessary.
*/
static void
limit_sig_digits (char * str, int digits)
{
    int ii, kk;
    int found_point = FALSE;	       /* TRUE means "found" the decimal point (am to thr right of it) */
    int round_digit;		       /* value of digit the determines whether or not to round up */

    if (digits) {		       /* zap out extraneous digits (non-significant) */
	int dig_found = 0;	       /* number of significant digits found */

	/* count & step past the significant digits */
	for (ii = dig_found = 0; (ii < strlen (str)) && (dig_found < digits); ii++) {
	    if (isdigit (str[ii]))
		dig_found++;
	    if (str[ii] == '.')
		found_point = TRUE;
	}

	if ((dig_found < digits) || (str[ii] == '\0'))
	    /* string doesn't have enough significant digits */
	    return;		       /* not an error, just don't need to do anything else */

	if (str[ii] == '.') {
	    found_point = TRUE;
	    ii++;
	}

	/* ii now points to the first non-significant digit - will use this */
	/* to determine whether to round up or down */
	round_digit = str[ii] - '0';

	/* Now zap all non-significant digits */
	for (kk = ii; !found_point; kk++) {
	    if ((str[kk] >= '0') && (str[kk] <= '9'))
		str[kk] = '0';
	    if (str[kk] == '.')
		found_point = TRUE;
	}
	str[kk] = '\0';

	/* Now determine if necessary to round up */
	if ((round_digit >= 5) && (round_digit <= 9)) {	/* round up */
	    int jj;		       /* pointer to digit being rounded up */
	    int done = FALSE;	       /* indicates whether rounding operation is complete */

	    for (jj = ii - 1; !done && (jj >= 0); jj--)
		switch (str[jj]) {
		case '.':
		case '-':
		    break;	       /* skip over non-digits */

		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':	       /* increment digits (then we are done) */
		    str[jj] += 1;
		    done = TRUE;
		    break;
		case '9':	       /* round up then carry */
		    str[jj] = '0';
		    /* not done (wrap around to perform carry on next digit) */
		    break;
		default:	       /* why are we here ??? */
		    fprintf (stderr,
			     "(%s %d) Error: str->%s<- str[%d]=%c (%02x)\n",
			     __FILE__, __LINE__, str, jj, str[jj], str[jj]);
		    done = TRUE;
		    break;
		}		       /* switch */

	    if (!done) {
		/* still need to round up, by adding a		 */
		/* digit such as from 99 to 100 (or 999 to 1K)	 */
		/* Will change first digit from a 0 to a 1 and	 */
		/* move the decimal point 1 place to the right	 */

		int first_zero = 1;

		for (jj = 0; jj < strlen (str); jj++)
		    switch (str[jj]) {
		    case '-':
			break;
		    case '0':
			if (first_zero) {
			    first_zero = 0;
			    str[jj] = '1';
			}
			break;
		    case '.':
			str[jj++] = '0';
			str[jj++] = '.';
			str[jj++] = '\0';
			break;
		    case '9':
			str[jj] = '1';
			break;
		    case '\0':
			str[jj++] = '0';
			str[jj++] = '.';
			str[jj++] = '\0';
			break;
		    default:
			fprintf (stderr,
				 "(%s %d) Error: str[%d]=%c (%02x)\n",
				 __FILE__, __LINE__, jj, str[jj], str[jj]);
			break;
		    }		       /* switch */
	    }			       /* if !done */
	}			       /* if round up */

    }				       /* if digits */


}				       /* limit_sig_digits */


/*-------------------------------------------
	eng_format()
  -------------------------------------------*/
static void
eng_format (double value, int exponent, int digits)
{
    char *ptr;
    int length;


    sprintf (buffer[(buf_ptr + 1) % NUM_BUFS], OVERWRITE_MESSAGE);

    ptr = buffer[buf_ptr % NUM_BUFS];

    sprintf (ptr, "%14.10f", value);

    if (digits)
	limit_sig_digits (ptr, digits);

    /* leave all significant digits (but zap trailing 0s) */
    length = strlen (ptr);
    while ((ptr[length - 1] == '0') && (length > 1))
	ptr[--length] = '\0';
    if (ptr[length - 1] == '.')
	ptr[--length] = '\0';

    /* Now see if formatting put it into the next */
    /* engineering unit (i.e rounding 999u to 1000u */
    /* should be displayed as 1m)			 */
    if ((strcmp (ptr, "1000") == 0) || (strcmp (ptr, "-1000") == 0)) {
	if (ptr[0] == '-')
	    strcpy (ptr, "-1");
	else
	    strcpy (ptr, "1");
	exponent += 3;
	length = strlen (ptr);
    }

    /* add engineering suffix */
    ptr[length] = suffix[exponent / 3 + SUFFIX_OFFSET];
    ptr[length + 1] = '\0';
}


/*-------------------------------------------
	feng()
  -------------------------------------------*/
char *
feng (double real_value, int sig_digits = 0)

/*
	Converts the input value to engineering notation and returns as a
	character string. Engineering notation is a format
	where the mantissa is 1 to 3 digits, a decimal point and an optional
	fraction part. The number is appended with a character indicating
	the magnitude: 'f' (femto) is e-15, 'p' (pico) is e-12, 'n' (nano)
	is e-9, 'u' (micro) is e-6, m (milli) is e-3, unity (e0) has no
	magnitude character, 'K' (Kilo) is e3, 'M' (Mega) is e6, and 'G' (Giga)
	is e9.
*/
{
    double absolute_value;


    /* This algorithm is obvious, but not very efficient, especially for smaller values */
    /* (a lot of time is wasted doing floating point comparisons). This should be recoded with */
    /* something that examines the floating point format directly. */

    absolute_value = (real_value > 0.0) ? real_value : 0.0 - real_value; /* don't use fabs(), since it */
						/* requires linking with the math library */
    if (absolute_value >= 1e12)
	eng_format (real_value / 1e12, 12, sig_digits);
    else if (absolute_value >= 1e9)
	eng_format (real_value / 1e9, 9, sig_digits);
    else if (absolute_value >= 1e6)
	eng_format (real_value / 1e6, 6, sig_digits);
    else if (absolute_value >= 1e3)
	eng_format (real_value / 1e3, 3, sig_digits);
    else if (absolute_value >= 1e0)
	eng_format (real_value, 0, sig_digits);
    else if (absolute_value >= 1e-3)
	eng_format (real_value * 1e3, -3, sig_digits);
    else if (absolute_value >= 1e-6)
	eng_format (real_value * 1e6, -6, sig_digits);
    else if (absolute_value >= 1e-9)
	eng_format (real_value * 1e9, -9, sig_digits);
    else if (absolute_value >= 1e-12)
	eng_format (real_value * 1e12, -12, sig_digits);
    else if (absolute_value >= 1e-15)
	eng_format (real_value * 1e15, -15, sig_digits);
    else if (absolute_value > MIN_VAL)
	eng_format (0.0, 0, sig_digits);
    else
	eng_format (real_value, 0, 0);

    return (buffer[buf_ptr++ % NUM_BUFS]);

}


#define MAX_LENGTH 1024
#define Tokens	" -|'`\n\r"
#define Tokens2	" |'`\n\r"
#define MAX_PIN_LENGTH	128
#define MAX_DATA_ROWS	1024
#define TR_NO_FLOAT	1e32



struct PRow {
    double Start;
    double Stop;
    double Dur;
    int Level;
    int Phase;
    char *Str;

    int Init(char * buff, int level, int &largest_level);
    void Print(FILE *fp, int);
};


double FindFP(char * &buff)
{
    if (buff != NULL) {
	char *offs = strstr(buff, ".");
	if ((offs != NULL) && (isdigit(offs[1])) && (isdigit(offs[-1]))) {
	    char *st = offs - 1;
	    for (int ii = 0; ii < 10; ii++) {
		if (isdigit(*st) == 0) {
		    *st = '\0';
		    st++;
		    break;
		}
		st--;
	    }
	    char *end = offs + 1;
	    for (int ii = 0; ii < 10; ii++) {
		if (isdigit(*end) == 0)
		    break;
		end++;
	    }
	    *end = '\0';
	    double ret = atof(st);
	    buff = end + 1;
	    return ret;
	}
    }
    return -1.0;
}

static int MaxLen = 0;

void StripIt(char * buff)
{
    if (buff != NULL) {
	int len = strlen(buff);
	for (int ii = len - 1; ii >= 0; ii--) {
	    if (buff[ii] != ' ') {
		if (ii > 72)
		    ii = 72;
		buff[ii + 1] = '\0';
		return;
	    }
 	}
    }
}


// NOTE: "buff" can't be const because it gets passed to "StripIt" which modifies the string
int PRow::
Init(char * buff, int level, int &largest_level)
{
    if ((buff != NULL) && (strlen(buff) > 10) && (strstr(buff, ".") != NULL)
			&& (strstr(buff, "Unknown BaseSymbol") == NULL)) {
	Level = level;

	if (largest_level < Level)
	    largest_level = Level;

	char *pos = buff;
	Start = FindFP(pos);
	if (Start < 0.0) return 0;
	StripIt(buff);
	int len = strlen(buff);
	Str = new char[len + 5];
	strcpy (Str, buff);
	if (len > MaxLen) MaxLen = len;

	Stop = FindFP(pos);
	if (Stop < 0.0) return 0;
	Dur = FindFP(pos);
	if (Dur < 0.0) return 0;

	return 1;
    }
    return 0;
}

static char LSPBuff[8192];

char * LevelSP(const char *str, int level)
{
    int len = strlen(str);
    int off = (level * 1) + 3;
    sprintf(LSPBuff, "%2d ", level);
    memset(&LSPBuff[3], ' ', off - 3);
    strncpy(&LSPBuff[off], str, len);
    LSPBuff[off+len] = '\0';
    return LSPBuff;
}


void PRow::
Print(FILE *fp, int dolevel = 0)
{
    if (dolevel == 0)
    	fprintf(fp, "%-90s %10sS %10sS %10sS\n", Str, feng(Start), feng(Stop), feng(Dur));
    else
	fprintf(fp, "%-100s %10sS %10sS %10sS\n", LevelSP(Str, Level), feng(Start), feng(Stop), feng(Dur));
}

extern "C"
{
static int levelsort(const void *a, const void *b)
{
        PRow *one = (PRow *)a;
        PRow *two = (PRow *)b;
	if (one->Start > two->Start)
	   return 1;
	if (one->Start < two->Start)
	   return -1;
	return (one->Level - two->Level);
}
}

void DumpSorted(FILE *fp, PRow *Rows, int NRows)
{
    if ((fp != NULL) && (Rows != NULL)) {
	qsort(Rows, NRows, sizeof(PRow), levelsort);
	for (int ii = 0; ii < NRows; ii++)
	    Rows[ii].Print(fp, 1);
    }
}

void MergeEvtcTpa (PRow Rows[2][MAX_ROWS], int *NRows, int phase, int *largest_level)
{
    for (int ii = 1; ii <= phase; ii++) {
	for (int jj = 0; jj < NRows[ii]; jj++) {
	    if (MAX_ROWS <=  Rows[ii][jj].Level + largest_level[0]) {
		fprintf(stdout, "PROFILER_METRICS not enough rows: num rows: %d additional rows needed: %d\n",
			Rows[ii][jj].Level + largest_level[0], NRows[ii] - jj);
		return;
	    }
	    Rows[ii][jj].Level += largest_level[0];
	    Rows[0][NRows[0]] = Rows[ii][jj];
	    NRows[0]++;
	}
    }
}

void PrintOpportunity (FILE *fp, PRow *Rows, int NRows)
{
    static const char * TEST_FLAG = "[EVO_OldTest::LoadColumn]";
    static const char * ETEST_FLAG = "[EVET_Block::LoadFields]";
    static const char * PSEQ_FLAG = "PatternSequence:";
    static const char * THREAD_FLAG = "Thread:";
    static const char * BUSY_FLAG = "ev_ResolveBusyLoop";
    static const char * SUBTEST_TIME_FLAG = " -- Column Loop";
    static const char * ESUBTEST_TIME_FLAG = "ICadStk::execute block test";
    char thread_name[MAX_LENGTH] = "";
    char pseq_name[MAX_LENGTH] = "";
    char test_name[MAX_LENGTH] = "";
    char test_col_name[MAX_LENGTH] = "";
    double subtest_time = 0.0;
    double busy_time = 0.0;
    int print_test = FALSE;
    int print_test_col = FALSE;

    char buff[MAX_LENGTH]= "";
    if ((fp != NULL) && (Rows != NULL)) {
	for (int ii = 0; ii < NRows; ii ++) {
	    if (strstr(Rows[ii].Str, TEST_FLAG) != 0) {
		strcpy(buff, Rows[ii].Str);
		char *end = strchr (buff, '[');
		if (end != NULL) {
		    *(end-1) = '\0';
		    char *front = strstr(buff, "Test:");
		    if (front != NULL) {
			char *ptr = front + 6;
			if (strcmp(ptr, test_name)) {
			    print_test = TRUE;
			}
			strcpy (test_name, ptr);
		    }
		}
		strcpy(buff, Rows[ii+1].Str);
		end = strchr(buff, ']');
		char *front = strchr(buff, '[');
		if ((end != NULL) && (front != NULL)) {
		    char *ptr = front + 1;
		    *end = '\0';
		    if (strcmp(ptr, test_col_name) || (print_test == TRUE)) {
			print_test_col = TRUE;
		    }
		    strcpy(test_col_name, ptr);
		}
	    }
	    else if (strstr(Rows[ii].Str, ETEST_FLAG) != 0) {
		strcpy(buff, Rows[ii].Str);
		char *end = strchr (buff, '[');
		if (end != NULL) {
		    *(end-1) = '\0';
		    char *front = strstr(buff, "ETest:");
		    if (front != NULL) {
			char * ptr = front + 7;
			if (strcmp(ptr, test_name)) {
			    print_test = TRUE;
			}
			strcpy (test_name, ptr);
		    }
		}
		strcpy(buff, Rows[ii+1].Str);
		end = strchr(buff, ']');
		char *front = strchr(buff, '[');
		if ((end != NULL) && (front != NULL)) {
		    char *ptr = front + 1;
		    *end = '\0';
		    if (strcmp(ptr, test_col_name) || (print_test == TRUE)) {
			print_test_col = TRUE;
		    }
		    strcpy(test_col_name, ptr);
		}

	    }
	    else if (strstr(Rows[ii].Str, PSEQ_FLAG) != 0) {
		strcpy(buff, Rows[ii].Str);
		char *end = strchr(buff, '[');
		if (end != NULL) {
		    *(end-1) = '\0';
		    char *front = strstr(buff, PSEQ_FLAG);
		    if (front != NULL) {
			char *ptr = front + 17;
			strcpy (pseq_name, ptr);
		    }
		}
	    }
	    else if (strstr(Rows[ii].Str, THREAD_FLAG) != 0) {
		strcpy(buff, Rows[ii].Str);
		char *end = strchr(buff, '[');
		if (end != NULL) {
		     *(end-1) = '\0';
		     char *front = strstr(buff, THREAD_FLAG);
		     if (front != NULL) {
			 char *ptr = front + 8;
			 strcpy (thread_name, ptr);
		     }
		}
	    }
	    else if (strstr(Rows[ii].Str, SUBTEST_TIME_FLAG) != 0) {
		subtest_time = Rows[ii].Dur;
	    }
	    else if (strstr(Rows[ii].Str, ESUBTEST_TIME_FLAG) != 0) {
		subtest_time = Rows[ii].Dur;
	    }
	    else if (strstr(Rows[ii].Str, BUSY_FLAG) != 0) {
		busy_time = Rows[ii].Dur;
		if (print_test) {
		    fprintf (fp, "Test <%s> : PatternSequence <%s>\n",test_name, pseq_name);
		}
		if (print_test_col) {
		    fprintf (fp, "\t<%s> : %10sS\n", test_col_name, feng(subtest_time));
		}
		// always print thread and busy time.
		fprintf (fp, "\t\tThread <%s> : %10sS\n", thread_name, feng(busy_time));

		print_test = FALSE;
		print_test_col = FALSE;
		subtest_time = 0.0;
		busy_time = 0.0;
	    }
	}
    }
}

static char *DefName = (char *)"Total.level";

int main (int argc, char *argv [])
{
    char *file_name = DefName;
    if (argc > 1)
	file_name = argv[1];
    FILE *fp = fopen (file_name, "r");
    if (fp != NULL) {
	PRow Rows[2][MAX_ROWS];
        char buff[MAX_LENGTH];
	int off[2] = { 0, 0 };
	int LargestLevel[2] = {0, 0};
	int level = 0;
	int phase = 0;
        while (fgets (buff, MAX_LENGTH, fp) != NULL) {
	    if (strstr(buff, "At level") != NULL) {
		if (strstr(buff, "At level 0") != NULL) {
		    level = 0;
		    if (off[phase] > 0)
		    	phase++;
		}
		else
		    level++;
	    }
	    else if (Rows[phase][off[phase]].Init(buff, level, LargestLevel[phase]))
		off[phase]++;
	}
	fclose(fp);

	char output_file[MAX_LENGTH] = "";
	snprintf (output_file, sizeof(output_file), "%s.sorted", file_name);
	fp = fopen(output_file, "w");
	if (fp != NULL) {
	    MergeEvtcTpa (Rows, off, phase, LargestLevel);
	    DumpSorted (fp, Rows[0], off[0]);
	    fclose (fp);
	    fprintf(stdout, "Sorted information output to %s\n", output_file);
	}

	// create name for metrics file
	strcpy (buff, file_name);
	char *end = strchr(buff, '.');
	*end = '\0';
	snprintf (output_file, sizeof(output_file), "%s.ctmetrics", buff);
	fp = fopen(output_file, "w");
	if (fp != NULL) {
	    PrintOpportunity (fp, Rows[0], off[0]);
	    fclose (fp);
	    fprintf(stdout, "Concurrent Test metrics output to %s\n", output_file);
	}

	/******
	fp = fopen("Total.level.sorted", "w");
	if (fp != NULL) {
	    for (int ii = 0; ii <= phase; ii++) {
	    	DumpSorted(fp, Rows[ii], off[ii], ii);
		fprintf(fp, "\n\n\n\n");
	    }
	    fclose(fp);
	}
	fp = fopen("Total.level.times", "w");
	if (fp != NULL) {
	    for (int ii = 0; ii <= phase; ii++) {
	    	DumpTimes(fp, Rows[ii], off[ii], ii);
		fprintf(fp, "\n\n\n\n");
	    }
	    fclose(fp);
	}
	******/
    }
    else
	fprintf (stdout, "Unable to open file %s for reading.\n", file_name);

    return 0;
}
