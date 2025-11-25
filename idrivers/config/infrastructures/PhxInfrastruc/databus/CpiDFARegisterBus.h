#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  CPI implementation of the Segment RegisterBus with DFA support.
 *
*/
#include "CpiRegisterBus.h"
#include "InstrumentPciFabric.h"
#include "testerbus/xdb/RegTypes.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiDFARegBus : public CpiRegBus {
		    Phoenix::CpiRegBus &_parBus;

		  public:
		    CpiDFARegBus(Phoenix::CpiRegBus &parBus);
		    ~CpiDFARegBus(); // Subclassed by Mirror and Verilog simulators

		    virtual std::string getName(bool fullPath=true) const;
		    virtual void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
		    virtual void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
		    virtual void write  (unsigned int hwaddr, unsigned int value);
		    virtual void write64(unsigned int hwaddr, Cosmos::ulong64 value);
		    virtual unsigned int read(unsigned int hwaddr);
		    virtual Cosmos::ulong64 read64(unsigned int hwaddr);
		    Core::HwStatus::TagPtr  getTag(unsigned int usDly);
		    bool statusItemExists(const std::string&) const;
		    Core::HwStatus::ItemPtr getStatusItem(const std::string&);
		    void getStatusItems(Cosmos::ArrayOfString&) const;

		  protected:
		    std::string getDmaExceptionDetail(unsigned int errCode, unsigned long long);
		  private:
		    CpiDFARegBus(const CpiDFARegBus&) = delete; // Disallow copying of any type.
		    CpiDFARegBus &operator=(const CpiDFARegBus&) = delete;
		};
	}
}
