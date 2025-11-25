#if !defined(BASE_ETIC_HXX)
#define BASE_ETIC_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

        Module: BaseEtic.hxx - header file for the  base enVision Tester
		Interface Class.

        Created: Don Organ & Mei-Mei Su,  November 3, 1995

 ***************************************************************************/

#include <stdio.h>
#include <packet.h>

#if !defined(PHASE_TPA_SIM) && !defined(PHASE_TPA)
#include <rtls_id.hxx>
typedef ev_TestId::DataType ev_TestId_DataType;
#define ev_TestId_IsInteger  ev_TestId::IsInteger
#define ev_TestId_IsString  ev_TestId::IsString
#else
enum ev_RTLS_types {};
typedef int ev_TestId_DataType;
#define ev_TestId_IsInteger  0
#define ev_TestId_IsString  1
#endif /* !PHASE_TPA_SIM && !PHASE_TPA */

const int ETIC_NAME_LENGTH = 40;

/***************************************************************************
			class ev_MinorId
 ***************************************************************************/
/*	A simple class to ease the interfacing to the MinorId. Most of the
	enVision language statements (formerly called RTLSs, now called
	ETICs) accept a MinorId. The MinorId is a component of the ev_TestId
	class and is used as statement identifier or a test number. Formerly,
	most of the RTLSs were overloaded to accept an int or a const char*
	for this argument. This class allows us to provide the same callable
	interface without the overloading in the RTLSs (or ETICs).
*/


class ev_MinorId {
    public:
	ev_TestId_DataType IdType;
        union {
                int minor_id_int;
                const char* minor_id_string;   // Not valid on TPA
        };


	ev_MinorId(const char* minor_id);
	ev_MinorId(int minor_id);

	~ev_MinorId();

	void DebugDump(FILE * fout=stderr, unsigned int indent=0, const char *section=NULL) const;
	
};





/***************************************************************************
			class BaseEtic
 ***************************************************************************/

class BaseEtic
{

  public:
	BaseEtic(int Id, const char*EticName, const char* file, int, boolean, const ev_MinorId& minor_id);

	BaseEtic(const BaseEtic&);

	static void* operator new(size_t, void *fifo=NULL);	// allocates memory in FIFO (if NULL, then
								// the default fifo is used).
	const BaseEtic& operator =(const BaseEtic&);

	void DoRPC(boolean synchronous);

	
#if !defined(TPA)
	virtual boolean ParamCheck();
	virtual void TraceCallBack();
	virtual void MicroFlowCallBack();
	virtual void DataLogCallBack();		// Old way is combined with TraceCallBack - should this change?
	virtual ev_RTLS_types EticType() const;
#else
	static void GetRPC(void *FIFO);
	static int RegisterETIC(const char *RtlsName,  void (*Exec)(BaseEtic *));
#endif

	const char* EticName() const;

	// Regarding EticIds: The EticId_ data member of this class is initialized by the TC and
	// read by the TPA as an index into a jump table (to call the corresponding TPA routine).
	// If EticId_ is 0, this means the TC doesn't know the appropriate index. The TPA will
	// then determine the appropriate index by searching through all of its Etics and looking
	// for a match on the EticName_[] (a somewhat slow operation). The TPA will then assign
	// this index into EticId_, and the TC should then remember this value for future calls.
	// It is intended that each Etic (which are derived from BaseEtic) have a static integer
	// data member to remember this value. EticId_ can be written and read via EticId().
	// The static member of the derived classes can be written and read via StaticEticId().
	int& EticId();
	virtual int& StaticEticId() = 0;

	// this is only valid on the machine in which the object is created.
	virtual void DebugDump(FILE*fout=stderr,unsigned int indent=0, const char*section=NULL) const;

	void LocalDebugDump(FILE*fout=stderr,unsigned int indent=0, const char*section=NULL) const;
	void dbx_DebugDump() const;

  private:
	volatile int EticId_;	// identifying number given to this by the TPA. When the TPA is restarted, the TC
				// needs to mark these numbers invalid.
	char EticName_[ETIC_NAME_LENGTH];	// String name of this Etic. Used by the TPA to initiallize the EticId.

	// Following are data specific to the TC and may not be valid on the TPA
	packet_t*	tc_packet_address_;
	void*		this_fifo_;
	const char* 	file_;
	int 		line_;
	boolean 	check_mode_;

	ev_MinorId	MinorId_;

	// Flag used to tell the TC when the TPA have processed a call.
	volatile int32 CompletedTransactionCount_;	// Set by the TPA at the conclusion of execution


	~BaseEtic();					// Not needed (shouldn't be called)
	static void operator delete(void*);		// Not implemented
	BaseEtic(); // Not implemented
};


#endif
