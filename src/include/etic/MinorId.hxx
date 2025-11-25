//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: MinorId.hxx
// Created: Nov 21, 1994
// Description:
//

#if !defined(MINORID_HXX)
#define MINORID_HXX

#include <stdio.h>
#include <string.h>
#include <tr_typedefs.h>

#if !defined(TPA)
#include <rtls_id.hxx>
#include <TestId.hxx>

typedef ev_TestId::DataType ev_TestId_DataType;
#define ev_TestId_IsInteger  ev_TestId::IsInteger
#define ev_TestId_IsString  ev_TestId::IsString
#else /* !TPA */
enum ev_RTLS_types {};
typedef int ev_TestId_DataType;
#define ev_TestId_IsInteger  0
#define ev_TestId_IsString  1
#endif /* !TPA */

//
// class ev_MinorId
//
// A simple class to ease the interfacing to the MinorId. Most of the enVision
// language statements (formerly called RTLSs, now called ETICs) accept a
// MinorId. The MinorId is a component of the ev_TestId class and is used as
// statement identifier or a test number. Formerly, most of the RTLSs were
// overloaded to accept an int or a const char* for this argument. This class
// allows us to provide the same callable interface without the overloading in
// the RTLSs (or ETICs). 


class ev_MinorId
{
  public:
    ev_MinorId();
    ev_MinorId(const char* minor_id);
    ev_MinorId(const ev_MinorId&);
    const ev_MinorId& operator=(const ev_MinorId&);

    ev_MinorId (int minor_id);

    ~ev_MinorId ();

    boolean operator==(const ev_MinorId&) const;
    boolean operator!=(const ev_MinorId&) const;

    int GetMinorIdInt() const;
  
    ev_TestId_DataType GetIdType() const;
      
#if !defined(TPA)
    void Set() const;
#endif
    
    void DebugDump(FILE * fout=stderr, unsigned int indent=0,
		   const char *section = NULL) const;
    void FormatStr(char* buf, int len) const;
#if !defined(TPA)
    static const ev_MinorId NIL;
#else
    static ev_MinorId NIL;
#endif
  private:
    ev_TestId_DataType IdType;
    union
    {
	int minor_id_int;
	const char* minor_id_string;   // Not valid on TPA
    };
};

#endif
