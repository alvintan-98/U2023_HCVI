#pragma once
#ifndef CSCCreateDeskewFile_h
#define CSCCreateDeskewFile_h

#include <unistd.h>
#include <ctype.h>
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <stdio.h>
#include <sstream>
#include <fstream>
#include <set>
#include <map>
#include "CDiagBaseClass.h"
//include "DiagDisplayUtil.h"
//using namespace csc;
using namespace std;

class CSCDPIN96CardImp;
class CSCSDPIN96Nvm;
class CSCCreateDeskewFile: public CSCDiagBaseClass
{
 public:
    
    CSCCreateDeskewFile(CSCDPIN96CardImp *dpin, int slot);
    virtual ~CSCCreateDeskewFile ( );
    int write_cal_file( );
    void writeOutOneEdgeTypeCalValues ( ofstream& fout, const string& tg_tag_Name, unsigned int tgCalValue );
    void writeOutOneChnlTgCal ( ofstream& fout, unsigned int ch, unsigned int tgNum );
    void getCalDir(string &dir_str);
    void registerTest(void){};
    int runTest(void) { return(-1); };
    void loadResourceMap(void) {};
    void calibrate(csc::UINT32 slot) {}
 private:
    unsigned int m_slot;
    DeskewDriveStruct drvcal;
    DeskewCompareStruct expcal;
    CSCDPIN96CardImp* m_dpin;
};

#endif
