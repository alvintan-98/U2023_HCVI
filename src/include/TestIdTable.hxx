#ifndef TEST_ID_TABLE_HXX
#define TEST_ID_TABLE_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: TestIdTable.hxx

	Created: Don Organ  June 25, 1992

 ***************************************************************************/

#include <sm_chrptr.hxx>
#include <TestId.hxx>
#include <trigger.hxx>
#include <EVD_StateMachine.hxx>

#include <array_typedefs.hxx>

/***************************************************************************
			class ev_TestIdData
 ***************************************************************************/

/* A symbol-table of "TestId" strings. Used to count the activations of TestIds
	and to support triggers on TestIds.
*/

class ev_TestIdData : public BaseSharedObject
{
	public:
		ev_TestIdData();
		ev_TestIdData(const char* test_id_string);
		~ev_TestIdData();

		const char*	GetTestIdString(void)	const;

		int		GetCount(void)	const;
		ev_trigger &GetTrigger(EV_TRIG_TYPE);

		void		DebugDump( FILE * fout = stderr, int indent = 0)	const;



	private:
		sm_chrptr	TestIdString;
		int		Count;
		ev_trigger	before_trigger;
		ev_trigger	after_trigger;

		ev_TestIdData(ev_TestIdData&);	/* Do not use */
		ev_TestIdData& operator=(ev_TestIdData&);	/* Do not use */

};			/* class ev_TestIdData */




/***************************************************************************
			class ev_TestIdTable
 ***************************************************************************/

class ev_TestIdTable : public BaseSharedObject
{
public:
	ev_TestIdTable();
	~ev_TestIdTable();

	ev_TestIdData*	FindTestId(const char* id_string) const;		/* Returns ptr if the
										   test_id is already
										   in the table. Returns
										   NULL if not. */
	ev_TestIdData*	ObtainTestId(const char* id_string);			/* Similar to FindTestId(), but
										   does an AddTestId() if it
										   doesn't yet exist. */
	void		DebugDump( FILE * fout = stderr, int indent = 0) const;
		

private:
	ev_TestIdData2d	TestIdTable;	/* 1st index is the DataId (from the state table). 2nd
						dimension is an arbitrary list of TestIds with
						that DataId. */
	int		NumTestIds;	/* Just a count of how many TestIds are stored in this table. */
	EVD_StateMachine StateTable;

	int		FindDataId(const char* test_id_string)			const;
	int		ObtainDataId(const char* test_id_string)		const;
	ev_TestIdData*	FindData(const char* test_id_string, int data_id)	const;
};	/* Class ev_TestIdTable */



#endif
