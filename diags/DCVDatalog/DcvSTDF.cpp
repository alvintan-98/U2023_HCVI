/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*****************************************************************************************

  Module      : DcvSTDF.cxx
  Purpose     : STDF v4 Binary Datalog Formatter for DCV

 *****************************************************************************************/

#include "DcvSTDF.h"
#include "DCV_generate_STDFV4_records.hxx"    // For DCV_STDF_generator
#include "DcvDlogControl.h"                   // For DcvDlogControl::

#include <time.h>                           // for time()
#include <sys/types.h>                      // for umask()
#include <sys/stat.h>                       // for umask(), stat()
#include <memory>                           // unique_ptr

#ifndef    WIN32
#include <unistd.h>                         // for access()
#else
#include <io.h>                             // for _access(), _chmod()
#include <direct.h>                         // for _mkdir()
#endif

#ifdef    WIN32
#define stat     _stat
#define access   _access
#define chmod    _chmod
#define mkdir    _mkdir
#endif /* WIN32 */

#define   DATALOGGER_NAME  "DcvSTDF"
#define   REV              "1.3"

#include <cstdlib>
#include <cstring>
#include <cstdio>

using namespace DCV;

// The STDF formatter creates and buffers the output.
// Only one formatter is needed, since the buffer is flushed when changing files.
static binary_STDF_formatter *g_formatter;

// STDF generator class object(s) which will populate the records and use the
// formatter object(s) to output them...
static DCV_STDF_generator *g_STDFgen = NULL;

// Local function

static bool check_STDF_file(const char *fname)
{
    struct stat st;
    char tmp[MAXPATHLEN] = "";

    strcpy(tmp, fname);

    // if the file already exists, make sure it is writeable
    if (stat(tmp, &st) == 0)
    {
#ifndef   WIN32
        int failed = (access(tmp, W_OK) != 0);
#else  /* WIN32 */
		int failed = _access(tmp, 02 | 04);
#endif /* WIN32 */
		if (failed)
        {
            fprintf(stderr,
                "%s, line %d:\n "
                "Unable to write to STDF file, '%s' is write-protected.\n",
                __FILE__, __LINE__,
                tmp);
            return false;
        }
		// file exists and is writeable
		return true;
    }
    else  // File doesn't exist - check parent directory...
    {
        char *tok;
        char path[MAXPATHLEN] = "";

        // strtok_r() will strip off any leading '/', so we need to restore it...
        if(tmp[0] == '/')
            strcpy(path, "/");

        char *lasts(0);
        tok = strtok_r(tmp, "/", &lasts);

        while (tok != NULL)
        {
            if (path[0])
            {
                if (stat(path, &st) == 0)
                {   // directory exists
                    if ((st.st_mode & S_IFMT) != S_IFDIR)
                    {
                        fprintf(stderr,
                            "%s, line %d:\n "
                            "Unable to write to STDF file, '%s'.\n "
                            "File %s exists and is not a directory.\n",
                            __FILE__, __LINE__,
                            fname, path);
                        return false;
                    }
                }
                else
				{
#ifndef   WIN32
					int failed = mkdir(path, 0777);
					failed |= chmod(path, 0777);
#else  /* WIN32 */
					int failed = _mkdir(path);
#endif /* WIN32 */
					if (failed)
					{
						char errmsg[MAXPATHLEN];
						snprintf(errmsg, sizeof(errmsg), "Unable to create directory '%s'", path);
						perror(errmsg);
						return false;
					}
				}
            }
            if (!strlen(path) || path[strlen(path) - 1] != '/')
                strcat(path, "/");
            strcat(path, tok);
            tok = strtok_r(NULL, "/", &lasts);
        }

        if (tok = strrchr(path, '/'))
            *tok = '\0';                 // strip off filename

        // now check permission on parent directory of STDF file...
#ifndef   WIN32
		int failed = (access(path, W_OK) != 0);
#else  /* WIN32 */
		int failed = _access(path, 02 | 04);
#endif /* WIN32 */
        if (failed)
        {
            fprintf(stderr,
                "%s, line %d:\n "
                    "Unable to write to STDF file, '%s'.\n "
                    "Directory '%s' is write-protected.\n",
                    __FILE__, __LINE__,
                    fname, path);
            return false;
        }
    }
   return true;
}

namespace {
	std::shared_ptr<DCV::DcvStdFile> nullStdFile(new DcvStdFile("null", -1 /*slot*/));
}

DcvSTDF::DcvSTDF()
	: m_curStdFile(nullStdFile)
{
	initialize_DcvSTDF();
}

DcvSTDF::~DcvSTDF()
{
	close_and_rename();
}

// Constructor
DcvStdFile::DcvStdFile(std::string baseName, int slot)
	: m_load_time(convert_time_gmt_to_local((u4_integer)time(NULL)))
	, m_slot(slot)
	, m_stdf_fp(0)
	, m_std_is_created(false)
	, m_open_basename(baseName)
{
	m_PMR_generated.clear();
	m_PIR_generated.clear();
}

DcvStdFile::~DcvStdFile()
{
}

const std::string &DcvStdFile::GetBaseName()
{
	return m_open_basename;
}

// SetBaseName()
// Creates and switches to a new STDF file object, but does not fopen() the file.
// This is not used in Unison; it is for compatibility with ASLX.
// Legal slot values are 0..255
// Slot=-1 disables appending the slot number "_SlotN_SN1234" to the basename
void DcvSTDF::SetBaseName(const std::string &new_basename, int slot)
{
	// close and rename the current STDF file(s).
	if(m_curStdFile) {
		std::string oldBaseName = m_curStdFile->GetBaseName();
		if (new_basename == oldBaseName) {
			return;
		}
		m_curStdFile->close_and_rename();
		m_stdf_map.erase(oldBaseName);
	}

	std::shared_ptr<DcvStdFile> inst(new DcvStdFile(new_basename, slot));
	m_curStdFile = m_stdf_map[new_basename] = inst;

} // end DcvSTDF::SetBaseName()

// select_STDF_file is called for each measurement (MPR) written to the file.
// See comments in DcvStdf.h
std::shared_ptr<DCV::DcvStdFile> DcvSTDF::select_STDF_file(std::string newBaseName, int slot)
{
	std::shared_ptr<DcvStdFile> newStdFile = m_stdf_map[newBaseName];
	if (m_curStdFile)
	{
		if (newStdFile == m_curStdFile) {
			return m_curStdFile; // No change
		}
		// Close the current file
		// (but don't rename it from .std_open to .std)
		m_curStdFile->close_STDF_file();
	}

	if ( !newStdFile)
	{
		std::shared_ptr<DcvStdFile> inst(new DcvStdFile(newBaseName, slot));
		newStdFile = m_stdf_map[newBaseName] = inst;
	}
	m_curStdFile = newStdFile;

	// Open (or re-Open) the selected file
	m_curStdFile->open_STDF_file();

	return m_curStdFile;

} // end DcvSTDF::select_STDF_file()

// Returns true if either:
// the ".std_open" file was already open
// the ".std_open" file was reopened (after switching to a different file), or
// a new ".std_open" file was created.
bool DcvStdFile::open_STDF_file()
{
	if (m_stdf_fp) {
		// the ".std_open" file was already open
		return true;
	}

	if (m_std_is_created) {
		// Append; open or create the existing binary file for writing at end-of-file
		m_stdf_fp = fopen(m_full_pathname.c_str(), "ab");
		if (m_stdf_fp) {
			g_formatter->set_output_file_name(m_full_pathname.c_str());
			return true; // the ".std_open" file was reopened
		}
		// The old ".std_open" file is missing or unwritable
		// Continue and either create a new one
		// or print a message (in check_STDF_file())
	}

	std::string new_dir      = DcvDlogControl::GetDirectoryName();
	std::string new_basename = DcvDlogControl::GetBaseName(m_slot);

	// CreateFileName adds the optional timestamp
	std::string new_filename = CreateFileName(new_basename);
	std::string new_name = new_dir + new_filename + ".std_open";
	std::string new_full_pathname = new_name;

	bool directoryOK = check_STDF_file(new_full_pathname.c_str());
	if (!directoryOK) {
		// An error message has already been sent
		return false;
	}

	// Truncate binary file to zero length or create it for writing.
	// If the given file exists, its previous contents are destroyed.
	m_stdf_fp = fopen(new_full_pathname.c_str(), "wb");
	if (!m_stdf_fp)
	{
        fprintf(stderr,
            "%s, line %d:\n "
            "Can't open STDF file : '%s'\n",
            __FILE__, __LINE__,
            new_full_pathname.c_str());
		return false;
	}

	//            Without timestamp    With timestamp
	//            -----------------    --------------------
	// basename   sdu_ck               sdu_ck_Slot6_SN12345
	// filename   sdu_ck.std_open      sdu_ck_Slot6_SN12345_<timestamp>.std_open
	m_open_dir      = new_dir;
	m_open_basename = new_basename;
	m_open_filename = new_filename; // sdu_check_Slot6_SN11111111_<timestamp>
	m_full_pathname = new_full_pathname;

	// PMR = Pin Map Record
	m_PMR_generated.clear();
	// PIR = Part Identification
	m_PIR_generated.clear();

	m_load_time = convert_time_gmt_to_local((u4_integer)time(NULL));
	(g_formatter->get_MIR())->setup_t = m_load_time;

	g_formatter->set_output_file_name(m_full_pathname.c_str());

	g_STDFgen->initialize_STDF_data(); // SPR 161537 added

	// FAR = File Atttribute
	g_STDFgen->generate_FAR_record(m_stdf_fp);

	// MIR = Lot Info (= Master Info)
	g_STDFgen->generate_MIR_record(m_stdf_fp);

	// SDR = Site Description
	g_STDFgen->generate_SDR_record(m_stdf_fp);

	m_std_is_created = true;
	return true; // a new ".std_open" file was created.

} // end open_STDF_file()


void DcvStdFile::close_STDF_file()
{
	if (!m_stdf_fp) {
		return;
	}
	g_formatter->flush_output_buffer(m_stdf_fp);
	fclose(m_stdf_fp);
	m_stdf_fp = NULL;
	g_formatter->set_output_file_name("");

} // end DcvStdFile::close_STDF_file()

// close_and_rename()
// Updates the timestamp (if any) and changes the .extension
// from .std_open to .std.  Closing the file flushes the buffers.
// SPR 141669 - Re-open the file, add MRR, close it again.
void DcvStdFile::close_and_rename()
{
	if (m_std_is_created)
	{
		DcvStdFile::open_STDF_file();
		if (m_stdf_fp) {
			(g_formatter->get_MRR())->finish_t = m_last_time;
			g_STDFgen->generate_MRR_record(m_stdf_fp);
		}
	}

	close_STDF_file();

	if (m_std_is_created)
	{
		// To avoid clobbering the previous timestamped file for this slot,
		// make sure the timestamped STDF file has been open for at least 1 sec.
		u4_integer end_time(m_last_time);
		if ((end_time == m_load_time) && DcvDlogControl::GetTimestampEnable())
		{
			while (end_time == m_load_time) {
				usleep(100000); // 100mSec
				end_time = convert_time_gmt_to_local((u4_integer)time(NULL));
			}
			usleep(100000); // Another 100mSec to be sure we lost the race
		}

		// Updates the timestamp to the current time, and changes ".std_open" to ".std"
		std::string old_name = m_open_dir + m_open_filename + ".std_open";
		std::string new_name = m_open_dir + CreateFileName(m_open_basename) + ".std";
		rename(old_name.c_str(), new_name.c_str());
		m_std_is_created = false;
	}

} // end DcvStdFile::close_and_rename()


// The filename does not include the directory or .extension
const std::string DcvStdFile::CreateFileName(std::string baseName)
{
	std::string timeStamp = DcvDlogControl::GetStdfTimestampString();
	return baseName + timeStamp;
}

void DcvSTDF::initialize_DcvSTDF()
{
	if (!g_formatter) {
		g_formatter = new binary_STDF_formatter(DATALOGGER_NAME, REV);
	}

	if (!g_STDFgen) {
		g_STDFgen = new DCV_STDF_generator(g_formatter);
		// generic stdf record initialization...
		//g_STDFgen->initialize_STDF_data(); // SPR 161537 removed
	}
}

// initialize_site() is called at the beginning of every parametric and
// function test event.  This prevents the creation of empty STDF files
// (empty other than the header records) by deferring file creation
// until there is actually something to be logged.

void DcvStdFile::initialize_site(int site)
{
	if ( !open_STDF_file()) {
		// Can't create the output file.
		// An error message has already been sent
		return;
	}

    unsigned int lastSite = 255;
    if (site > lastSite)
	{
		// Error ...
        fprintf(stderr,
            "%s, line %d:\n "
            "slot (%d) out of range (0-%d)\n",
            __FILE__, __LINE__,
            site, lastSite);
		return;
	}

	if (!m_PIR_generated.count(site))
	{
		g_STDFgen->generate_PIR_record(m_stdf_fp, site);
		m_PIR_generated.insert(site);
	}

} // end initialize_site()


void DcvSTDF::close_and_rename()
{
	// Force all new .stdf files on the next record

	// SPR 141669 - Add an MRR record.
	// If there is an .stdf_open file with an open file descriptor,
	// process it first.  This avoids using more than one file descriptor.
	if(m_curStdFile) {
		m_curStdFile->close_and_rename(); // Also adds MRR
	}

	std::map<std::string, std::shared_ptr<DcvStdFile> >::iterator it = m_stdf_map.begin();
	while (it != m_stdf_map.end())
	{
		std::shared_ptr<DcvStdFile> stdFil = (*it++).second;
		if (stdFil) {
			stdFil->close_and_rename();
		}
	}
	// Don't clear the map here.

} // end DcvSTDF::close_and_rename()

// ExecEnd() occures when the SMC is terminated or Optool unloads the program
void DcvSTDF::ExecEnd()
{
	close_and_rename();
	m_stdf_map.clear();
}


// EndOfTest processing for one file.
// Generates PRR records for each slot, by writing the matching PRR
// for any slot with an uncomplete PIR/PRR pair.
void DcvStdFile::EndOfTest()
{
	if (m_PIR_generated.empty()) {
		return;
	}
	open_STDF_file();

	std::set<int>::iterator it = m_PIR_generated.begin();
	while (it != m_PIR_generated.end())
	{
		int site = (*it++);
		g_STDFgen->generate_PRR_record(m_stdf_fp, site);
	} // end for (site)
	m_PIR_generated.clear();

	// Close the ".std_open" file, but don't rename it to ".std".
	close_STDF_file();
}

// Send an EndOfTest to each file.
// This will send the matching PRR for the PIR/PRR pair.
void DcvSTDF::EndOfTest()
{
	std::map<std::string, std::shared_ptr<DcvStdFile> >::iterator it = m_stdf_map.begin();
	while (it != m_stdf_map.end())
	{
		std::shared_ptr<DcvStdFile> stdFil = (*it++).second;
		if (stdFil) {
			stdFil->EndOfTest();
		}
	}
}


void DcvSTDF::LogFloat(
	unsigned int  testID,
	int           slot,
	int           pin,
	double        value,
	double        min_data,
	double        max_data,
	const char   *unit,
	const char   *logMsg,
	bool          pinPassed,
	bool          disableScaling)
{

    // Avoid crashing if this field is not filled in (should never happen)
    // SPR 121299
    if (!logMsg)
       return;

	initialize_DcvSTDF();

	// Which file should we write this record into?
	std::string taskStdfName = DcvDlogControl::GetBaseName(slot);
	std::shared_ptr<DcvStdFile> stdFile = select_STDF_file(taskStdfName, slot);

	stdFile->LogFloat(testID, slot, pin, value, min_data, max_data, unit, logMsg, pinPassed, disableScaling);
}


void DcvStdFile::LogFloat(
	unsigned int  testID,
	int           slot,
	int           pin,
	double        value,
	double        min_data,
	double        max_data,
	const char   *unit,
	const char   *logMsg,
	bool          pinPassed,
	bool          disableScaling)
{
    initialize_site(slot); // generate PIR if needed

	// Save the timestamp of the most recent test for the MRR->finish_t
	m_last_time = convert_time_gmt_to_local((u4_integer)time(NULL));

	// Delayed generation of PMR records assures every pin has one,
	// without generating 192 or more records in every STDF file.
	if (!m_PMR_generated.count(pin))
	{
		g_STDFgen->generate_one_PMR_record(m_stdf_fp, pin, /*site*/ 1);
		m_PMR_generated.insert(pin);
	}

    // SPR 126794 - Always generate MPR's
	g_STDFgen->generate_MPR_record(
		m_stdf_fp, testID, slot, &pin,
		&value, 1, min_data, max_data,
		unit, logMsg, &pinPassed, disableScaling);
}

// end of file
