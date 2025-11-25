/**************************************************************************************
*
*	Test Modle Name: CSCScramblerFuncTest.cpp
*
*	Data: 2/26/2008
*
*	Description: This test module verifies the scrambler logic block on Dpin96 instrument.
*		Its functions such as data width, length, and mapping data between the scrambler
*               inputs and outputs are verified and tested to the extent described in the bit map
*               hardware specification document.
*
*	Test Requirements:
*		+ Dpin96 16M/32M options with minimum firmware revisions for Diamond Software
*		  v2.0.x.
*		+ TBD
*
*
*
*
*
***************************************************************************************/

#include <iostream>
#include <string>
#include <sstream>
#include <set>
#include <vector>
#include <map>

#include "CSCScramblerFuncTest.h"


///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace std;
using namespace csc;
using namespace dpin96;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace CSC::Diag::Dpin96;
using namespace LTXC;

typedef     vector<unsigned int>    pattern;

//------------------------------------------------------------------------------
//
CSCScramblerFuncTest::CSCScramblerFuncTest(int slot, CTaskBase *dcInterface)
{
     m_slot    = slot;
     m_DCInterface = dcInterface;

     m_MsgIf	= CSCMessageDriverInterface::getInstance();
     pTHConfig	= CSCTHConfigMap::getInstance();
}

CSCScramblerFuncTest::~CSCScramblerFuncTest ( )
{
	if (m_dpin96CardImp) {
		delete m_dpin96CardImp;
		m_dpin96CardImp = 0;
	}
	if( m_pDCMScramble ){
		delete m_pDCMScramble;
		m_pDCMScramble = 0;
	}
	if( m_pVecBlkTrnsp ){
		delete m_pVecBlkTrnsp;
		m_pVecBlkTrnsp = 0;
	}
	if( m_dcmMemPtr ){
		delete m_dcmMemPtr;
		m_dcmMemPtr = 0;
	}
	if( m_TestXfer ){
		delete m_TestXfer;
		m_TestXfer = 0;
	}
}

bool
CSCScramblerFuncTest::init( )
{
	Core::InstrumentInfo const *instInfo(m_MsgIf->getInstInfoObj(m_slot));

	// create services layer card imp to access the registers.

	//CSCDpin96DCMXferDiag          *m_TestXfer;
	m_TestXfer  	= new CSC::Diag::Dpin96::CSCDpin96DCMXferDiag( );
	m_dpin96CardImp = new CSCDPIN96CardImp ( instInfo,m_slot, " " );
	m_pDCMScramble  = new CSCDPIN96DCMScramble ( instInfo,m_slot );
	m_pVecBlkTrnsp  = new CSCDPIN96VecBlkTrnsp_RevC ( instInfo,m_slot );

	m_dcmMemPtr     = new CSCMCDcmDiagNew (m_slot, m_DCInterface );

	m_testerMode = pTHConfig->get_THConfigMode();

	if ( m_pVecBlkTrnsp->init()== false) {
		sout<<"m_pVecBlkTrnsp->init failed"<<endl;
		m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
		return false;
	}


	if ( m_pDCMScramble->init()== false) {
		sout<<"m_pDCMScramble->init failed"<<endl;
		m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
		return false;
	}

	if( m_TestXfer->init(m_slot)== false ){
		sout<<"m_TestXfer->init failed"<<endl;
		m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
		return false;
	}

	return true;
}


bool CSCScramblerFuncTest::writeDCMScrambleMemory2(int startIndex, int endIndex, csc::UINT32 *pData)
{
    bool fstatus = false;

    if( (endIndex - startIndex +1) > 32 ) {
        cerr << "invalid passing parameter " << endl;
        return false;
    }

    UINT32 *pTemp  = pData;
    UINT32 regAddr = A_IC_DCM_SCRAM_REMAP_VALUE2 + 4 * startIndex;
    UINT32 regPage = dpin96::Page_IC_0;

    for( int i= startIndex; i <= endIndex; i++ ) {

        *pTemp   = *pTemp & M_IC_DCM_SCRAM_REMAP_VALUE2;
        fstatus = fstatus || (!m_dpin96CardImp->writePageDPIN96Reg( regPage, regAddr, *pTemp ));
        regAddr+= 4;
        if( i != endIndex ){
            pTemp++;
        }
    }

    if( fstatus == true ){
        //throw exception
        CSCErrorHardwareFailureException e("writeDCMScrambleMemroy()");
        e.setFormattedMessage(e.getFormat(), "write DCM Scramble Memory");
        THROW_FORMAT(e);
    }

    return true;
}

bool CSCScramblerFuncTest::writeDCM_SCRAM_PSB_ENABLE2( csc::UINT32 value)
{


    UINT32 regAddr = A_IC_DCM_SCRAM_PSB_ENABLE2;
    UINT32 regPage = dpin96::Page_IC_0;

    return (m_dpin96CardImp->writePageDPIN96Reg( regPage, regAddr, value ));
}


#if 0

//*------------------------------------------------------------------------------
//
// Write test data to a file
// **** for purpose of calculating CRC ****
//
//*------------------------------------------------------------------------------

bool
CSCScramblerFuncTest::writeTestDatToFile( 	UINT32 	*usrspcPtr,
				 		UINT32 	*dcmArry,
						int 	buffSizeBlk,
						int	slot   )
{

    bool test_result = true;
    csc::UINT32  	*expectPtr;
    csc::UINT32  	*actualPtr;
    csc::UINT32         tmpData = 0;
    csc::UINT32         tmpData1 = 0;
    int 		cnt =0;

    fstream 		fOut;
    char 		tempBuff[128];

    sprintf(tempBuff, "DCMTransferData_Size%d_slot%d.txt",buffSizeBlk, slot);
    fOut.open( tempBuff, ios::out );

    expectPtr = dcmArry;
    actualPtr = usrspcPtr;

    fOut << "    idx \t   Received data"  << endl;

    for( int i =0; i < buffSizeBlk * 2; i++ ){

	if (cnt <= 1)
	{
	   if (cnt == 0) tmpData  = *actualPtr;
	   if (cnt == 1) tmpData1 = *actualPtr;
	   cnt++;

	   if (cnt > 1)
	   {
              fOut << "  "                << dec  << setw( 4 ) << i/2 + 1;
	      fOut << "\t"   <<  showbase << hex  << setw(10)  << tmpData1 << ", " << tmpData << endl;

	      cnt = 0;
	   }
	}

        // expectPtr++;
	actualPtr++;
    }

    fOut.close();
    return test_result;
}


//*------------------------------------------------------------------------------
//
// Save Dcm Memory data on data array
//
//*------------------------------------------------------------------------------

void
CSCScramblerFuncTest::moveDcmtoDataArry( unsigned int icPage, UINT32 addr, UINT32 count,UINT32 *arrPtr  )
{

   csc::UINT32  readData;
   csc::UINT32  *tmpPt = arrPtr;


   // set auto-fetch & flush
   m_dpin96CardImp->writePageDPIN96Reg(icPage, VMC_CLC_CSR_ADRS, 0x0083);
   // set vector start addr
   m_dpin96CardImp->writePageDPIN96Reg(icPage, VMC_CLC_PTR_ADRS, addr);

   for (csc::UINT32 i=0; i< count; i++)  {

      m_dpin96CardImp->readPageDPIN96Reg(icPage,A_VMC_CLC_DIRECT_ACCESS_0,readData);
      *tmpPt = readData;
      tmpPt++;

      m_dpin96CardImp->readPageDPIN96Reg(icPage,A_VMC_CLC_DIRECT_ACCESS_1,readData);
      *tmpPt = readData;
      tmpPt++;

      m_dpin96CardImp->readPageDPIN96Reg(icPage,A_VMC_CLC_DIRECT_ACCESS_2,readData);
      *tmpPt = readData;
      tmpPt++;

      m_dpin96CardImp->writePageDPIN96Reg(icPage, VMC_CLC_CSR_ADRS, 0x400);

   }

}


/*------------------------------------------------------------------------------
**
**   Function: displayScrambleMapMemoryData (UINT32 *pData);
*/

void
CSCScramblerFuncTest::displayScrambleMapMemoryData (UINT32 *pData)
{
   //UINT32 *tmpData  = pData;
   int    scramSize = 32;

   // read SCRAM0 map and display its contents
   // m_pDCMScramble->readDCMScrambleMemroy( scramStartIdx, scramEndIdx, scrampData);

   sout << "\nSCRAM MAP MEMORY DATA: " << endl;
   sout << "Bit Field " << "\t Mapping Data " << endl;
   m_DCInterface->LogMessage(1,sout);

   for (int idx = 0; idx < scramSize; idx++)
   {
      sout << " "          <<  dec << setw( 4 ) << idx;
      sout << "\t " 	      <<  hex << setw(10)  << *pData << endl;

      m_DCInterface->LogMessage(1,sout);

      pData++;
   }
}

#endif

/*------------------------------------------------------------------------------
**
**   Function: generateScrambleMapMemoryData (int leftshiftOffset, int bitGroup, UINT32 *pData);
*/

void
generateScrambleMapMemoryData (int presetPatNumber, int offsetNumber, int inputDataWidth, UINT32 *pData)
{
    csc::UINT32 *pTemp   = pData;
    // unsigned int  rightPad = 0;


    for (int i = 0; i < inputDataWidth; i++)
    {
       switch (presetPatNumber) {

	   case 1:
		  *pTemp = offsetNumber;
		  break;
	    case 2:
		  if (offsetNumber == 32) {
		     *pTemp = offsetNumber + i;
		  }
		  break;
	    case 3:
		  if (offsetNumber == 16) {
		     *pTemp = offsetNumber + i;
		  }
		  break;
	    default:
		  *pTemp = i;
		  break;
          }     // end switch

          pTemp++;

     }
}

/*------------------------------------------------------------------------------
**
**   Function: generateExpectTestData (int testMode, int vecCnt, UINT32 *pData, UNIT32 *pExpect);
*/

void
CSCScramblerFuncTest::generateExpectTestData (int testMode, int vecCnt, UINT32 shift2, UINT32 shift1, UINT32 *pData, UINT32 *pExpect )
{
   csc::UINT32 *tmpPt    = pData;
   csc::UINT32 *tmpExPt  = pExpect;

   // csc::UINT32 *holdPt   = new csc::UINT32[(sizeof (pData) /* vecCnt * 2*/) + 1];

   UINT32  tmpData1(0), tmpData2(0), tmpData31(0), tmpData32(0);

   int  cnt	    	= 0;
   int maxIndex;
   int wordsToTrx;
   int dcmword  	= 3;
   //int wordOffset  	= 32;
   //int wordAlignNum     = 16;

   UINT32 maskWrd11	= 0xFFFFFFFF;
   UINT32 maskWrd12	= 0xFFFFFFFF;
   UINT32 maskWrd2      = 0xFFFF0000;
   UINT32 maskWrd3      = 0x0000FFFF;


   if (shift1 > 0) {
      //maskWrd11		= shift1    << maskWrd11;

      if (shift1 != 32) {

      	 maskWrd11	<<=  shift1 ;
      }
      else {
         maskWrd11    	= 0x0;
      }

      maskWrd12		=    maskWrd12 >> (32 - shift1);
   }
   if (shift2 > 0) {
      maskWrd2          = maskWrd2 << shift2  ;
      maskWrd3		= (maskWrd3 | 0xFFFFFFFF)  >> (16 - shift2);
   }



   switch (testMode) {

      case DATA_SCRAMBLE:
	      wordsToTrx  = 1;
	      maxIndex       = vecCnt * wordsToTrx ;
              break;
      case RAW_96BIT:
	      wordsToTrx  = 3;
	      maxIndex       = vecCnt * wordsToTrx;
              break;
      case BITMAP:
	      wordsToTrx  = 3;
	      maxIndex       = vecCnt * wordsToTrx;
              break;
      default:
	      wordsToTrx  = 3;
	      maxIndex       = vecCnt * wordsToTrx;
              break;
   }

// Work to extract info from bit group connected to input of SCRAM2. i.e: the normal 1-1 connection
// for SCRAM2 is bit group [79:48].

   for (int idx = 0; idx < maxIndex; idx++)
   {
      if (cnt <= wordsToTrx - 1)
      {

 	 if (cnt <= 1)     		// generate 1st word -- the word can be formatted using & | and shift functions
	 {
	    if (cnt == 0) {

	       tmpData1 = 0;
	       tmpData2 = 0;

	       if (shift1 == 0) {
		  tmpData31 = *tmpPt & maskWrd11;
		  *tmpExPt = tmpData31;
		  tmpExPt++;
	       }
	       else {
	          tmpData31 = *tmpPt & maskWrd11;
	         // sout << "shift1::maskWrd11::tmpData31 > 0" << hex << maskWrd11 << "::" << tmpData31 << endl;
	         // m_DCInterface->LogMessage(sout, keDCLOG_PASS);
	       }
	    }

	    if (cnt == 1 && shift1 > 0) {
	       tmpData32 = *tmpPt & maskWrd12;
	       *tmpExPt = tmpData32 | tmpData31;
	       tmpExPt++;
	    }

	 }

  	 if (cnt > 0)			// generate 2nd word
	 {
	    if (cnt == 1) {
	       tmpData1 = (*tmpPt & maskWrd2) >> 16;

	    }

	    if (cnt == 2) {
	       if (shift2 == 0){
	          tmpData2 = (*tmpPt & maskWrd3) << 16;
	       }
	       else {
	          tmpData2 = (*tmpPt & maskWrd3);
	       }
	       //tmpData1 = (*tmpPt & maskWrd2) >> 16;
	       //tmpData2 = 16 << (*tmpPt & maskWrd3) ;
	       tmpData2 = (tmpData2 | tmpData1);

	       *tmpExPt =  tmpData2;
	       tmpExPt++;
	    }

	 }

      }

      if (cnt ==  dcmword - 1) {
         cnt = 0;
      }
      else {
         cnt++;
      }

      tmpPt++;

   }
}


/*------------------------------------------------------------------------------
**
**   Overload Function: generateExpectTestData (int testMode, int vecCnt, UINT32 mask, UINT32 tePat, UINT32 *pExpect);
*/

void
CSCScramblerFuncTest::generateExpectTestData (int testMode, int vecCnt, UINT32 mask, UINT32 tePat, UINT32 *pExpect)
{
   // csc::UINT32 *tmpPt    = pData;
   csc::UINT32 *tmpExPt  = pExpect;

   // csc::UINT32 *holdPt   = new csc::UINT32[(sizeof (pData) /* vecCnt * 2*/) + 1];

   //UINT32  tmpData1, tmpData2;

   int  cnt	         = 0;
   int maxIndex;
   int wordsToTrx;
   int dcmword  	= 3;
   //int wordOffset  	= 32;
   //int wordAlignNum     = 16;

   //UINT32 maskWrd2      = 0xFFFF0000;
   //UINT32 maskWrd3      = 0x0000FFFF;


   // memset(holdPt, 0, sizeof (pData) + 1);

   switch (testMode) {

      case DATA_SCRAMBLE:
	      wordsToTrx  = 1;
	      maxIndex    = vecCnt * wordsToTrx ;
              break;
      case RAW_96BIT:
	      wordsToTrx  = 3;
	      maxIndex    = vecCnt * wordsToTrx;
              break;
      case BITMAP:
	      wordsToTrx  = 3;
	      maxIndex    = vecCnt * wordsToTrx;
              break;
      default:
      	      wordsToTrx  = 3;
	      maxIndex    = vecCnt * wordsToTrx;
              break;
   }


   for (int idx = 0; idx < maxIndex; idx++)
   {
      if (cnt <= wordsToTrx - 1)
      {

 	 if (cnt == 0)
	 {
	    //tmpData1 = 0;
	    //tmpData2 = 0;
	    *tmpExPt = tePat & mask;
	    tmpExPt++;
	 }

  	 if (cnt > 0)
	 {
	    if (cnt == 1) {
	       // tmpData1 = (*tmpPt & maskWrd2) >> 16;
	    }

	    if (cnt == 2) {
	       // tmpData2 = (*tmpPt & maskWrd3) << 16;
	       // tmpData2 = tmpData2 | tmpData1;

	       *tmpExPt =  tePat & mask;
	       tmpExPt++;
	    }

	 }

      }

      if (cnt ==  dcmword - 1) {
         cnt = 0;
      }
      else {
         cnt++;
      }
   }
}


/*------------------------------------------------------------------------------
**
**   Function: compareTestResult (int vecCnt, csc::UINT32 *recvPtr, csc::UINT32 *expPtr);
*/

bool
CSCScramblerFuncTest::compareTestResult(int vecCnt, UINT32 *recvPt, UINT32 *exPt, int startTestID, const char * comment)
{
     csc::UINT32 *tmpRecv = recvPt;
     csc::UINT32 *tmpExpt = exPt;
     csc::UINT32 tmpData1, tmpData2;

     bool testPassed = true;
     bool testResult = true;
     bool printHeader = true;
     int passCount = 0;
     int failCount = 0;
     int maxFail = 20;

     // char *msg_str = new char[128];

     int  wordCnt    = 0;
     int  multiplier = 2;        	// for BITMAP each vector contains 2 data words

     /*sout << "\nBITMAP TRANSFER TEST RESULT: "  << endl ;
     sout << "  Vec#"   <<  "\t\t Expected Data " << "\t\t RECEIVED DATA " << endl;
     sout << "      "   <<  "\t\t Word2 \t Word1      "  << "\t Word2\t Word1    \n" << endl;

     m_DCInterface->LogMessage(1,sout);*/

#if 1 // Old style data logging, e.g. log all locations with DLog
     for (int idx = 0; idx < vecCnt*2; idx++)
     {
        if (wordCnt <= multiplier - 1) {
            char comment2[60] = "";
            char word[30]    = "";
            int testID = startTestID + idx * 5;

            if (wordCnt == 0)   // (!wordCnt)
            {
                //tmpData1 = *tmpExpt;
                //tmpData2 = *tmpRecv;
                strcpy(word, "Word1");
            }else if(wordCnt == multiplier - 1){
                strcpy(word, "Word2");
            }

            sprintf(comment2,"Vec# %d, %s", idx/2, word);


            //(*tmpExpt == *tmpRecv)?  : testPassed = false;

            testPassed = m_DCInterface->m_dlog->DLog
                (testID, comment, *tmpRecv, *tmpExpt, *tmpExpt, U_HEX32, comment2,
                 DiagSupportLib::GetSlotNumber(),TR_NO_INT);

            if (!testPassed) {
                testResult = false;
            }

        }

        if (wordCnt == multiplier - 1)
        {
           /*sout << "  "   <<  dec << setw(4) << idx/(multiplier) + 1 ;
           sout << "\t"   <<  hex << setw(10)  << *tmpExpt << "  " << setw(10)  << tmpData1;
           sout << "\t"   <<  hex << setw(10)  << *tmpRecv << "  " << setw(10)  << tmpData2;

           if (*tmpExpt == *tmpRecv && tmpData1 == tmpData2) {

           }
           else
           {
               sout << "\t ** FAIL **";
               testPassed = false;
           }

           sout << endl;

           m_DCInterface->LogMessage(1,sout);*/

           wordCnt = 0;

           /*if (!testPassed) {
              testResult = false;
           }

           testPassed = true;*/
        }
        else
        {
            wordCnt++ ;
        }

        tmpRecv++;
        tmpExpt++;
     }
#endif
#if 0 // New style data logging, e.g. log only failed locations with
      // DLogTestMessage and log pass/fail statistics with DLog
     for (int idx = 0; idx < vecCnt*2; idx++)
     {
        if (wordCnt <= multiplier - 1) {
            if (wordCnt == 0)   // (!wordCnt)
            {
                tmpData1 = *tmpExpt;
                tmpData2 = *tmpRecv;
            }
        }

        if (wordCnt == multiplier - 1)
        {
            if (*tmpExpt == *tmpRecv && tmpData1 == tmpData2) {
                passCount++;
            }
            else
            {
                failCount++;
                if(failCount <= maxFail){
                    stringstream so;
                    if(printHeader){
                        //so << "\nBITMAP TRANSFER TEST RESULT: "  << endl ;
                        so << "  Vec#"   <<  "\t\t Expected Data " << "\t\t RECEIVED DATA " << endl;
                        so << "      "   <<  "\t\t Word2 \t Word1      "  << "\t Word2\t Word1    \n" << endl;
                        printHeader = false;
                    }

                    so << "  "   <<  dec << setw(4) << idx/(multiplier) + 1 ;
                    so << "\t"   <<  hex << setw(10)  << *tmpExpt << "  " << setw(10)  << tmpData1;
                    so << "\t"   <<  hex << setw(10)  << *tmpRecv << "  " << setw(10)  << tmpData2;
                    so << "\t ** FAIL **";
                    so << endl;
                    m_DCInterface->m_dlog->DLogTestMessage(1, so.str().c_str());
                }
            }
            wordCnt = 0;

        }
        else
        {
            wordCnt++ ;
        }
     }

     testResult = m_DCInterface->m_dlog->DLog
         (startTestID, comment, passCount, passCount + failCount, passCount + failCount, U_INT, " Passed Count",
          DiagSupportLib::GetSlotNumber(),TR_NO_INT);
#endif
    return testResult;
}

/*------------------------------------------------------------------------------
**
**  Overload Function: compareTestResult (int vecCnt, UINT32 *recvPtr, UINT32 *expPtr);
*/

bool
CSCScramblerFuncTest::compareTestResult(int vecCnt, int testNum, UINT32 dataWrdhi, UINT32 beginAthi, UINT32 cnthi,
                                                           UINT32 dataWrdlo, UINT32 beginAtlo, UINT32 cntlo,
					                   UINT32 *recvPt, int startTestID, const char *comment)
{
     UINT32 *tmpRecv = recvPt;
     UINT32 tmpData1, tmpData2, tmpData3;

     UINT32 vec;

     bool testPassed = true;
     bool testResult = true;
     bool printHeader = true;

     int passCount = 0;
     int failCount = 0;
     int maxFail = 20;

     int  wordCnt    = 0;
     int  multiplier = 2;        	// for BITMAP each vector contains 2 data words

     UINT32 loRanglval = beginAtlo;
     UINT32 loRanguval = (beginAtlo + cntlo);
     UINT32 hiRanglval = beginAthi;
     UINT32 hiRanguval = (beginAthi + cnthi);

     // sout << "\nBITMAP TRANSFER TEST RESULT: "  << endl ;
     //sout << "  Vec#"   <<  "\t\t Expected Data " << "\t\t RECEIVED DATA " << endl;
     //sout << "      "   <<  "\t\t Word2 \t Word1      "  << "\t Word2\t Word1    \n" << endl;

      //m_DCInterface->LogMessage(1, sout);

#if 1 // Old style data logging, e.g. log all locations with DLog
     for (int idx = 0; idx < vecCnt*2; idx++)
     {
        vec = idx/multiplier + 1;
        if (wordCnt <= multiplier - 1) {

	  if (wordCnt == 0)   // (!wordCnt)
	  {
	     if (vec >= loRanglval && vec <= loRanguval && UINT32(testNum) == vec)
	     {
	        tmpData1 = dataWrdlo;
    	     }
	     else  tmpData1 = 0x0;

	     tmpData2 = *tmpRecv;
	  }
	}

	if (wordCnt == multiplier - 1)
	{

	   if (vec >= hiRanglval && vec <= hiRanguval && vec == UINT32(testNum + 48) )
	   {
	      tmpData3 = dataWrdhi;
    	   }
	   else tmpData3 = 0x0;

       char comment2[60] = "";

       int testID = startTestID + idx/2 * 5;
       sprintf(comment2,"Vec# %d, Word1", idx/2);
       testPassed = m_DCInterface->m_dlog->DLog
           (testID, comment, *tmpRecv, tmpData3, tmpData3, U_HEX32, comment2,
            DiagSupportLib::GetSlotNumber(),TR_NO_INT);
       testID = startTestID + (idx/2 + 1) * 5;
       sprintf(comment2,"Vec# %d, Word2", idx/2);
       testPassed &= m_DCInterface->m_dlog->DLog
           (testID, comment, tmpData2, tmpData1, tmpData1, U_HEX32, comment2,
            DiagSupportLib::GetSlotNumber(),TR_NO_INT);

	   /*sout << "  "   <<  dec << setw(4) << vec ;
	   sout << "\t"   <<  hex << setw(10)  << tmpData3 << "  " << setw(10)  << tmpData1;
	   sout << "\t"   <<  hex << setw(10)  << *tmpRecv << "  " << setw(10)  << tmpData2;	*/

	   if (testPassed)
	   {
	       //sout << "" ;
	   }
	   else
	   {
	       //sout << "\t ** FAIL **";
	       testPassed = false;
	   }

	   //sout << endl;

	   //m_DCInterface->LogMessage(1,sout);

	   wordCnt = 0;

	   if (!testPassed) {
	      testResult = false;
	   }

	   testPassed = true;
        }
        else
	{
           wordCnt++ ;
        }

	tmpRecv++;
     }
#endif
#if 0 // New style data logging, e.g. log only failed locations with
      // DLogTestMessage and log pass/fail statistics with DLog
     for (int idx = 0; idx < vecCnt*2; idx++)
     {
         vec = idx/multiplier + 1;
         if (wordCnt <= multiplier - 1) {
             if (wordCnt == 0)   // (!wordCnt)
             {
                 if (vec >= loRanglval && vec <= loRanguval && UINT32(testNum) == vec)
                 {
                     tmpData1 = dataWrdlo;
                 }
                 else  tmpData1 = 0x0;
                 tmpData2 = *tmpRecv;
             }
         }

         if (wordCnt == multiplier - 1)
         {

             if (vec >= hiRanglval && vec <= hiRanguval && vec == UINT32(testNum + 48) )
             {
                 tmpData3 = dataWrdhi;
             }
             else tmpData3 = 0x0;


             if (tmpData3 == *tmpRecv && tmpData1 == tmpData2)
             {
                 passCount++;
             }
             else
             {
                 failCount++;
                 if(failCount < maxFail){
                     stringstream so;
                     if(printHeader){
                         //so << "\nBITMAP TRANSFER TEST RESULT: "  << endl ;
                         so << "  Vec#"   <<  "\t\t Expected Data " << "\t\t RECEIVED DATA " << endl;
                         so << "      "   <<  "\t\t Word2 \t Word1      "  << "\t Word2\t Word1    \n" << endl;
                         printHeader = false;
                     }
                     so << "  "   <<  dec << setw(4) << vec ;
                     so << "\t"   <<  hex << setw(10)  << tmpData3 << "  " << setw(10)  << tmpData1;
                     so << "\t"   <<  hex << setw(10)  << *tmpRecv << "  " << setw(10)  << tmpData2;
                     so << "\t ** FAIL **";
                     so << endl;
                     m_DCInterface->m_dlog->DLogTestMessage(1, so.str().c_str());
                 }
             }

             wordCnt = 0;

         }
         else
         {
             wordCnt++ ;
         }

         tmpRecv++;
     }

     testResult = m_DCInterface->m_dlog->DLog
         (startTestID, comment, passCount, passCount + failCount, passCount + failCount, U_INT, " Passed Count",
          DiagSupportLib::GetSlotNumber(),TR_NO_INT);
#endif
     return testResult;
}


void
CSCScramblerFuncTest::create_DCMpattern( UINT32 *patPtr, UINT32 patMode, UINT32 vecCnt ){

    UINT32 *pTemp = patPtr;
    const csc::UINT32 vecRec = 3;

    int vecAlign 	= 0;
    //int wordCnt     = 0;


    UINT32 temp0 = 0;
    UINT32 temp1 = 0;
    UINT32 temp2 = 0;

    UINT32 zeros = 0x00000000;
/*
//constant definitions
enum dcmTest {
      WALKING_0S = 0,
      WALKING_1S,
      INCREMENTAL,
};
*/

    for( UINT32 i=0; i < vecCnt; i++ ) {
	vecAlign = i%96;
	for( UINT32 j=0; j < vecRec; j++ ) {
	     switch (j){
		  case 0:

		         if (vecAlign <= 31) {
			      if (temp0 == 0) {
				      temp0 = 0x00000001;
			      }
			      if( patMode == WALKING_1S ){
				      *pTemp = temp0;
			      }else{
				      *pTemp = ~temp0;
			      }
			      temp0  = temp0 << 1;
			 }
			 else {
			      *pTemp = zeros;
		         }
			 break;
		  case 1:

		         if (vecAlign >= 32 && vecAlign < 64) {

			      if (temp1 == 0) {
				      temp1 = 0x00000001;
			      }
			      if( patMode == WALKING_1S ){
				      *pTemp = temp1;
			      }else{
				      *pTemp = ~temp1;
			      }
			      temp1  = temp1 << 1;
			 }
			 else {
			      *pTemp = zeros;
		         }
			 break;
		  case 2:
		         if (vecAlign >= 64 && vecAlign < 96) {

			      if (temp2 == 0) {
				      temp2 = 0x00000001;
			      }
			      if( patMode == WALKING_1S ){
				      *pTemp = temp2;
			      }else{
				      *pTemp = ~temp2;
			      }
			      temp2  = temp2 << 1;
			 }
			 else {
			      *pTemp = zeros;
		         }
			 break;
	    }   // switch
	    pTemp++;
	 }
    }
}



/*------------------------------------------------------------------------------
**
**
*/
bool CSCScramblerFuncTest::scramOutMap1(int m_slot, UINT32 vecCnt, UINT32 startAdd, int testID)
{
   XferError 	trx_result;
   bool      	testPassed 	= true;
   bool     	cp_result 	= true;
   int      	mc_num 		= 0;
   int      	vmc_Page;

   csc::UINT32 scalar  	= 4;
   csc::UINT32 wordSizeBlk   	= vecCnt * 3;  						// size in word
   csc::UINT32 byteSizeBlk    = wordSizeBlk * scalar;  				// size in byte
   csc::UINT32 *pData       	= new csc::UINT32[byteSizeBlk];
   csc::UINT32 *recvData    	= new csc::UINT32[byteSizeBlk];
   csc::UINT32 *stoPat       	= new csc::UINT32[byteSizeBlk];               	// to store DCM readback
   csc::UINT32 *pExpect     	= new csc::UINT32[byteSizeBlk];               	// to store Expect received data

   memset( pData,    0, byteSizeBlk * sizeof(csc::UINT32));
   memset( recvData, 0, byteSizeBlk * sizeof(csc::UINT32));
   memset( stoPat,   0, byteSizeBlk * sizeof(csc::UINT32));
   memset( pExpect,  0, byteSizeBlk * sizeof(csc::UINT32));

   int 	patNumber1;
   int	patNumber2;
   int  scramStartIdx 	= 0;
   int 	scramEndIdx   	= 31;
   int 	testMode        = BITMAP;
   int 	cnt1             = 0;                 // used to generate offset in mapmem
   int 	cnt2             = 0;

   const unsigned int	maxscramWidth  	= 64;
   CSC::Services::DCMScramblWdth scramInWidth 	= CSC::Services::DCM_SCRAMBL_64BIT;
   unsigned int 	group		= 32;
   int 			testNumber 	= 2;

   int 			testPatMult	= 1;

   int			testPatIdx;			// 1 = walkingOne , 0 = walkingZero

   UINT32 		scramPENA1  	= 0xFFFFFFFF;
   UINT32 		scramPENA2	= scramPENA1;

   UINT32      		tPatMode        = 1;	        // mode for expected testpat generation  1= walkingOne

   UINT32		shift1		= 0;
   UINT32		shift2		= 0;

   UINT32 		*scramMpData 	= new csc::UINT32[maxscramWidth + 1];
   UINT32 		*scramMpData2 	= new csc::UINT32[maxscramWidth + 1];

   // initialize memory block data
   memset( scramMpData,  0, (maxscramWidth));  		// scram1 input range [63:0]
   memset( scramMpData2, 0, (maxscramWidth));         	// scram2 input range [95:48]

   for (mc_num = 0; mc_num < 2; mc_num++) {

      if (mc_num == 0) {
       	vmc_Page = 0x8;
      } else
      if (mc_num == 1) {
        vmc_Page = 0x9;
      }

      // testPatMult is number of walking One patterns got fill into Dcm. Each walking one requires 96 vectors
      m_dcmMemPtr->vmcDcmFillMemoryWalkingOne ( vmc_Page, startAdd, testPatMult );

      for (int idx = 0; idx <  testNumber  /* vecCnt */; idx++)
      {

	 switch (idx) {
            case 0:
		    patNumber1  	= 0;
		    patNumber2  	= patNumber1;
		    cnt1        	= 0;
		    cnt2		= cnt1;
		    shift1             	= cnt1;
		    shift2             	= cnt2;
		    testPatIdx		= 1;
		    tPatMode        	= testPatIdx;
		    break;
            case 1:
		    patNumber1  	= 2;
		    patNumber2 		= 3;
		    cnt1        	= 32;
		    cnt2 		= 16;
		    shift1             	= cnt1;
		    shift2             	= cnt2;
		    tPatMode        	= 1;
		    break;
            default:
		    patNumber1  	= 0;
		    patNumber2  	= patNumber1;
		    cnt1        	= 0;
		    cnt2		= cnt1;
		    shift1             	= cnt1;
		    shift2             	= cnt2;
		    testPatIdx		= 1;
		    tPatMode        	= testPatIdx;
	            break;
	  }

	  create_DCMpattern ( stoPat, tPatMode, vecCnt );
 	  generateExpectTestData (testMode, vecCnt, shift2, shift1, stoPat, pExpect);

	  // reset scram state machine
	  m_pDCMScramble->DCM_Scram_Reset();

	  m_pDCMScramble->writeDCM_Scram_Mode_Width(scramInWidth);

	  //sout << "\n\nTESTING scrambler OUTPUT MAP on slot:" << dec << m_slot << " vmc# " << mc_num << endl;
      stringstream so;
      so << "Test pattern = WALKING ONE, ";

	  if (idx%2 == 0) {
          so << "Scram1 output map: straight "  << " To input: [31:0], ";
          so << "Scram2 output map: straight "  << " To input: [79:48]";
	  } else {
          so << "Scram1 output map: straight "  << " To input: [63:32], ";
          so << "Scram2 output map: straight "  << " To input: [95:64]";
	  }

	  //m_DCInterface->LogMessage(1,sout);

	  // enable SCRAM0 , write SCRAM0 map memory,  read SCRAM0 map memory
	  m_pDCMScramble->writeDCM_SCRAM_PSB_ENABLE( scramPENA1 );
	  writeDCM_SCRAM_PSB_ENABLE2( scramPENA2 );                           // local function call

	  // create map data for writing to SCRAM1 & SCRAM2
	  generateScrambleMapMemoryData (patNumber1, cnt1, group,  scramMpData);
	  m_pDCMScramble->writeDCMScrambleMemory( scramStartIdx, scramEndIdx, scramMpData);

	  generateScrambleMapMemoryData (patNumber2, cnt2, group,  scramMpData2);
	  writeDCMScrambleMemory2( scramStartIdx, scramEndIdx, scramMpData2);

	  // EXECUTE THE TRANSFER AND DISPLAY RECEIVED DATA ON HOST

	  trx_result = m_TestXfer->runDCMXfer( testMode, startAdd, vecCnt, recvData, mc_num, 0, CAPTURE_ALL, 0 );

      int effTestID = testID + mc_num * 10000 + idx  * 1000;

      char buff[255] = "";
      sprintf(buff, "DCM Transfer of %u vector, %s", vecCnt, so.str().c_str()); 
      m_DCInterface->m_dlog->DLog(effTestID, "", trx_result, 0, 0, U_INT, buff, DiagSupportLib::GetSlotNumber(), TR_NO_INT);

	  cp_result = compareTestResult(vecCnt, recvData, pExpect, effTestID + 10, "");

	  if (trx_result || !cp_result) {
	     /*if (trx_result){
		sout <<"\n DCM Transfer of %d vector has encounter an ERROR !!!: \n\n" << vecCnt << endl;
		m_DCInterface->LogMessage(1,sout);
	     }	*/
             testPassed = false;
	  }
       }   //  end if cnt

   }     // mc_num

   delete [] scramMpData;
   delete [] scramMpData2;
   delete [] pData;
   delete [] recvData;
   delete [] stoPat;
   delete [] pExpect;

   return testPassed;
}

/*------------------------------------------------------------------------------
**
**
*/
bool CSCScramblerFuncTest::scramOutMap2(int m_slot, UINT32 vecCnt, UINT32 startAdd, int testID)
{
    XferError 	trx_result;

    bool      	testPassed 	= true;
    bool     	cp_result 	= true;

    int      	mc_num 		= 0;
    int      	vmc_Page;

    csc::UINT32 scalar  	= 4;
    csc::UINT32 wordSizeBlk   = vecCnt * 3;  						// size in word
    csc::UINT32 byteSizeBlk   = wordSizeBlk * scalar;  				// size in byte

    csc::UINT32 *pData       	= new csc::UINT32[byteSizeBlk];
    csc::UINT32 *recvData    	= new csc::UINT32[byteSizeBlk];
    csc::UINT32 *stoPat       = new csc::UINT32[byteSizeBlk];               	// to store DCM readback
    csc::UINT32 *pExpect     	= new csc::UINT32[byteSizeBlk];               	// to store Expect received data

    memset( pData,    0, byteSizeBlk );
    memset( recvData, 0, byteSizeBlk );
    memset( stoPat,   0, byteSizeBlk );
    memset( pExpect,  0, byteSizeBlk );


     //  BEGIN SETTING UP SCRAM PARAMETER

    int 		patNumber1;
    int			patNumber2;
    int  		scramStartIdx 	= 0;
    int 		scramEndIdx   	= 31;
    int 		testMode        = BITMAP;
    int 		cnt1            = 0;                 // used to generate offset in mapmem
    int 		cnt2            = 0;

    const unsigned int	maxscramWidth  	= 64;
    CSC::Services::DCMScramblWdth scramInWidth 	= CSC::Services::DCM_SCRAMBL_64BIT;
    unsigned int 	group		= 32;
    int 		testNumber 	= 64;

    int 		testPatMult	= 1;


    UINT32 		scramPENA1  	= 0xFFFFFFFF;
    UINT32 		scramPENA2	= scramPENA1;

    UINT32 		*scramMpData 	= new csc::UINT32[maxscramWidth + 1];
    UINT32 		*scramMpData2 	= new csc::UINT32[maxscramWidth + 1];

    // initialize memory block data
    memset( scramMpData,  0, (maxscramWidth) );  	// scram1 input range [63:0]
    memset( scramMpData2, 0, (maxscramWidth) );         // scram2 input range [95:48]


    UINT32 testCnt 	= 0;
    UINT32 cpWrdhi 	= 0xFFFFFFFF;
    UINT32 cpAthi  	= 48;
    UINT32 cnthi	= 48;
    UINT32 cpWrdlo	= 0xFFFFFFFF;
    UINT32 cpAtlo	= 0;
    UINT32 cntlo	= 64;


    for (mc_num = 0; mc_num < 2; mc_num++) {
       if (mc_num == 0) {
       	 vmc_Page = 0x8;
       } else
       if (mc_num == 1) {
         vmc_Page = 0x9;
       }

       m_dcmMemPtr->vmcDcmFillMemoryWalkingOne ( vmc_Page, startAdd, testPatMult );

       for (int idx = 0; idx <  testNumber  /* vecCnt */; idx++)
       {

	  patNumber1  	= 1;			// scrambler1 map all output pins to the walking one input pin
	  patNumber2    = 1;
	  cnt1        	= idx;
	  cnt2		= cnt1;
	  testCnt       = idx + 1;

	  // reset scram state machine
	  m_pDCMScramble->DCM_Scram_Reset();

	  m_pDCMScramble->writeDCM_Scram_Mode_Width(scramInWidth);

	  /*sout << "\n\nTesting scrambler Output Map on slot:" << dec << m_slot << " vmc# " << mc_num << endl;
	  sout << "Test Number: " << dec << idx << " -- Test pattern = WalkingOne \n"  << endl;
      m_DCInterface->LogMessage(1,sout);*/


	  // enable SCRAM0 , write SCRAM0 map memory,  read SCRAM0 map memory
	  m_pDCMScramble->writeDCM_SCRAM_PSB_ENABLE( scramPENA1 );
	  writeDCM_SCRAM_PSB_ENABLE2( scramPENA2 );                           // local function call


	  // create map data for writing to SCRAM1 & SCRAM2
	  generateScrambleMapMemoryData (patNumber1, cnt1, group,  scramMpData);
	  m_pDCMScramble->writeDCMScrambleMemory( scramStartIdx, scramEndIdx, scramMpData);

	  generateScrambleMapMemoryData (patNumber2, cnt2, group,  scramMpData2);
	  writeDCMScrambleMemory2( scramStartIdx, scramEndIdx, scramMpData2);


	  // EXECUTE THE TRANSFER AND DISPLAY RECEIVED DATA ON HOST


	  trx_result = m_TestXfer->runDCMXfer( testMode, startAdd, vecCnt, recvData, mc_num, 0, CAPTURE_ALL, 0 );

      int effTestID = testID + mc_num * 65000 + idx  * 1000;

      char buff[255] = "";
      sprintf(buff, "DCM Transfer of %u vector, test pattern = WalkingOne", vecCnt);  
      m_DCInterface->m_dlog->DLog(effTestID, "", trx_result, 0, 0, U_INT, buff, DiagSupportLib::GetSlotNumber(), TR_NO_INT);

      cp_result = compareTestResult(vecCnt, testCnt, cpWrdhi, cpAthi, cnthi,cpWrdlo, cpAtlo, cntlo, recvData, effTestID + 10, "");

	  //cp_result = compareTestResult(vecCnt, recvData, pExpect);

	  if (trx_result || !cp_result) {
             if (trx_result) {
	        /*sout <<"\n DCM Transfer of %d vector has encounter an ERROR !!!: \n\n" << vecCnt << endl;
		m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);*/
	     }
             testPassed = false;
	  }

       }   //  end if cnt

    }     // mc_num

    delete [] scramMpData;
    delete [] scramMpData2;
    delete [] pData;
    delete [] recvData;
    delete [] stoPat;
    delete [] pExpect;

    return testPassed;
}

/*------------------------------------------------------------------------------
**
**
*/
bool CSCScramblerFuncTest::scramOutEnable1(int m_slot, UINT32 vecCnt, UINT32 startAdd, int startTestID)
{
    XferError 	trx_result;

    bool      	testPassed 	= true;
    bool     	cp_result 	= true;

    int      	mc_num 		= 0;
    int      	vmc_Page;

    csc::UINT32 scalar  	= 4;
    csc::UINT32 wordSizeBlk  	= vecCnt * 3;  						// size in byte
    csc::UINT32 byteSizeBlk   = wordSizeBlk * scalar;  				// size in byte
    csc::UINT32 *pData       	= new csc::UINT32[byteSizeBlk];
    csc::UINT32 *recvData    	= new csc::UINT32[byteSizeBlk];
    csc::UINT32 *stoPat       = new csc::UINT32[byteSizeBlk];               	// to store DCM readback
    csc::UINT32 *pExpect     	= new csc::UINT32[byteSizeBlk];               	// to store Expect received data

     memset( pData,    0, byteSizeBlk);
     memset( recvData, 0, byteSizeBlk);
     memset( stoPat,   0, byteSizeBlk);
     memset( pExpect,  0, byteSizeBlk);


     //  BEGIN SETTING UP SCRAM PARAMETER

    int 		patNumber1;
    int			patNumber2;
    int  		scramStartIdx 	= 0;
    int 		scramEndIdx   	= 31;

    int 		testMode        = BITMAP;

    int 		cnt1            = 0;                 // used to generate offset in mapmem
    int 		cnt2            = 0;


    const unsigned int	maxscramWidth  	= 64;
    CSC::Services::DCMScramblWdth scramInWidth 	= CSC::Services::DCM_SCRAMBL_64BIT;
    unsigned int 	group		= 32;

    int 		testNumber 	= 32;
    int         testID      = startTestID;


    UINT32		testexpPat;

    UINT32		mask1 		= 0xFFFFFFFF;

    UINT32 		scramPENA1;
    UINT32 		scramPENA2;

    UINT32 		*scramMpData 	= new csc::UINT32[maxscramWidth + 1];
    UINT32 		*scramMpData2 	= new csc::UINT32[maxscramWidth + 1];

    UINT32		tePat_Mask 	= 0x1;

    patNumber1  	= 0;
    patNumber2    	= 0;
    cnt1        	= 0;
    cnt2		= cnt1;

    for (mc_num = 0; mc_num < 2; mc_num++) {

       if (mc_num == 0) {
       	 vmc_Page = 0x8;
       } else
       if (mc_num == 1) {
         vmc_Page = 0x9;
       }

       m_dcmMemPtr->vmcDcmFillMemoryAllOne( vmc_Page, startAdd, vecCnt );

       for (int idx = 0; idx <  testNumber; idx++)
       {

	   tePat_Mask 		= 0x1 << idx;
	   scramPENA1		= 0x0 | tePat_Mask;
	   scramPENA2		= scramPENA1;
	   testexpPat         	= 0x0 | tePat_Mask;

	   generateExpectTestData (testMode, vecCnt, mask1, testexpPat, pExpect);


	   // reset scram state machine
	   m_pDCMScramble->DCM_Scram_Reset();;

	   m_pDCMScramble->writeDCM_Scram_Mode_Width(scramInWidth);

	   // initialize memory block data
	   memset( scramMpData,  0, (maxscramWidth + 1) );  	// scram1 input range [63:0]
	   memset( scramMpData2, 0, (maxscramWidth + 1) );         // scram2 input range [95:48]

       stringstream so;

	  //sout << "\n\nTESTING scrambler OUTPUT ENABLE #1# on slot:" << dec << m_slot << " vmc# " << mc_num << endl;
	  so << "Test pattern = " << showbase << hex << setw(10) << testexpPat << ", ";

	  so << "Scram1 output map: straight "  << " To input: [31:0], ";
	  so << "Scram2 output map: straight "  << " To input: [79:48]";


	  //m_DCInterface->LogMessage(1,sout);


	   // enable SCRAM0 , write SCRAM0 map memory,  read SCRAM0 map memory
	   m_pDCMScramble->writeDCM_SCRAM_PSB_ENABLE( scramPENA1 );
	   writeDCM_SCRAM_PSB_ENABLE2( scramPENA2 );                           // local function call


	   // create map data for writing to SCRAM1 & SCRAM2
	   generateScrambleMapMemoryData (patNumber1, cnt1, group,  scramMpData);

	   m_pDCMScramble->writeDCMScrambleMemory( scramStartIdx, scramEndIdx, scramMpData);

	   generateScrambleMapMemoryData (patNumber2, cnt2, group,  scramMpData2);
	   writeDCMScrambleMemory2( scramStartIdx, scramEndIdx, scramMpData2);

	  // EXECUTE THE TRANSFER AND DISPLAY RECEIVED DATA ON HOST

	  trx_result = m_TestXfer->runDCMXfer( testMode, startAdd, vecCnt, recvData, mc_num, 0, CAPTURE_ALL, 0 );

      int effTestID = testID + mc_num * 40000 + idx  * 1000;

      char buff[255] = "";
      sprintf(buff, "DCM Transfer of %u vector, %s", vecCnt, so.str().c_str());  
      m_DCInterface->m_dlog->DLog(effTestID, "", trx_result, 0, 0, U_INT, buff, DiagSupportLib::GetSlotNumber(), TR_NO_INT);

	  cp_result = compareTestResult(vecCnt, recvData, pExpect, effTestID + 10, "");

	  if (trx_result || !cp_result) {

             testPassed = false;
             /*sout <<"\n DCM Transfer of %d vector has encounter an ERROR !!!: \n\n" << vecCnt << endl;
             m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);*/
	  }
       }   //  end if cnt

    }     // mc_num

    delete [] pData;
    delete [] recvData;
    delete [] stoPat;
    delete [] pExpect;
    delete [] scramMpData;
    delete [] scramMpData2;

    return testPassed;
}

/*------------------------------------------------------------------------------
**
**
*/
bool CSCScramblerFuncTest::scramOutEnable(int m_slot, UINT32 vecCnt, UINT32 startAdd, int testID)
{
    XferError 	trx_result;

    bool      	testPassed 	= true;
    bool     	cp_result 	= true;

    int      	mc_num 		= 0;
    int      	vmc_Page;

   csc::UINT32 scalar  	= 4;
   csc::UINT32 wordSizeBlk   	= vecCnt * 3;  						// size in word
   csc::UINT32 byteSizeBlk    = wordSizeBlk * scalar;  				// size in byte
   csc::UINT32 *pData       	= new csc::UINT32[byteSizeBlk];
   csc::UINT32 *recvData    	= new csc::UINT32[byteSizeBlk];
   csc::UINT32 *stoPat       	= new csc::UINT32[byteSizeBlk];               	// to store DCM readback
   csc::UINT32 *pExpect     	= new csc::UINT32[byteSizeBlk];               	// to store Expect received data

     memset( pData,    0, byteSizeBlk);
     memset( recvData, 0, byteSizeBlk);
     memset( stoPat,   0, byteSizeBlk);
     memset( pExpect,  0, byteSizeBlk);


     //  BEGIN SETTING UP SCRAM PARAMETER

    int 		patNumber1	= 0;
    int			patNumber2	= 0;

    int  		scramStartIdx 	= 0;
    int 		scramEndIdx   	= 31;

    int testMode        = BITMAP;

    int cnt1             = 0;                 // used to generate offset in mapmem
    int cnt2             = 0;


    const unsigned int	maxscramWidth  	= 64;
    CSC::Services::DCMScramblWdth scramInWidth 	= CSC::Services::DCM_SCRAMBL_64BIT;
    unsigned int 	group		= 32;

    int 		testNumber 	= 4;

    UINT32		testexpPat;
    UINT32		mask1 		= 0xFFFFFFFF;

    UINT32 		scramPENA1;
    UINT32 		scramPENA2;

    UINT32 		*scramMpData 	= new csc::UINT32[maxscramWidth + 1];
    UINT32 		*scramMpData2 	= new csc::UINT32[maxscramWidth + 1];


    patNumber1  	= 0;
    patNumber2    	= patNumber1;
    cnt1        	= 0;
    cnt2		= cnt1;

    for (mc_num = 0; mc_num < 2; mc_num++) {

       if (mc_num == 0) {
       	 vmc_Page = 0x8;
       } else
       if (mc_num == 1) {
         vmc_Page = 0x9;
       }

       m_dcmMemPtr->vmcDcmFillMemoryAllOne( vmc_Page, startAdd, vecCnt );

       for (int idx = 0; idx <  testNumber; idx++)
       {

	  switch (idx) {
             case 0:
		     scramPENA1		= 0xAAAAAAAA;
		     scramPENA2		= scramPENA1;
		     testexpPat         = scramPENA1;
		     break;
             case 1:
		     scramPENA1		= 0x55555555;
		     scramPENA2		= scramPENA1;
		     testexpPat         = scramPENA1;
		     break;
             case 2:
		     scramPENA1		= 0xF0F0F0F0;
		     scramPENA2		= scramPENA1;
		     testexpPat         = scramPENA1;
		     break;

             case 3:
		     scramPENA1		= 0x0F0F0F0F;
		     scramPENA2		= scramPENA1;
		     testexpPat         = scramPENA1;
		     break;
             default:
		     scramPENA1		= 0x00000000;
		     scramPENA2		= scramPENA1;
		     testexpPat         = scramPENA1;
	             break;
	   }

	  // create_DCMpattern(stoPat, tPatMode, vecCnt );
	  generateExpectTestData (testMode, vecCnt, mask1, testexpPat, pExpect);

	  // reset scram state machine
	  m_pDCMScramble->DCM_Scram_Reset();

	  m_pDCMScramble->writeDCM_Scram_Mode_Width(scramInWidth);

	   // initialize memory block data
	  memset( scramMpData,  0, (maxscramWidth + 1) );  	// scram1 input range [63:0]
	  memset( scramMpData2, 0, (maxscramWidth + 1) );         // scram2 input range [95:48]

      stringstream so;

	  //sout << "\n\nTESTING scrambler OUTPUT ENABLE on slot:" << dec << m_slot << " vmc# " << mc_num << endl;
	  so << "Test pattern = " << showbase << hex << setw(10) << testexpPat << ", ";

	  so << "Scram1 output map: straight "  << " To input: [31:0], " ;
	  so << "Scram2 output map: straight "  << " To input: [79:48]";

	  //m_DCInterface->LogMessage(1,sout);

	   // enable SCRAM0 , write SCRAM0 map memory,  read SCRAM0 map memory
	   m_pDCMScramble->writeDCM_SCRAM_PSB_ENABLE( scramPENA1 );
	   writeDCM_SCRAM_PSB_ENABLE2( scramPENA2 );                           // local function call

	   // create map data for writing to SCRAM1 & SCRAM2
	   generateScrambleMapMemoryData (patNumber1, cnt1, group,  scramMpData);

	   m_pDCMScramble->writeDCMScrambleMemory( scramStartIdx, scramEndIdx, scramMpData);

	   generateScrambleMapMemoryData (patNumber2, cnt2, group,  scramMpData2);
	   writeDCMScrambleMemory2( scramStartIdx, scramEndIdx, scramMpData2);


	   // EXECUTE THE TRANSFER AND DISPLAY RECEIVED DATA ON HOST


	   trx_result = m_TestXfer->runDCMXfer( testMode, startAdd, vecCnt, recvData, mc_num, 0, CAPTURE_ALL, 0 );

       int effTestID = testID + mc_num * 5000 + idx  * 1000;

       char buff[255] = "";
       sprintf(buff, "DCM Transfer of %u vector, %s", vecCnt, so.str().c_str());  
       m_DCInterface->m_dlog->DLog(effTestID, "", trx_result, 0, 0, U_INT, buff, DiagSupportLib::GetSlotNumber(), TR_NO_INT);

	   cp_result = compareTestResult(vecCnt, recvData, pExpect, effTestID + 10, "");

	   if (trx_result || !cp_result) {

              testPassed = false;
	      /*sout <<"\n DCM Transfer of %d vector has encounter an ERROR !!!: \n\n" << vecCnt << endl;
              m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);*/
	   }

       }   //  end if cnt

    }     // mc_num

    delete [] pData;
    delete [] recvData;
    delete [] stoPat;
    delete [] pExpect;
    delete [] scramMpData;
    delete [] scramMpData2;

    return testPassed;
}



/*------------------------------------------------------------------------------
**
**
*/
bool CSCScramblerFuncTest::scramInputWordWidth(int m_slot, UINT32 vecCnt, UINT32 startAdd, int testID)
{

    XferError 	trx_result;

    bool      	testPassed 	= true;
    bool     	cp_result 	= true;

    int      	mc_num 		= 0;
    int      	vmc_Page;

   csc::UINT32 scalar  	= 4;
   csc::UINT32 wordSizeBlk   	= vecCnt * 3;  						// size in word
   csc::UINT32 byteSizeBlk    = wordSizeBlk * scalar;  				// size in byte
   csc::UINT32 *pData       	= new csc::UINT32[byteSizeBlk];
   csc::UINT32 *recvData    	= new csc::UINT32[byteSizeBlk];
   csc::UINT32 *stoPat       	= new csc::UINT32[byteSizeBlk];               	// to store DCM readback
   csc::UINT32 *pExpect     	= new csc::UINT32[byteSizeBlk];               	// to store Expect received data

   memset( pData,    0, byteSizeBlk);
   memset( recvData, 0, byteSizeBlk);
   memset( stoPat,   0, byteSizeBlk);
   memset( pExpect,  0, byteSizeBlk);


     //  BEGIN SETTING UP SCRAM PARAMETER

    int 	patNumber1	= 0;
    int		patNumber2	= 0;

    int  	scramStartIdx 	= 0;
    int 	scramEndIdx   	= 31;

    UINT32 	scramPENA  	= 0xFFFFFFFF;             // SCRAM1 ENABLE VALUE
    UINT32 	scramPENA2  	= 0xFFFFFFFF;             // SCRAM2 ENABLE VALUE


    int 	testMode        = BITMAP;

    int 	cnt1            = 0;                      // used to generate offset in mapmem
    int 	cnt2            = 0;


    const unsigned int	maxscramWidth  	= 64;
    CSC::Services::DCMScramblWdth scramInWidth 	= CSC::Services::DCM_SCRAMBL_64BIT;
    UINT32          dispScramInWdth= 64;
    unsigned int 	group		= 32;

    int 		testNumber 	= 8;

    UINT32		testPat		= 0xFFFFFFFF;
    UINT32		mask1 		= 0xFFFFFFFF;

    UINT32 	*scramMpData 	= new csc::UINT32[maxscramWidth + 1];
    UINT32 	*scramMpData2 	= new csc::UINT32[maxscramWidth + 1];

    for (mc_num = 0; mc_num < 2; mc_num++) {

       if (mc_num == 0) {
       	 vmc_Page = 0x8;
       } else
       if (mc_num == 1) {
         vmc_Page = 0x9;
       }

       m_dcmMemPtr->vmcDcmFillMemoryAllOne( vmc_Page, startAdd, vecCnt );

       for (int idx = 0; idx <  testNumber; idx++)
       {

	  switch (idx) {
             case 0:
             dispScramInWdth= 64;
             scramInWidth   = CSC::Services::DCM_SCRAMBL_64BIT;
	  	     //scramInWidth 	= 64;           // setup1 to connect lower 32 bit input to output
		     patNumber1  	= 0;
		     patNumber2    	= patNumber1;
		     cnt1        	= 0;
		     cnt2		= cnt1;
		     testPat		= 0xFFFFFFFF;
		     mask1 		= 0xFFFFFFFF;
		     break;
             case 1:
             dispScramInWdth= 64;
             scramInWidth   = CSC::Services::DCM_SCRAMBL_64BIT;
	  	     //scramInWidth 	= 64;          // setup2 to connect upper 32 bit input to output
		     patNumber1  	= 2;
		     patNumber2 	= 3;
		     cnt1        	= 32;
		     cnt2 		= 16;
		     testPat		= 0xFFFFFFFF;
		     mask1 		= 0xFFFFFFFF;
		     break;
             case 2:
             dispScramInWdth= 48;
             scramInWidth   = CSC::Services::DCM_SCRAMBL_48BIT;
	  	     //scramInWidth 	= 48;		 // setup1 to connect lower 32 bit input to output
		     patNumber1  	= 0;
		     patNumber2 	= patNumber1;
		     cnt1        	= 0;
		     cnt2		= cnt1;
		     testPat		= 0xFFFFFFFF;
		     mask1 		= 0xFFFFFFFF;
		     break;

             case 3:
             dispScramInWdth= 48;
             scramInWidth   = CSC::Services::DCM_SCRAMBL_48BIT;
	  	     //scramInWidth 	= 48;		// setup2 to connect upper 32 bit input to output
		     patNumber1  	= 2;
		     patNumber2 	= 2;
		     cnt1        	= 32;
		     cnt2 		= 32;
		     testPat		= 0xFFFFFFFF;
		     mask1		= 0xFFFF;
		     break;

             case 4:
             dispScramInWdth= 32;
             scramInWidth   = CSC::Services::DCM_SCRAMBL_32BIT;
	  	     //scramInWidth 	= 32;		// setup1 to connect lower 32 bit input to output
		     patNumber1  	= 0;
		     patNumber2 	= patNumber1;
		     cnt1        	= 0;
		     cnt2		= cnt1;
		     testPat		= 0xFFFFFFFF;
	             mask1		= 0xFFFFFFFF;
		     break;

             case 5:
             dispScramInWdth= 32;
             scramInWidth   = CSC::Services::DCM_SCRAMBL_32BIT;
	  	     //scramInWidth 	= 32;		// setup2 to connect upper 32 bit input to output
		     patNumber1  	= 2;
		     patNumber2 	= 2;
		     cnt1        	= 32;
		     cnt2 		= 32;
		     testPat 		= 0x00000000;

		     break;

             case 6:
             dispScramInWdth= 16;
             scramInWidth   = CSC::Services::DCM_SCRAMBL_16BIT;
	  	     //scramInWidth 	= 16;		// setup to connect lower 32 bit input to output
		     patNumber1  	= 0;
		     patNumber2 	= patNumber1;
		     cnt1        	= 0;
		     cnt2		= cnt1;
		     testPat 		= 0x0000FFFF;

		     break;

             case 7:
             scramInWidth   = CSC::Services::DCM_SCRAMBL_16BIT;
	  	     //scramInWidth 	= 16;		// setup to connect upper 32 bit input to output
		     patNumber1  	= 2;
		     patNumber2 	= 2;
		     cnt1        	= 32;
		     cnt2 		= 32;
		     testPat 		= 0x00000000;
		     break;

             default:
             dispScramInWdth= 64;
             scramInWidth   = CSC::Services::DCM_SCRAMBL_64BIT;
	  	     //scramInWidth 	= 64;           // setup1 to connect lower 32 bit input to output
		     patNumber1  	= 0;
		     patNumber2    	= patNumber1;
		     cnt1        	= 0;
		     cnt2		= cnt1;
		     testPat		= 0xFFFFFFFF;
		     mask1 		= 0xFFFFFFFF;
	             break;
	   }

	   // create_DCMpattern(stoPat, tPatMode, vecCnt );
	   generateExpectTestData (testMode, vecCnt, mask1, testPat, pExpect);

	   // reset scram state machine
	   m_pDCMScramble->DCM_Scram_Reset();

	  m_pDCMScramble->writeDCM_Scram_Mode_Width(scramInWidth);

	   // initialize memory block data
	   memset( scramMpData,  0, (maxscramWidth + 1) );  	// scram1 input range [63:0]
	   memset( scramMpData2, 0, (maxscramWidth + 1) );         // scram2 input range [95:48]
       stringstream so;

	  /*sout << "\n\nTESTING scrambler INPUT DATA WIDTH on slot:" << dec << m_slot << " VMC# " << mc_num << endl;
	  sout << "\nInput data width = " << dec << dispScramInWdth << "   ____________________________\n"  << endl;*/

	  if (idx%2 == 0) {
	    so << "Scram1 output map: straight "  << " To input: [31:0], ";
	    so << "Scram2 output map: straight "  << " To input: [79:48]";
	  } else {
	    so << "Scram1 output map: straight "  << " To input: [63:32], ";
	    so << "Scram2 output map: straight "  << " To input: [95:64]";
	  }

	  //m_DCInterface->LogMessage(1,sout);


	   // enable SCRAM0 , write SCRAM0 map memory,  read SCRAM0 map memory
	   m_pDCMScramble->writeDCM_SCRAM_PSB_ENABLE( scramPENA );
	   writeDCM_SCRAM_PSB_ENABLE2( scramPENA2 );                           // local function call

	   // create map data for writing to SCRAM1 & SCRAM2
	   generateScrambleMapMemoryData (patNumber1, cnt1, group,  scramMpData);

	   m_pDCMScramble->writeDCMScrambleMemory( scramStartIdx, scramEndIdx, scramMpData);

	   generateScrambleMapMemoryData (patNumber2, cnt2, group,  scramMpData2);
	   writeDCMScrambleMemory2( scramStartIdx, scramEndIdx, scramMpData2);

	   // EXECUTE THE TRANSFER AND DISPLAY RECEIVED DATA ON HOST


	   trx_result = m_TestXfer->runDCMXfer( testMode, startAdd, vecCnt, recvData, mc_num, 0, CAPTURE_ALL, 0 );

       int effTestID = testID + mc_num * 10000 + idx  * 1000;

       char buff[255] = "";
       sprintf(buff, "DCM Transfer of %u vector, width %u, %s ", vecCnt, dispScramInWdth, so.str().c_str()); // 32_to_64_porting
       m_DCInterface->m_dlog->DLog(effTestID, "", trx_result, 0, 0, U_INT, buff, DiagSupportLib::GetSlotNumber(), TR_NO_INT);

	   cp_result = compareTestResult(vecCnt, recvData, pExpect, effTestID + 10, "");

	   if (trx_result || !cp_result) {

              testPassed = false;
	      /*sout <<"\n DCM Transfer of %d vector has encounter an ERROR !!!: \n\n" << vecCnt << endl;
              m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);*/
	   }

       }   //  end if cnt

    }     // mc_num

    delete [] pData;
    delete [] recvData;
    delete [] stoPat;
    delete [] pExpect;
    delete [] scramMpData;
    delete [] scramMpData2;

    return testPassed;
}


/*------------------------------------------------------------------------------
**
**
*/

int
CSCScramblerFuncTest::dpin96MemDepthCheck ( )
{

  int depth_indx = 0;          // return 16 for 16M / 32 for 32M

  if ( m_dpin96CardImp->getVMemDepth ( ) == CSCCardImpBase::VM_32M )  depth_indx = 32;
  if ( m_dpin96CardImp->getVMemDepth ( ) == CSCCardImpBase::VM_16M )  depth_indx = 16;

  return depth_indx;

}

/*------------------------------------------------------------------------------
**
**  Notes:      Current FIRMWARE versus Software Matrix shows FIRMWARE requirement for
**       	Dpin96-32 are:  BI
**				IC
**				VMC  5.2.22 min.
**		Dpin96-16 are:  BI
**				IC
** 				VMC  4.5.7
**
**		At time of this software testing, Dpin96-32 VMC = 5.2.21 and
**						  Dpin96-16 VMC = 4.5.6
*/

bool
CSCScramblerFuncTest::fpgaRevCheck ( int memDepthIdx )
{
    if ( 0 == m_dpin96CardImp ) return false;

    if ( CSCTesterMode::getInstance()->isTesterOffLine ( ) )  return true;

    csc::UINT32 rev, cp_rev;
    csc::UINT32 ver, cp_ver;
    csc::UINT32 build, cp_build;

    m_dpin96CardImp->getMCVersion ( 0, rev, ver, build );

   /*sout <<"\n Current VMC FPGA Revision:  " << rev << "." << ver << "." << build << " \n" << endl;
   m_DCInterface->LogMessage(1,sout);*/

    string vmc ( "Vmc" );

    switch ( memDepthIdx ) {
      case 32:
         cp_rev   = 5;
	 cp_ver   = 2;
	 cp_build = 21;
	 break;
      case 16:
         cp_rev   = 4;
	 cp_ver   = 5;
	 cp_build = 6;
	 break;
      default:
         cp_rev   = 0;
	 cp_ver   = 0;
	 cp_build = 0;
         break;
    }


    CSCSFWVersion startOfVmcVersionWithMemCmds ( vmc, cp_rev, cp_ver, cp_build);
    CSCSFWVersion currentVmcVersion ( vmc, rev, ver, build );

    return (currentVmcVersion >= startOfVmcVersionWithMemCmds);

}

//------------------------------------------------------------------------------
//

teTaskResult
CSCScramblerFuncTest::runTest ( )
{

   // Test result flagss
   bool scramInWidth_Result 		= true;
   bool scramOutEnable_Result 		= true;
   bool scramOutEnable1_Result 		= true;
   bool scramOutMap1_Result 		= true;
   bool scramOutMap2_Result 		= true;

   // Test enable flags
   bool sramInWidth_teEnable 		= true;
   bool scramOutEnable_teEnable 	= true;
   bool scramOutEnable1_teEnable 	= true;
   bool scramOutMap1_teEnable 		= true;
   bool scramOutMap2_teEnable 		= true;

   csc::UINT32 vecCnt  	= 96;
   csc::UINT32 startAdd  	= 0;
   int           testID     = 0;

   bool testPassed	 = true;

   try {

     if  (fpgaRevCheck ( dpin96MemDepthCheck( ))  )    // check for the appropriate rev before start testing
     {


         init();

         // Scram input data width test range [63:0] increment by 16
	 if (sramInWidth_teEnable) {
            testID = 10;
            scramInWidth_Result = scramInputWordWidth(m_slot,
	    							         vecCnt, startAdd, testID);
	 }

         // Scram Enable test
	 if (scramOutEnable_teEnable) {
            testID = 20000;
            scramOutEnable_Result = scramOutEnable (m_slot,
	    							         vecCnt, startAdd, testID);
	 }

         // Scram Enable test
	 if (scramOutEnable1_teEnable) {
            testID = 30000;
            scramOutEnable1_Result = scramOutEnable1 (m_slot,
	    					       vecCnt, startAdd, testID);
	 }

	 // Scram Map test
	 if (scramOutMap1_teEnable) {
            testID = 110000;
            scramOutMap1_Result = scramOutMap1  (m_slot,
                                                 vecCnt, startAdd, testID);
	 }

	 // Scram Map test
	 if (scramOutMap2_teEnable) {
         testID = 120000;
         scramOutMap2_Result = scramOutMap2  (m_slot,
	    							vecCnt, startAdd, testID);
	 }

      }   // Fpga Rev support bitmap transfer
      else
      {
         sout << " !!! Current MC FPGA Firmware does not support Bitmap Transfer !!! " << endl;
	 m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
	 return keTR_NONE;				// if failed firmware check exit test and return test none
      }

    }
    catch (CSCErrorException  &e)  {
      cerr << e.getMessage().c_str();
      cerr << e.getInternalMessage().c_str();
    }
    catch (exception  &e)  {
      cerr << e.what() << endl;
    }
    catch ( ... ) {
        // cleanup ( );
        return keTR_ABORTED;
    }

    // summarize test result
    if (scramInWidth_Result && scramOutEnable_Result && scramOutEnable1_Result
    			    &&  scramOutMap1_Result  && scramOutMap2_Result    ) {
        testPassed = true;
    }
    else{
        testPassed = false;
    }

/*    ret = m_DCInterface->ReportMsrmntResult(
              (testPassed == true) ? keTR_PASSED : keTR_FAILED);
    if (ret == keCMD_STOP) {
       throw keTR_ABORTED;
    }
*/
	bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
	if (reset_pushed)
	{
		///<SPR_128061> In the original source (see above) "throw" statement is used
		return keTR_ABORTED;
		///</SPR_128061>
	}

    return (testPassed == true)? keTR_PASSED: keTR_FAILED;
}


