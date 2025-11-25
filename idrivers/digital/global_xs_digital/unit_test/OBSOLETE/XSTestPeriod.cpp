
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Vinh Doan
// Module:      XSTestPeriod.cpp
// Created:     April 29, 2008
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <TestProg.hxx>
#include <hwp.h>
#include <PatSetup.hxx>
                                                                                                   
#include <evIterator.hxx>
#include <FX1_stage_dependencies.h>
#include <register_names.h>
#include <reg_arrays.h>
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>

// ***************************************************************************** 

#define UDIG_DELETED //UDIG: PENDING - "Merged Digital Model Concept" require to delete some APIs, 
                     //                 particularly GetActivePeriodTimesets()  API which is used in this file.

bool NearEQ(double v1, double v2, double GB = 62.5 psec)
{
    return ((v1 >= (v2 - GB)) && (v1 <= (v2 + GB))) ? true : false;
}

int CountNumEqual(const PinML &pins, const FloatM1D &vals, const FloatM1D &valT, double GB = 62.5 psec)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++) {
    for (int ii = 0; ii < npins; ii++)
        if (NearEQ(vals[*si1][ii], valT[*si1][ii], GB))
        NEq++;
    }
    return NEq;
}

int CountNumEqual(const PinML &pins, const FloatM1D &vals, double val, double GB = 62.5 psec)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++) {
    for (int ii = 0; ii < npins; ii++)
        if (NearEQ(vals[*si1][ii], val, GB))
        NEq++;
    }
    return NEq;
}

template <class EN>
int CountNumEqual(const PinML &pins, const EnumM1D<EN> &vals, EN val)
{
    int NEq = 0;
    int npins = pins.GetNumPins();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++) {
    for (int ii = 0; ii < npins; ii++)
        if (vals[*si1][ii] == val)
        NEq++;
    }
    return NEq;
}

int CountNumEqual(const StringS1D &Estring, const StringS1D &Rstring, int num_index)
{
    int Eq = 0;

    for (int ii = 0; ii < num_index; ii++)
    {
        if (Estring[ii] == Rstring[ii] )
            Eq++;

        cout << "Estring = " << Estring[ii] << "     " << "Rstring = " << Rstring[ii] << endl;
    }
    return Eq;
}

int CountNumEqual(const FloatM &EfloatM, const FloatM &RfloatM, int num_index, double GB = 62.5 psec)
{
    int Eq = 0;

    for (int ii = 1; ii < num_index+1; ii++)
    {
        if (NearEQ(EfloatM[(SITE)ii], RfloatM[(SITE)ii], GB))
            Eq++;
        
        cout << "EfloatM? " << EfloatM[(SITE)ii] << "     " << "RfloatM? " << RfloatM[(SITE)ii] << endl;
    }
    cout << "Eq is? " << Eq << endl;
    return Eq;
}



int NumValsExpected(const PinML &pins)
{
    int nsites = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
    nsites++;
    return nsites * pins.GetNumPins();
}

int GetNumSite()
{
    int nsites = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
    nsites++;
    return nsites;
}


// Unit Tests for Markers interfaces
// Test Program: XSTest_WPatPeriod.una
// Overlay utso: XSTestPeriod.utso
// Pattern files: SampleCPM.evo  SampleDPM.evo  SampleMix.evo
//                SimpleScan.evo
//
// Until HUT can support PreSetup(to compile pattern files with test program)
// use command "epc -v -f -t FX1 -c XSTest_WPatPeriod.una"
// Also it is optional to use shmem to verify cache data setting
// shmem +C3x object SamplePatSeq -v
// shmem +C3x ltsa
//   Note that in the PatSetupCache dump section Site = 4 is 0x4(binary 100, bit3) Site3
//

// VLSI mode PatSeq and TimeSet info used for tests:
// SamplePatSeq: Fill up more info
//           

//*******************************************************************************************************

// MSDI data, setup by Test FX1PreSetup
EVO_PatSetup *PatSetupPtr;
EVO_PatSetup *E_O_PatSetupPtr;
PinML AD_bus;
PinML AD_odd;
PinML AD_even;
PinML AD0;
PinML AD1;
PinML All_bids;                        
PinML Async;
int N_AD_bus;
int N_AD_odd;
int N_AD_even;
int N_AD0;
int N_AD1;
StringS testname("TSet1");
StringS testname_Mix("TSet_Mix");
StringS testname_SBC("TSet_SBC");
StringS testname_O_E("TSet_O_E");

// VLSI data, 
EVO_PSeq *PSeqPtr;
EVO_PSeq *PSeqPtr_1;
PinML All_Pins;
int N_All_Pins;

// ******************************************************************************************************
// #define Mydebug

TEST(XSTestPeriodMSDI)
{
    StringS1D SetTSName(3, "hey");
    SetTSName[0] = "TSet1";
    SetTSName[1] = "TSet_SBC";
    SetTSName[2] = "TSet_Mix";

    cout << "- Start XSTestPeriodMSDI Tests - " << endl;
    int size = SetTSName.GetSize();

    UnitTestSetupObjects setupObjects("MSDI_1");
    CHECK(setupObjects.Valid());

    Pattern Patt_functional_msdi   = "functional_msdi";   	// "regular" pattern, (MSDI) 

     EVO_PatSetup *setup = (EVO_PatSetup *) TR_FindSymbol("MSDI_1", EV_PAT_SETUP);
     double master_period = setup->ObtainActualBasePerExpr()->GetValue();
     cout << "ObtainActualBasePerExpr() " <<  master_period << endl;


    // GetActivePeriodTimesets *****************************************************************
//---------------------------------
//UDIG: PENDING - GetActivePeriodTimesets() API doesn't exist any more.
#ifdef UDIG_DELETED
    StringS1D RString(3, "hey");
    RString[0] = "TSet1";
    RString[1] = "TSet_SBC";
    RString[2] = "TSet_Mix";
#else
    StringS1D RString = DIGITAL.GetActivePeriodTimesets();
#endif
//---------------------------------

    for(int ii=0; ii<RString.GetSize(); ii++)         
        cout << "ActivePeriodTimesets = " << RString[ii] << endl;
    cout << endl;
    CHECK(RString.GetSize()== SetTSName.GetSize());                                                  

    // GetBasePeriod / GetBaseFrequency *****************************************************************
    FloatS BasePeriod = DIGITAL.GetBasePeriod();
    cout << "BasePeriod is = " << BasePeriod << endl;
    cout << endl;

    CHECK(NearEQ(BasePeriod, master_period, 1.0 nsec) == true);

    FloatS BaseFrequency = DIGITAL.GetBaseFrequency();
    cout << "BaseFrequency is = " << BaseFrequency << endl;
    cout << endl;

    // SetT0Period / GetT0Period *********** MSDI context only ****************************************************
    for( int jj=0; jj<size; jj++)
    {
        FloatM CurrentTP = DIGITAL.GetT0Period(SetTSName[jj]);
        cout << "DIGITAL.GetT0Period(" << SetTSName[jj] << ") = " << CurrentTP << endl;
        FloatM MyTestTP( 45.0 nsec);
        MyTestTP += 20 nsec * ( 1.0 * jj );
        //DIGITAL.SetT0Period(SetTSName[jj], MyTestTP, true);     /////////// SetT0Period /////////
    
        FloatM RfloatMTP;
        //RfloatMTP = DIGITAL.GetT0Period(SetTSName[jj]);
        
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            //cout << "DIGITAL.GetT0Period(" << SetTSName[jj] << ") = " << RfloatMTP[(SITE)ii] << endl;
            //CHECK(NearEQ(RfloatMTP[(SITE)ii], MyTestTP[(SITE)ii], 1.0 nsec) == true);
        }
        cout << endl;
    }
/*
    cout << "Test: SetT0Period for all time sets " << endl; 
    for( int jj=0; jj<size; jj++)
    {
        DIGITAL.SetT0Period(95.0 nsec, true);     /////////// SetT0Period /////////
    
        FloatM RfloatMTP;
        RfloatMTP = DIGITAL.GetT0Period(SetTSName[jj]);
        
        for(int ii=1; ii<GetNumSite()+1; ii++)
        {
            cout << "DIGITAL.GetT0Period(" << SetTSName[jj] << ") = " << RfloatMTP[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMTP[(SITE)ii], 95.0 nsec, 1.0 nsec) == true);
        }
        cout << endl;
    }

    // SetT0Frequency / GetT0Frequency *************** MSDI context only ******************************************
    for( int jj=0; jj<size; jj++)
    {
        FloatM MyTestTP( 50.0 MHz);
        MyTestTP += 10.0 MHz * (1.0 * jj); 
        DIGITAL.SetT0Frequency(SetTSName[jj], MyTestTP, true);  //////////////// SetT0Frequency //////////////
        FloatM RfloatMTF;
        RfloatMTF = DIGITAL.GetT0Frequency(SetTSName[jj]);
    
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            cout << "DIGITAL.GetT0Frequency(" << SetTSName[jj] << ") = " << RfloatMTF[(SITE)ii] 
                 << ", Expected " << MyTestTP[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMTF[(SITE)ii], MyTestTP[(SITE)ii], 10.0 MHz) == true);
        }
        cout << endl;
    }

    for( int jj=0; jj<size; jj++)
    {
        DIGITAL.SetT0Frequency(70.0 MHz, true);  //////////////// SetT0Frequency //////////////
        FloatM RfloatMTFAll;
        RfloatMTFAll = DIGITAL.GetT0Frequency(SetTSName[jj]);
    
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            cout << "DIGITAL.GetT0Frequency(" << SetTSName[jj] << ") = " << RfloatMTFAll[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMTFAll[(SITE)ii], 70.0 MHz, 5.0 MHz) == true);
        }
        cout << endl;
    }
*/
    // SetC0Period / GetC0Period ************ MSDI context only ******************************************************
    for( int jj=0; jj<size; jj++)
    {
        FloatM MyTestTP( 10.0 nsec);
        MyTestTP += 20 nsec * ( 1.0 * jj );
//        DIGITAL.SetC0Period(SetTSName[jj], MyTestTP, true);     /////////// SetT0Period /////////
        
        FloatM RfloatMCP = DIGITAL.GetC0Period(SetTSName[jj]);
        cout << "DIGITAL.GetC0Period(" << SetTSName[jj] << ") = " << RfloatMCP << endl;
    
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            //cout << "DIGITAL.GetC0Period(" << SetTSName[jj] << ") = " << RfloatMCP[(SITE)ii] << endl;
//           CHECK(NearEQ(RfloatMCP[(SITE)ii], MyTestTP[(SITE)ii], 1.0 nsec) == true);
        }
        cout << endl;
    }
/*
    for( int jj=0; jj<size; jj++)
    {
        DIGITAL.SetC0Period(30 nsec, true);  //////////////// SetT0Period //////////////
        
        FloatM RfloatMCPAll = DIGITAL.GetC0Period(SetTSName[jj]);
    
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            cout << "DIGITAL.GetC0Period(" << SetTSName[jj] << ") = " << RfloatMCPAll[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMCPAll[(SITE)ii], 30.0 nsec, 1.0 nsec) == true);
        }
        cout << endl;
    }

    // SetC0Frequency / GetC0Frequency ************ MSDI context only ******************************************************
    for( int jj=0; jj<size; jj++)
    {
        FloatM MyTestTP( 10.0 MHz);
        MyTestTP += 20.0 MHz *  (1.0 * jj); 
        DIGITAL.SetC0Frequency(SetTSName[jj], MyTestTP, true);  
                                                   //////////////// SetC0Frequency //////////////
                                                                               // 
        FloatM RfloatMCF = DIGITAL.GetC0Frequency(SetTSName[jj]);

        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            cout << "DIGITAL.GetC0Frequency(" << SetTSName[jj] << ") = " 
                  << RfloatMCF[(SITE)ii] << ", Expected " << MyTestTP[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMCF[(SITE)ii], MyTestTP[(SITE)ii], 10.0 MHz) == true);
        }
        cout << endl;       
    }

    for( int jj=0; jj<size; jj++)
    {
        DIGITAL.SetC0Frequency(75 MHz, true);  //////////////// SetC0Frequency //////   
                                                                               // 
        FloatM RfloatMCF = DIGITAL.GetC0Frequency(SetTSName[jj]);

        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            cout << "DIGITAL.GetC0Frequency(" << SetTSName[jj] << ") = " << RfloatMCF[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMCF[(SITE)ii], 75.0 MHz, 10.0 MHz) == true);
        }
        cout << endl;       
    }

#if 0 // REMOVE ME
    // NOT YET READY, NEED UpdateBasePeriod option support
    // GetBasePeriod / GetBaseFrequency *****************************************************************
    FloatS BasePeriod_End = DIGITAL.GetBasePeriod();
    cout << "BasePeriod is = " << BasePeriod_End << endl;
    cout << endl;

    FloatS BaseFrequency_End = DIGITAL.GetBaseFrequency();
    cout << "BaseFrequency is = " << BaseFrequency_End << endl;
    cout << endl;
#endif // REMOVE ME

*/
    cout << "- End of XSTestPeriodMSDI Tests - " << endl;
}

TEST(XSTestPeriodVLSI)
{
    StringS1D SeqTSName(3, "hey");
    SeqTSName[0] = "t0.SampleGrp";
    SeqTSName[1] = "t2.SampleGrp";
    SeqTSName[2] = "t3.SampleGrp";

    int size = SeqTSName.GetSize();
    
    cout << "- Start XSTestPeriodVLSI Tests - " << endl;
    UnitTestSetupObjects setupObjects("SamplePatSeq");
    CHECK(setupObjects.Valid());
    PatternBurst Burst_CPMTH0   = "CPMTH0";   	// used patter burst
    PatternBurst Burst_MixTH0   = "MixTH0";   	// used patter burst
    PatternBurst Burst_CPMScan  = "CPMScan";   	// used patter burst
    PatternBurst Burst_CPMOnly  = "CPMOnly";   	// used patter burst

    // GetActivePeriodTimesets *****************************************************************
//----------------------------
//UDIG: PENDING - GetActivePeriodTimesets() API doesn't exist any more.
#ifdef UDIG_DELETED
    StringS1D VLSI_timesets(3, "hey");
    VLSI_timesets[0] = "t0.SampleGrp";
    VLSI_timesets[1] = "t2.SampleGrp";
    VLSI_timesets[2] = "t3.SampleGrp";
#else
    StringS1D VLSI_timesets = DIGITAL.GetActivePeriodTimesets();
#endif
//----------------------------

    for(int ii=0; ii<VLSI_timesets.GetSize(); ii++)         
        cout << "ActivePeriodTimesets = " << VLSI_timesets[ii] << endl;
    cout << endl;

    //CHECK(RString.GetSize()== SeqTSName.GetSize());                                                                                    
    // GetBasePeriod / GetBaseFrequency *****************************************************************
    FloatS BasePeriod = DIGITAL.GetBasePeriod();
    cout << "BasePeriod is = " << BasePeriod << endl;
    cout << endl;

    FloatS BaseFrequency = DIGITAL.GetBaseFrequency();
    cout << "BaseFrequency is = " << BaseFrequency << endl;
    cout << endl;
    // SetT0Period / GetT0Period ************ VLSI context only *************************************************
	
    for( int jj=0; jj<size; jj++)
    {
        
        FloatM MyTestTP( 35.0 nsec);
        MyTestTP += 11.0 nsec * ( 1.0 * jj );
        //DIGITAL.SetT0Period(SeqTSName[jj], MyTestTP, true);     /////////// SetT0Period /////////

        FloatM RfloatMTP;
        RfloatMTP = DIGITAL.GetT0Period(SeqTSName[jj]);
        cout << "DIGITAL.GetT0Period(" << SeqTSName[jj] << ") = " << RfloatMTP << endl;
        
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            //cout << "DIGITAL.GetT0Period(" << SeqTSName[jj] << ") = " << RfloatMTP[(SITE)ii] << endl;
            //CHECK(NearEQ(RfloatMTP[(SITE)ii], MyTestTP[(SITE)ii], 1.0 nsec) == true);
        }
        cout << endl;
    }
	/*
#ifdef Mydebug
    EV_BreakPoint("TimeSet t0 should have period 3.5e-8 now; t2 should have period 4.6e-8 now; t3 should have period 5.7e-8 now;");
#endif // Mydebug
    for( int jj=0; jj<size; jj++)
    {
        DIGITAL.SetT0Period(65 nsec, true);     /////////// GetT0Period /////////
    
        FloatM RfloatMTPAll;
        RfloatMTPAll = DIGITAL.GetT0Period(SeqTSName[jj]);
        
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            cout << "DIGITAL.GetT0Period(" << SeqTSName[jj] << ") = " << RfloatMTPAll[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMTPAll[(SITE)ii], 65.0 nsec, 1.0 nsec) == true);
        }
        cout << endl;
    }
#ifdef Mydebug
    EV_BreakPoint("TimeSet t0, t2 and t3 should have period 6.5e-8 now;");
#endif // Mydebug

    // SetT0Frequency / GetT0Frequency ************ VLSI context only *******************************************************
    for( int jj=0; jj<size; jj++)
    {
        DIGITAL.SetT0Frequency(SeqTSName[jj], ((int)(50+(jj*10))) MHz, true);  //////////////// SetT0Frequency //////////////
        FloatM RfloatMTF;
        RfloatMTF = DIGITAL.GetT0Frequency(SeqTSName[jj]);
    
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
            cout << "DIGITAL.GetT0Frequency(" << SeqTSName[jj] << ") = " << RfloatMTF[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMTF[(SITE)ii], (50.0 MHz + (10.0 MHz * (1.0 * jj ))), 1.0 MHz) == true);
        }
        cout << endl;
    }
#ifdef Mydebug
    EV_BreakPoint("TimeSet t0 should have frequency 5e+7 now; t0 should have frequency 6e+7 now; t0 should have frequency 7e+7 now;");
#endif // Mydebug
    for( int jj=0; jj<size; jj++)
    {
        DIGITAL.SetT0Frequency(50 MHz, true);  //////////////// GetT0Frequency //////////////
        FloatM RfloatMTFAll;
        RfloatMTFAll = DIGITAL.GetT0Frequency(SeqTSName[jj]);
    
        for(int ii=1; ii<GetNumSite()+1; ii++) 
        {
                cout << "DIGITAL.GetT0Frequency(" << SeqTSName[jj] << ") = " << RfloatMTFAll[(SITE)ii] << endl;
            CHECK(NearEQ(RfloatMTFAll[(SITE)ii], 50.0 MHz, 5.0 MHz) == true);
        }
        cout << endl;
    }
#ifdef Mydebug
    EV_BreakPoint("TimeSet t0, t2 and t3 should have frequency 5e+7 now;");
#endif // Mydebug
    // NOT YET READY, NEED UpdateBasePeriod option support
    // GetBasePeriod / GetBaseFrequency *****************************************************************
    FloatS BasePeriod_End = DIGITAL.GetBasePeriod();
    cout << "BasePeriod is = " << BasePeriod_End << endl;
    cout << endl;

    FloatS BaseFrequency_End = DIGITAL.GetBaseFrequency();
    cout << "BaseFrequency is = " << BaseFrequency_End << endl;
    cout << endl;

    cout << "- End of XSTestPeriodVLSI Tests - " << endl;
	*/
}

