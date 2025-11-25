#include "UT_DPIN96_FPGA_Version.h"
#include "CSCEnv.h"
#include <fstream>
#include <iostream>

using namespace std;

const string VERSION_FILE = CSCEnv::getenv("DMD") + "/tools/unitTestSupportFiles/Services/DPIN96_FPGA_version.txt";


UT_DPIN96_FPGA_Version::UT_DPIN96_FPGA_Version()
{
     
    m_keywordMapVer["MC_FPGA"] = 0;
    m_keywordMapVer["Instrument_Controller_FPGA"] = 0;
    m_keywordMapVer["BI_FPGA"] = 0;

}

UT_DPIN96_FPGA_Version::~UT_DPIN96_FPGA_Version()
{
    m_keywordMapVer.clear();
 
}

UT_DPIN96_FPGA_Version::UT_DPIN96_FPGA_Version( UT_DPIN96_FPGA_Version & in )
{
    // private method
    if( this == &in ) {
        return ;
    } else {    
        m_keywordMapVer = in.m_keywordMapVer;
    }
}

bool UT_DPIN96_FPGA_Version::init()
{
    return loadVersionFile();
}

void UT_DPIN96_FPGA_Version::setInstCntrlVer(unsigned long instCntrlVer_in)
{
    m_keywordMapVer["Instrument_Controller_FPGA"] = instCntrlVer_in;    
}


void UT_DPIN96_FPGA_Version::setMCVer(unsigned long mcVer_in)
{
    m_keywordMapVer["MC_FPGA"] = mcVer_in;    
}

void UT_DPIN96_FPGA_Version::setBIVer(unsigned long biVer_in)
{
    m_keywordMapVer["BI_FPGA"] = biVer_in;    
}


unsigned long UT_DPIN96_FPGA_Version::getInstCntrlVer()
{
    return m_keywordMapVer["Instrument_Controller_FPGA"];
}

unsigned long UT_DPIN96_FPGA_Version::getMCVer()
{
    return m_keywordMapVer["MC_FPGA"];
}

unsigned long UT_DPIN96_FPGA_Version::getBIVer()
{
    return m_keywordMapVer["BI_FPGA"];
}

bool UT_DPIN96_FPGA_Version::loadVersionFile()
{

    ifstream fsrc (VERSION_FILE.c_str());
	if (!fsrc.good ()) {
		cerr << "error::UT_DPIN96_FPGA_Version::loadVersionFile() Cannot open " << 
                VERSION_FILE << endl;
		return false;
	}

    char dataBuff[128];
    char *pToken;
    char seps[]   = " ,\t\n:";
    //unsigned long value =0;
    map<string, unsigned long>::iterator iter;

    fsrc.getline (dataBuff, sizeof (dataBuff));
    char* l;
    while ( fsrc.eof() == false ) {
        if( (strcmp(dataBuff, "") != 0 ) &&  (strncmp(dataBuff, "//", 1)!= 0)   ){
            pToken =strtok_r(dataBuff,seps, &l );
            for( iter  = m_keywordMapVer.begin(); 
                 iter != m_keywordMapVer.end();
                 ++iter ){
                if( strcmp( iter->first.c_str(), pToken) == 0 ) {
                    pToken = strtok( 0, seps, &l );
                    iter->second =  strtoul( pToken, 0, 0 );
                }
            }      
        }
        fsrc.getline (dataBuff, sizeof (dataBuff));
    }

    // dump output
    return true;
}


