
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CMultiSetCtrl.cpp $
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
//---------------------------------------------------------------------------
// file CMultiSetCtrl.cpp

#include "CMultiSetCtrl.h"
#include "DPIN96CardImp.h"
#include "CDPIN96EEPROM.h"
#include "Calsets.h"

using namespace csc;

//---------------------------------------------------------------------------

//-------------------------------------------------------------------
// class CMultiSetCtrl
//-------------------------------------------------------------------
CMultiSetCtrl::CMultiSetCtrl(CSCDPIN96CardImp *_dpin, TCalsetVerTbl *_tbl)
:  CDmdMultiNvmCtrl(_dpin), dpin(_dpin)
{

    // set NVMs

    // read CalsetVerTbl from NVM
    NVM_read_table();
    if (strncmp(CalsetVerTbl.Signature, _SIGNATURE_, 8)) {
        memset((void *)&CalsetVerTbl, 0, sizeof(TCalsetVerTbl));
        strncpy(CalsetVerTbl.Signature, _SIGNATURE_, 8);
        // write CalsetVerTbl to NVM
        NVM_write_table();
    }
    m_EE_free_space     = get_size() - sizeof(CalsetVerTbl)/2;
}

//-------------------------------------------------------------------
// add new set(image) to CalsetVerTbl; update CalsetVerTbl.Count, .Size
// return available EEPROM space
//-------------------------------------------------------------------
int CMultiSetCtrl::add(unsigned ver, char *desc, unsigned short *image, unsigned size)
{
TCalsetVerTblNode *p, *pp;
int i, start = 0, inst = 0;
    for (i=0, p=&CalsetVerTbl.Items[0];
                (p->Ver != 0 && (unsigned int)i<MAX_CALSETS); p = &CalsetVerTbl.Items[++i]) {
        if ((int)ver == p->Ver)        inst++; // counts instances of this ver
        start += p->Size/2;                  // track 'next' start addr
    }
    if ((unsigned int) i == MAX_CALSETS) {
        return -1;      // no available slots in table
    } else if ((start + size/2) >= dpin->getEeprom()->getCalDataSize()) {
        return -2;      // no available space (but there is avail slot)
    } else {
        if (i == 0) {
            p->Start_addr = 0;
        } else {
            pp = &CalsetVerTbl.Items[i-1];
            p->Start_addr = pp->Start_addr + pp->Size/2;
        }
        p->Ver = ver; p->Instance = ++inst;
        p->Start_addr = start; p->Size = size;
//        ((TCalset_v0 *)image)->inst = inst;
        // write 'set' to NVM
        NVM_write_set(start, size/2, image);
        if (desc != NULL)   strncpy((char *)&p->Version_str, desc, sizeof(name_t));
        time_t t; time(&t);
        char tb[32];
        strcpy((char *)&p->Time_created_str, ctime_r(&t, tb));
        strcpy((char *)&p->Time_modified_str, ctime_r(&t, tb));
        CalsetVerTbl.Count++;
        CalsetVerTbl.Size = start + size/2;
        // write CalsetVerTbl to NVM
        NVM_write_table();
    }
//    return CalsetVerTbl.Count;
    m_EE_free_space = dpin->getEeprom()->getCalDataSize() - CalsetVerTbl.Size - sizeof(TCalsetVerTbl)/2;
    return m_EE_free_space;
}


//-------------------------------------------------------------------
void CMultiSetCtrl::setSelected(unsigned index, unsigned id)
{
    CalsetVerTbl.Selected[id] = index;
    TCalsetVerTblNode *p = &CalsetVerTbl.Items[index];
    time_t t; time(&t);
    char tb[32];
    strcpy((char *)&p->Time_accessed_str, ctime_r(&t, tb));
    // write CalsetVerTbl to NVM
    NVM_write_table();
}

//-------------------------------------------------------------------
int CMultiSetCtrl::add(CCalset_v0 *set, char *desc)
{
    return add(set->get_ver(), desc, set->get_addr(), set->get_size());
}

//-------------------------------------------------------------------
unsigned short * CMultiSetCtrl::load(unsigned ver, unsigned inst, unsigned short *data)
{
    // read CalsetVerTbl from NVM
    NVM_read_table();
    //search for {ver, inst} set
    int index = find(ver, inst);
    if (index != -1) {
        TCalsetVerTblNode *p = &CalsetVerTbl.Items[index];
        NVM_read_set( p->Start_addr, p->Size/2, (unsigned short *)data);
        return data;   // OK: {ver, inst} set was loaded (found)
    } else {
        return NULL;  // FAIL: {ver, inst} set was not loaded (not found)
    }
}

//-------------------------------------------------------------------
CCalset_v0 * CMultiSetCtrl::create_set(unsigned ver, TCalset_v0 * data)
{
CCalset_v0 * p;
    switch(ver) {
        case 1: p = (CCalset_v1 *)new CCalset_v1((TCalset_v1 *)(void *)data); break;
        case 2: p = (CCalset_v2 *)new CCalset_v2((TCalset_v2 *)(void *)data); break;
        case 3: p = (CCalset_v3 *)new CCalset_v3((TCalset_v3 *)(void *)data); break;
    }
    return p;
}

//-------------------------------------------------------------------
// int CMultiSetCtrl::update_at(unsigned index, unsigned inst)
// update 'inst' value for 'index' row
// i.e. (CalsetVerTbl.Items[index]->Instance = inst)
//-------------------------------------------------------------------
int CMultiSetCtrl::update_at(unsigned index, unsigned inst)
{
   CalsetVerTbl.Items[index].Instance = inst;
   // write CalsetVerTbl to NVM
   NVM_write_table();
   return index;
}

//-------------------------------------------------------------------
int CMultiSetCtrl::update_at(unsigned index, char *desc, unsigned short *image, unsigned size)
{
TCalsetVerTblNode *p = &CalsetVerTbl.Items[index];
   if (p->Size != size) return -1;
   if (desc != NULL)   strncpy((char *)&p->Version_str, desc, sizeof(name_t));
   // update data
   NVM_write_set(p->Start_addr, size/2, image);
   char tb[32];
   time_t t; time(&t); strcpy((char *)&p->Time_modified_str, ctime_r(&t, tb));
   // write CalsetVerTbl to NVM
   NVM_write_table();
   return index;
}

//-------------------------------------------------------------------
int CMultiSetCtrl::update(unsigned ver, unsigned inst, char *desc,
                                unsigned short *image, unsigned size)
{
   int index = find(ver, inst);
   if (index == -1)     return -1;
   return update_at(index, desc, image, size);
}

//-------------------------------------------------------------------
unsigned CMultiSetCtrl::get_num_inst(unsigned ver)
{
TCalsetVerTblNode *p;
int i, cnt=0;
    for (i=0, p=&CalsetVerTbl.Items[0]; p->Ver != 0; p = &CalsetVerTbl.Items[++i])
        if (p->Ver == (signed int)ver)   cnt++;
    return cnt;
}

// USE find (ver, 1);                     // ... to find the first instance
// USE find (ver, get_num_inst());        // ... to find the last instance
//-------------------------------------------------------------------
int CMultiSetCtrl::find(unsigned ver, unsigned inst)
{
TCalsetVerTblNode *p;
int i;
    for (i=0, p=&CalsetVerTbl.Items[0]; p->Ver != 0; p = &CalsetVerTbl.Items[++i])
        if (p->Ver == (signed int)ver && (p->Instance == inst || inst == 0))
            return i;    // return index
    return -1; // 'ver' was not found
}

//-------------------------------------------------------------------
TCalsetVerTblNode * CMultiSetCtrl::find_at(unsigned index)
{
    if (index >= CalsetVerTbl.Count)        return NULL;
    return &CalsetVerTbl.Items[index]; // 'ver' was not found
}

//-------------------------------------------------------------------
const char * CMultiSetCtrl::list_all()
{
TCalsetVerTblNode *p;
unsigned int i;
ostringstream cout;
    for (i=0, p=&CalsetVerTbl.Items[0];
         p->Ver != 0 && i < MAX_CALSETS; p = &CalsetVerTbl.Items[++i])
        cout << "ver: " << p->Ver
             << "  inst: " << p->Instance
             << "  size: " << p->Size
             << "  name: " << p->Version_str
             << "  created: " << p->Time_created_str;// << endl;
    strcpy(bbuf, cout.str().c_str());
    return bbuf;
}

//-------------------------------------------------------------------
unsigned CMultiSetCtrl::pack()
{
TCalsetVerTblNode *p, *pp;
unsigned short i, n=0, *buf;
unsigned size_all = 0;
unique_ptr<unsigned short *> bb;
bool need_pack = false;
    for (i=0, p=&CalsetVerTbl.Items[0]; p->Ver != 0; p = &CalsetVerTbl.Items[++i]) {
        if (p->Ver != -1)   size_all += (p->Size);    // calc size_all
        else                need_pack = true;       //
    }
    if (!need_pack) {        // no need for pack
        m_EE_free_space = dpin->getEeprom()->getCalDataSize() - CalsetVerTbl.Size - sizeof(TCalsetVerTbl)/2;
        return m_EE_free_space;
    }
    buf = new unsigned short [sizeof(CalsetVerTbl)/2+size_all];
    // only copy active sets to buf[] & rearange CalsetVerTbl
    m_EE_addr = 0;
    for (i=0, p=&CalsetVerTbl.Items[0]; p->Ver != 0; p = &CalsetVerTbl.Items[++i]) {
        if (p->Ver != -1) {
//            m_EE_addr = p->Start_addr;
            m_EE_size = p->Size/2;
            /*int cnt =*/ NVM_read_set( m_EE_addr, m_EE_size/* number of WORDs*/,
                (csc::UINT16 *)&buf[sizeof(CalsetVerTbl)/2+m_EE_addr]/* data*/);
            m_EE_addr += m_EE_size;
            n++;
            pp = &CalsetVerTbl.Items[n-1];
            if (p->Ver != pp->Ver || p->Instance != pp->Instance) {
                memcpy(pp, p, sizeof(TCalsetVerTblNode));
                pp->Start_addr = m_EE_addr - m_EE_size;
                p->Instance = 0;
            }
        }
    }
    CalsetVerTbl.Size = m_EE_addr;
    CalsetVerTbl.Items[n].Ver = 0;  // set 'end' marker
    // return the whole buf[] content to EEPROM as one 'block'
    /*int cnt =*/ NVM_write( 0/*m_EE_addr*/,
                             sizeof(CalsetVerTbl)/2+CalsetVerTbl.Size/* number of WORDs*/,
                             (csc::UINT16 *)&buf[0]/* data*/);
    delete buf;
    m_EE_free_space = dpin->getEeprom()->getCalDataSize() - CalsetVerTbl.Size - sizeof(TCalsetVerTbl)/2;
    return m_EE_free_space;
}

//-------------------------------------------------------------------
unsigned CMultiSetCtrl::remove(unsigned ver, unsigned inst)
{
TCalsetVerTblNode *p;
    unsigned int i;
    int  inst_ = 0, index = find(ver, inst);
    m_EE_free_space = dpin->getEeprom()->getCalDataSize() - CalsetVerTbl.Size
                      - sizeof(TCalsetVerTbl)/2;
    if (index == -1) {  // not found - do nothing but return free mem
        return m_EE_free_space;
    } else {
        CalsetVerTbl.Items[index].Ver = -1;  // mark as deleted
        m_EE_free_space = pack();    // the real deleting
        for (i=0, p=&CalsetVerTbl.Items[0]; p->Ver != 0; p = &CalsetVerTbl.Items[++i])
           if ((int)ver == p->Ver)
               update_at(i, 0); // set 'inst'=0 for all items of this ver
        for (i=0, p=&CalsetVerTbl.Items[0]; (p->Ver != 0 && i<MAX_CALSETS);
                                                p = &CalsetVerTbl.Items[++i]) {
           if ((int)ver == p->Ver)
               update_at(i, ++inst_); // anotate instances of this ver
        }
        CalsetVerTbl.Count--;
        // update CalsetVerTbl.Selected[]
        for (i=0; i<MAX_USERS; i++) {
            int cs = CalsetVerTbl.Selected[i];
            CalsetVerTbl.Selected[i] = (cs == index) ? 0/**/ :
                                       (cs <  index) ? cs : cs-1;
        }
        // write CalsetVerTbl to NVM
        NVM_write_table();
        return m_EE_free_space;      // return EE_free_space
    }
}


//-------------------------------------------------------------------
bool CMultiSetCtrl::backup()
{
    char fname[100];
    sprintf (fname, "Backup_%s", dpin->get_ID());
    ofstream os(fname, ios::out | ios::binary | ios::trunc);
    if (!os.is_open()) {
       cerr << "Warning: Can not open output file " << dpin->get_ID() << endl;
       return false;
    }
//    setDateTimeNow();
    unique_ptr <TEEbuf> buf(new TEEbuf);
    NVM_read(0, EEPROM_SIZE, (unsigned short *)buf.get());
    os.write((const char *)buf.get(), EEPROM_SIZE*2);
    return true;
}


//-------------------------------------------------------------------
bool CMultiSetCtrl::restore()
{
    char fname[100];
    sprintf (fname, "Backup_%s", dpin->get_ID());
    ifstream is(fname, ios::in | ios::binary);
    if (!is.is_open()) {
        cerr << "Warning: Can not open input file " << dpin->get_ID() << endl;
        return false;
    }
    unique_ptr <TEEbuf> buf(new TEEbuf);
    is.read((char *)buf.get(), EEPROM_SIZE*2);
    NVM_write(0, EEPROM_SIZE, (unsigned short *)buf.get());
//        setLimits();
    return true;
}

//-------------------------------------------------------------------
int CMultiSetCtrl::format_NVM()
{
    unique_ptr <TEEbuf> buf(new TEEbuf);
    for (unsigned i=0; i<EEPROM_SIZE; i++)      buf->buf[i] = 0xFFFF;
    memset((void *)&CalsetVerTbl, 0, sizeof(TCalsetVerTbl));
    strncpy(CalsetVerTbl.Signature, _SIGNATURE_, 8);
//    ofstream os(dpin->get_ID(), ios::out | ios::binary | ios::trunc);
//    os.write((const char *)buf.get(), EEPROM_SIZE*2);
//    os.close();
    NVM_write(0, EEPROM_SIZE, (unsigned short *)buf.get());
    return 0;
}

//-------------------------------------------------------------------
int CMultiSetCtrl::NVM_read_table()
{
    return NVM_read(EEPROM_CALSETVERTBL_ADDR/* start_addr*/,
            sizeof(TCalsetVerTbl)/2/*size*/, (unsigned short *)&CalsetVerTbl);
}

//-------------------------------------------------------------------
int CMultiSetCtrl::NVM_write_table()
{
    return NVM_write(EEPROM_CALSETVERTBL_ADDR/* start_addr*/,
            sizeof(TCalsetVerTbl)/2/*size*/, (unsigned short *)&CalsetVerTbl);
}

//-------------------------------------------------------------------
int CMultiSetCtrl::NVM_read_set(unsigned start, unsigned size, unsigned short *data)
{
    return NVM_read(EEPROM_CALSETVERTBL_ADDR+sizeof(TCalsetVerTbl)/2+start/* start_addr*/,
                    size, data);
}

//-------------------------------------------------------------------
int CMultiSetCtrl::NVM_write_set(unsigned start, unsigned size, unsigned short *data)
{
//    strcpy((char *)data, "test");
    return NVM_write(EEPROM_CALSETVERTBL_ADDR+sizeof(TCalsetVerTbl)/2+start/* start_addr*/,
                    size, data);
}


