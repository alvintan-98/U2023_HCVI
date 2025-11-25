#ifndef VX6_ATTR_TABLE_HXX
#define VX6_ATTR_TABLE_HXX
/***************************************************************************
	Copyright (C) LTX Corporation 2000. All rights reserved.

	Module: Vx6_AttrTable.hxx

	Created: Ravi Kant

        Date: 12/8/2003

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/

#include <primitives.h>
#include <AttrTable.hxx>

class Vx6_Attr;

/***************************************************************************
                        Vx6_AttrTable
 **************************************************************************/

class Vx6_AttrTable : public AttrTable {
public:
        struct Vx6_Attr_Data {
		const char *Name;
		int NumBits;
		ev_AttrDestination Destination;
		unsigned32 Mask[4];
		unsigned32 Flag[4];
		int ValueWord;			/* can be any value from  0 to 3 */
		int ValueShift;			/* 0-31 bit (position in word) */
		int FlagWord;			/* can be any value from  0 to 3 */
		int FlagShift;			/* 0-31 bit (position in word) */
		AttrValueIndex MaxValueIndex;
		struct evz_AttrField *Value;
	};
	Vx6_AttrTable(void) : AttrTable()	{ TableInitialize(); };
	~Vx6_AttrTable(void)		{ };


	const char*	TableName(void);
	void 		DebugDump( FILE *fout = stderr, int indent = 0 );


	AttrFieldIndex	MaxFieldIndex(void);
	const char*	FieldName(AttrFieldIndex);

	AttrValueIndex	MaxFieldValueIndex(AttrFieldIndex);
	const char*	ValueName(AttrFieldIndex,AttrValueIndex);
	unsigned 	GetValue(AttrFieldIndex,AttrValueIndex);

	AttrUnaryIndex	MaxUnaryIndex(AttrFieldIndex);
	const char*	UnaryOperatorName(AttrFieldIndex,AttrUnaryIndex);
	/* HELP - need to supply the operators */

	AttrBinaryIndex	MaxBinaryIndex(AttrFieldIndex);
	const char*	BinaryOperatorName(AttrFieldIndex,AttrBinaryIndex);
	/* HELP - need to supply the operators */

	AttrFieldIndex	FindFieldName(const char*, int start=0);
	AttrValueIndex	FindValueName(AttrFieldIndex, const char*);

	void		Substitute(Vx6_Attr &, AttrFieldIndex, AttrValueIndex);
	AttrValueIndex	GetValue(const Vx6_Attr &, AttrFieldIndex);

	boolean		SetLoSpeedAIO(Vx6_Attr &, char *);
	char *		GetLoSpeedAIO(const Vx6_Attr &);

        boolean		SetAsciiField  (Vx6_Attr &, const char *, ev_AttrDestination dest);
	ev_AttrDestination	AttrDestination(AttrFieldIndex);
        int                     NumDestinationFields(ev_AttrDestination);
        AttrFieldIndex          GetDestinationField(ev_AttrDestination, int);
	
private:
        static Vx6_Attr_Data *TableData;
	static AttrFieldIndex LastFieldIndex;
        static int DestinationNumFields[AttrLast];
        static AttrFieldIndex *DestinationFields[AttrLast];

	static void TableInitialize(void);


	Vx6_AttrTable(Vx6_AttrTable&);	/* Not supported */
	AttrTable& operator=(Vx6_AttrTable&);	/* Not supported */

}; /* class Vx6_AttrTable */

#endif

