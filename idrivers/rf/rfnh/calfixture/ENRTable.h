#if _MSC_VER > 1000
#pragma once
#endif
#ifndef RF16LIB_ENRTABLE_H
#define RF16LIB_ENRTABLE_H

#include "NFCalData.h"
#include "StringArray.h"
#include "Rf16Board.h"


class CENRTable : public vector<CFreqEnrPair>
{
    static const char m_strSNprefix[];
    std::string    m_strSN;

    bool OpenFile( FILE **f, const char* path, bool isAutoRfLoadBoard = false ) const;
    void ReadAllSNs( FILE *f, const char* path, StrArr &arr ) const;
    unsigned int PromptForSN( const char* path, const StrArr &arr ) const;
    void Load( FILE *f, const char* sn );
    bool Confirm(bool isAutoRfLoadBoard = false) const;
    void AddPair( double freq, double nf );
    bool LoadGuts(const char* directory, bool isAutoRfLoadBoard, bool show_message);

public:
    CENRTable() {}
    CENRTable( const CENRTable &x ) : vector<CFreqEnrPair>(x) {}
    virtual ~CENRTable() {}

    CENRTable& operator=( const CENRTable &x ) { vector<CFreqEnrPair>::operator=(x); return *this; }

    bool LoadAutoCal(const char* directory, bool show_message);
    bool Load(bool isAutoRfLoadBoard = false, bool show_message = true);
    double GetENR( double freq ) const;
};

typedef CENRTable::iterator pFreqEnrPair;
typedef CENRTable::const_iterator cpFreqEnrPair;
#endif
