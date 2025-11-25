
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CMultiSetCtrl.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describes ...
//             
//
// 02/01/05 EG: Created
//
//---------------------------------------------------------------------------
//-------------------------------------------------------------------
// file CMultiSetCtrl.h

#ifndef CMultiSetCtrlH
#define CMultiSetCtrlH

#include <memory>
#include "CNvmBase.h"
#include "CDmdMultiNvmCtrl.h"
//#include "Calsets.h"

// Calset_Version related defs
const unsigned MAX_CALSETS          = 5;
const unsigned MAX_USERS            = 50;
const unsigned EEPROM_CALSETVERTBL_ADDR = 0;
const char _SIGNATURE_[8] = "DIAMOND";

//enum TLoadFromStatus { LOAD_FROM_FILE, LOAD_FROM_EEPROM, LOAD_DEFAULTS };
//enum TEEPROMSaveStatus { SAVE_NEW, REPLACE_OLD, NO_SPACE };

typedef char name_t[64];
typedef char DateTime_t[26];

struct  TCalset_v0;
class   CCalset_v0;

//-------------------------------------------------------------------
typedef struct {
    int                 Ver;
    unsigned            Instance;
    unsigned            Start_addr;         // [WORDs]
    unsigned            Size;               // [BYTEs]
    name_t              Version_str;        // char[64]
    DateTime_t          Time_created_str;   // char[26]
    DateTime_t          Time_modified_str;  // char[26]
    DateTime_t          Time_accessed_str;  // char[26]
} TCalsetVerTblNode;

typedef struct {
    unsigned            Count;
    unsigned            Size;
    unsigned            Selected[MAX_USERS];
    char                Signature[8];
    name_t              Location;   // will be struct {machine, mod, slot, etc.}
    TCalsetVerTblNode   Items[MAX_CALSETS];
} TCalsetVerTbl;

//-------------------------------------------------------------------
class CMultiSetCtrl : public CDmdMultiNvmCtrl
{
public:
    CMultiSetCtrl(CSCDPIN96CardImp *_dpin, TCalsetVerTbl *_tbl=NULL);
    const char * list_all();
    int add(CCalset_v0 *set, char *desc);
    int add(unsigned ver, char *desc, unsigned short *image, unsigned size);
    int update_at(unsigned index, unsigned inst);
    int update_at(unsigned index, char *desc, unsigned short *image, unsigned size);
    int update(unsigned ver, unsigned inst, char *desc, unsigned short *image, unsigned size);
    unsigned remove(unsigned ver, unsigned inst=1);
    unsigned short * load(unsigned ver, unsigned inst, unsigned short *data);
    int find(unsigned ver, unsigned inst=1);
    TCalsetVerTblNode * find_at(unsigned index);
    unsigned getCount()         { return CalsetVerTbl.Count; }
    unsigned getSelected(unsigned id=0)      { return CalsetVerTbl.Selected[id]; }
    void setSelected(unsigned index, unsigned id=0);
    unsigned get_free_space()   { return m_EE_free_space; }
    unsigned get_num_inst(unsigned ver);
    bool backup();
    bool restore();
    int NVM_read_table();
    int NVM_read_set(unsigned start, unsigned size, unsigned short *data);
    int format_NVM();
protected:
    int NVM_write_table();
    int NVM_write_set(unsigned start, unsigned size, unsigned short *data);
    CCalset_v0 * create_set(unsigned ver, TCalset_v0 * data);
    unsigned pack();

    TCalsetVerTbl       CalsetVerTbl;
    CSCDPIN96CardImp   *dpin;
    char bbuf[2000];
    unsigned            m_EE_addr, m_EE_size, m_EE_free_space; // units are [WORD]
};


#endif


