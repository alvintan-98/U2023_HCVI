#ifndef _CSC_DATALOG_TIME_H_

namespace CSC {
namespace Datalog {

class Time
{
public:
	Time()
	  : m_seconds(0),
		m_microSeconds(0) {}
	Time(unsigned long long seconds, unsigned long long microSeconds)
	  : m_seconds(seconds),
		m_microSeconds(microSeconds) {}
	~Time() {}
	Time(const Time& source)
	  : m_seconds(source.m_seconds),
		m_microSeconds(source.m_microSeconds) {}
	Time& operator=(const Time& source) {
		if (this != &source) {
			m_seconds = source.m_seconds;
			m_microSeconds = source.m_microSeconds;
		}
		return *this;
	}

	void setSeconds(unsigned long long seconds) { m_seconds = seconds; }
	unsigned long long getSeconds() const { return m_seconds; }

	void setMicroSeconds(unsigned long long microSeconds) {
		m_microSeconds = microSeconds;
	}
	unsigned long long getMicroSeconds() const { return m_microSeconds; }

	static unsigned long long getElapsedTime(const Time& start,
	  const Time& end) {
		unsigned long long elapsedTime = 0;
		if (end.m_seconds < start.m_seconds || (end.m_seconds ==
		  start.m_seconds && end.m_microSeconds < start.m_microSeconds)) {
			return elapsedTime;
		} else if (start.m_seconds == end.m_seconds) {
			elapsedTime = end.m_microSeconds - start.m_microSeconds;
		} else {
			elapsedTime = 1000000 - start.m_microSeconds;
			elapsedTime += end.m_microSeconds;
			unsigned long long seconds = end.m_seconds - start.m_seconds - 1;
			elapsedTime += seconds * 1000000;
		}
		return elapsedTime;
	}

private:
	unsigned long long m_seconds;
	unsigned long long m_microSeconds;
};

} // namespace Datalog
} // namespace CSC

#define  _CSC_DATALOG_TIME_H_
#endif //_CSC_DATALOG_TIME_H_
