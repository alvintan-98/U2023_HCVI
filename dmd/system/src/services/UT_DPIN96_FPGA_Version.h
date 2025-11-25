#ifndef _UT_DPIN96_FPGA_VERSION_
#define _UT_DPIN96_FPGA_VERSION_

#include <map>
#include <string>
    
class UT_DPIN96_FPGA_Version{

public:
	UT_DPIN96_FPGA_Version();
	~UT_DPIN96_FPGA_Version();

    bool init();

    void setInstCntrlVer(unsigned long instCtrlVer_in);
    void setMCVer(unsigned long mcVer_in);
    void setBIVer(unsigned long biVer_in);

	unsigned long getInstCntrlVer();
    unsigned long getMCVer();
	unsigned long getBIVer();

private:

	UT_DPIN96_FPGA_Version( UT_DPIN96_FPGA_Version & x );
    bool loadVersionFile();

     std::map< std::string, unsigned long> m_keywordMapVer;



};



#endif
