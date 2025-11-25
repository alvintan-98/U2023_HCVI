#ifndef  _CSC_DATALOG_PROCESSOR_H_

#include <string>
#include <utility>
#include <vector>
#include "map"
#include "vector"
#include "CSCDatalogRecord.h"
#include "string"
#include "time.h"

namespace CSC {
namespace Datalog {

namespace FilterOptions {

static const signed int FunctionalPass = (1 <<  0);
static const signed int FunctionalFail = (1 <<  1);
static const signed int DCPass		 = (1 <<  2);
static const signed int DCFail		 = (1 <<  3);
static const signed int ACPass		 = (1 <<  4);
static const signed int ACFail		 = (1 <<  5);
static const signed int VariablePass	 = (1 <<  6);
static const signed int VariableFail	 = (1 <<  7);
static const signed int LotStart		 = (1 <<  8);
static const signed int LotEnd		 = (1 <<  9);
static const signed int MapStart		 = (1 << 10);
static const signed int MapEnd		 = (1 << 11);
static const signed int DeviceStart	 = (1 << 12);
static const signed int DeviceEnd		 = (1 << 13);

static const signed int FunctionalTest = (FunctionalPass | FunctionalFail);
static const signed int DCTest	     = (DCPass | DCFail);
static const signed int ACTest	     = (ACPass | ACFail);
static const signed int VariableTest   = (VariablePass | VariableFail);
static const signed int Tests		     = (FunctionalTest|DCTest|ACTest|VariableTest);

static const signed int Pass           = (FunctionalPass|DCPass|ACPass|VariablePass);
static const signed int Fail           = (FunctionalFail|DCFail|ACFail|VariableFail);
static const signed int ParametricPass = (DCPass | ACPass | VariablePass);
static const signed int ParametricFail = (DCFail | ACFail | VariableFail);

static const signed int Lot            = (LotStart | LotEnd);
static const signed int Map            = (MapStart | MapEnd);
static const signed int Device         = (DeviceStart | DeviceEnd);
static const signed int Events	     = (Lot | Map | Device);

static const signed int All		     = (Tests | Events);

} // namespace FilterOptions

class Processor
{
public:
	Processor() {}
	virtual ~Processor() {}

	virtual Processor *clone() const { return 0; }

	virtual void setDisplayWidth(unsigned int width) {}
	virtual unsigned int getDisplayWidth() const { return 0; }

    virtual void setApgDatalog(unsigned int apgDatalog) {}
	virtual unsigned int getApgDatalog() const { return 0; }

    virtual void setHistRamDatalog(unsigned int histRamgDatalog) {}
	virtual unsigned int getHistRamDatalog() const { return 0; }

	virtual void setFilterOptions(unsigned int options) {}
	virtual unsigned int getFilterOptions() const { return 0; }

	virtual void addTestFilter(unsigned int testNumber) {}
	virtual void addTestFilter(unsigned int firstTestNumber,
	  unsigned int lastTestNumber) {}
	virtual void addTestFilter(const std::string& testName) {}

	virtual void removeTestFilter(unsigned int testNumber) {}
	virtual void removeTestFilter(unsigned int firstTestNumber,
	  unsigned int lastTestNumber) {}
	virtual void removeTestFilter(const std::string& testName) {}

	virtual void clearTestNumbers() {}
	virtual void clearTestNames() {}

	virtual std::vector<std::pair<unsigned int,unsigned int> >
	  getTestFilterNumbers() const {
		std::vector<std::pair<unsigned int,unsigned int> >numbers;
		return numbers;
	}
	virtual std::vector<std::string>getTestFilterNames() const {
		std::vector<std::string>names;
		return names;
	}

	virtual void start() = 0;
	virtual void stop() = 0;

	virtual bool wantRecord(const Record& record) { return true; }
	virtual void processRecord(Record& record) = 0;

	virtual void acceptCommand(const std::string& command,
	  const std::string& arg) {};
	virtual void query(const std::string& command, std::string& response)
	  const {};

	
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_PROCESSOR_H_
#endif //_CSC_DATALOG_PROCESSOR_H_
