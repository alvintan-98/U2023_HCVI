#ifndef _ITETOOL_OPTIONS_H_

#include <bitset>
#include <map>
#include <vector>
#include "CmdResult.h"
#include "JobTestSetup.h"

class CSCIteToolOptions : public CSCCmdResult
{
 public:
	CSCIteToolOptions()
	  : m_frameX(0),
		m_frameY(0),
		m_frameWidth(0),
		m_frameHeight(0),
		m_sashPosition(200),
		m_testSashProportion(75)
	{
		// These are the defaults!!!
		m_options[ShowJobTreeJobEdit] = true;
		m_options[ShowJobTreeJobLoad] = true;
		m_options[UseJobSetups] = true;
		m_options[DidDoScripts] = false;
		m_includeEditor = "pd";
		m_progEditor = "pd";
		m_stilEditor = "pd";
		m_initialDir = "./";
	}
	~CSCIteToolOptions(){}
	CSCIteToolOptions(const CSCIteToolOptions& source) {
		copyData(source);
	}
	CSCIteToolOptions& operator=(const CSCIteToolOptions& source) {
		if (this != &source) {
			copyData(source);
		}

		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::IteToolOptions;
	}

	typedef enum {
		ShowJobTreeJobEdit = 0,
		ShowJobTreeJobLoad,
		UseJobSetups,
		DidDoScripts,
		NumOptions
	} Options;

	void setOption(Options opt, bool value) { m_options[opt] = value; }
	bool getOption(Options opt) const { return m_options[opt]; }

	void setFrameRect(unsigned int x, unsigned int y, unsigned int width,
	  unsigned int height) {
		m_frameX = x;
		m_frameY = y;
		m_frameWidth = width;
		m_frameHeight = height;
	}
	void getFrameRect(unsigned int& x, unsigned int& y, unsigned int& width,
	  unsigned int& height) {
		x = m_frameX;
		y = m_frameY;
		width = m_frameWidth;
		height = m_frameHeight;
	}

	void setSashPosition(int pos) { m_sashPosition = pos; }
	unsigned int getSashPosition() { return m_sashPosition; }

	void setTestSashProportion(int pct) { m_testSashProportion = pct; }
	unsigned int getTestSashProportion() { return m_testSashProportion; }

	void setProgEditor(std::string editor) { m_progEditor = editor; }
	std::string getProgEditor() const { return m_progEditor; }
	void setIncludeEditor(std::string editor) { m_includeEditor = editor; }
	std::string getIncludeEditor() const { return m_includeEditor; }
	void setStilEditor(std::string editor) { m_stilEditor = editor; }
	std::string getStilEditor() const { return m_stilEditor; }
	void setInitialDir(std::string dir) { m_initialDir = dir; }
	std::string getInitialDir() const { return m_initialDir; }

	void addJobPath(std::string JobPath) { m_JobPaths.push_back(JobPath); }
	void clearJobPaths() { m_JobPaths.clear(); }
	size_t getJobPathArrSize() { return m_JobPaths.size(); }
	std::string getJobPath(int iNdx) { return m_JobPaths[iNdx]; }
private:
	void copyData(const CSCIteToolOptions& source) {
		m_options = source.m_options;
		m_frameX = source.m_frameX;
		m_frameY = source.m_frameY;
		m_frameWidth = source.m_frameWidth;
		m_frameHeight = source.m_frameHeight;
		m_sashPosition = source.m_sashPosition;
		m_testSashProportion = source.m_testSashProportion;

		m_includeEditor = source.m_includeEditor;
		m_progEditor = source.m_progEditor;
		m_stilEditor = source.m_stilEditor;
		m_initialDir = source.m_initialDir;

		m_JobPaths = source.m_JobPaths;
	}

	std::bitset<NumOptions>m_options;
	unsigned int m_frameX;
	unsigned int m_frameY;
	unsigned int m_frameWidth;
	unsigned int m_frameHeight;
	unsigned int m_sashPosition;
	unsigned int m_testSashProportion;

	std::string m_includeEditor;
	std::string m_progEditor;
	std::string m_stilEditor;
	std::string m_initialDir;

	std::vector<std::string> m_JobPaths;
};

// Job Specific Options
class CSCIteJobOptions : public CSCCmdResult
{
 public:
	CSCIteJobOptions(){}
	~CSCIteJobOptions(){}
	CSCIteJobOptions(const CSCIteJobOptions& source) {
		copyData(source);
	}
	CSCIteJobOptions& operator=(const CSCIteJobOptions& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}


	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::IteJobOptions;
	}

private:
	void copyData(const CSCIteJobOptions& source) {
	  m_jobTestSetup = source.m_jobTestSetup;
	}

	std::map<std::string, CSCJobTestSetup*> m_jobTestSetup;
};

#define  _ITETOOL_OPTIONS_H_
#endif //_ITETOOL_OPTIONS_H_
