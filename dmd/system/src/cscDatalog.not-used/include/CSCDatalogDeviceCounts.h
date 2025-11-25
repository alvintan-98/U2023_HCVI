#ifndef _CSC_DATALOG_DEVICE_COUNTS_H_

#include "CSCDatalogDefs.h"
#include <string>

namespace CSC {
namespace Datalog {

class DeviceCounts
{
public:
	DeviceCounts()
	  : m_device(MissingULong),
		m_retest(MissingULong),
		m_abort(MissingULong),
		m_good(MissingULong),
		m_functional(MissingULong) {}
	~DeviceCounts() {}
	DeviceCounts(const DeviceCounts& source)
	  : m_device(source.m_device),
		m_retest(source.m_retest),
		m_abort(source.m_abort),
		m_good(source.m_good),
		m_functional(source.m_functional) {}
	DeviceCounts& operator=(const DeviceCounts& source) {
		if (this != &source) {
			m_device = source.m_device;
			m_retest = source.m_retest;
			m_abort = source.m_abort;
			m_good = source.m_good;
			m_functional = source.m_functional;
		}
		return *this;
	}

	void incrementDevice() {
		if (m_device == MissingULong) {
			m_device = 1;
		} else {
			++m_device;
		}
	}
	unsigned int getDevice() const { return m_device; }

	void incrementRetest() {
		if (m_retest == MissingULong) {
			m_retest = 1;
		} else {
			++m_retest;
		}
	}
	unsigned int getRetest() const { return m_retest; }

	void incrementAbort() {
		if (m_abort == MissingULong) {
			m_abort = 1;
		} else {
			++m_abort;
		}
	}
	unsigned int getAbort() const { return m_abort; }

	void incrementGood() {
		if (m_good == MissingULong) {
			m_good = 1;
		} else {
			++m_good;
		}
	}
	unsigned int getGood() const { return m_good; }

	void incrementFunctional() {
		if (m_functional == MissingULong) {
			m_functional = 1;
		} else {
			++m_functional;
		}
	}
	unsigned int getFunctional() const { return m_functional; }

private:
	unsigned int m_device;
	unsigned int m_retest;
	unsigned int m_abort;
	unsigned int m_good;
	unsigned int m_functional;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_DEVICE_COUNTS_H_
#endif //_CSC_DATALOG_DEVICE_COUNTS_H_
