#ifndef  _CSC_TETRAMAX_PROCESSOR_H_

#include "CSCDatalog.h"
#include "CSCDatalogProcessor.h"

namespace CSC {
namespace TetraMAX {

class Processor : public Datalog::Processor
{
public:
	Processor() {}
	virtual ~Processor() {}

	virtual void start() {}
	virtual void stop() {}

	virtual bool wantRecord(const Datalog::Record& record);
	virtual void processRecord(Datalog::Record& record);

        std::string getTimeStamp() const;

private:
	Processor(const Processor& source);
	Processor& operator=(const Processor& source);

	std::string getSysError() const;
};

} // namespace TetraMax
} // namespace CSC

#define  _CSC_TETRAMAX_PROCESSOR_H_
#endif //_CSC_TETRAMAX_PROCESSOR_H_
