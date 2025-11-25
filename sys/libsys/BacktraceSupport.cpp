#include "BacktraceSupport.h"
#include "string"
#include "dlfcn.h"
#include <execinfo.h> // backtrace
#include <cxa_demangle.h>
#include <math.h>
#include <iostream>
#include <map>
#include <sstream>
#include <limits>
#include <vector>
#include <cstdio>
#include <cstring>
#include <memory>
#include <boost/container/flat_map.hpp>

namespace LTXC { namespace BacktraceSupport {

// The code below is not 'allocation' safe.
// boost flat_map, std::string and stringstream do allocations.
// popen may also not be entirely safe to be used from a signal handler.
// Given a symbol pointer (from backtrace), and the DL info from dladdr
// returns a filename and line number, or an empty string and 0.


// This map stores by pointer, not string, so that if a library gets reloaded
// it won't map to the same data
typedef std::pair<void*,ptrdiff_t> file_line_key_type;
typedef std::map<file_line_key_type, std::string> fileline_map_type;
namespace
{
    std::mutex fileAndLineMapMutex {};
    fileline_map_type & fileAndLineMap()
    {
        static fileline_map_type * instance = new fileline_map_type;
        return *instance;
    }

    std::string DoAddr2Line(void* fbase, const char * fname, ptrdiff_t offset)
    {
        std::string ret;
        std::lock_guard lck { fileAndLineMapMutex };
        file_line_key_type key(fbase, offset);
        fileline_map_type & map = fileAndLineMap();
        fileline_map_type::iterator it = map.find(key);
        if (it != map.end())
        {
            ret = it->second;
            return ret;
        }

        char buffer[1024] = {0};
        if (!snprintf(buffer, sizeof(buffer), "addr2line -e %s 0x%x 2>/dev/null", fname, (int)offset))
            return ret;

        FILE * pipe = popen(buffer, "r");

        if (!pipe)
            return ret;

        *buffer = '\0';
        if (!fgets(buffer, 1024, pipe))
            return ret;

        pclose(pipe);

        ret = buffer;
        map[key] = ret;
        return ret;
    }
}

typedef std::pair<std::string, size_t> file_line_pair_type;
file_line_pair_type GetFileAndLine(void * sym, const Dl_info & info)
{
    file_line_pair_type ret;

    if (!info.dli_fname)
        return ret;

    ptrdiff_t offset = static_cast<char*>(sym) -
                       static_cast<char *>(info.dli_fbase) - 1;

    std::string buffer = DoAddr2Line(info.dli_fbase, info.dli_fname, offset);
    std::stringstream strm(buffer);
    std::string file;
    size_t line;

    if (!std::getline(strm,file,':'))
        return ret;

    if (file.compare("??") == 0)
        return ret;

    strm >> line;

    ret.first = file;
    ret.second = line;

    return ret;
}

size_t demangle(const char * str, char *& outbuf, size_t bufsize)
{
    using namespace __cxxabiv1::__libcxxabi;

    // aligned as it stores data structures in it (cxa_demangle.cpp aligns)
    __attribute((aligned(16))) char tbuf[buffer_size(str)];

    // Created the demangle data tree
    __demangle_tree tree(str, tbuf, sizeof(tbuf));
    if (tree.__status() == invalid_mangled_name)
        tree.__parse(); // parses the mangled string

    // If success,
    if (tree.__status() == success)
    {
        size_t size = tree.size();
        // Make use of GCC's extension for static arrays of dynamic size
        // Can switch to calloc if necessary
        char buf2[size+1]; // size + 1 to make room for null byte at the end
        char * final = tree.__get_demangled_name(buf2);
        *final++ = '\0'; // Make sure the last char is a null byte
        // If the size is greater than our predefined line length,
        // tack on '...' at the end of the string, leaving room for the \n as well
        if (size > bufsize)
        {
            buf2[bufsize-4] = '.';
            buf2[bufsize-3] = '.';
            buf2[bufsize-2] = '.';
            size = bufsize-1;
        }
        // Copy into the output buffer
        strncpy(outbuf, buf2, size);
        outbuf[size] = '\n';
        outbuf += size+1; // size+1 includes \n
        return size;
    }
    else
    {
        // Otherwise, just copy the symbol name over
        size_t len = std::min(strlen(str), bufsize-1);
        strncpy(outbuf,str,len);
        outbuf[len] = '\n';
        outbuf += len+1;
        return len;
    }
}

std::string get_selfpath()
{
    char buff[1024];
    ssize_t len = readlink("/proc/self/exe", buff, sizeof(buff)-1);
    if (len != -1)
    {
        buff[len] = '\0';
        return std::string(buff);
    }
    /* handle error condition */
    return std::string();
}

std::string exec(const char* cmd)
{
    std::shared_ptr<FILE> pipe(popen(cmd, "r"), pclose);
    if (!pipe)
        return "ERROR";
    char buffer[128];
    std::string result = "";
    while (!feof(pipe.get())) {
        if (fgets(buffer, 128, pipe.get()) != NULL)
            result += buffer;
    }
    return result;
}

// generate and process a backtrace (stacktrace)
char * provide_backtrace(char buf[], size_t max_line_length, size_t max_syms, size_t skip, bool showLines)
{
    char * ptr = buf;
    if (max_line_length * max_syms == 0)
        return ptr;

    void * syms[max_syms];
    size_t count = (size_t)backtrace( syms, max_syms );
    bool inUserCode = false;

    return process_backtrace(buf, syms, count, max_line_length, max_syms, skip, showLines, inUserCode);
}

// Provides a stacktrace that is demangled, given the stacktrace 
// If there is user code (something under /tmp/ like an application library) seen in the stack,
// then the stack is shortened to only show the user code and one non-user method next to it (that was
// called by the user code)
char *  process_backtrace(char buf[], void ** syms, size_t count, size_t max_line_length, size_t max_syms, bool skip, bool showLines, bool & inUserCode)
{
    char * ptr = buf;
    const char * last_sname = NULL;
    // See if we have user code in the stack or not
    for(size_t it = skip; it < count; ++it)
    {
        Dl_info info;
        if (dladdr (syms[it], &info))
        {
            // applibs are copied to /tmp/
            if (info.dli_fname && strncmp(info.dli_fname, "/tmp/", 4) == 0)
            {
                inUserCode = true;
                break;
            }
        }
    }

    for(size_t it = skip; it < count; ++it)
    {
        Dl_info info;
        if (dladdr (syms[it], &info))
        {
            // applibs are copied to /tmp/
            // If the stack had an applib in it, output a shorter stack
            // Otherwise, output the full stack
            if (!inUserCode || (info.dli_fname && strncmp(info.dli_fname, "/tmp/", 4) == 0))
            {
                if (info.dli_sname)
                {
                    // Prepend the last entry in the stack (the API that the customer code called)
                    // No need to keep track of the length returned by demangle - it takes up one of the lines of max_syms
                    if (last_sname)
                    {
                        *ptr = '\t'; ++ptr;
                        demangle(last_sname, ptr, max_line_length - 1);
                        *ptr = '\0';
                        last_sname = NULL;
                    }

                    const char * startLine = ptr;

                    *ptr = '\t'; ++ptr;
                    demangle(info.dli_sname, ptr, max_line_length - 1);
                    *ptr = '\0';

                    // If we have a filename from an applib, append it to the demangled name
                    if (info.dli_fname && (inUserCode || showLines))
                    {
                        size_t len = (ptr - startLine);

                        // Skip past the /tmp/.../
                        const char * file = strchr(info.dli_fname + 5, '/');
                        if (file)
                            ++file;
                        else
                            file = info.dli_fname;
                        size_t printLen = snprintf(NULL, 0, " - %s\n", file) + 1; // +1 from \0
                        if (max_line_length - len > printLen)
                        {
                            ptr -= 1;
                            ptr += snprintf(ptr, printLen, " - %s\n", file);
                            len = (ptr - startLine);
                        }

                        file_line_pair_type flinfo = GetFileAndLine(syms[it],info);
                        if (!flinfo.first.empty())
                        {
                        	// 32_to_64_porting
                            size_t printLen = snprintf(NULL, 0, "(%s:%zu)\n", flinfo.first.c_str(),flinfo.second) + 1; // +1 from \0
                            if (max_line_length - len > printLen)
                            {
                                ptr -= 1; // \n
							// 32_to_64_porting
                                ptr += snprintf(ptr, printLen, "(%s:%zu)\n", flinfo.first.c_str(),flinfo.second);
                                len = (ptr - startLine);
                            }
                        }
                    }
                }

            }
            else if (info.dli_sname && info.dli_sname[0] != '\0')
            {
                // Keeps track of the last non-user stack name seen for the above code
                last_sname = info.dli_sname;
            }
        }
    }
    *ptr = '\0';
    return ptr;
}


/**
 * This function produces a stack backtrace with demangled function & method names.
 *
 * @param callerAddress Used to set the base memory address
 *
 * @return std::string containing the backtrace
 */
std::string GetStackStringSimple(void* callerAddress)
{
    void* callstack[128];
    const int nMaxFrames = sizeof(callstack) / sizeof(callstack[0]);
    char buf[1024];

    int nFrames    = backtrace(callstack, nMaxFrames);
    callstack[1]   = callerAddress;
    char** symbols = backtrace_symbols(callstack, nFrames);

    // Get the executable path
    std::string exePath = LTXC::BacktraceSupport::get_selfpath();

    std::ostringstream trace_buf;
    for (int i = 1; i < nFrames; i++)
    {
//        printf("%s\n", symbols[i]);

        // Lookup the line numbers
        // NOTE: Removed all exec(...) calls from this function due to it causing deadlocks.
        std::string addrLookup;

        // Trim the redundant address information off the end e.g. [0xf0645c0f]
        std::string trimmedSymbol = symbols[i];
        trimmedSymbol = trimmedSymbol.substr(0, trimmedSymbol.find_last_of('['));

        Dl_info info;
        if (dladdr(callstack[i], &info) && info.dli_sname)
        {
            char* demangled = NULL;
            int status = -1;
            if (info.dli_sname[0] == '_')
                demangled = abi::__cxa_demangle(info.dli_sname, // mangled name
                                                NULL,           // unmangled name pointer
                                                0,              // unmangled name size
                                                &status);       // status

            snprintf(buf, sizeof(buf), "%-3d %*p   %s\n",
                     i,
                     int(2 + sizeof(void*) * 2), callstack[i],
                     status == 0 ? demangled : info.dli_sname == 0 ? trimmedSymbol.c_str() : info.dli_sname);
            free(demangled);
        }
        else
        {
            snprintf(buf, sizeof(buf), "%-3d %*p   %s\n",
                     i,
                     int(2 + sizeof(void*) * 2), callstack[i],
                     trimmedSymbol.c_str());
        }
        trace_buf << buf;
    }

    // Cleanup
    free(symbols);

    if (nFrames == nMaxFrames)
        trace_buf << "[truncated]\n";

    return trace_buf.str();
}

void ResetFileLineCache()
{
    std::lock_guard lck { fileAndLineMapMutex };
    fileAndLineMap().clear();
}

// Call backtrace once - it causes a calls to malloc that only happen on the first call
// This happens due to a call to dlopen in libgcc_s.so
// See http://sourceware.org/bugzilla/show_bug.cgi?id=956
bool initBacktrace()
{
    void *syms[1];
    backtrace( syms, 1 );
    return true;
}

// Initialize the new handler at global initialization time
bool dummy = initBacktrace();

std::string GetStackString()
{
    const size_t MAX_SYMS = 64; // Maximum lines in the backtrace
    const size_t LINE_LEN = 256; // Max characters per line in the backtrace
    const size_t BUFFER_SIZE = MAX_SYMS * (LINE_LEN+2); // For extra lines

    const char alloc_str_prepend [] = "Stack:\n";

    char buffer[BUFFER_SIZE+sizeof(alloc_str_prepend)];
    std::copy(std::begin(alloc_str_prepend), std::end(alloc_str_prepend), buffer);
    LTXC::BacktraceSupport::provide_backtrace(buffer + sizeof(alloc_str_prepend)-1, LINE_LEN, MAX_SYMS, 0, true);
    buffer[sizeof(buffer)-1] = '\0';

    return buffer;
}


} } // End namespace LTXC::BacktraceSupport




