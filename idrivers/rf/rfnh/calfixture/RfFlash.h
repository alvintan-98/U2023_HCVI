#if _MSC_VER > 1000
#pragma once
#endif
#ifndef RF16LIB_RFFLASH_H
#define RF16LIB_RFFLASH_H


//------------------------------------------------------------------------------
// Read/Write a generic flash page.
// Read does not check validity of data, and cannot "fail".
// Page writes are verified by read the page back and comparing.
// Users of Dut Site Flash pages should create their own verification scheme (i.e. checksum).
//------------------------------------------------------------------------------

const unsigned int iFlashPageSize = 128;

void ReadDutFlashPage( unsigned int chip, unsigned int page, unsigned char *pageData );
#endif // RF16LIB_RFFLASH_H
