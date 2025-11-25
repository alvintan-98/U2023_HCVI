/*************************************************************************\
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*****************************************************************************
 *
 * File: SapDiff.cpp
 *
 * Description:
 *
 *  Can compare n pairs of files, not only one
 *	Specific diff tocompare test outputs with gold files.
 *  Optionally can ignore lines starting with a special string (-s option)
 *  handles -w option like diff
 *  With -e option does not compare a pait \r of files if the first file of a pair does not exist.
 *
 *****************************************************************************/

#include <string>
#include <fstream>
#include <iostream>
#include <boost/regex.hpp>

// include with declarations common with the lex generated files
// Also has definitions for this main program only.
#define FOR_MAIN_PROGRAM
#include "regexp.h"

using namespace std;

vector<pair<boost::regex, string>> regexes;


// ============================================================================

/// options set by command line args
static int opt_no_space = 0; // eliminate spaces (' ' and tabs)
static int opt_outlen = 3000;

/// Print SapDiff synopsis and exit
void synopsis(const char *message, const char *arg)
{
	printf("%s %s\nSynopsis: SapDiff [-b] [-m<size>] [-<token>[<action>[<config>]]] <file1> <file2>\n"
	       , message, arg);
	exit(-1);
}

/// manage option arguments setting an action and its possible configuration for a given token.
static void optionSetAction(char *option) {
	char id = option[0], action = option[1];
	for (int t = 0; t < regTokensNum; t++) {
		if (id == regTokens[t].id) {
			for (int a = 0; a < regActionsNum; a++) {
				if (action == regActions[a]) {
					regTokens[t].action = action;
					if (action && option[2]) {
						if (ycmpConfigureAction(option + 1)) {
							synopsis("bad action configuration in", option);
						}
					}
					return;
				}
			}
			synopsis("bad action in ", option);
		}
	}
	synopsis("bad arg in ", option);
}

/// Process comand line options
static int optionProcess(int argc, char **argv)
{
	int i;

#ifdef VERBOSE
	printf("process %d options\n", argc - 1);
#endif
	for (i = 1; i < argc && (*argv[i] == '-') ; i++) {
#ifdef VERBOSE
		printf("option %s\n", argv[i]);
#endif
		char *arg = argv[i];
		if (arg[1] == 'm') {
			if (arg[2]) {
				opt_outlen = atoi(arg + 2);
			} else if (i < argc -1 && *argv[i+1] != '-') {
					i++;
				opt_outlen = atoi(argv[i]);
			} else {
					opt_outlen = 0;
			}
#ifdef VERBOSE
			printf("-m: set max length of output to %d\n", opt_outlen);
#endif
		} else if (arg[1] == 'b') {
			ycmpSkipAll = 1;
			regTokens[BEGIN_COMPARE].action = ENABLECOMPARE;
        }
        else if (arg[1] == 'r')
        {
            if (i+2 >= argc)
                synopsis("\"search\" \"replace\" required", "-r");
            else
            {
                regexes.push_back({boost::regex(argv[i+1]), argv[i+2]});
                i += 2;
            }
		}
        else {
			optionSetAction(arg + 1);
		}
	}
#ifdef VERBOSE
	printf("end options %d\n", i);
#endif
	return i;
}

// A simple class that reads an entire file into an internal text buffer.

class BufferedFile
{
public:
	BufferedFile(char *name);
	~BufferedFile() {};

	void print(const char *message);

	string name() { return _name; }
	const char *contents() { return _contents.c_str(); }
	unsigned length() { return _contents.length(); }
	bool exists() { return _exists; }

private:
	string _name;
	string _contents;
	bool   _exists;
};


//-----------------------------------------------------------------------------
//
// Read the entire file into the internal buffer.
//
//-----------------------------------------------------------------------------

BufferedFile::BufferedFile(char *name)
{
	_name = name;

	ifstream input(name);
	_exists = input.good();

    if (!_exists)
        return;

    // Remove output from the ut_sequencer

    regexes.push_back({boost::regex("ut_sequencer.*\n"), ""});
    regexes.push_back({boost::regex("^-+\n"), ""});

    // Remove output from valgrind stderr
    regexes.push_back({boost::regex("==\\d+== Handling new value.*\n"), ""});

	string line;
	while (getline(input, line))
	{
        line += '\n';

        for (auto &it : regexes)
            line = boost::regex_replace(line, it.first, it.second);

        if (!line.empty())
		_contents += line;
	}
}


//-----------------------------------------------------------------------------
//
// Print a message and the file contents to standard output.
//
//-----------------------------------------------------------------------------

void BufferedFile::print(const char *message)
{
	cout << "SapDiff " << message << " " << _name << ":" << endl;

	char c;
	int count = 0;
	const char *str = _contents.c_str();

	while ((c = str[count]) != '\0')
	{
		cout << c;
		count++;

		if (c == '\n' && count >= opt_outlen)
		{
			cout << "Output truncated after " << count << " characters" << endl;
			break;
		}
	}

	cout.flush();
}


/// execute the standard "diff" command on the two source files.
/// read the output through a pipe, truncate if too long.
void execute_diff(const string &file1, const string &file2)
{
	char command[2048];
	FILE *fp;

	if (opt_no_space) // we have an option to eliminate spaces (only...)
		sprintf(command, "/usr/bin/diff -w %s %s", file1.c_str(), file2.c_str());
	else
		sprintf(command, "/usr/bin/diff %s %s", file1.c_str(), file2.c_str());

	fp = popen(command, "r");
	if (fp == NULL) {
		printf("Cannot run %s\n", command);
		exit(-1);
	}
	
	int c, count = 0;
	int last = 0;
	bool echo = true;
	// Read and echo the output of 'diff' until we reach the specified character
	// count. But we must fetch ALL the output or else diff crashes.
	bool onlyFile1 = true; // false when we get at least 1 character from file2
	while ((c = getc(fp)) != EOF) {
		if (onlyFile1) {
			if (c == '>' && last == '\n') {
				// Got to the first line from the second file.
				onlyFile1 = false;
				// Turn echo back on if it is off.
				echo = true;
			}
			last = c;
		}
		if (echo) {
			putchar(c);
			count++;
			if (c == '\n') {
				if (onlyFile1 && count >= opt_outlen/2) {
					// Stop outputting file1 stuff and skip to file2
					printf("diff output from %s truncated after %d characters\n---\n", file1.c_str(), count);
					echo = false;
				}
				else if (count >= opt_outlen) {
					printf("diff output truncated after %d characters\n", count);
					echo = false;
				}
			}
		}
	}
	pclose(fp);
}

/// our own diff, skipping what we need to
int bufferDiff(const char *buf1, unsigned len1, const char *buf2, unsigned len2)
{
	yref_inbuf = buf1;
	yref_size = len1;
	ycmp_inbuf = buf2;
	ycmp_size = len2;
	while (yrefProcessToken()) {
		if (ycmpProcessToken() <= 0) {
			return 1;
		}
#ifdef VERBOSE
		// printf("(%s:%s)\n", yreftext, ycmptext);
#endif
	}
	// ref is finished but not cmp
	if (ycmpProcessToken()) {
		return 1;
	}
	return 0;
}

int fileDiff(const char *message, BufferedFile *ref, BufferedFile *cmp)
{
	if (bufferDiff(ref->contents(), ref->length(), cmp->contents(), cmp->length())) {
		if (!ref->length())
			cmp->print("found unexpected messages in");
		else {
			printf("SapDiff found %s diff in %s and %s:\n", message, ref->name().c_str(), cmp->name().c_str());
			execute_diff(ref->name(), cmp->name());
		}
		return 1;
	}
	return 0;
}

int main(int argc, char** argv) {

	int iarg;

	if (argc < 3) {
		synopsis("not enough arguments", "");
	}
	iarg = optionProcess(argc, argv);
	
	if (!(iarg == argc - 4 || iarg == argc - 2)) {
		synopsis("not the right number of files", "");
	}

	// Do we have error files to compare?

	if (iarg == argc - 4)
	{
		BufferedFile err_gold(argv[argc-2]);
		BufferedFile err(argv[argc-1]);

		// If there was any error output, then compare it with it's gold file.

		if (err.length())
		{
			if (fileDiff("error messages", &err_gold, &err))
				return -1;
		}
		else
		{
			// If there was no error output, then
			// confirm that none was expected.

			if (err_gold.length())
			{
				err_gold.print("did not find expected error messages from");
				return -3;
			}
		}
	}

	// Compare the normal output and it's gold file

	BufferedFile gold(argv[iarg]), out(argv[iarg + 1]);
	if (out.length()) {
		if (!gold.exists()) {
			return 0;
		}
		if (!gold.length()) {
			out.print("found unexpected output in");
			return 2;
		}
		//  gold_file exist and has non-zero size
		if (fileDiff("output", &gold, &out)) {
			return 1;
		}
	} else { // output file does not exist or has zero size
		if (gold.length()) {
			gold.print("did not find the expected output from");
			return 3;
		}
	}

	return 0;
}
