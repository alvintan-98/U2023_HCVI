#ifndef _CSC_MEM_STREAM_FLOW_NODE_H_

#include <limits>
#include <string>
#include <vector>
#include "CSCMemStream.h"

#ifdef max
#undef max
#endif

class CSCMemStreamFlowNode : public CSCMemStream
{
public:
	class Condition;
	class ExitPort;

	CSCMemStreamFlowNode()
	  : m_testNumber(std::numeric_limits<unsigned int>::max()),
		m_maxLoops(0),
		m_lineNo(std::numeric_limits<unsigned int>::max()),
		m_id(std::numeric_limits<unsigned int>::max()) {}
	CSCMemStreamFlowNode(const CSCMemStreamFlowNode& source) {
		copy(source);
	}
	~CSCMemStreamFlowNode() {}
	CSCMemStreamFlowNode& operator=(const CSCMemStreamFlowNode& source) {
		if (this != &source) {
			copy(source);
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamFlowNode;
	}

	void setName(const std::string& name) { m_name = name; }
	const std::string& getName() const { return  m_name; }

	void setNewName(const std::string& name) { m_newName = name; }
	const std::string& getNewName() const { return  m_newName; }

	void setTestName(const std::string& name) { m_testName = name; }
	const std::string& getTestName() const { return  m_testName; }

	void setTestNumber(unsigned int number) { m_testNumber = number; }
	unsigned int getTestNumber() const { return  m_testNumber; }

	void setTestObject(const std::string& name) { m_testObject = name; }
	const std::string& getTestObject() const { return  m_testObject; }

	void setTestFlow(const std::string& name) { m_testFlow = name; }
	const std::string& getTestFlow() const { return  m_testFlow; }

	void setTestFunction(const std::string& name) { m_testFunction = name; }
	const std::string& getTestFunction() const { return  m_testFunction; }

	void setForcePort(const std::string& name) { m_forcePort = name; }
	const std::string& getForcePort() const { return  m_forcePort; }

	void setBypassPort(const std::string& name) { m_bypassPort = name; }
	const std::string& getBypassPort() const { return  m_bypassPort; }

	void setMaxLoops(unsigned int count) { m_maxLoops = count; }
	unsigned int getMaxLoops() const { return  m_maxLoops; }

	void setLoopExit(const std::string& name) { m_loopExit = name; }
	const std::string& getLoopExit() const { return  m_loopExit; }

	void setLineNo(unsigned int lineNo) { m_lineNo = lineNo; }
	unsigned int getLineNo() const { return  m_lineNo; }

	void setId(unsigned int id) { m_id = id; }
	unsigned int getId() const { return  m_id; }

	void addCondition(const Condition& condition) {
		m_conditions.push_back(condition);
	}
	const std::vector<Condition>& getConditions() const {
		return m_conditions;
	}

	void addExitPort(const ExitPort& port) {
		m_exitPorts.push_back(port);
	}
	const std::vector<ExitPort>& getExitPorts() const {
		return m_exitPorts;
	}

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	void copy(const CSCMemStreamFlowNode& source) {
		m_name = source.m_name;
		m_newName = source.m_newName;
		m_testName = source.m_testName;
		m_testNumber = source.m_testNumber;
		m_testObject = source.m_testObject;
		m_testFlow = source.m_testFlow;
		m_testFunction = source.m_testFunction;
		m_forcePort = source.m_forcePort;
		m_bypassPort = source.m_bypassPort;
		m_maxLoops = source.m_maxLoops;
		m_loopExit = source.m_loopExit;
		m_id = source.m_id;
		m_lineNo = source.m_lineNo;
		m_conditions = source.m_conditions;
		m_exitPorts = source.m_exitPorts;
	}
	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamFlowNode& node);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamFlowNode& node);

	std::string m_name;
	std::string m_newName;
	std::string m_testName;
	unsigned int m_testNumber;
	std::string m_testObject;
	std::string m_testFlow;
	std::string m_testFunction;
	std::string m_forcePort;
	std::string m_bypassPort;
	unsigned int m_maxLoops;
	std::string m_loopExit;
	unsigned int m_lineNo;
	unsigned int m_id;
	std::vector<Condition>m_conditions;
	std::vector<ExitPort>m_exitPorts;
};

class CSCMemStreamFlowNode::Condition
{
public:
	Condition() {}
	Condition(const Condition& source)
	  : m_commands(source.m_commands),
		m_paramTable(source.m_paramTable),
		m_exitPort(source.m_exitPort) {}
	~Condition() {}
	Condition& operator=(const Condition& source) {
		if (this != &source) {
			m_commands = source.m_commands;
			m_paramTable = source.m_paramTable;
			m_exitPort = source.m_exitPort;
		}
		return *this;
	}

	std::vector<std::pair<unsigned int,unsigned int> >m_commands;
	std::vector<std::string>m_paramTable;
	std::string m_exitPort;
};

class CSCMemStreamFlowNode::ExitPort
{
public:
	ExitPort()
	  : m_stop(false),
		m_index(std::numeric_limits<unsigned int>::max()) {}
	ExitPort(const ExitPort& source)
	  : m_name(source.m_name),
		m_nextNode(source.m_nextNode),
		m_stop(source.m_stop),
		m_returnPort(source.m_returnPort),
		m_bin(source.m_bin),
		m_index(source.m_index) {}
	~ExitPort() {}
	ExitPort& operator=(const ExitPort& source) {
		if (this != &source) {
			m_name = source.m_name;
			m_nextNode = source.m_nextNode;
			m_stop = source.m_stop;
			m_returnPort = source.m_returnPort;
			m_bin = source.m_bin;
			m_index = source.m_index;
		}
		return *this;
	}

	std::string m_name;
	std::string m_nextNode;
	bool m_stop;
	std::string m_returnPort;
	std::string m_bin;
	bool m_index;
};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlowNode& node);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlowNode& node);

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlowNode::Condition& condition);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlowNode::Condition& condition);

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlowNode::ExitPort& port);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlowNode::ExitPort& port);

#define  _CSC_MEM_STREAM_FLOW_NODE_H_
#endif //_CSC_MEM_STREAM_FLOW_NODE_H_
