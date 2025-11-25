//////////////////////////////////////////////////////////////////////
//             Copyright 2001, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// DPRO_Common.hxx  --  
//
// This file defines some common constants used by DPRO 3GL+
//////////////////////////////////////////////////////////////////////
#ifndef DPRO_COMMON_HXX
#define DPRO_COMMON_HXX

#include <stdio.h>
#include <Pgid.hxx>

//we'll use an integer number as handle, -1 is invalid
#define BAD_DPRO_DOWNLOAD_NAME_ID -1

//I dont want to type the name too long, so instead of making it a class
//variable, I'll use MACRO
#define MAX_DPRO_DOWNLOAD_NAME_LEN 32

#define DPRO_NONE       0    //no dpro usage
#define DPRO_STROBE     1    //has dpro strobe
#define DPRO_DOWNLOAD   2    //has dpro download(end strobe)

//for VX4 tester, the DPRO hardware architecture and use model are completely
//changed. Define some constants for it here:
typedef enum Dpro_Submode
{
    DPRO_MODE1 = 0, //if only one capture on CT2 or CT4
    DPRO_MODE2, //if two captures on CT2 and CT4(what happens if CT3/CT4 pair is capture window?)
    DPRO_MODE4,  //All 4 markers are used for capture(or at least 3)
    LAST_DPRO_SUBMODE = DPRO_MODE4
} DPRO_SUBMODE;

extern const char *DproSubModeNames[];// = {"DPRO_M1", "DPRO_M2", "DPRO_M4"};

//this is the bits should be set for the DPRO submode in register PMDG on
//PECX(PATI) board. It uses bits 8 - 12(5 bits). To set these bits, the program
//should read the value of the register and OR with these values, then write
//to the register - for VX4 testers
extern const int32 DproSubModeValue[];// = {0x2400, 0x2500, 0x2600};

//enum type of DPRO 3GL+ data pattern compile error
typedef enum Dpro_Comp_Error
{
    NO_PIN = 0,   //pin is not presented
    NO_DPRO,      //pin has no DPRO usage
    NOT_STROBE,   //should be download, not strobe
    NOT_DOWNLOAD, //should be strobe, not download
    NOT_BANKSWITCH, //should be strobe/end strobe, not bank switch
    DIFF_PGID,    //pin group(include order) different
    DIFF_DOWNLOAD,//download id different
    NEED_MORE,    //pins are not complete
    DVM_ERROR,    //DVM mode error
    LAST_DPRO_ERROR
} DPRO_COMP_ERROR;

//the error recording stuff can take a lot of memory(if there are a lot of
//errors) because we want to make it user friendly(i.e. give user as much
//information as possible)

//this is a simple struct that record an error
typedef struct dpro_error
{
    int vector;  //which vector
    int check_pin; //the pin I'm checking now(pin group id)
    int error_pin; //the pin that has error while checking against 'check_pin'
} Dpro_Error;

//Pattern DPRO 3GL+ data compile error reporting mechanism
class DproCompilerErrMgr
{
private:
    //record number of errors for each type
    int NumErrors[LAST_DPRO_ERROR];
    //memory allocated for each error type
    int NumErrMem[LAST_DPRO_ERROR];
    //the errors, indexed by error type
    Dpro_Error *DproErrors[LAST_DPRO_ERROR];
    int ReallocSize;
public:
    DproCompilerErrMgr(int resize = 10);
    ~DproCompilerErrMgr();
    int GetNumErrors(DPRO_COMP_ERROR type) const;
    void ResetError();

};


inline int DproCompilerErrMgr::
GetNumErrors(DPRO_COMP_ERROR type) const
    {
    return NumErrors[type];
    }

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

