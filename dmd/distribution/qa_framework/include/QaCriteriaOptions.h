#ifndef _QA_CRITERIA_OPTIONS_H_

#include <bitset>
#include <map>
#include <vector>
#include "CmdResult.h"
#include "qafFilterProps.h"

class CSCQaCriteriaOptions : public CSCCmdResult
{
 public:
	CSCQaCriteriaOptions()
	{
		CSCQafFilterOptions& options = qafFilterProps::getInstance()->getOptions();
		std::map<std::string, long unsigned int>fixtureTypes = options.getFixtureType();
	  
		// These are the defaults!!!
		m_options[QaTestStatus] = true;
		m_options[QaCmdScript] = false;
		m_options[QaUseLogForCompare] = false;
		m_testType = QA_FUNCTIONAL_TEST;
		m_testerMode = QA_TESTER_BOTH;
		m_testerType = QA_TESTER_TYPE_D;
		m_testResultType = QA_DONT_CARE;
		m_fixtureType = fixtureTypes["Any"];
		m_maxTestTime = 0;
		m_programType = QA_PROG_DMD_EXE;
		
	}
	~CSCQaCriteriaOptions(){}
	CSCQaCriteriaOptions(const CSCQaCriteriaOptions& source) {
		copyData(source);
	}
	CSCQaCriteriaOptions& operator=(const CSCQaCriteriaOptions& source) {
		if (this != &source) {
			copyData(source);
		}

		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::QaCriteriaOptions;
	}

	typedef enum {
		QA_TEST_TYPE_NONE = 0,
		QA_FUNCTIONAL_TEST = 1,
		QA_REGRESSION_TEST = 2,
		QA_PERFORMANCE_TEST = 4,
		QA_TEST_TYPE_LAST = 0xFFFF
	} QaTestType;

	typedef enum {
		QA_TESTER_NONE = 0,
		QA_TESTER_OFFLINE = 1,
		QA_TESTER_ONLINE = 2,
		QA_TESTER_BOTH = 3,
		QA_TESTER_LAST = 0xFFFF
	} QaTesterMode;

	typedef enum {
		QA_TESTER_TYPE_NONE = 0,
		QA_TESTER_TYPE_D = 1,
		QA_TESTER_TYPE_X = 2,
		QA_TESTER_TYPE_P = 4,
		QA_TESTER_TYPE_LAST = 0xFFFF
	} QaTesterType;

	typedef enum {
		QA_RESULT_NONE = 0,
		QA_EXPECT_PASS = 1,
		QA_EXPECT_FAIL = 2,
		QA_DONT_CARE = 4,
		QA_CMP_FILE = 8,
		QA_CMP_STDF = 16,
		QA_CMP_LAST = 0xFFFF
	} QaTestResultType;

	typedef enum {
		QA_PROG_NONE = 0,
		QA_PROG_DMD_EXE = 1,
		QA_PROG_DSC = 2,
		QA_PROG_APGC = 4,
		QA_PROG_LINK = 8,
		QA_PROG_SCRIPT = 16,
		QA_PROG_HUT_TEST = 32,
		QA_PROG_AUT_TEST = 64,
		QA_PROG_LAST = 0xFFFF
	} QaProgramType;

	typedef enum {
		QaTestStatus = 0,
		QaCmdScript,
		QaUseLogForCompare,
		NumOptions
	} Options;

	void setOption(Options opt, bool value) { m_options[opt] = value; }
	bool getOption(Options opt) const { return m_options[opt]; }

	void setTestName(std::string name) { m_testName = name; }
	void setTestDesc(std::string name) { m_testDesc = name; }
	void setMinSwVersion(std::string version) { m_minSWVer = version; }
	void setMaxSwVersion(std::string version) { m_maxSWVer = version; }
	void setTestType(QaTestType type) { m_testType = type; }
	void setMaxTestTime(unsigned int time) { m_maxTestTime = time; }
	void setTesterMode(QaTesterMode mode) { m_testerMode = mode; } 
	void setTesterType(QaTesterType mode) { m_testerType = mode; } 
	void setTestResultType(QaTestResultType type, bool add = false) { 
	  if (add) {
	    unsigned long type1, type2, ordType;
	    type1 = (unsigned long)m_testResultType;
	    type2 = (unsigned long)type;
	    ordType = type1 | type2;
	    m_testResultType = (QaTestResultType)ordType;
	  } else {
	    m_testResultType = type;
	  }
	}

	void setFixtureType(long unsigned int fixtureType) { m_fixtureType = fixtureType; } 

	void setProgramType(QaProgramType program) { m_programType = program; } 

	std::string getTestName() const { return m_testName; }
	std::string getTestDesc() const { return m_testDesc; }
	std::string getMinSwVersion() const { return m_minSWVer; }
	std::string getMaxSwVersion() const { return m_maxSWVer; }
	unsigned int getMaxTestTime() const { return m_maxTestTime; }

	QaTestType getTestType() const { return m_testType; }
	QaTesterMode getTesterMode() const { return m_testerMode; }
	QaTesterType getTesterType() const { return m_testerType; }
	QaTestResultType getTestResultType() const { return m_testResultType; }
	long unsigned int getFixtureType() const { return m_fixtureType; }
	    
	QaProgramType getProgramType() const { return m_programType; }

	std::string getAsciiTestType() {
	  switch (m_testType) {
	  case CSCQaCriteriaOptions::QA_FUNCTIONAL_TEST:
	    return("FUNCTIONAL");
	    break;
	  case CSCQaCriteriaOptions::QA_REGRESSION_TEST:
	    return ("REGRESSION");
	    break;
	  case CSCQaCriteriaOptions::QA_PERFORMANCE_TEST:
	    return ("PERFORMANCE");
	    break;
	  default:
	    return ("unknown");
	  }
	};
	  
	std::string getAsciiProgramType() {
	  switch (m_programType) {
	  case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
	    return ("dmd_exe");
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_DSC:
	    return ("dsc");
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_APGC:
	    return ("apgc");
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_LINK:
	    return ("Link");
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_SCRIPT:
	    return ("Script");
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
	    return ("Hardware Unit Test");
	    break;
	  case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
	    return ("Application Unit Test");
	    break;
	  default:
	    return ("unknown");
	    break;
	  }
	};

#if 0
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
#endif

private:
	void copyData(const CSCQaCriteriaOptions& source) {
		m_testName = source.m_testName;
		m_testDesc = source.m_testDesc;
		m_minSWVer = source.m_minSWVer;
		m_maxSWVer = source.m_maxSWVer;
		m_testType = source.m_testType;
		m_maxTestTime = source.m_maxTestTime;
		m_testerMode = source.m_testerMode;
		m_testerType = source.m_testerType;
		m_testResultType = source.m_testResultType;
		m_fixtureType = source.m_fixtureType;
		m_programType = source.m_programType;
		m_options[QaTestStatus] = source.m_options[QaTestStatus];
		m_options[QaCmdScript] = source.m_options[QaCmdScript];
		m_options[QaUseLogForCompare] = source.m_options[QaUseLogForCompare];
	}

	std::bitset<NumOptions>m_options;
	std::string m_testName;
	std::string m_testDesc;
	std::string m_minSWVer;
	std::string m_maxSWVer;
	QaTestType m_testType;
	unsigned int m_maxTestTime;
	QaTesterMode m_testerMode;
	QaTesterType m_testerType;
	QaTestResultType m_testResultType;
	long unsigned int m_fixtureType;
	QaProgramType m_programType;
	
#if 0
	unsigned int m_frameX;
	unsigned int m_frameY;
	unsigned int m_frameWidth;
	unsigned int m_frameHeight;
#endif

};


#define  _QA_CRITERIA_OPTIONS_H_
#endif //_QA_CRITERIA_OPTIONS_H_
