#include "cosmlib/unit_test/DiffFile.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;


//-----------------------------------------------------------------------------
//
// Read then sort the file. If the file doesn't exist, then the vector of
// strings will be empty.
//
//-----------------------------------------------------------------------------

static vector<string> readFile(const string &filename)
{
	vector<string> strings;
	string line;

	// Read all the lines from the file.

    ifstream input(filename);
    while (getline(input, line))
        strings.push_back(line);
    input.close();

	// Sort them.

	sort(strings.begin(), strings.end());

	// All done.

	return strings;
}


//-----------------------------------------------------------------------------
//
// Compares two vectors of strings. Returns true if they are equal.
//
//-----------------------------------------------------------------------------

static bool equal(const vector<string> &s1, const vector<string> &s2)
{
	// Different lengths must be different.

	if (s1.size() != s2.size())
		return false;

	// Check each line one by one.

	for (size_t i = 0; i < s1.size(); ++i)
	{
		if (s1[i] != s2[i])
			return false;
	}

	// If we get here then they were all the same.

	return true;
}


//-----------------------------------------------------------------------------
//
// Checks if two files, when sorted, are different. This is useful for
// checking the output of multi-threaded programs which may output line
// in an indeterminate order.
//
// Returns true, and prints the differences, if there is a difference.
//
//-----------------------------------------------------------------------------

bool LTXC::Cosmos::SortedFileDiff(const string &file1,
                                  const string &file2)
{
	vector<string> strings1 = readFile(file1);
	vector<string> strings2 = readFile(file2);

	if (!equal(strings1, strings2))
	{
		// Use the diff command to give a formatted output.

		string command = "/usr/bin/diff ";
		command += file1 + " " + file2;
		system(command.c_str());

		return true;
	}

	return false;
}

