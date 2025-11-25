#ifndef ATTR_TABLE_HXX
#define ATTR_TABLE_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: AttrTable.hxx

	Created: Don Organ - February 20, 1992

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:
		This is an abstract base class for all attribute tables.
	(i.e. there will never be objects created in this class, it will
	be used only to derive other classes which will then contain
	the objects). This class defines the external interface to the
	that can be used on any attribute table. An attribute table is
	a static (compile-time constant) data structure that contains
	information about attributes, such as the number of fields, there
	names, their legal values, etc. Attributes are information contained
	in pattern cells.


 ***************************************************************************/

#include <TS_Attr.hxx>

struct evz_AttrField {
    const char *Name;
    int Data;
};


/***************************************************************************
			AttrTable
 **************************************************************************/

class AttrTable {
public:
	virtual const char*	TableName(void)						= 0;
	virtual	void		DebugDump( FILE *fout = stderr, int indent = 0 )	= 0;


	virtual AttrFieldIndex	MaxFieldIndex(void)					= 0;
	virtual const char*	FieldName(AttrFieldIndex)				= 0;

	virtual	AttrValueIndex	MaxFieldValueIndex(AttrFieldIndex)			= 0;
	virtual	const char*	ValueName(AttrFieldIndex,AttrValueIndex)		= 0;
	virtual	unsigned 	GetValue(AttrFieldIndex,AttrValueIndex)			= 0;

	virtual	AttrUnaryIndex	MaxUnaryIndex(AttrFieldIndex)				= 0;
	virtual	const char*	UnaryOperatorName(AttrFieldIndex,AttrUnaryIndex)	= 0;
	/* HELP - need to supply the operators */

	virtual	AttrBinaryIndex	MaxBinaryIndex(AttrFieldIndex)				= 0;
	virtual	const char*	BinaryOperatorName(AttrFieldIndex,AttrBinaryIndex)	= 0;
	/* HELP - need to supply the operators */

	virtual AttrFieldIndex	FindFieldName(const char*, int start=0)			= 0;
	virtual AttrValueIndex	FindValueName(AttrFieldIndex,const char*)			= 0;

	virtual ev_AttrDestination 	AttrDestination(AttrFieldIndex)			= 0;
	virtual int		NumDestinationFields(ev_AttrDestination)		= 0;
	virtual AttrFieldIndex	GetDestinationField(ev_AttrDestination, int)		= 0;

		
protected:
	AttrTable(void)		{};
	virtual ~AttrTable(void)	{};

private:
	/* These routines should never be accessed (since this is an abstract base class) */
	AttrTable(AttrTable&);
	AttrTable& operator=(AttrTable&);


}; /* AttrTable */


#endif

