#ifndef DLOG_TEST_ID_HXX
#define DLOG_TEST_ID_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: DlogTestId.hxx - header file for the TestId class to be
			used by datalog formatting routines. This class
			contains pointers and is therefore not shared
			memory safe.

	Created: Don Organ  June 26, 1992

	This class is the enVision answer to "test-numbers". There is a
	document title "enVision 3GL DataLogging" which describes this
	concept. This class is intended to be a member of the datalog
	records.


 ***************************************************************************/

#include <stdio.h>
#include <tr_typedefs.h>

/***************************************************************************
			class DlogTestId
 ***************************************************************************/
class ev_TestId;

class DlogTestId
{
  public:
    enum IdType
    {
        IsInteger,
        IsString
    };

    DlogTestId();
    DlogTestId(const DlogTestId&);
    DlogTestId(const ev_TestId&);
    const DlogTestId&	operator=(const DlogTestId&);
    const DlogTestId&	operator=(const ev_TestId&);
    ~DlogTestId();

    int GetTestIdInt(boolean force = FALSE) const;
    const char* GetMajorId() const;
    int	GetMajorIdInt()	const;
    const char* GetMinorId() const;
    int	GetMinorIdInt()	const;

    static	const	char*	Name(IdType);

    void	DebugDump(FILE *fout=stderr, int indent=0)	const;


  private:
    union DlogTestIdUnion {
        char*	String;
        int	Int;
    };

    IdType		MajorIdType;
    DlogTestIdUnion	MajorId;

    IdType		MinorIdType;
    DlogTestIdUnion	MinorId;

};	/* Class DlogTestId */



#endif
