#include "EVm_Exception.h"
#include <string.h>
#include <stdio.h>

base_msd_exception::base_msd_exception(const char* msg, const char* fileName, int line) : std::exception(), m_line(line) 
{
    if (fileName) {
        strncpy(m_fileName, fileName, EXCEPTION_TEXT_BUFFER_SIZE - 1);
        m_fileName[EXCEPTION_TEXT_BUFFER_SIZE - 1] = '\0';
    }
    else 
        m_fileName[0] = '\0';

    if (msg) {
        strncpy(m_msg, msg, EXCEPTION_TEXT_BUFFER_SIZE - 1);
        m_msg[EXCEPTION_TEXT_BUFFER_SIZE - 1] = '\0';
    }
    else 
        m_msg[0] = '\0';

}

e_invalid_addr::e_invalid_addr(unsigned int addr, const char* fileName, int line) 
        : base_msd_exception(0, fileName, line), m_addr(addr) 
{
    sprintf(m_msg, "Invalid address 0x%8.8lX", addr);
}

