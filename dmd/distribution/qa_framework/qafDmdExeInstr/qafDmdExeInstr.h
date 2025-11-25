
class qafDmdExeInstr 
{
 public:

	static qafDmdExeInstr *getInstance() { 
		if (m_instance == 0) {
		  m_instance = new qafDmdExeInstr();
		}
		return m_instance;
	}
	void save_summary();
	void printf(const char *format, ...);
	void close(); // the printf file
	void setTestName(const std::string& testName) { m_testName = testName; };
  
 private:
	qafDmdExeInstr();
	~qafDmdExeInstr();
	static qafDmdExeInstr *m_instance;
	std::string m_testName;
	std::string m_outFileName;
	FILE* m_outFile;
};



  
