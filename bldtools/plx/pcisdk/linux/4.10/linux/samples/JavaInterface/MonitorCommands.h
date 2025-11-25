#ifndef _MONITOR_COMMANDS_H
#define _MONITOR_COMMANDS_H

/******************************************************************************
 *
 * File Name:
 *
 *      MonitorCommands.h
 *
 * Description:
 *
 *      Header for the Monitor commands
 *
 * Revision History:
 *
 *      05-31-02 : PCI SDK v3.50
 *
 ******************************************************************************/


#include "RegisterDefs.h"


typedef enum _BarNum {BAR0VA,BAR1VA,BAR2VA,
                      BAR3VA,BAR4VA,BAR5VA,
		      EEPROMVA,BARHBA} 
              BarNum;
#define MAXWORD 5
#define MAXLENGTH 17

/*************************************
*          Functions
*************************************/
void
Command_Version(
    void
    );

void
Command_Help(
    void
    );

void
Command_Dev(
    char *Args
    );

void
Command_Reset(
    void
    );

void
Command_PciRegs(
    char *Args
    );

void
Command_Regs(
    U8    Regs,
    char *Args
    );

void
Command_Eep(
    char *Args
    );

void
Command_MemRead(
    char *Args,
    char  size,
    BarNum BaseVa,
    char *filename = NULL
    );

void
Command_MemWrite(
    char *Args,
    char  size,
    BarNum BaseVa
    );

void
Command_Scan(
    void
    );

void
TCommand_MemWrite(
    char *Args,
    char  size,
    BarNum BaseVa
    );

BOOLEAN ExitLoop();
void Write(U32 Addr,ULONGLONG Value,char size);
int DisplayPhysicalAddr(HANDLE hDevice);
int DisplayHBufAddr(HANDLE hDevice);
int Process_File(FILE *infile);
void Command_LoadFile(char *Args);
#endif
