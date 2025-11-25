#ifndef _CSC_MEM_STREAM_FLOW_H_

#include <string>
#include <vector>
#include "CSCMemStream.h"
#include "CSCMemStreamFlowNode.h"

class CSCMemStreamFlow : public CSCMemStream
{
public:
	class Parameter;

	CSCMemStreamFlow() {}
	CSCMemStreamFlow(const CSCMemStreamFlow& source)
	  : m_name(source.m_name),
		m_newName(source.m_newName),
		m_sourceFile(source.m_sourceFile),
		m_lineNumber(source.m_lineNumber),
		m_title(source.m_title),
		m_firstNode(source.m_firstNode),
		m_nextId(source.m_nextId),
		m_parameters(source.m_parameters),
		m_nodes(source.m_nodes),
		m_deletedNodes(source.m_deletedNodes) {}
	~CSCMemStreamFlow() {}
	CSCMemStreamFlow& operator=(const CSCMemStreamFlow& source) {
		if (this != &source) {
			m_name = source.m_name;
			m_newName = source.m_newName;
			m_sourceFile = source.m_sourceFile;
			m_lineNumber = source.m_lineNumber;
			m_title = source.m_title;
			m_firstNode = source.m_firstNode;
			m_nextId = source.m_nextId;
			m_parameters = source.m_parameters;
			m_nodes = source.m_nodes;
			m_deletedNodes = source.m_deletedNodes;
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamFlow;
	}

	void setName(const std::string& name) { m_name = name; }
	const std::string& getName() const { return  m_name; }

	void setNewName(const std::string& name) { m_newName = name; }
	const std::string& getNewName() const { return  m_newName; }

	void setSourceFile(const std::string& file) { m_sourceFile = file; }
	const std::string& getSourceFile() const { return m_sourceFile; }

	void setLineNumber(unsigned int lineno) { m_lineNumber = lineno; }
	unsigned int getLineNumber() const { return m_lineNumber; }

	void setTitle(const std::string& title) { m_title = title; }
	const std::string& getTitle() const { return  m_title; }

	void setFirstNode(const std::string& name) { m_firstNode = name; }
	const std::string& getFirstNode() const { return m_firstNode; }

	void setNextId(unsigned int id) { m_nextId = id; }
	unsigned int getNextId() const { return m_nextId; }

	void addParameter(const Parameter& param) {
		m_parameters.push_back(param);
	}
	const std::vector<Parameter>& getParameters() const {
		return m_parameters;
	}

	void addNode(const CSCMemStreamFlowNode& node) {
		m_nodes.push_back(node);
	}
	const std::vector<CSCMemStreamFlowNode>& getNodes() const {
		return m_nodes;
	}

	void setDeletedNodes(const std::set<std::string>& names) {
		m_deletedNodes = names;
	}
	void addDeletedNode(const std::string& name) {
		m_deletedNodes.insert(name);
	}
	const std::set<std::string>&getDeletedNodes() const {
		return m_deletedNodes;
	}

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamFlow& flow);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamFlow& flow);

	std::string m_name;
	std::string m_newName;
	std::string m_sourceFile;
	unsigned int m_lineNumber;
	std::string m_title;
	std::string m_firstNode;
	unsigned int m_nextId;
	std::vector<Parameter>m_parameters;
	std::vector<CSCMemStreamFlowNode>m_nodes;
	std::set<std::string>m_deletedNodes;
};

class CSCMemStreamFlow::Parameter
{
public:
	typedef enum {
		tNone = 0,
		tInt,
		tString
	} type;

	Parameter()
	  : m_type(tNone) {}
	Parameter(type typ, const std::string& name)
	  : m_type(typ),
		m_name(name) {}
	Parameter(const Parameter& source)
	  : m_type(source.m_type),
		m_name(source.m_name) {}
	~Parameter() {}
	Parameter& operator=(const Parameter& source) {
		if (this != &source) {
			m_type = source.m_type;
			m_name = source.m_name;
		}
		return *this;
	}

	type m_type;
	std::string m_name;
};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlow& flow);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlow& flow);

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlow::Parameter& param);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlow::Parameter& param);

#define  _CSC_MEM_STREAM_FLOW_H_
#endif //_CSC_MEM_STREAM_FLOW_H_
