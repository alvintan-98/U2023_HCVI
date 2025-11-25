#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// To avoid testID conflicts, a DCV STDF file cannot contain data
// for different instruments (qfvi v.s. qtmu), or different diag types (cal, vrf, ck).
//
// For ASLX and R15.X, only one STDF file is updated per program load.
// The entire diag (qfvi_cal, qfvi_ck, or qfvi_vrf) runs on each slot
// before going to the next slot.
//
// ASLX
//   ASLX STDF files normally contains one run of one diag on one slot.
//   When looping using the "maintenance grid", multiple STDF files are created,
//   with the slot and timestamp as part of the filename.
//   When looping in the "Engineering interface" using the "multiple run" button,
//   the STDF file contains multiple runs of one diag on one slot,
//   and only one timestamp.
//
// OPTOOL
//   For optool "diag sequencer" mode, each STDF file contains
//   one run of one diag on multiple slots.
//   The STDF filename is not timestamped (e.g. qfvi_cal.h1.std).
//   When looping on a sequence, e.g. 10 loops of (qfvi_cal, qfvi_vrf) = 20 diag runs,
//   each diags is loaded, executed on all qfvi slots, and unloaded,
//   creating a new STDF file for each loop, overwriting the previous STDF file at unload.
//   A script is used to look for new STDF files and "collect" them for each loop,
//   before they are overwritten by the next loop iteration.  The script also timestamps the files.
//
//   When the sequence contains only a single diag (or using the production panel),
//   the diag is not unloaded and reloaded between runs, in which case
//   the STDF file (qfvi_cal.hi.std) contains multiple runs of one diag on all qfvi slots.
//
// SMC
//   For SMC, diags are executed as a series of tasks, organized into "task groups".
//   A "task group" is equivalent to a diag (e.g. qfvi_cal is a task group).
//   Tasks from multiple instruments can be selected, executed, and looped-on,
//   with no unloading.  Each task has the name of the STDF file it belongs in.
//   Any combination of tasks can be selected, across multiple instrument types,
//   and each task has a separate entry to specify the STDF name.
//
//   An SMC session is defined as (start SMC, loop on one or more diags, exit SMC)
//   One session will create a collection of STDF files, typically one per task group,
//   where each STDF file contains multiple loops of multiple slots of a signel diag,
//   with no overwrites.  No "collect" script is needed.
//
//   For SMC, the DcvSTDF class creates a collection of ".std_open" files,
//   (e.g. qfvi_cal.std_open, qfvi_vrf.std_open).  There is no arbitrary limit
//   to the number of .std output files that can be ".std_open" at the same time.
//   Only one file is actually open at a time to conserve file descriptors.
//   All of the .std_open files are renamed to ".std" at session unload (SMC exit).

// IMPORT LIBRARIES ************************************************************

#include "DCV_STDFV4_record_types.h"        // For u4_integer

#include <string>
#include <set>
#include <map>
#include <memory>

namespace DCV {

//******************************************************************************
//******************************************************************************
// The DcvSTDF class creates an an object of type DcvStdFile
// for each ".std_open" file.
// Output switches to the correct file on each record.
//
class DcvStdFile {

private:
	int             m_slot; // slot == site. -1 = all sites
	// Program load time (becomes MIR->setup_t)
	u4_integer      m_load_time;
	// m_last_time becomes MRR->finish_t = time the last measurement was logged (to this file)
	u4_integer      m_last_time;

	// m_std_is_created indicates that the ".std_open" file has been created,
	// the header records, plus at least one MPR record has been written to it.
	// It is false until the first measurement is datalogged.
	bool            m_std_is_created;

	// m_stdf_fp - Non-null indicates the file is open for write (or append)
	FILE           *m_stdf_fp;

	// PIR_generated
	// The slot is added to set, when a PIR = Part Identification has been generated for this slot,
	// and removed when the matching PRR (of the PIR/PRR pair) is generated.
	std::set<int>    m_PIR_generated;

	// PMR_generated
	//   This set is cleared in the constructor.  The first time a pin is logged,
	//   a corresponding Pin Map Record (PMR) is prepended, just prior to the MPR.
	//   Once added to the set, it is never removed, which prevents repeating the same PMR.
	std::set<int>    m_PMR_generated;

	std::string      m_open_dir;      // Directory only
	std::string      m_open_basename; // Basename (no timestamp or .extension)
	std::string      m_open_filename; // Filename (no extension)
	std::string      m_full_pathname;

private:
	void             initialize_site(int site);

public:
	// Constructor DcvStdFile::DcvStdFile();
	DcvStdFile(std::string baseName, int slot);

	// Destructor
	~DcvStdFile();

	// CreateFileName() should be called when a DcfStdFile is opened or renamed.
	// It creates a filename by adding the (optional) timestamp
	// from DcvDlogControl::GetStdfTimestampString()
	// (does not include the directory or .extension)
	static  const std::string  CreateFileName(std::string baseName);

	const std::string  &GetBaseName();

	// Opens the STDF file for append.
	// Side effects:
	// Creates the file if needed, writes the header records if not already.
	bool                open_STDF_file();

	// Temporarily closes the ".std_open" file so we can switch to a different one.
	void                close_STDF_file();

	// This is the final "close"
	// The extension is ".std_open" while open, renamed to ".std" on close.
	void                close_and_rename();

	void                LogFloat(
		unsigned int  testID,
		int           site,
		int           pin,
		double        value,
		double        min_data,
		double        max_data,
		const char   *unit,
		const char   *logMsg,
		bool          pinPassed,
		bool          disableScaling);

	void EndOfTest();

}; // end class DcvStdFile

// CLASS DECLARATION ***********************************************************

// For Unison (both Optool and SMC), multiple STDF files are written per run.
// (STDF names are selectable on a task-by-task basis, in the diag's XML file).
//
// For Envision and ASLX, there is only one open at a time.



class DcvSTDF
{
public:

	// The following functions are to be coded by the DatalogFormat programmer.
	void ExecEnd();
	void EndOfTest();
	void Reset();

	// Basename is the first part of the filename (before the timestamp and .extension)
	// SetBaseName() close and renames the old STDF, CSV, and Ascii files
	// when the filename changes, but does not store the passed-in name.
	void                  SetBaseName(const std::string &new_basename, int slot);

private:

	// m_stdf_map is the collection of active STDF files (one per task group)
	// The index is the basename (with slot but without the timestamp)
	std::map<std::string, std::shared_ptr<DCV::DcvStdFile> > m_stdf_map;

	// m_DcvStdFile remembers the DcvStdFile which was most recently written into.
	// It may have been a long time ago, since some tasks
	// do not send anything to the STDF file.
	// It will be NULL either before the diag has started,
	// or after the session has ended.
	std::shared_ptr<DCV::DcvStdFile> m_curStdFile;

public:
	// LogFloat() switches to the file associated with this task,
	// and then sends an MPR record to the file.
	// The first record creates the ".std_open" file and writes to it.
	void LogFloat(
		unsigned int testID, int site, int pin,
		double value, double min_data, double max_data,
		const char *unit, const char *logMsg, bool testPassed,
		bool disableScaling);

	DcvSTDF( void );
	~DcvSTDF( void );

private:
	// select_STDF_file is called for each measurement (MPR) written to the file.
	// It checks that the STDF name is correct, and if not,
	// ir closes, but does not rename, the current .std_open file (if any),
	// creates a new DcvStdFile with the new name (if it does not exist)
	// opens the .std_open file,
	// and writes the STDF file header (if not already written).
	//
	std::shared_ptr<DcvStdFile> select_STDF_file(std::string newBaseName, int slot);

public:
	static void  initialize_DcvSTDF();

	// Close and rename all files. (called at program unload)
	void  close_and_rename();

}; // class DcvSTDF */

}; // end namespace DCV
