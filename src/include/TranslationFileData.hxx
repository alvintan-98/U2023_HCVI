#ifndef TRANSLATIONFILEDATA_HXX
#define TRANSLATIONFILEDATA_HXX	1

#include <stdio.h>
#include <primitives.h>
#include <tr_typedefs.h>
#include <EV_FlexFileApps.h>
#include <EV_FlexFile.h>
#include <EV_FlexSection.h>
#include <WFDescription.hxx>
#include <DNT_TranslationTable.hxx>

// ---------------------------------------------------------------------------------
//
//	TS entries including minors.
//
//	Data is in the form:
//
//		major, data, num_minors, num_lsbytes
//			lsbyte1
//			lsbyte2
//			  ...
//			lsbyteN
//			minor1, trans. level
//			minor2, trans. level
//			  ...
//			minorM, trans. level
//		major, data, num_minors, num_lsbytes
//		 ...
//		major, data, num_minors, num_lsbytes
//
//	The data field contains the EV_TranslationEntry bit fields packed together
//	into a 16-bit unit.
//   
// ---------------------------------------------------------------------------------

class TSEntryFileData : public EVf_Section
{
public:
	TSEntryFileData(TranslationTable *tbl);
	~TSEntryFileData();
        
	virtual int FlexRead();
	virtual int FlexWrite();

	void DebugDump(FILE *fout = stderr, unsigned int indent = 0) const;
	const char* Id() const;

protected:
	TranslationTable *trans_tbl;
};

// TI entries including minors
class TIEntryFileData : public EVf_Section
{
public:
	TIEntryFileData(TranslationTable *tbl);
	~TIEntryFileData();
        
	int FlexRead();
	int FlexWrite();

	void DebugDump(FILE *fout = stderr, unsigned int indent = 0) const;
	const char* Id() const;

protected:
	TranslationTable *trans_tbl;
};

// TI lookup table
class TILookupFileData : public EVf_Section
{
public:
	TILookupFileData(TranslationTable *tbl);
	~TILookupFileData();
        
	int FlexRead();
	int FlexWrite();

	void DebugDump(FILE *fout = stderr, unsigned int indent = 0) const;
	const char* Id() const;

protected:
	TranslationTable *trans_tbl;
};

#endif	// TRANSLATIONFILEDATA_HXX
