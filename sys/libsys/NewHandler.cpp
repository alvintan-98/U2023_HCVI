#include <exception>
#include <new>
#include <string.h>
#include <algorithm>
#include <iostream>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <BacktraceSupport.h>
// Constants
const size_t MAX_SYMS = 64; // Maximum lines in the backtrace
const size_t LINE_LEN = 256; // Max characters per line in the backtrace
const size_t BUFFER_SIZE = MAX_SYMS * (LINE_LEN+2); // For extra lines

const char alloc_str_prepend [] = "Bad Allocaton. Stack:\n";

// new_handler must throw an exception inheriting from type std::bad_alloc
class bad_alloc_exception : public std::bad_alloc
{
public:
    bad_alloc_exception() : std::bad_alloc()
    {
        std::copy(std::begin(alloc_str_prepend), std::end(alloc_str_prepend), buffer);
        LTXC::BacktraceSupport::provide_backtrace(buffer + sizeof(alloc_str_prepend)-1, LINE_LEN, MAX_SYMS, 3);

        buffer[sizeof(buffer)-1] = '\0';
    }
    bad_alloc_exception(const bad_alloc_exception & ot) : std::bad_alloc()
    {
        strncpy(buffer,ot.buffer,sizeof(buffer));
    }
    virtual ~bad_alloc_exception() throw ()
    {

    }
    virtual const char* what() const throw()
    {
        return buffer;
    }
private:
    char buffer[BUFFER_SIZE+sizeof(alloc_str_prepend)];
};

// New handler
// Provides a backtrace with the exception
void backtrace_new_handler()
{
    throw bad_alloc_exception();
}

// Sets the new handler to the above handler
std::new_handler initHandler()
{
    return std::set_new_handler(backtrace_new_handler);
}

// Initialize the new handler at global initialization time
std::new_handler oldHandler = initHandler();
