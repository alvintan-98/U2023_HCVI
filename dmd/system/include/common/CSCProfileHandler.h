#ifndef _CSC_PROFILE_HANDLER_H_

#include <fstream>
#include <vector>

namespace CSC {
namespace Profile {

class Measurement
{
public:
	typedef enum {
		NoType,
		Flow,
		FlowNode,
		TestObject,
		User
	} Type;

	Measurement()
	  : m_type(NoType) {}
	Measurement(Type type, const std::string& desc, double time)
	  : m_type(type),
		m_description(desc) {
		m_times.push_back(time);
	}
	Measurement(const Measurement& source)
	  : m_type(source.m_type),
		m_description(source.m_description),
		m_times(source.m_times) {}
	~Measurement() {}
	Measurement& operator=(const Measurement& source) {
		if (this != &source) {
			m_type = source.m_type;
			m_description = source.m_description;
			m_times = source.m_times;
		}
		return *this;
	}

	void setType(Type type) { m_type = type; }
	Type getType() const { return m_type; }

	void setDescription(const std::string desc) { m_description = desc; }
	const std::string& getDescription() const { return m_description; }

	void addTime(double time) { m_times.push_back(time); }
	const std::vector<double>& getTimes() const { return m_times; }

private:
	Type m_type;
	std::string m_description;
	std::vector<double>m_times;
};

class Handler
{
public:
	static Handler *getInstance() {
		if (m_instance == 0) {
			m_instance = new Handler;
		}
		return m_instance;
	}

	static void unload() {
		delete m_instance;
		m_instance = 0;
	}

	void setMode(unsigned int mode) { m_mode = mode; }
	unsigned int getMode() const { return m_mode; }


	bool isQueueEnabled() const { return m_queueEnabled; }


	void setDisplayWidth(unsigned int width) { m_displayWidth = width; }

private:
	Handler();

	~Handler() {}
	Handler(const Handler& source);
	Handler& operator=(const Handler& source);

	unsigned int m_mode;
	bool m_queueEnabled;
	std::vector<Measurement>m_queue;
	std::ofstream m_file;
	unsigned int m_displayWidth;
	unsigned int m_precision;
	static Handler *m_instance;
};

} // namespace Profile
} // namespace CSC

#define  _CSC_PROFILE_HANDLER_H_
#endif //_CSC_PROFILE_HANDLER_H_
