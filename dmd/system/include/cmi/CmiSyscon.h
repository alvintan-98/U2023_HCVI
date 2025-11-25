#ifndef _CMI_SYSCON_H_

#include <iostream>
#include <fstream>
#include <vector>

class cmiSyscon
{
public:

	static cmiSyscon *getInstance() { 
		if (m_instance == 0) {
		  m_instance = new cmiSyscon();
		}
		return m_instance;
	}

    enum FPGA_State
    {
        RECOMMEND=0,
        COMPATIBLE=1,
        INCOMPATIBLE=2,
    };
    struct FPGA
    {
        std::string fpga;
        FPGA_State state;

    };
    struct Syscon
    {
        
        int module;
        int slot;
        std::string instr;
        std::string hwRev;
        std::string partNo;
        std::string ver;
        std::string rev;
        std::string serialNo;
        std::vector <cmiSyscon::FPGA> fpga;
    };
    struct HostInfo
    {
        std::string testerMode;
        std::string dmdVer;
        std::string rfServer;
        std::string rfClent;
        std::string cpuSpeed;
        std::string cacheSize;
        std::string memTotal;
        std::string memFree;
        std::string swapTotal;
        std::string swapFree;
        std::string diskTotal;
        std::string diskFree;
    };

	//static void unload() { delete m_instance; }
    Syscon* getBoardInfo(int i) { 
        if ( (i>=0) && (i<(int)m_data.size()))
             return &m_data[i]; 
        else 
            return ((Syscon*)0);
    };

    bool isOnlineMode();

    int getBoardNo(){ return m_data.size();};
    void unload () {delete m_instance;};

  
private:

	cmiSyscon();
	~cmiSyscon() { m_instance = 0; }

    void getTestHeadConfig();
    void getHostInfo();

	static cmiSyscon *m_instance;

	std::vector<Syscon> m_data;
    HostInfo m_host;

};

#define  _CMI_SYSCON_H_
#endif //_CMI_SYSCON_H_
