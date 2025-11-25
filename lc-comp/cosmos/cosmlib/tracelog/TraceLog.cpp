#include "TraceLog.h"
#include <fcntl.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <vector>
#include "boost/algorithm/string/split.hpp"
#include "boost/algorithm/string/trim.hpp"
#include "boost/filesystem.hpp"

using namespace std;
using namespace LTXC::Cosmos;


//-----------------------------------------------------------------------------
//!
//! Writes an error message to the log file:
//!
//! \code
//! TraceLog::error("patterns") << "The limit is " << limit << std::endl;
//! \endcode
//!
//-----------------------------------------------------------------------------

TraceLog &TraceLog::error(const char *tag)
{
	return instance("Error", tag, true);
}


//-----------------------------------------------------------------------------
//!
//! Writes a warning message to the log file:
//!
//! \code
//! TraceLog::warning("patterns") << "The limit is " << limit << std::endl;
//! \endcode
//!
//-----------------------------------------------------------------------------

TraceLog &TraceLog::warning(const char *tag)
{
	return instance("Warning", tag, true);
}


//-----------------------------------------------------------------------------
//!
//! Writes an informational warning message to the log file:
//!
//! \code
//! TraceLog::info("patterns") << "The limit is " << limit << std::endl;
//! \endcode
//!
//! These messages are always written, so don't use informational messages
//! for comfort noise.
//!
//-----------------------------------------------------------------------------

TraceLog &TraceLog::info(const char *tag)
{
	return instance("Info", tag, true);
}


//-----------------------------------------------------------------------------
//!
//! Writes a debug message to the log file:
//!
//! \code
//! TraceLog::debug("patterns") << "The limit is " << limit << std::endl;
//! \endcode
//!
//! \note Debug messages are only written if enabled.
//!
//-----------------------------------------------------------------------------

TraceLog &TraceLog::debug(const char *tag, signed int mask)
{
	return instance("Debug", tag, isEnabled(tag, mask));
}


//-----------------------------------------------------------------------------
//
// Returns a singleton TraceLog stream. The stream is locked until it receives
// a std::endl.
//
//-----------------------------------------------------------------------------

TraceLog &TraceLog::instance(const char *type, const char *tag, bool enable)
{
	static TraceLog *traceLog = new TraceLog();

	traceLog->buffer.bufferMutex.lock();
	traceLog->buffer.tag  = tag;
	traceLog->buffer.type = type;
	traceLog->buffer.enabled = enable;

	return *traceLog;
}


//-----------------------------------------------------------------------------
//
// Parses the LTXC_TRACELOG environment variable to see which debug tags should
// be enabled.
//
//-----------------------------------------------------------------------------

static map<string, signed int> parseEnv()
{
	map<string, signed int> envs;
	const char *env = getenv("LTXC_TRACELOG");

	if (env)
	{
		vector<string> fields;
		boost::split(fields, env, boost::is_any_of(","));

		for (size_t i = 0; i != fields.size(); ++i)
		{
			vector<string> keys;
			boost::split(keys, fields[i], boost::is_any_of("="));

			if (keys.size() > 0)
			{
				signed int val = -1;
				if (keys.size() > 1)
					val = strtol(keys[1].c_str(), 0, 0);

				boost::trim(keys[0]);
				envs[keys[0]] = val;
			}
		}
	}

	return envs;
}


//-----------------------------------------------------------------------------
//!
//! Check if a particular debug tag is enabled.
//!
//! If collecting the data to be logged for a debug message is going to harm
//! performance, the caller can first check to see if the message has been
//! enabled.
//!
//! \code
//! if (TraceLog::isEnabled("patterns", 0x1))
//! {
//!   // Collect the data to be logged.
//!   ...
//!   // And then log it.
//!   TraceLog::debug("patterns", 0x1) << data << endl;
//! }
//! \endcode
//!
//-----------------------------------------------------------------------------

bool TraceLog::isEnabled(const char *tag, signed int mask)
{
	static map<string, signed int> envs = parseEnv();

	if (envs.empty())
		return false;

	auto it = envs.find(tag);
	if (it != envs.end())
		return (it->second & mask);

	return false;
}


//-----------------------------------------------------------------------------
//!
//! Enable or disable a particular debug tag's mask.
//!
//! This method can be called to programatically enable or disable a
//! particular debug tag. If the mask is set to zero, then the tag is
//! disabled.
//!
//! \code
//! TraceLog::setEnable("patterns", 0x7));
//! \endcode
//!
//-----------------------------------------------------------------------------

void TraceLog::setEnable(const char *tag, signed int mask)
{
	// TBD??
}


TraceLog::TraceLog() : ostream(&buffer)
{
}


TraceLog::~TraceLog()
{
	// Flush the buffer.

	buffer.pubsync();
}


TraceLog::Buffer::Buffer() : streambuf()
{
}


TraceLog::Buffer::~Buffer()
{
}


int TraceLog::Buffer::overflow(int c)
{
	// Make sure we own the lock ??

	if (enabled)
		buffer += (char)c;

	return c;
}


int TraceLog::Buffer::sync()
{
	static int fd = -1;

	// Make sure we own the lock ??

	if (enabled)
	{
		// Only open the log file the first time. If we are never
		// enabled, the the file will never be created.

		if (fd == -1)
			fd = openLogFile();

        if (fd != -1)
        {
            // What time is it?

            struct timespec tsp;
            clock_gettime(CLOCK_REALTIME, &tsp);

            char tbuffer[80];
            struct tm *timeinfo = localtime(&tsp.tv_sec);
            strftime(tbuffer, 80, "%Y/%m/%d %k:%M:%S", timeinfo);

            // Format the output line.

            stringstream sbuffer;
            sbuffer << "[" 
                    << tbuffer << "." << setw(9) << setfill('0') << tsp.tv_nsec
                    << " " << type << " " << tag << " "
                    << getpid() << " " << syscall(SYS_gettid) << "] " << buffer;

            // Do a single atomic write.

            ::write(fd, sbuffer.str().c_str(), sbuffer.str().length());

            buffer.erase();
        }
	}

	bufferMutex.unlock();
	return 0;
}


streamsize TraceLog::Buffer::xsputn(const char *s, streamsize n)
{
	// Make sure we own the lock ??

	if (enabled)
		buffer.append(s, n);

	return n;
}


//-----------------------------------------------------------------------------
//
// Open the appropriate log file.
//
//-----------------------------------------------------------------------------

int TraceLog::Buffer::openLogFile()
{
	const int MaxLogFileSize = 128*1024;    // Arbitrary limit.

	// We are going to append onto the end of any existing log file.

	int flags = O_CREAT|O_WRONLY|O_APPEND;
	string filename = getFilename();

	// If the log file is too big, then move it to a backup and start a new one.

	struct stat buf;
	if ((stat(filename.c_str(), &buf) != -1) && (buf.st_size > MaxLogFileSize))
	{
		string backup = filename + ".bak";
		(void) rename(filename.c_str(), backup.c_str());
		flags |= O_TRUNC;
	}

	// Ready to go.

	return open(filename.c_str(), flags, 0660);
}


//-----------------------------------------------------------------------------
//
// What is the name of our log file?
//
//-----------------------------------------------------------------------------

string TraceLog::Buffer::getFilename()
{
	namespace fs = boost::filesystem;
	fs::path dir;

	// What directory will we use?

	const char *envDir = getenv("LTXC_TRACELOG_DIR");
	if (envDir)
        dir = envDir;
    else
	{
		const char *tester = getenv("LTX_TESTER");
		if (tester)
			dir = fs::path("/opt/ltx/testers/") / tester / "/log/";
		else
			dir = "/tmp/";
	}

    // Make sure the directory exists

	fs::create_directories(dir);

	// What is the name of the log file?

	ifstream cmdline("/proc/self/cmdline");
	string process;
	cmdline >> process;

	// Remove any leading directory paths.

	size_t found = process.rfind('/');
	if (found)
		process.erase(0, found+1);

	// Why do we assign process.c_str() into process?
	// The reason is that the /proc/self/cmdline file has a trailing zero
	// (null byte) at the end of the process name. The extraction operator
	// above ends up putting this trailing zero into the process string.
	// So if we just concatenate dir + process + ".txt", we get the null
	// byte stored before the ".txt". If we try to call c_str() on the
	// return value from this function, the .txt extension is effectively
	// past the end of the string and is not seen.

	process = std::string(process.c_str());

	return (dir / (process + ".txt")).string();
}

