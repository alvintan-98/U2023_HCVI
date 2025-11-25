#include <sstream>
#include <mutex>

#pragma once

namespace stgcore {
namespace CommUtils {
    //! This TraceLog class provides a simple way to write messages to a system log file.
    //!
    //! A TraceLog object is an ostream, so messages can be appended to the
    //! file using the usual C++ programming style:
    //!
    //! \code
    //! TraceLog::error("patterns") << "The limit is " << limit << endl;
    //! TraceLog::warning("patterns") << "Unknown internal problem" << endl;
    //! \endcode
    //!
    //! The log files are formatted text files and are stored in
    //! /opt/ltx/testers/<tester-name>/log/<process-name>.txt. The format
    //! of each line in the file is:
    //!
    //! \verbatim [yyyy/mm/dd hh:mm:ss.nsecs severity tag process-id thread-id] message \endverbatim
    //!
    //! Severity is one of error, warning, info or debug.
    //!
    //! Multiple threads within a process may safely write to the log
    //! file at the same time. To ensure thread-safety, after obtaining the
    //! TraceLog object, the log file is locked until the endl is sent to
    //! flush the stream.
    //!
    //! The logging of debug messages can be activied via an environment
    //! variable or programatically. They are not logged by default. The
    //! LTXC_TRACELOG environment variable may be set with one or more
    //! comma separated tags to enable the relevant debug messages.
    //!
    //! \verbatim setenv LTXC_TRACELOG patterns,flow \endverbatim
    //!
    //! For further granularity, debug message tags may also specify an
    //! enabling bit mask:
    //!
    //! \verbatim setenv LTXC_TRACELOG patterns=0x5,flow=0x10 \endverbatim
    //!
    //! The caller may specify a particular bit (or set of bits) when
    //! calling the TraceLog. If the bitwise AND of these bits and the
    //! enabling bits is true, then the message will be printed.
    //!
    //! \code
    //! TraceLog::debug("patterns", 0x4) << "The limit is " << limit << endl;
    //! \endcode
    //!
    //! \warning Do not continue writing to the stream after sending the
    //! endl. You must obtain a new TraceLog object for the next message.
    //!
    //! \note There is a separate log file for each process.

    class TraceLog : public std::ostream
    {
    public:
        // Write different types of messages to the log file.

        static TraceLog& error(const char* tag);
        static TraceLog& warning(const char* tag);
        static TraceLog& info(const char* tag);
        static TraceLog& debug(const char* tag, signed int mask = ~0);

        // Check if a particular debug message is enabled.

        static bool isEnabled(const char* tag, signed int mask = ~0);

        // Enable or disable particular debug messages.

        static void setEnable(const char* tag, signed int mask);

        static void setTester(const std::string& tester);

    private:
        TraceLog();
        ~TraceLog();

        static TraceLog& instance(const char* type, const char* tag, bool enable);

        class Buffer : public std::streambuf
        {
        public:
            Buffer();
            virtual ~Buffer();

            // Public data members are ok because this is a private class.

            const char* type;
            const char* tag;
            bool        enabled;
            std::mutex  bufferMutex;

            int         fdLog;
            std::string newTester;

        protected:
            // All these are inherited from std::streambuf.

            virtual int             overflow(int c);
            virtual int             sync();
            virtual std::streamsize xsputn(const char*, std::streamsize n);

        private:
            int openLogFile();
            // Will use LTXC_TRACELOG_DIR if it is set,
            // otherwise will try LTX_TESTER. Will default to /tmp otherwise.
            std::string getFilename();

            // The actual buffer which contains the message to be logged
            // as it is being accumulated.

            std::string buffer;
        };

        Buffer buffer;
    };
}
}
