/*
 *  blf.h - header structure of a BLF format
 *  
 *           Copyright 2001, LTX Corporation
 *
 *  Revision History:
 *
 *    01-02-13  pssm   SPR LTXun14139 - created from 'elf2blf.c'
 */

typedef struct
{
  unsigned int fileLength;
  unsigned int startAddress;
} BLF_HEADER;

