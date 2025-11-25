//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017-2017 by Xcerra, Milpitas, California.                          //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: MPT_FPGA_Training.cpp
// Description:
//             Class defintion for MPT instrument FPGA training.
//
// History:
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"

#include "Unison.h"

#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Register
#include "support_lib/port_support/PortRsrcIter.h"

//class MPT_PhaserCheck
class MPT_PhaserCheck : public LTXC::DCVAPI::DcvTaskBase
{
 public:
    MPT_PhaserCheck();
    virtual ~MPT_PhaserCheck() {};
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);

    typedef enum
    {
	Vern_E1_Dat = 0,
	Vern_L1_Dat,
	Vern_E2_Dat,
	Vern_L2_Dat,
	Vern_Meas_Dat,
	Vern_TXRX_E1_Dat,
	Vern_TXRX_L1_Dat,
   	Vern_TXRX_E2_Dat,
	Vern_TXRX_L2_Dat,
	Phsr_P1_Dat,
	Phsr_P2_Dat,
	FailMax_Dat,
	CalPins_Dat
    } cell_data;

    typedef enum
    {
	searchFwd = 0,
	searchRev
    } searchDir;

 private:
    int m_slot, m_chan, m_trefSrc;

    struct freqInfo
    {
	std::string freqName;
	double freqVal;
	double perVal;
    };

    typedef std::map<int, freqInfo> freqList;

    class MPT_TCalFreqs
    {
    public:
	freqList _calFreqs;

	MPT_TCalFreqs();
	virtual ~MPT_TCalFreqs() {};

	freqList &calFreqs() { return(_calFreqs); }
    };

    //Storage class for intermediate cal search values
    struct bitCellData
    {
	//The earlieast point at which all 1s are found using the clock vernier to find the
	//data L->H edge (0101 data pat) with the data phaser set to 0.
	int Vern_E1;

	//The latest point at which all 1s are found using the clock vernier to find the
	//data H->L edge (0101 data pat) with the data phaser set to 0.
	int Vern_L1;

	//The earlieast point at which all 0s are found using the clock vernier to find the
	//data H->L edge (1010 data pat) with the data phaser set to 0.
	int Vern_E2;

	//The latest point at which all 0s are found using the clock vernier to find the
	//data L->H edge (1010 data pat) with the data phaser set to 0.
	int Vern_L2;

	//Special intermediate values for RX
	int Vern_Meas;
	int Vern_TXRX_E1;
	int Vern_TXRX_L1;
	int Vern_TXRX_E2;
	int Vern_TXRX_L2;

	//The earliest point at which all 1s are found using the data phaser to find the
	//clock L->H edge (1010 data pat) with the clock vernier programmed to Vern_E1.
	//The value should be close to the phaser maximum.
	int Phaser_P1;

	//The earliest point at which all 0s are found using the data phaser to find the
	//clock L->H edge (0101 data pat) with the clock vernier programmed to Vern_E2.
	//The value should be close to the phaser maximum.
	int Phaser_P2;

	int FailMax;

	signed int CalPins;

    };

    struct perPinData
    {
	//Per-pin storage of bit-cell data
	std::map <int, bitCellData> chanBitCellMap;

	int getData(int chanNum, cell_data datType)
	{
	    switch(datType)
	    {
	    case Vern_E1_Dat:
		return (chanBitCellMap[chanNum].Vern_E1);
	    case Vern_L1_Dat:
		return (chanBitCellMap[chanNum].Vern_L1);
	    case Vern_E2_Dat:
		return (chanBitCellMap[chanNum].Vern_E2);
	    case Vern_L2_Dat:
		return (chanBitCellMap[chanNum].Vern_L2);
	    case Vern_Meas_Dat:
		return (chanBitCellMap[chanNum].Vern_Meas);
	    case Vern_TXRX_E1_Dat:
		return (chanBitCellMap[chanNum].Vern_TXRX_E1);
	    case Vern_TXRX_L1_Dat:
		return (chanBitCellMap[chanNum].Vern_TXRX_L1);
	    case Vern_TXRX_E2_Dat:
		return (chanBitCellMap[chanNum].Vern_TXRX_E2);
	    case Vern_TXRX_L2_Dat:
		return (chanBitCellMap[chanNum].Vern_TXRX_L2);
	    case Phsr_P1_Dat:
		return (chanBitCellMap[chanNum].Phaser_P1);
	    case Phsr_P2_Dat:
		return (chanBitCellMap[chanNum].Phaser_P2);
 	    case FailMax_Dat:
		return (chanBitCellMap[chanNum].FailMax);
 	    case CalPins_Dat:
		return (chanBitCellMap[chanNum].CalPins);
	    default:
		return(-1);
	    }
	}
	void setData(int chanNum, cell_data datType, int inVal)
	{
	    switch(datType)
	    {
	    case Vern_E1_Dat:
		chanBitCellMap[chanNum].Vern_E1 = inVal;
		break;
	    case Vern_L1_Dat:
		chanBitCellMap[chanNum].Vern_L1 = inVal;
		break;
	    case Vern_E2_Dat:
		chanBitCellMap[chanNum].Vern_E2 = inVal;
		break;
	    case Vern_L2_Dat:
		chanBitCellMap[chanNum].Vern_L2 = inVal;
		break;
	    case Vern_Meas_Dat:
		chanBitCellMap[chanNum].Vern_Meas = inVal;
		break;
	    case Vern_TXRX_E1_Dat:
		chanBitCellMap[chanNum].Vern_TXRX_E1 = inVal;
		break;
	    case Vern_TXRX_L1_Dat:
		chanBitCellMap[chanNum].Vern_TXRX_L1 = inVal;
		break;
	    case Vern_TXRX_E2_Dat:
		chanBitCellMap[chanNum].Vern_TXRX_E2 = inVal;
		break;
	    case Vern_TXRX_L2_Dat:
		chanBitCellMap[chanNum].Vern_TXRX_L2 = inVal;
		break;
	    case Phsr_P1_Dat:
		chanBitCellMap[chanNum].Phaser_P1 = inVal;
		break;
	    case Phsr_P2_Dat:
		chanBitCellMap[chanNum].Phaser_P2 = inVal;
		break;
	    case FailMax_Dat:
		chanBitCellMap[chanNum].FailMax = inVal;
		break;
 	    case CalPins_Dat:
		chanBitCellMap[chanNum].CalPins = inVal;
		break;
	    }
	}
    };

    struct perInstrBitCellData
    {
	//Per-pin storage of bit-cell data
	std::map <int, perPinData> instBitCellMap;

	int getData(int slotNum, int chanNum, cell_data datType)
	{ return (instBitCellMap[slotNum].getData(chanNum, datType)); }
	void setData(int slotNum, int chanNum, cell_data datType, int inDat)
	{ instBitCellMap[slotNum].setData(chanNum, datType, inDat); }
    };

    struct perPinBitCellCharData
    {
	int firstVal;  //fail count at first clock delay
	int lastVal;   //fail count at last clock delay
	int first0;    //clock delay when first all 0s is seen
	int last0;     //clock delay when last all 0s is seen
	int first1;    //clock delay when first all 1s is seen
	int last1;     //clock delay when last all 1s is seen

        bool bitCellTweak;  //bit shift need to be updated to get correct data?
	int e1SearchStart;
	int e2SearchStart;

	int maxFailDat;

	int bitCellCalShift;  //Value used during cal

	std::vector <int> failDat;

	perPinBitCellCharData()
	{
	    first0 = last0 = -1;
	    first1 = last1 = -1;
	    firstVal = lastVal = -1;
	    bitCellCalShift = 7;
	    bitCellTweak = false;
	}
    };

    typedef std::map<int, perPinBitCellCharData> charDataBoard;  //index per pin
    std::map<int, charDataBoard> charDataRZ;                     //index per freq
    std::map<int, charDataBoard> charDataRO;
//    std::map<int, charDataBoard> charDataRZInv;  //inverted bit shift
//    std::map<int, charDataBoard> charDataROInv;
    std::map<int, charDataBoard> charDataRZSpec1;                 //index per freq
    std::map<int, charDataBoard> charDataRZSpec2;
    std::map<int, charDataBoard> charDataROSpec1;
    std::map<int, charDataBoard> charDataROSpec2;

    //Per-frequency storage
    typedef std::map <std::string, perInstrBitCellData> bitCellDataPerFreq;
    bitCellDataPerFreq txBitCellData;
    bitCellDataPerFreq rxBitCellData;

    void charTxAlign(const utl_IPinML& Pins, freqList::iterator& calFreq);

    void measTxEdges(const utl_IPinML& Pins, freqList::iterator& calFreq);

    void measRxEdges(const utl_IPinML& Pins, freqList::iterator& calFreq);

//    long bitCellSearch(LTXC::Core::RsrcItemIter &srchPinIter,      //Pin(s) to searchLTXC::Core::Register &reg,   //HW access
    signed int bitCellSearch(LTXC::PortRsrcIter &srchPinIter,      //Pin(s) to searchLTXC::Core::Register &reg,   //HW access
		       int searchRsrc,              //What are we searching with
		       searchDir srchDir,           //Direction of search
		       signed int clkVernStart,           //Starting value for clock delay vernier
		       signed int phaserStart,            //Starting value for data phaser
		       signed int searchStep,             //What is the step in bits
		       signed int failSig,                //What is the expected fail count
		       signed int failMax,                //What is the max expected fail count
		       bool prcntFail,             //Are we looking for a percentage of fails
		       LTXC::Core::Resource &specRsrc);

//    long bitCellSearch(LTXC::Core::RsrcItemIter &srchPinIter,      //Pin(s) to searchLTXC::Core::Register &reg,   //HW access
    signed int bitCellSearch(LTXC::PortRsrcIter &srchPinIter,      //Pin(s) to searchLTXC::Core::Register &reg,   //HW access
		       int searchRsrc,              //What are we searching with
		       signed int clkVernSt,              //Starting point for search
		       signed int phaserSt,               //Starting point for search
		       signed int failSig,                //What is the expected fail count
		       signed int failMax,                //What is the max expected fail count
		       bool prcntFail,             //Are we looking for a percentage of fails
		       LTXC::Core::Resource &specRsrc);


    void printError(int errKey, const char* measName, signed int testID, const char* freqName);

    void initPinGroups(const utl_IPinML& iPins);

    LTXC::DCVAPI::DiagStatus bitCellAlignTX(const utl_IPinML& iPins);

    LTXC::DCVAPI::DiagStatus bitCellAlignRX(const utl_IPinML& iPins);

    void loadPat(const utl_IPinML& iPins);

    void startPat(LTXC::Core::HWContext &hwc, char const *seqName);

    bool stopPat(LTXC::Core::HWContext &hwc);

 protected:
    PinML tempRemoveMe;

};
