
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: Calsets.h $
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
#ifndef CalsetsH
#define CalsetsH

#include <memory>
#include "time.h"
#include "NVMS.h"
#include "CDPIN96Nvm.h"
#include "DPIN96CardImp.h"
#include "CDPIN96EEPROM.h"
#include "CSCBasicTypes.h"

//-------------------------------------------------------------------
// increment (change) CALSET_VER in order to force a replacement of the old cal files
//-------------------------------------------------------------------
//#define SW_VERSION_     2

#define DEBUG           0     // 0 - use macros; 1 - use classes (for Debug)


class CCalset_v0;
struct TCalset_v0;

//-------------------------------------------------------------------
class CEEPROM
{
public:
    CEEPROM(CSCDPIN96CardImp *_dpin) { dpin = _dpin; }
    unsigned readEEPROMBlock( unsigned EE_addr, unsigned EE_size/* number of WORDs*/,
                unsigned short *data/* data*/);
    unsigned writeEEPROMBlock( unsigned EE_addr, unsigned EE_size/* number of WORDs*/,
                unsigned short *data/* data*/);
    unsigned get_size();
private:
    CSCDPIN96CardImp * dpin;
};


//---------------------------------------------------------------------------
#define DECL_CALSET_DATA(x,y)    \
struct TCalset_v##y : public TCalset_v##x \
{\

//---------------------------------------------------------------------------
#define DECL_CALSET_FUNC(x,y)     \
}; /* end of struct TCalset_v##y */ \
 \
class CCalset_v##y : public CCalset_v##x \
{ \
private: \
    TCalset_v##y *p; \
public: \
    CCalset_v##y(TCalset_v##y * _data = NULL) : CCalset_v##x(_data) \
    { \
        data = (TCalset_v0 *) _data; \
        if (data != NULL) { \
            data->ver = y; \
            data->size = sizeof(TCalset_v##y); \
        } \
        p = reinterpret_cast<TCalset_v##y *>(data); \
    } \
    ~CCalset_v##y()  { ; }  \
/**/\
    virtual CCalset_v##y * load_set(CSCSDPIN96Nvm * nvm, unsigned inst) \
    { \
       return new CCalset_v##y((TCalset_v##y *) \
/*              nvm->load(y, inst, (unsigned short *) &TCalset_v##y()) ); */\
              nvm->load(y, inst, (unsigned short *) new TCalset_v##y()) ); \
    } \
/**/

//---------------------------------------------------------------------------
#define DECL_CALSET_END     \
};

//---------------------------------------------------------------------------
#define DECL_SET_VER(name, ver)   \
    std::unique_ptr<CCalset_v##ver> ##name( new CCalset_v##ver( &TCalset_v##ver() )  )\

//---------------------------------------------------------------------------
#define DECL_SET_PTR_VER(name, ver)   \
    std::unique_ptr<CCalset_v##ver> ##name \

/*
//---------------------------------------------------------------------------
#define LOAD_SET_new(nvm, ver, inst) \
    new CCalset_v##ver((TCalset_v##ver *) \
        nvm->load(ver, inst, (unsigned short *) new TCalset_v##ver) ) \
*/

//---------------------------------------------------------------------------
#define LOAD_SET_VER(name, nvm, ver, inst) \
    std::unique_ptr<CCalset_v##ver> ##name( new CCalset_v##ver((TCalset_v##ver *) \
        nvm->load(ver, inst, (unsigned short *)(void *) new TCalset_v##ver()) ) ); \


//---------------------------------------------------------------------------
// LEVEL #0
struct TCalset_v0 {
    unsigned        size;
    unsigned        ver;
};


//-------------------------------------------------------------------
class CCalset_v0
{
public:
    CCalset_v0(TCalset_v0 * _data = NULL) : data(_data) {
        if (data != NULL) {
            data->ver = 0;
            data->size = sizeof(TCalset_v0);
        }
    }
    virtual ~CCalset_v0() { ; }
    unsigned get_ver()  { return data->ver; }
    unsigned short * get_addr() { return (unsigned short *) data; }
    unsigned get_size() { return data->size; }
//    void set_data(unique_ptr <TCalset_v0> _data) { data = _data; }
    TCalset_v0 * data;
//    const unique_ptr <TCalset_v0> data;
/*
    virtual CCalset_v0 * load_set(CSCSDPIN96Nvm * nvm, unsigned inst)
    {
       return new CCalset_v0((TCalset_v0 *)
              nvm->load(0, inst, (unsigned short *) new TCalset_v0) );
    }
*/
};

//typedef TCalset_v0 TCalsetBase;
//typedef CCalset_v0 CCalsetBase;


#if DEBUG   // 0 - use macros; 1 - use classes (for Debug)
//---------------------------------------------------------------------------
struct TCalset_v1 : public TCalset_v0
{
    int A1;
}; /* end of struct TCalset_v1 */

class CCalset_v1 : public CCalset_v0
{
public:
    CCalset_v1(TCalset_v1 * _data = NULL);
    virtual ~CCalset_v1() {  }
    void setA1(int v)   { p->A1 = v; }
    int  getA1()        { return p->A1; }
/*
    virtual CCalset_v1 * load_set(CSCSDPIN96Nvm * nvm, unsigned inst)
    {
       return new CCalset_v1((TCalset_v1 *)
              nvm->load(1, inst, (unsigned short *) new TCalset_v1) );
    }
*/
private:
    TCalset_v1 *p;
};


CCalset_v1::CCalset_v1(TCalset_v1 * _data)
 : CCalset_v0(_data)
{
        if (data != NULL) {
            data->ver = 1;
            data->size = sizeof(TCalset_v1);
        }
        p = reinterpret_cast<TCalset_v1 *>(data);
}

//---------------------------------------------------------------------------
struct TCalset_v2 : public TCalset_v1
{
    static unsigned inst_cnt;
    int A2;
}; /* end of struct TCalset_v2 */

class CCalset_v2 : public CCalset_v1
{
public:
    CCalset_v2(TCalset_v2 * _data = NULL);
    virtual ~CCalset_v2() { ; }
    void setA2(int v)   { p->A2 = v; }
    int  getA2()        { return p->A2; }
/*
    virtual CCalset_v2 * load_set(CSCSDPIN96Nvm * nvm, unsigned inst)
    {
       return new CCalset_v2((TCalset_v2 *)
              nvm->load(2, inst, (unsigned short *) new TCalset_v2) );
    }
*/
private:
    TCalset_v2 *p;
};

CCalset_v2::CCalset_v2(TCalset_v2 * _data)
 : CCalset_v1(_data)
{
        if (data != NULL) {
            data->ver = 2;
            data->size = sizeof(TCalset_v2);
        }
        p = reinterpret_cast<TCalset_v2 *>(data);
}

//---------------------------------------------------------------------------
struct TCalset_v3 : public TCalset_v2
{
    static unsigned inst_cnt;
    int A3;
}; /* end of struct TCalset_v2 */

class CCalset_v3 : public CCalset_v2
{
public:
    CCalset_v3(TCalset_v3 * _data = NULL);
    virtual ~CCalset_v3() { ; }
    void setA3(int v)   { p->A3 = v; }
    int  getA3()        { return p->A3; }
/*
    virtual CCalset_v3 * load_set(CSCSDPIN96Nvm * nvm, unsigned inst)
    {
       return new CCalset_v3((TCalset_v3 *)
              nvm->load(3, inst, (unsigned short *) new TCalset_v3) );
    }
*/
private:
    TCalset_v3 *p;
};

CCalset_v3::CCalset_v3(TCalset_v3 * _data)
 : CCalset_v2(_data)
{
        if (data != NULL) {
            data->ver = 3;
            data->size = sizeof(TCalset_v3);
        }
        p = reinterpret_cast<TCalset_v3 *>(data);
}


#else


//---------------------------------------------------------------------------
DECL_CALSET_DATA(0,1)
    int A1;
//    int ALL_NVM_DATA[10]; // All cal specific data in CSCDPIN96NvmImage
DECL_CALSET_FUNC(0,1);
    void setA1(int v)   { p->A1 = v; }
    int  getA1()        { return p->A1; }
//    void AllNvmFunc(){}    // All cal specific func in CSCDPIN96Nvm
DECL_CALSET_END;

//---------------------------------------------------------------------------
DECL_CALSET_DATA(1,2)
    int A2;
//    int NEW_NVM_DATA[20]; // All cal specific data in CSCDPIN96NvmImage
DECL_CALSET_FUNC(1,2);
    void setA2(int v)   { p->A2 = v; }
    int  getA2()        { return p->A2; }
//    void NewNvmFunc(){}    // All cal specific func in CSCDPIN96Nvm
DECL_CALSET_END;

//---------------------------------------------------------------------------
DECL_CALSET_DATA(2,3)
    int A3;
DECL_CALSET_FUNC(2,3);
    void setA3(int v)   { p->A3 = v; }
    int  getA3()        { return p->A3; }
DECL_CALSET_END;

#endif





#endif
