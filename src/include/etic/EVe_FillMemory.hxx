// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//

#ifndef EVE_FILL_MEMORY_HXX
#define EVE_FILL_MEMORY_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Pgid.hxx>
#include <Multi_Int32.hxx>
#include <utility_macros.h>

class EVe_FillMemory
  : public EVe_BaseEtic
{
  public:
    EVe_FillMemory( int32 channel,
	reg_names ptr,
	reg_names data,
	int32 start,
	int32 writecnt,
	int32 seqcnt,
	int32 *dataseq,
	boolean  autoincrement,
	const ev_MinorId& minor_id,
	char *source_file, unsigned32 line);
    const char *ActionStr() const;
    virtual void FormatBreakBefore(char *, int) const;
    virtual boolean ParamCheck() const;
    virtual void CallBackFunc() const;
  private:
	int32 Channel;
	reg_names PointerRegister;
	reg_names DataRegister;
	int32 StartAddress;
	int32 WriteCount;
	int32 SeqCount;
	int32 DataSeq[100];
	boolean  AutoIncrement;
	ETIC_DECLARATIONS(EVe_FillMemory);
};

#if !TPA

      
#endif//#if !TPA
#endif
