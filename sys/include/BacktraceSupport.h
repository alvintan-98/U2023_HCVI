#pragma once
#include <string>
#include <dlfcn.h> // Dl_info

namespace LTXC
{
    namespace BacktraceSupport
    {
        // demangles str into outbuf at most bufsize characters
        // Requires outbuf be at least bufsize characters long
        // Returns number of characters written
        // Side effects:
        //  Appends a \n to the end of the outbuf
        //  outbuf is pointing to the last char written + 1 location
        //  If the bufsize is too small, last 3 characters are replaced with ...
        size_t demangle(const char * str, char *& outbuf, size_t bufsize);

        // generate and process a backtrace
        char * provide_backtrace(char buf[], size_t max_line_length, size_t max_syms, size_t skip, bool showLines = false);

        // Provides a backtrace that demangles symbol names without allocating memory
        // Requires a backtrace to be passed in as 'syms' below
        // Requires buf be at least max_line_length*max_syms characters long
        // max_line_length - maximum characters per line
        // max_syms is the maximum number of symbols to trace
        // skip is the number of symbols to skip - useful if you don't want the callee in the trace
        // syms - symbols from backtrace
        // count - number of symbols from backtrace
        char * process_backtrace(char buf[], void ** syms, size_t count, size_t max_line_length, size_t max_syms, bool skip, bool showLines, bool & inUserCode);

        // Given an element of the array returned by 'backtrace(...)'
        // And the Dl_info setup through 'dladdr(element, info)'
        // Returns a pair of string and size_t, filename and line number
        // filename will be .empty() if it failed
        typedef std::pair<std::string, size_t> file_line_pair_type;
        file_line_pair_type GetFileAndLine(void * sym, const Dl_info & info);

        std::string get_selfpath();

        std::string GetStackStringSimple(void *callerAddress);

        void ResetFileLineCache();
    }
}

std::string GetStackString();

