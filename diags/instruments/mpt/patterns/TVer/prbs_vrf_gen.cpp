
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#include <iostream>
#include <fstream>
#include <string>
#include <bitset>
#include <limits>
#include <map>

const int DEBUG_PRINT = 0;

namespace
{
    long _totSeqVect = 0;

    typedef struct
    {
	int seed;
	double delay;
    } prtDat;

    typedef struct
    {
	std::string freqName;
	double perVal;
    } freqDat;

    std::map<int, freqDat> freqInfo;
    std::map<int, std::string> freqNames;
    typedef std::map<int, std::string>::iterator freqItr;

    typedef std::map<int, prtDat> portInfo;  //port data for a single frequency
    typedef portInfo::iterator portInfoItr;

//    typedef std::map<int, std::map<int, prtDat> > portData;  //[freq][prdDat]
    typedef std::map<int, portInfo> portData;  //[freq][prdDat]

    typedef portData::iterator portDataItr;

    typedef std::map<int, prtDat>::iterator singleFreqItr;

    std::map<int, std::string> vNames;
};

bool _writeToFile = true;//false;
std::ofstream myFile;

//Dir = 0: ports 0 and 2 drive, 1 and 3 receive.
//Dir = 1: ports 1 and 3 drive, 0 and 2 receive.
//
void genPrbs(std::ostream *strSel, int prbsNum, int prbsSeed, int tap1, int tap2, unsigned mask, int portNum, int dir)
{
    int maxBit = prbsNum;
    int maxVect = 0;
    int vectCnt = 0;
    unsigned long long a = prbsSeed;
    std::string shortList;

//    std::cout << "tap1 = " << tap1 << " tap2 = " << tap2 << std::endl;
//    std::cout << "prbsNum = " << prbsNum << " prbsSeed = " << prbsSeed << std::endl;
//    std::cout << "portNum = "<< portNum << " dir = " << dir << std::endl;
    //create pattern and loop over i tto determine pattern length
    for (int i = 1;; i++)
    {
	int newbit = (((a >> tap1) ^ (a >> tap2)) & 1);
	a = ((a << 1) | newbit) & mask;
 	std::string str =
	    std::bitset<std::numeric_limits<unsigned long long>::digits>(a).to_string();

	std::string::size_type n = str.find('1');
	int size = str.substr(n).size();
	int addBits = maxBit - size;
	std::string allBits;
	for (int cnt = 0; cnt < addBits; cnt++)
	    allBits = allBits + '0';

	allBits = allBits + str.substr(n);
	for (std::string::iterator strItr(allBits.begin()); strItr != allBits.end(); strItr++)
	{
	    vectCnt++;

	    //Save off some random vectors to pad the end
	    if ((vectCnt < 128) && ((vectCnt % 7) == 0))
	    {
		shortList = shortList + (*strItr);
		if (DEBUG_PRINT)
		    std::cout << "shortList = " << shortList << std::endl;
	    }
		
	}

	if (a == prbsSeed) 
	{
	    maxVect = vectCnt;
	    if (DEBUG_PRINT)
	    {
		std::cout << "repetion period = " << i << std::endl;
		std::cout << "max vectors = " << maxVect << std::endl;
	    }
	    break;
	}
    }

    a = prbsSeed;
    int vectNum = 0;
    bool jmpPrint = false;

    for (int i = 1;; i++)
    {
	int newbit = (((a >> tap1) ^ (a >> tap2)) & 1);
	a = ((a << 1) | newbit) & mask;
 	std::string str =
	    std::bitset<std::numeric_limits<unsigned long long>::digits>(a).to_string();

	std::string::size_type n = str.find('1');
	int size = str.substr(n).size();
	int addBits = maxBit - size;
	std::string allBits;
	for (int cnt = 0; cnt < addBits; cnt++)
	    allBits = allBits + '0';

	allBits = allBits + str.substr(n);
	if ((maxVect % 8) != 0)
	{
	    int needed = 8 - (maxVect % 8);
	    if (DEBUG_PRINT)
		std::cout << "Need " << needed << " extra vectors" << std::endl;
	    maxVect += needed;
	    int tmpCnt = 0;
	    for (std::string::iterator strItr(shortList.begin()); (strItr != shortList.end()) && (tmpCnt < needed); strItr++)
	    {
		allBits = allBits + (*strItr);
		if (DEBUG_PRINT)
		    std::cout << "Adding " << *strItr << " to allBits " << std::endl;
		tmpCnt++;
	    }
	}

	for (std::string::iterator strItr(allBits.begin()); strItr != allBits.end(); strItr++)
	{
	    if (vectNum == 0)
	    {
//		*strSel << "stlp   * ";
		*strSel << "       * ";
	    }

	    for (int portCnt = 0; portCnt < 7; portCnt++)
	    {
		if ((portCnt == 0) && (vectNum != 0))
		    *strSel << "       * ";
		for (int colNum = 0; colNum < 11; colNum++)
		{
		    if ((portCnt < 5) && (colNum > 9))
			continue;

		    if (portNum < 4)
		    {
			//print out RX
			if (
			    ((dir == 0) && (portCnt == (portNum + 1))) ||
			    ((dir == 1) && (portCnt == (portNum - 1)))
			    )
			{
			    if (*strItr == '1')
				*strSel << 'H';
			    else
				*strSel << 'L';
			}
			else
			{
			    if (portCnt == portNum)
				*strSel << *strItr;
			    else //if (portCnt > (portNum))
				*strSel << '0';
			}
		    }
		    else
		    {
			if (portCnt < 4)
			    *strSel << '0';  //no-op all ports 4 - 6
			else
			{
			    if (portNum == 4)
			    {
				if (portCnt == 4)
				    *strSel << *strItr;
				else if (portCnt == 5)
				{
				    switch (colNum)
				    {
				    case 2:
				    case 4:
				    case 5:
				    case 10:
					if (*strItr == '1')
					    *strSel << 'H';
					else
					    *strSel << 'L';
					break;
				    default:
					*strSel << 'L';
				    }
				}
				else if (portCnt == 6)
				{
				    if (colNum < 6)
				    {
					if (*strItr == '1')
					    *strSel << 'H';
					else
					    *strSel << 'L';
				    }
				    else
					*strSel << 'L';
				}
			    }  //portNum == 4
			    else if (portNum == 5)
			    {
				if (portCnt == 5)
				{
				    if  ((colNum == 0) || (colNum == 1) || (colNum == 3))
					*strSel << '0';
				    else
					*strSel << *strItr;
				}
				else if (portCnt == 4)
				{
				    switch (colNum)
				    {
				    case 6:
				    case 7:
				    case 8:
					if (*strItr == '1')
					    *strSel << 'H';
					else
					    *strSel << 'L';
					break;
				    default:
					*strSel << 'L';
				    }
				}
				else if (portCnt == 6)
				{
				    if (colNum > 5)
				    {
					if (*strItr == '1')
					    *strSel << 'H';
					else
					    *strSel << 'L';
				    }
				    else
					*strSel << 'L';
				}
			    }  //portNum == 5
			    else if (portNum == 6)
			    {
				if (portCnt == 6)
				{
				    if ((colNum == 8) || (colNum == 9))
					*strSel << '0';
				    else
					*strSel << *strItr;
				}
				else if (portCnt == 4)
				{
				    if (colNum < 6)
				    {
					if (*strItr == '1')
					    *strSel << 'H';
					else
					    *strSel << 'L';
				    }
				    else
					*strSel << 'L';
				}
				else if (portCnt == 5)
				{
				    switch (colNum)
				    {
				    case 6:
				    case 7:
				    case 10:
					if (*strItr == '1')
					    *strSel << 'H';
					else
					    *strSel << 'L';
					break;
				    default:
					*strSel << 'L';
				    }
				}
			    }
			}
		    }  //port > 3
		}  //colunm loop
 		*strSel << " ";
	    }  //portCnt loop

 	    vectNum++;
	    if ((vectNum > 0) && ((vectNum % 8) == 0))
	    {
//		if (((vectNum + 16) > maxVect) && (!jmpPrint))
//		{
//		    *strSel << "*<JMP stlp COND FLAG1>;";
//		    jmpPrint = true;
//		}
//		else
		*strSel << "*;  //" << ++_totSeqVect; //(vectNum / 8) + 1;
	    }
	    else
		*strSel << "*;";

	    *strSel << std::endl;
	}

	if (a == prbsSeed) 
	{
	    *strSel << std::endl;
	    break;
	}
    }
}

void printHeader(std::ostream *strSel, double perVal, int portNum, int dir, bool incTiming = false)
{
    *strSel << "//****************************************************************************" << std::endl;
    *strSel << "// Sequence" << std::endl;
    *strSel << "//****************************************************************************" << std::endl;
    *strSel << "Sequence mySeq1 {" << std::endl;
    *strSel << "  HwType = MP1;" << std::endl;
    *strSel << "  MainSegmentList = mySeqPar1;" << std::endl;
    *strSel << "}" << std::endl;
    *strSel << "" << std::endl;
    *strSel << "SegmentList mySeqPar1 {" << std::endl;
    *strSel << "  HwType = MP1;" << std::endl;
    *strSel << "  Type = Parallel;" << std::endl;
    *strSel << "  LoadAddress = 0;" << std::endl;
    *strSel << "  TCI = ON;" << std::endl;
    *strSel << "  StopOnFail = OFF;" << std::endl;
    *strSel << "  IGNFCount = 0;" << std::endl;
    *strSel << "" << std::endl;
    *strSel << "  { IGNF=OFF; DC=INIT_ON; FC=OFF; SR=OFF; VectorLocation {start1; stop1;} } <RPT 1>  " << std::endl;
    *strSel << "}" << std::endl;
    *strSel << "" << std::endl;
    *strSel << "" << std::endl;
    if (incTiming)
    {
	*strSel << "//****************************************************************************" << std::endl;
	*strSel << "// Timing" << std::endl;
	*strSel << "//****************************************************************************" << std::endl;
	*strSel << "Timing {" << std::endl;
	*strSel << "  HwType = MP1;" << std::endl;
	*strSel << "  Period = " << perVal << "ns;" << std::endl;
	//    *strSel << "  //Period = 1.25ns;   //DUT: 800MHz, Sequencer: 100 MHz  " << std::endl;
	//    *strSel << "  //Period = 1.67ns;   //DUT: 600MHz, Sequencer: 75MHz" << std::endl;
	//    *strSel << "  //Period = 1.875ns;    //DUT: 533MHz, Sequencer: 66.67MHz" << std::endl;
	*strSel << "" << std::endl;
	*strSel << "  Port 0 { TX = 0ns; RX = 0ns; AltTX = 0ns; }" << std::endl;
	*strSel << "       1 {      0ns;      0ns;         0ns; }" << std::endl;
	*strSel << "       2 {      0ns;      0ns;         0ns; }" << std::endl;
	*strSel << "       3 {      0ns;      0ns;         0ns; }" << std::endl;
	*strSel << "       4 {      0ns;      0ns;         0ns; }" << std::endl;
	*strSel << "       5 {      0ns;      0ns;         0ns; }" << std::endl;
	*strSel << "       6 {      0ns;      0ns;         0ns; }" << std::endl;
	*strSel << "}" << std::endl;
    }
    *strSel << "" << std::endl;
    *strSel << "//****************************************************************************" << std::endl;
    *strSel << "// Pattern" << std::endl;
    *strSel << "//****************************************************************************" << std::endl;
    *strSel << "Pattern pat1 {" << std::endl;
    *strSel << "  Type = Parallel; " << std::endl;
    *strSel << "  LoadAddress = $1500; //must be modulo 84" << std::endl;
    *strSel << "" << std::endl;
    *strSel << "// -----------------------------------------------------------------" << std::endl;
    *strSel << "// | Port    |  0  |   1   |   2   |   3   |   4   |   5   |   6   |" << std::endl;
    *strSel << "// -----------------------------------------------------------------" << std::endl;
    *strSel << "// | Channel | 0-9 | 10-19 | 20-29 | 30-39 | 40-49 | 50-60 | 61-71 |" << std::endl;
    *strSel << "// -----------------------------------------------------------------" << std::endl;
    *strSel << "" << std::endl;
    std::string ptVect;
    if (dir == 0)
    {
	switch(portNum)
	{
	case 0:
	    ptVect = "* 0000000000 LLLLLLLLLL 0000000000 0000000000 0000000000 00000000000 00000000000 *;";
	    break;
	case 2:
	    ptVect = "* 0000000000 0000000000 0000000000 LLLLLLLLLL 0000000000 00000000000 00000000000 *;";
	    break;
	}
    }
    else
    {
	switch(portNum)
	{
	case 1:
	    ptVect = "* LLLLLLLLLL 0000000000 0000000000 0000000000 0000000000 00000000000 00000000000 *;";
	    break;
	case 3:
	    ptVect = "* 0000000000 0000000000 LLLLLLLLLL 0000000000 0000000000 00000000000 00000000000 *;";
	    break;
	}
    }
    switch (portNum)
    {
    case 4:
	ptVect = "* 0000000000 0000000000 0000000000 0000000000 0000000000 LLLLLLLLLLL LLLLLLLLLLL *;";
	break;
    case 5:
	ptVect = "* 0000000000 0000000000 0000000000 0000000000 LLLLLLLLLL 00000000000 LLLLLLLLLLL *;";
	break;
    case 6:
	ptVect = "* 0000000000 0000000000 0000000000 0000000000 LLLLLLLLLL LLLLLLLLLLL 00000000000 *;";
	break;
    }

    *strSel << "start1 " << ptVect << std::endl;
    int tmpCnt = 0;
    for (; tmpCnt < 6; tmpCnt++)
	*strSel << "       " << ptVect << std::endl;
    *strSel << "       " << ptVect << " //" << ++_totSeqVect << std::endl;
    for (tmpCnt = 0; tmpCnt < 7; tmpCnt++)
	*strSel << "       " << ptVect << std::endl;
    *strSel << "       " << ptVect << " //" << ++_totSeqVect << std::endl;
    *strSel << std::endl;
}

void printTrailer(std::ostream *strSel, int portNum, int dir)
{
    std::string ptVect;
    if (dir == 0)
    {
	switch(portNum)
	{
	case 0:
	    ptVect = "* 0000000000 LLLLLLLLLL 0000000000 0000000000 0000000000 00000000000 00000000000 *;";
	    break;
	case 2:
	    ptVect = "* 0000000000 0000000000 0000000000 LLLLLLLLLL 0000000000 00000000000 00000000000 *;";
	    break;
	}
    }
    else
    {
	switch(portNum)
	{
	case 1:
	    ptVect = "* LLLLLLLLLL 0000000000 0000000000 0000000000 0000000000 00000000000 00000000000 *;";
	    break;
	case 3:
	    ptVect = "* 0000000000 0000000000 LLLLLLLLLL 0000000000 0000000000 00000000000 00000000000 *;";
	    break;
	}
    }
    switch (portNum)
    {
    case 4:
	ptVect = "* 0000000000 0000000000 0000000000 0000000000 0000000000 LLLLLLLLLLL LLLLLLLLLLL *;";
	break;
    case 5:
	ptVect = "* 0000000000 0000000000 0000000000 0000000000 LLLLLLLLLL 00000000000 LLLLLLLLLLL *;";
	break;
    case 6:
	ptVect = "* 0000000000 0000000000 0000000000 0000000000 LLLLLLLLLL LLLLLLLLLLL 00000000000 *;";
	break;
    }

    int tmpCnt = 0;
    for (; tmpCnt < 7; tmpCnt++)
	*strSel << "       " << ptVect << std::endl;
    *strSel << "       " << ptVect << " //" << ++_totSeqVect << std::endl;
    for (tmpCnt = 0; tmpCnt < 7; tmpCnt++)
	*strSel << "       " << ptVect << std::endl;
    *strSel << "stop1  " << ptVect << " //" << ++_totSeqVect << std::endl;
    *strSel << std::endl;
    *strSel << "" << std::endl;
    *strSel << "}" << std::endl;
    *strSel << "" << std::endl;
    *strSel << "//****************************************************************************" << std::endl;
    *strSel << "// IOSet" << std::endl;
    *strSel << "//****************************************************************************" << std::endl;
    *strSel << "// Using auto-generated IOSet: do not specify IOSet block" << std::endl;
}

void genTogglePats(std::ostream *strSel, int togRate)
{
    std::string fName;
    char tmpBuf[128];
    int maxVect = (_totSeqVect - 4) * 8;

    for (int portNum = 0; portNum < 7; portNum++)
    {
	if (togRate == 0)
	    snprintf(tmpBuf, sizeof(tmpBuf), "toggle_port%d.pat", portNum);
	else
	    snprintf(tmpBuf, sizeof(tmpBuf), "toggle_1_%d_port%d.pat", togRate, portNum);
	fName = tmpBuf;

	if (_writeToFile)
	{
	    std::cout << "Creating file " << fName << std::endl;
	    myFile.open(fName.c_str());
	}

	_totSeqVect = 0;  //reset global counter
	int dir = ((portNum % 2) == 1) ? 1 : 0;

	printHeader(strSel, 1.875, portNum, dir);

	bool hVect;
	for (int vectCnt = 0; vectCnt < maxVect; vectCnt++)
	{
	    for (int portCnt = 0; portCnt < 7; portCnt++)
	    {
		if (portCnt == 0)
		    *strSel << "       * ";

		for (int colNum = 0; colNum < 11; colNum++)
		{
		    if ((portCnt < 5) && (colNum > 9))
			continue;

		    if (((togRate == 0) && ((vectCnt % 2) == 0)) ||
			((togRate != 0) && ((vectCnt % (togRate * 2)) < togRate)))
			hVect = true;
		    else
			hVect = false;
		    
		    if (portNum < 4)
		    {
			//print out RX
			if (
			    ((dir == 0) && (portCnt == (portNum + 1))) ||
			    ((dir == 1) && (portCnt == (portNum - 1)))
			    )
			{
			    if (hVect)
				*strSel << 'H';
			    else
				*strSel << 'L';
			}
			else  //print out TX
			{
			    if (portCnt == portNum)
			    {
				if (hVect)
				    *strSel << '1';
				else
				    *strSel << '0';
			    }
			    else //if (portCnt != portNum)
				*strSel << '0';
			}
		    }
		    else if (portCnt < 4)
		    {
			*strSel << '0';  //no-op all ports 4 - 6
		    }
		}  //colunm loop

		if ((portNum == 4) && (portCnt == 4))
		{
		    if (hVect)
			*strSel << "1111111111 LLHLHHLLLLH HHHHHHLLLLL";
		    else
			*strSel << "0000000000 LLLLLLLLLLL LLLLLLLLLLL";
		}
		else if ((portNum == 5) && (portCnt == 5))
		{
		    if (hVect)
			*strSel << "LLLLLLHHHL 00101111111 LLLLLHHHHHH";
		    else
			*strSel << "LLLLLLLLLL 00000000000 LLLLLLLLLLL";
		}
		else if ((portNum == 6) && (portCnt == 6))
		{
		    if (hVect)
			*strSel << "HHHHHHLLLL LLLLLLHHLLH 11111111001";
		    else
			*strSel << "LLLLLLLLLL LLLLLLLLLLL 00000000000";
		}

		//make sure things are spaced properly
		if ((portCnt < 4) || (portCnt == 6) ||
		    ((portCnt > 3) && (portNum < 4) && (portNum != portCnt)))
		*strSel << " ";

	    }  //portCnt loop

	    *strSel << "*;";
	    if ((vectCnt % 8) == 7)
	    {
		*strSel << "  //" << ++_totSeqVect; //(vectNum / 8) + 1;
	    }

	    *strSel << std::endl;
	}  //vectCnt loop

	*strSel << std::endl;

	printTrailer(strSel, portNum, dir);

	if (_writeToFile)
	    myFile.close();
    }  //portNum loop
}


void getTaps(int prbsType, int &tap1, int&tap2)
{
    //en.ikipedia.org/wiki/Liniear_feedback_shift_register
    switch (prbsType)
    {
    case 4:
	tap1 = 3;
	tap2 = 2;
	break;
    case 5:
	tap1 = 4;
	tap2 = 2;
	break;
    case 6:
	tap1 = 5;
	tap2 = 4;
	break;
    case 7:
	tap1 = 6;
	tap2 = 5;
	break;
    case 9:
	tap1 = 8;
	tap2 = 4;
	break;
    case 10:
	tap1 = 9;
	tap2 = 6;
	break;
    case 11:
	tap1 = 10;
	tap2 = 8;
	break;
    case 15:
	tap1 = 14;
	tap2 = 13;
	break;
    case 17:
	tap1 = 16;
	tap2 = 13;
	break;
    case 18:
	tap1 = 17;
	tap2 = 10;
	break;
    case 23:
	tap1 = 22;
	tap2 = 17;
	break;
    case 31:
	tap1 = 30;
	tap2 = 27;
	break;
    default:
	printf("Invalid PRBS # %d\n");
	printf("Valid #s are 4..7, 9..11, 15, 17, 18, 23, 31\n");
	tap1 = tap2 = -1;
    }
}


void genFiles(portData &pDat, int vSel, std::ostream *strSel, int prbsType, double perVal, int freqNum, std::string &freqName)
{
    std::string fName;
    char tmpBuf[128];
    int dir;
    unsigned mask = pow(2, prbsType) - 1;  //0x7F;
//    printf("mask = 0x%X\n", mask);
    int maxBit = prbsType;

    for (portInfoItr pInfofItr (pDat[freqNum].begin());
	 pInfofItr != pDat[freqNum].end(); pInfofItr++)
    {
	_totSeqVect = 0;
	int portNum = (*pInfofItr).first;
	int prbsSeed = pDat[freqNum][portNum].seed;
//	snprintf(tmpBuf, sizeof(tmpBuf), "prbs%d_%sv_port%d_", prbsType, vNames[vSel].c_str(), portNum);
	snprintf(tmpBuf, sizeof(tmpBuf), "prbs%d_port%d_", prbsType, portNum);
	fName = tmpBuf;

	fName = fName + freqName;

	snprintf(tmpBuf, sizeof(tmpBuf), "_seed%d", (*pInfofItr).second.seed);
	fName = fName + tmpBuf;

	if ((portNum % 2) == 1)
	{
	    dir = 1;
//	    fName  = fName + "dir1";
	}
	else
	{
	    dir = 0;
//	    fName  = fName + "dir0";
	}

	fName  = fName + ".pat";

	std::cout << "Creating file " << fName << std::endl;

	//    uint8_t start = 0x02;
	//    uint8_t a = start;
	unsigned start = prbsSeed;  //0x02;
	unsigned long long a = start;

	int tap1 = 6;  //default PRBS7
	int tap2 = 5;

	getTaps(prbsType, tap1, tap2);
//	if (tap1 == -1)
//	    return(-1);

	if (_writeToFile)
	    //	    myFile.open("testFstream");
	    myFile.open(fName.c_str());

	printHeader(strSel, perVal, portNum, dir, true);

	genPrbs(strSel, prbsType, prbsSeed, tap1, tap2, mask, portNum, dir);

	printTrailer(strSel, portNum, dir);

	if (_writeToFile)
	    myFile.close();
    }
}

enum freqSet {
    freq533 = 0,
    freq582,
    freq640,
    freq711,
    freq800,
    freq914,
    freq1066,
    FREQ_MAX
};

//
//Pattern list from design document
//
//FREQUENCY	533	582	640	711	800	914	1066	   
//SWING	PORT	SEED	DELAY	SEED	DELAY	SEED	DELAY	SEED	DELAY	SEED	DELAY	SEED	DELAY	SEED	DELAY	   
//1.0 V	0	221	2.531	109	5.187	104	4.608	209	8.806	229	8.69	254	5.872	97	0.652	   
//	1	28	4.354	213	8.818	76 	2.512	179	1.417	160	0.757	225	0.242	84	9.532	   
// 	2	37	2.091	2  	8.575	248	5.522	121	3.36	30	1.683	170	4.196	204	9.023	   
// 	3	58	0.559	243	9.092	120	3.776	136	5.47	117	0.508	9	2.283	91	2.414	   
// 	4	199	4.982	8  	1.654	111	5.87	248	2.385	42	2.431	138	1	246	2.522	   
// 	5	134	6	180	7.842	65 	1.852	40	4.608	157	2.247	222	5.531	42	0.109	   
// 	6	33	2.913	213	9.211	17 	1.422	187	8.06	110	2.552	92	8.283	86	1.531	   
//
//1.8 V	0	174	4.664	135	0.175	138	5.392	210	7.435	51	0.616	84	6.815	210	4.102	   
//	1	222	4.724	223	7.028	66 	8.492	94	6.795	214	0.222	139	6.799	69	7.997	   
// 	2	23	9.353	12 	9.648	18 	3.668	220	0.534	110	6.256	143	1.355	2	6.138	   
// 	3	228	2.107	234	1.385	109	8.979	215	3.593	237	9.653	149	4.679	122	8.899	   
// 	4	137	9.147	166	8.958	189	6.109	29	0.224	120	7.996	173	4.895	14	6.844	   
// 	5	28	2.451	42 	3.312	158	3	6	2.227	249	2.867	39	1.972	102	3.226	   
// 	6	117	3.819	228	7.74	198	1.074	197	6.609	17	5.729	176	1.157	195	7	   
//
//3.0 V	0	127	2.219	116	2.506	72	4.017	104	9.641	181	8.451	23	3.964	215	6.33	   
//	1	139	5.235	156	8.118	29	7.602	173	2.44	192	7.848	166	4.303	45	5.868	   
// 	2	206	9.646	152	3.826	109	0.563	206	7.284	37	7.106	106	4.086	115	5.791	   
// 	3	139	9.615	211	9.438	240	7.096	68	0.606	244	4.573	8	2.921	125	7.281	   
// 	4	83 	9.654	118	5.265	143	5.518	8	2.85	67	0.737	192	2.995	10	6.781	   
// 	5	43 	0.613	32 	5.088	240	9.045	201	8.442	153	3.31	13	6.128	195	6.627	   
//	6	10 	9.628	226	3.978	205	5.359	126	5.685	97	3.191	211	9.555	200	8.837	 

main(int argc, char* argv[])
{
    int prbsType = 9;
    if (argc == 2)
    {
	prbsType = atoi(argv[1]);
	if (prbsType < 9)
	{
	    std::cout << "PRBS of < 9 not currently supported" << std::endl;
	    return(-1);
	}
    }
    else
    {
	std::cout << "Usage: prbs_vrf_gen <PRBS TYPE>" << std::endl;
	return(-1);
    }

    std::ostream *strSel = (_writeToFile) ? &myFile : &std::cout;

    vNames[0] = "1p0";
    vNames[1] = "1p8";
    vNames[2] = "3p0";

    freqNames[freq533] = "533MHz";
    freqInfo[freq533].perVal = 1.875;

    freqNames[freq582] = "582MHz";
    freqInfo[freq582].perVal = 1.71875;

    freqNames[freq640] = "640MHz";
    freqInfo[freq640].perVal = 1.5625;

    freqNames[freq711] = "711MHz";
    freqInfo[freq711].perVal = 1.40625;

    freqNames[freq800] = "800MHz";
    freqInfo[freq800].perVal = 1.25;

    freqNames[freq914] = "914MHz";
    freqInfo[freq914].perVal = 1.09375;

    freqNames[freq1066] = "1066MHz";
    freqInfo[freq1066].perVal = 0.9375;

    portData seeds_1p0;  //[freq][port]
    portData seeds_1p8;
    portData seeds_3p0;

//FREQUENCY	533			582			640			711			800			914			1066	   
//SWING	PORT	SEED	DELAY		SEED	DELAY		SEED	DELAY		SEED	DELAY		SEED	DELAY		SEED	DELAY		SEED	DELAY	   
//1.0 V	0	221	2.531e-9  	109	5.187e-9	104	4.608e-9	209	8.806e-9	229	8.69e-9		254	5.872e-9	97 	0.652e-9
//	1	28 	4.354e-9	213	8.818e-9	76 	2.512e-9	179	1.417e-9	160	0.757e-9	225	0.242e-9	84 	9.532e-9
// 	2	37 	2.091e-9	2  	8.575e-9	248	5.522e-9	121	3.36e-9		30 	1.683e-9	170	4.196e-9	204	9.023e-9
// 	3	58 	0.559e-9	243	9.092e-9	120	3.776e-9	136	5.47e-9		117	0.508e-9	9  	2.283e-9	91 	2.414e-9
// 	4	199	4.982e-9	8  	1.654e-9	111	5.87e-9		248	2.385e-9	42 	2.431e-9	138	1.0e-9		246	2.522e-9
// 	5	134	6e.0-9		180	7.842e-9	65 	1.852e-9	40 	4.608e-9	157	2.247e-9	222	5.531e-9	42 	0.109e-9
// 	6	33 	2.913e-9	213	9.211e-9	17 	1.422e-9	187	8.06e-9		110	2.552e-9	92 	8.283e-9	86 	1.531e-9
//
//1.8 V	0	174	4.664e-9	135	0.175e-9	138	5.392e-9	210	7.435e-9	51 	0.616e-9	84 	6.815e-9	210	4.102e-9
//	1	222	4.724e-9	223	7.028e-9	66 	8.492e-9	94 	6.795e-9	214	0.222e-9	139	6.799e-9	69 	7.997e-9
// 	2	23 	9.353e-9	12 	9.648e-9	18 	3.668e-9	220	0.534e-9	110	6.256e-9	143	1.355e-9	2  	6.138e-9
// 	3	228	2.107e-9	234	1.385e-9	109	8.979e-9	215	3.593e-9	237	9.653e-9	149	4.679e-9	122	8.899e-9
// 	4	137	9.147e-9	166	8.958e-9	189	6.109e-9	29 	0.224e-9	120	7.996e-9	173	4.895e-9	14 	6.844e-9
// 	5	28 	2.451e-9	42 	3.312e-9	158	3.0e-9		6  	2.227e-9	249	2.867e-9	39 	1.972e-9	102	3.226e-9
// 	6	117	3.819e-9	228	7.74e-9		198	1.074e-9	197	6.609e-9	17 	5.729e-9	176	1.157e-9	195	7.0e-9  
//
//3.0 V	0	127	2.219e-9	116	2.506e-9	72 	4.017e-9	104	9.641e-9	181	8.451e-9	23 	3.964e-9	215	6.33e-9 
//	1	139	5.235e-9	156	8.118e-9	29 	7.602e-9	173	2.44e-9 	192	7.848e-9	166	4.303e-9	45 	5.868e-9
// 	2	206	9.646e-9	152	3.826e-9	109	0.563e-9	206	7.284e-9	37 	7.106e-9	106	4.086e-9	115	5.791e-9
// 	3	139	9.615e-9	211	9.438e-9	240	7.096e-9	68 	0.606e-9	244	4.573e-9	8  	2.921e-9	125	7.281e-9
// 	4	83 	9.654e-9	118	5.265e-9	143	5.518e-9	8  	2.85e-9		67  	0.737e-9	192	2.995e-9	10 	6.781e-9
// 	5	43 	0.613e-9	32 	5.088e-9	240	9.045e-9	201	8.442e-9	153	3.31e-9		13 	6.128e-9	195	6.627e-9
//	6	10 	9.628e-9	226	3.978e-9	205	5.359e-9	126	5.685e-9	97 	3.191e-9	211	9.555e-9	200	8.837e-9

    seeds_1p0[freq533][0].seed = 221;  //port 0 drives 1
    seeds_1p0[freq533][1].seed = 28;   //port 1 drives 0
    seeds_1p0[freq533][2].seed = 37;   //port 2 drives 3
    seeds_1p0[freq533][3].seed = 58;   //port 3 drives 2
    seeds_1p0[freq533][4].seed = 199;
    seeds_1p0[freq533][5].seed = 134;
    seeds_1p0[freq533][6].seed = 33;
    seeds_1p0[freq533][0].delay = 2.531e-9;
    seeds_1p0[freq533][1].delay = 4.354e-9;
    seeds_1p0[freq533][2].delay = 2.091e-9;
    seeds_1p0[freq533][3].delay = 0.559e-9;
    seeds_1p0[freq533][4].delay = 4.983e-9;
    seeds_1p0[freq533][5].delay = 6.0e-9;  
    seeds_1p0[freq533][6].delay = 2.913e-9;

    seeds_1p8[freq533][0].seed  = 174;
    seeds_1p8[freq533][1].seed  = 222;
    seeds_1p8[freq533][2].seed  = 23 ;
    seeds_1p8[freq533][3].seed  = 228;
    seeds_1p8[freq533][4].seed  = 137;
    seeds_1p8[freq533][5].seed  = 28 ;
    seeds_1p8[freq533][6].seed  = 117;
    seeds_1p8[freq533][0].delay = 4.664e-9;
    seeds_1p8[freq533][1].delay = 4.724e-9;
    seeds_1p8[freq533][2].delay = 9.353e-9;
    seeds_1p8[freq533][3].delay = 2.107e-9;
    seeds_1p8[freq533][4].delay = 9.147e-9;
    seeds_1p8[freq533][5].delay = 2.451e-9;
    seeds_1p8[freq533][6].delay = 3.819e-9;

    seeds_3p0[freq533][0].seed  = 127;
    seeds_3p0[freq533][1].seed  = 139;
    seeds_3p0[freq533][2].seed  = 206;
    seeds_3p0[freq533][3].seed  = 139;
    seeds_3p0[freq533][4].seed  = 83;
    seeds_3p0[freq533][5].seed  = 43;
    seeds_3p0[freq533][6].seed  = 10;
    seeds_3p0[freq533][0].delay = 2.219e-9;
    seeds_3p0[freq533][1].delay = 5.235e-9;
    seeds_3p0[freq533][2].delay = 9.646e-9;
    seeds_3p0[freq533][3].delay = 9.615e-9;
    seeds_3p0[freq533][4].delay = 9.654e-9;
    seeds_3p0[freq533][5].delay = 0.613e-9;
    seeds_3p0[freq533][6].delay = 9.628e-9;

    seeds_1p0[freq582][0].seed  = 109;
    seeds_1p0[freq582][1].seed  = 213;
    seeds_1p0[freq582][2].seed  = 2;
    seeds_1p0[freq582][3].seed  = 243;
    seeds_1p0[freq582][4].seed  = 8;
    seeds_1p0[freq582][5].seed  = 180;
    seeds_1p0[freq582][6].seed  = 213;
    seeds_1p0[freq582][0].delay = 5.187e-9;
    seeds_1p0[freq582][1].delay = 8.818e-9;
    seeds_1p0[freq582][2].delay = 8.575e-9;
    seeds_1p0[freq582][3].delay = 9.092e-9;
    seeds_1p0[freq582][4].delay = 1.654e-9;
    seeds_1p0[freq582][5].delay = 7.842e-9;
    seeds_1p0[freq582][6].delay = 9.211e-9;

    seeds_1p8[freq582][0].seed  = 135;
    seeds_1p8[freq582][1].seed  = 223;
    seeds_1p8[freq582][2].seed  = 12;
    seeds_1p8[freq582][3].seed  = 234;
    seeds_1p8[freq582][4].seed  = 166;
    seeds_1p8[freq582][5].seed  = 42;
    seeds_1p8[freq582][6].seed  = 228;
    seeds_1p8[freq582][0].delay = 0.175e-9;
    seeds_1p8[freq582][1].delay = 7.028e-9;
    seeds_1p8[freq582][2].delay = 9.648e-9;
    seeds_1p8[freq582][3].delay = 1.385e-9;
    seeds_1p8[freq582][4].delay = 8.958e-9;
    seeds_1p8[freq582][5].delay = 3.312e-9;
    seeds_1p8[freq582][6].delay = 7.74e-9; 

    seeds_3p0[freq582][0].seed  = 116;
    seeds_3p0[freq582][1].seed  = 156;
    seeds_3p0[freq582][2].seed  = 152;
    seeds_3p0[freq582][3].seed  = 211;
    seeds_3p0[freq582][4].seed  = 118;
    seeds_3p0[freq582][5].seed  = 32;
    seeds_3p0[freq582][6].seed  = 226;
    seeds_3p0[freq582][0].delay = 2.506e-9;
    seeds_3p0[freq582][1].delay = 8.118e-9;
    seeds_3p0[freq582][2].delay = 3.826e-9;
    seeds_3p0[freq582][3].delay = 9.438e-9;
    seeds_3p0[freq582][4].delay = 5.265e-9;
    seeds_3p0[freq582][5].delay = 5.088e-9;
    seeds_3p0[freq582][6].delay = 3.978e-9;

    seeds_1p0[freq640][0].seed = 104;
    seeds_1p0[freq640][1].seed = 76;
    seeds_1p0[freq640][2].seed = 248;
    seeds_1p0[freq640][3].seed = 120;
    seeds_1p0[freq640][4].seed = 111;
    seeds_1p0[freq640][5].seed = 65;
    seeds_1p0[freq640][6].seed = 17;
    seeds_1p0[freq640][0].delay = 4.608e-9;
    seeds_1p0[freq640][1].delay = 2.512e-9;
    seeds_1p0[freq640][2].delay = 5.522e-9;
    seeds_1p0[freq640][3].delay = 3.776e-9;
    seeds_1p0[freq640][4].delay = 5.87e-9; 
    seeds_1p0[freq640][5].delay = 1.852e-9;
    seeds_1p0[freq640][6].delay = 1.422e-9;

    seeds_1p8[freq640][0].seed  = 138;
    seeds_1p8[freq640][1].seed  = 66;
    seeds_1p8[freq640][2].seed  = 18;
    seeds_1p8[freq640][3].seed  = 109;
    seeds_1p8[freq640][4].seed  = 189;
    seeds_1p8[freq640][5].seed  = 158;
    seeds_1p8[freq640][6].seed  = 198;
    seeds_1p8[freq640][0].delay = 5.392e-9;
    seeds_1p8[freq640][1].delay = 8.492e-9;
    seeds_1p8[freq640][2].delay = 3.668e-9;
    seeds_1p8[freq640][3].delay = 8.979e-9;
    seeds_1p8[freq640][4].delay = 6.109e-9;
    seeds_1p8[freq640][5].delay = 3.0e-9;  
    seeds_1p8[freq640][6].delay = 1.074e-9;

    seeds_3p0[freq640][0].seed  = 72;
    seeds_3p0[freq640][1].seed  = 29;
    seeds_3p0[freq640][2].seed  = 109;
    seeds_3p0[freq640][3].seed  = 240;
    seeds_3p0[freq640][4].seed  = 143;
    seeds_3p0[freq640][5].seed  = 240;
    seeds_3p0[freq640][6].seed  = 205;
    seeds_3p0[freq640][0].delay = 4.017e-9;
    seeds_3p0[freq640][1].delay = 7.602e-9;
    seeds_3p0[freq640][2].delay = 0.563e-9;
    seeds_3p0[freq640][3].delay = 7.096e-9;
    seeds_3p0[freq640][4].delay = 5.518e-9;
    seeds_3p0[freq640][5].delay = 9.045e-9;
    seeds_3p0[freq640][6].delay = 5.359e-9;

    seeds_1p0[freq711][0].seed = 209;
    seeds_1p0[freq711][1].seed = 179;
    seeds_1p0[freq711][2].seed = 121;
    seeds_1p0[freq711][3].seed = 136;
    seeds_1p0[freq711][4].seed = 248;
    seeds_1p0[freq711][5].seed = 40;
    seeds_1p0[freq711][6].seed = 187;
    seeds_1p0[freq711][0].delay = 8.806e-9;
    seeds_1p0[freq711][1].delay = 1.417e-9;
    seeds_1p0[freq711][2].delay = 3.36e-9; 
    seeds_1p0[freq711][3].delay = 5.47e-9; 
    seeds_1p0[freq711][4].delay = 2.385e-9;
    seeds_1p0[freq711][5].delay = 4.608e-9;
    seeds_1p0[freq711][6].delay = 8.06e-9; 

    seeds_1p8[freq711][0].seed  = 210;
    seeds_1p8[freq711][1].seed  = 94;
    seeds_1p8[freq711][2].seed  = 220;
    seeds_1p8[freq711][3].seed  = 215;
    seeds_1p8[freq711][4].seed  = 29;
    seeds_1p8[freq711][5].seed  = 6;
    seeds_1p8[freq711][6].seed  = 197;
    seeds_1p8[freq711][0].delay = 7.435e-9;
    seeds_1p8[freq711][1].delay = 6.795e-9;
    seeds_1p8[freq711][2].delay = 0.534e-9;
    seeds_1p8[freq711][3].delay = 3.593e-9;
    seeds_1p8[freq711][4].delay = 0.224e-9;
    seeds_1p8[freq711][5].delay = 2.227e-9;
    seeds_1p8[freq711][6].delay = 6.609e-9;

    seeds_3p0[freq711][0].seed  = 104;
    seeds_3p0[freq711][1].seed  = 173;
    seeds_3p0[freq711][2].seed  = 206;
    seeds_3p0[freq711][3].seed  = 68;
    seeds_3p0[freq711][4].seed  = 8;
    seeds_3p0[freq711][5].seed  = 201;
    seeds_3p0[freq711][6].seed  = 126;
    seeds_3p0[freq711][0].delay = 9.641e-9;
    seeds_3p0[freq711][1].delay = 2.44e-9; 
    seeds_3p0[freq711][2].delay = 7.284e-9;
    seeds_3p0[freq711][3].delay = 0.606e-9;
    seeds_3p0[freq711][4].delay = 2.85e-9; 
    seeds_3p0[freq711][5].delay = 8.442e-9;
    seeds_3p0[freq711][6].delay = 5.685e-9;

    seeds_1p0[freq800][0].seed = 229;
    seeds_1p0[freq800][1].seed = 160;
    seeds_1p0[freq800][2].seed = 30;
    seeds_1p0[freq800][3].seed = 117;
    seeds_1p0[freq800][4].seed = 42;
    seeds_1p0[freq800][5].seed = 157;
    seeds_1p0[freq800][6].seed = 110;
    seeds_1p0[freq800][0].delay = 8.69e-9; 
    seeds_1p0[freq800][1].delay = 0.757e-9;
    seeds_1p0[freq800][2].delay = 1.683e-9;
    seeds_1p0[freq800][3].delay = 0.508e-9;
    seeds_1p0[freq800][4].delay = 2.431e-9;
    seeds_1p0[freq800][5].delay = 2.247e-9;
    seeds_1p0[freq800][6].delay = 2.552e-9;

    seeds_1p8[freq800][0].seed  = 51;
    seeds_1p8[freq800][1].seed  = 214;
    seeds_1p8[freq800][2].seed  = 110;
    seeds_1p8[freq800][3].seed  = 237;
    seeds_1p8[freq800][4].seed  = 120;
    seeds_1p8[freq800][5].seed  = 249;
    seeds_1p8[freq800][6].seed  = 17;
    seeds_1p8[freq800][0].delay = 0.616e-9;
    seeds_1p8[freq800][1].delay = 0.222e-9;
    seeds_1p8[freq800][2].delay = 6.256e-9;
    seeds_1p8[freq800][3].delay = 9.653e-9;
    seeds_1p8[freq800][4].delay = 7.996e-9;
    seeds_1p8[freq800][5].delay = 2.867e-9;
    seeds_1p8[freq800][6].delay = 5.729e-9;

    seeds_3p0[freq800][0].seed  = 181;
    seeds_3p0[freq800][1].seed  = 192;
    seeds_3p0[freq800][2].seed  = 37;
    seeds_3p0[freq800][3].seed  = 244;
    seeds_3p0[freq800][4].seed  = 67;
    seeds_3p0[freq800][5].seed  = 153;
    seeds_3p0[freq800][6].seed  = 97;
    seeds_3p0[freq800][0].delay = 8.451e-9;
    seeds_3p0[freq800][1].delay = 7.848e-9;
    seeds_3p0[freq800][2].delay = 7.106e-9;
    seeds_3p0[freq800][3].delay = 4.573e-9;
    seeds_3p0[freq800][4].delay = 0.737e-9;
    seeds_3p0[freq800][5].delay = 3.31e-9; 
    seeds_3p0[freq800][6].delay = 3.191e-9;

    seeds_1p0[freq914][0].seed = 254;
    seeds_1p0[freq914][1].seed = 225;
    seeds_1p0[freq914][2].seed = 170;
    seeds_1p0[freq914][3].seed = 9;
    seeds_1p0[freq914][4].seed = 138;
    seeds_1p0[freq914][5].seed = 222;
    seeds_1p0[freq914][6].seed = 92;
    seeds_1p0[freq914][0].delay = 5.872e-9;
    seeds_1p0[freq914][1].delay = 0.242e-9;
    seeds_1p0[freq914][2].delay = 4.196e-9;
    seeds_1p0[freq914][3].delay = 2.283e-9;
    seeds_1p0[freq914][4].delay = 1.0e-9;  
    seeds_1p0[freq914][5].delay = 5.531e-9;
    seeds_1p0[freq914][6].delay = 8.283e-9;

    seeds_1p8[freq914][0].seed  = 84;
    seeds_1p8[freq914][1].seed  = 139;
    seeds_1p8[freq914][2].seed  = 143;
    seeds_1p8[freq914][3].seed  = 149;
    seeds_1p8[freq914][4].seed  = 173;
    seeds_1p8[freq914][5].seed  = 39;
    seeds_1p8[freq914][6].seed  = 176;
    seeds_1p8[freq914][0].delay = 6.815e-9;
    seeds_1p8[freq914][1].delay = 6.799e-9;
    seeds_1p8[freq914][2].delay = 1.355e-9;
    seeds_1p8[freq914][3].delay = 4.679e-9;
    seeds_1p8[freq914][4].delay = 4.895e-9;
    seeds_1p8[freq914][5].delay = 1.972e-9;
    seeds_1p8[freq914][6].delay = 1.157e-9;

    seeds_3p0[freq914][0].seed  = 23;
    seeds_3p0[freq914][1].seed  = 166;
    seeds_3p0[freq914][2].seed  = 106;
    seeds_3p0[freq914][3].seed  = 8;
    seeds_3p0[freq914][4].seed  = 192;
    seeds_3p0[freq914][5].seed  = 13;
    seeds_3p0[freq914][6].seed  = 211;
    seeds_3p0[freq914][0].delay = 3.964e-9;
    seeds_3p0[freq914][1].delay = 4.303e-9;
    seeds_3p0[freq914][2].delay = 4.086e-9;
    seeds_3p0[freq914][3].delay = 2.921e-9;
    seeds_3p0[freq914][4].delay = 2.995e-9;
    seeds_3p0[freq914][5].delay = 6.128e-9;
    seeds_3p0[freq914][6].delay = 9.555e-9;

    seeds_1p0[freq1066][0].seed = 97;
    seeds_1p0[freq1066][1].seed = 84;
    seeds_1p0[freq1066][2].seed = 204;
    seeds_1p0[freq1066][3].seed = 91;
    seeds_1p0[freq1066][4].seed = 246;
    seeds_1p0[freq1066][5].seed = 42;
    seeds_1p0[freq1066][6].seed = 86;
    seeds_1p0[freq1066][0].delay = 0.652e-9;
    seeds_1p0[freq1066][1].delay = 9.532e-9;
    seeds_1p0[freq1066][2].delay = 9.023e-9;
    seeds_1p0[freq1066][3].delay = 2.414e-9;
    seeds_1p0[freq1066][4].delay = 2.522e-9;
    seeds_1p0[freq1066][5].delay = 0.109e-9;
    seeds_1p0[freq1066][6].delay = 1.531e-9;

    seeds_1p8[freq1066][0].seed  = 210;
    seeds_1p8[freq1066][1].seed  = 69;
    seeds_1p8[freq1066][2].seed  = 2;
    seeds_1p8[freq1066][3].seed  = 122;
    seeds_1p8[freq1066][4].seed  = 14;
    seeds_1p8[freq1066][5].seed  = 102;
    seeds_1p8[freq1066][6].seed  = 195;
    seeds_1p8[freq1066][0].delay = 4.102e-9;
    seeds_1p8[freq1066][1].delay = 7.997e-9;
    seeds_1p8[freq1066][2].delay = 6.138e-9;
    seeds_1p8[freq1066][3].delay = 8.899e-9;
    seeds_1p8[freq1066][4].delay = 6.844e-9;
    seeds_1p8[freq1066][5].delay = 3.226e-9;
    seeds_1p8[freq1066][6].delay = 7.0e-9;  

    seeds_3p0[freq1066][0].seed  = 215;
    seeds_3p0[freq1066][1].seed  = 45;
    seeds_3p0[freq1066][2].seed  = 115;
    seeds_3p0[freq1066][3].seed  = 125;
    seeds_3p0[freq1066][4].seed  = 10;
    seeds_3p0[freq1066][5].seed  = 195;
    seeds_3p0[freq1066][6].seed  = 200;
    seeds_3p0[freq1066][0].delay = 6.33e-9; 
    seeds_3p0[freq1066][1].delay = 5.868e-9;
    seeds_3p0[freq1066][2].delay = 5.791e-9;
    seeds_3p0[freq1066][3].delay = 7.281e-9;
    seeds_3p0[freq1066][4].delay = 6.781e-9;
    seeds_3p0[freq1066][5].delay = 6.627e-9;
    seeds_3p0[freq1066][6].delay = 8.837e-9;

    int freqNum;

    for (freqItr fItr(freqNames.begin()); fItr != freqNames.end(); fItr++)
    {
	freqNum = (*fItr).first;

//	if (freqNum > freq533)
//	    continue;

	genFiles(seeds_1p0, 0, strSel, prbsType, freqInfo[freqNum].perVal, freqNum, (*fItr).second);
	genFiles(seeds_1p8, 1, strSel, prbsType, freqInfo[freqNum].perVal, freqNum, (*fItr).second);
	genFiles(seeds_3p0, 2, strSel, prbsType, freqInfo[freqNum].perVal, freqNum, (*fItr).second);
    }

    genTogglePats(strSel, 0);
    genTogglePats(strSel, 2);
    genTogglePats(strSel, 4);
}
