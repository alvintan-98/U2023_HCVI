#include <string>
//#include <strstream.h>
#include "EVm_PatternLoad.h"
#include "EVm_ChanMap.h"
#include "FxSqaCommon.h"
#include "TestExecApi.h"
#include "EVm_PatternInterface.hxx"

extern "C" TESTAPP_API void PatternInterfaceTest()
{
    char buff[512];
    EV_Pgid allPins = EVm_CreatePgid("all_pins");

	fx1->PatternUnloadAll();
	TestResult(0, "Empty has keep alive", !ev_GetMSDPatternHasKeepAlive());
	TestResult(0, "Empty has exec mode", ev_GetMSDPatternExecMode(0) == EVP_ExecuteNormal);

	
	EVm_SetPatternDir("/vobs/ltx_drivers/msd/QA/CadenceTest/cpp");
	fx1->PatternLoad("cpm_all_opcode");
	
	fx1->SetMasterClock(MSD_MCLK0, 50.0e6);
	for (int tsetIndex = 1; tsetIndex < 9; tsetIndex++) {
		char tsetName[8];
		sprintf(tsetName, "Time%d", tsetIndex);
		fx1->SetClock (tsetName, 200e-9, 100e-9);
		fx1->SetDrive (tsetName, allPins, MSD_DRVFMT_NRZ, 1e-9, 5e-9);
		
	}
	fx1->SelectPinClock(allPins, MSD_T0_CLK);

	fx1->BurstEnable("Label1");
	const char* lastLabel = ev_MSDPatternLastExecutedLabel();
	TestStr(0, "Last executed label 1", lastLabel, "Label1");
	
	fx1->BurstEnable("Label4");
	lastLabel = ev_MSDPatternLastExecutedLabel();
	TestStr(0, "Last executed label 1", lastLabel, "Label4");

	int numLabels = ev_GetMSDNumPatternLabels();
	TestInt(0, "Number of labels", numLabels, 3);

	const char labels[3][32] = {"Label1", "Label4" , "cpm_all_opcode"};
	const char* s;
	
	for (int ii = 0; ii < 3; ii++) {
		s = ev_GetMSDPatternLabel(ii);
		sprintf(buff, "Pattern label %d", ii);
		TestStr(0, buff, s, labels[ii]);
	}

	EV_Pgid pgid = ev_GetMSDUsedPins();
	MsdChannelIterator i(pgid);
    int numPins = pgid.NumPins();
	TestInt(0, "Number of used pins", numPins, 16);

	for (i.Start(); !i.Done(); i.Next()) {
		sprintf(buff, "Used channel list element %d", i.ChanIndex());
		TestInt(0, buff, i.Channel(), (i.Site() - 1) * 16 + 15 - i.PinIndex());
	}

	TestResult(0, "ev_GetMSDPatternBurstExecuted()", ev_GetMSDPatternBurstExecuted());
	ev_ClearMSDPatternBurstExecuted();
	TestResult(0, "ev_GetMSDPatternBurstExecuted() after clear", !ev_GetMSDPatternBurstExecuted());
	fx1->BurstEnable("Label1");
	TestResult(0, "ev_GetMSDPatternBurstExecuted() after burst", ev_GetMSDPatternBurstExecuted());

	const char opcodes[][16] = {"nop","lc1 10","lc2 20","lc3 30","lc4 40",
								"cond NZC4","endl4 .-1","cond NZC3","endl3 l3","cond NZC2",
								"endl2 l2","cond NZC1","endl1 l1","jmp next","nop",
								"cjmp .+1","nop","jsr subr","cjsr csubr","cond !F1",
								"cond F2","cond F3","cond GF","cond FAIL","cond SEQF",
								"jsri","cjsri",""};
	/*	const char args[][16] = {"","10","20","30","40",
							 "NZC4",".-1","NZC3","l3","NZC2",
							 "l2","NZC1","l1","next","",
							 ".+1","","subr","csubr","F1",
							 "F2","F3","GF","FAIL","SEQF",
							 "","",""};
	*/
	const char extUCode[][32] = {"T=Time1 A3=start W1=next", "T=Time2", "T=Time3", "T=Time4", "T=Time5",
								 "T=Time6", "T=Time7", "T=-", "T=Time8", "",
								 "", "","W1 = start T=Time1","","",
								 "","FLAG = {!GF, F1}", "", "", "",
								 "","","","","",
								 "","",""};

	const char tsets[][8] = {"Time1","Time2", "Time3", "Time4", "Time5",
							  "Time6", "Time7", "-", "Time8", "Time1",
							  "Time1", "Time1", "Time1", "Time1", "Time1",
							  "Time1", "Time1", "Time1", "Time1", "Time1",
							  "Time1", "Time1", "Time1", "Time1", "Time1",
							  "Time1", "Time1",""};

	int offset = 0;
	while (opcodes[offset][0]){
		s = ev_GetMSDPatternOpcode(offset);
		sprintf(buff, "Offset %d opcode", offset);
		TestStr(0, buff, s, opcodes[offset]);
		//		sprintf(buff, "Offset %d opcode arg", offset);
		//TestResult(0, buff, strstr(s, args[offset]));
		//printf("%s\n", s);

		sprintf(buff, "Offset %d ext microcode", offset);
		s = ev_GetMSDPatternExtMicrocode(offset);
		TestStrWS(0, buff, s, extUCode[offset]);

		sprintf(buff, "Offset %d tset", offset);
		s = ev_GetMSDPatternTSetName(offset);
		TestStr(0, buff, s, tsets[offset]);
		offset++;
    }
    
		//        
	
	fx1->PatternLoad("DPMSplit");
	const char opcodes2[64][16] = {"nop", "rpt 64", "rpt 10", "rpt 10", "rpt 10", "rpt 10", "rpt 10", "nop", "nop", "rpt 64", "rpt 2046", "rpt 1954", "rpt 20", "rpt 20", "rpt 20", "rpt 20", "nop", "rpt 2", "rpt 30", "rpt 30", "rpt 30", "rpt 30", "rpt 30", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 1356", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 2046", "rpt 1356", "rpt 30", "rpt 30", "rpt 30", "rpt 4", "rpt 70", "nop", "rpt 4", "rpt 50", "rpt 50", "rpt 50", "rpt 50"};
	int cpmAddresses[64] = {40, 41, -1, -1, -1, -1, -1, 43, 44, 45, -1, -1, -1, -1, -1, -1, 47, 48, 49, 50, 51, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 53, 54, 55, 56, 57, 58, -1, -1};
	int dpmAddresses[64] = {-1, -1, 88, 89, 90, 91, 92, -1, -1, -1, 93, 94, 95, 96, 97, 98, -1, -1, -1, -1, -1, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, -1, -1, -1, -1, -1, -1, 134, 135};
	const char tsets2[64][8] = {"Time1", "Time2", "Time1", "Time2", "Time1", "Time2", "Time1", "Time3", "Time3", "Time1", "Time2", "Time2", "Time1", "Time2", "Time1", "Time2", "Time3", "Time3", "Time2", "Time1", "Time2", "Time1", "Time2", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time1", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time2", "Time1", "Time2", "Time1", "Time3", "Time1", "Time3", "Time3", "Time1", "Time2", "Time1", "Time2"};

	int cpmAddr, dpmAddr;
	const char *tset;
	for (offset = 0; offset < 64; offset++) {
		sprintf(buff, "CPM/DPM split offset %d opcode", offset);
		s = ev_GetMSDPatternOpcode(offset);
		TestStrWS(0, buff, s, opcodes2[offset]);

		sprintf(buff, "CPM/DPM split offset %d tset", offset);
		tset = ev_GetMSDPatternTSetName(offset);
		TestStr(0, buff, tset, tsets2[offset]);
		
		ev_GetMSDPatternAddress(offset, &cpmAddr, &dpmAddr);
		sprintf(buff, "CPM/DPM split offset %d cpm addr", offset);
		TestInt(0, buff, cpmAddr, cpmAddresses[offset]);
		sprintf(buff, "CPM/DPM split offset %d dpm addr", offset);
		TestInt(0, buff, dpmAddr, dpmAddresses[offset]);
	}
	
	fx1->BurstEnable("cpm_all_opcode", "Label4");

	ev_GetMSDPatternLabelAddress("Label4", &cpmAddr, &dpmAddr);
	TestInt(0, "Label4 cpm address", cpmAddr, 22);
	TestInt(0, "Label4 dpm address", dpmAddr, -1);

	ev_GetMSDPatternLabelAddress("Label1", &cpmAddr, &dpmAddr);
	TestInt(0, "Label1 cpm address", cpmAddr, 13);
	TestInt(0, "Label1 dpm address", dpmAddr, -1);


	s = ev_GetMSDPatternLabelByOffset(13);
	TestStr(0, "Label at offset 13", s, "Label1");

	s = ev_GetMSDPatternLabelByOffset(14);
	TestStr(0, "Label at offset 14", s, "next");

	s = ev_GetMSDPatternLabelByOffset(22);
	TestStr(0, "Label at offset 22", s, "Label4");

	TestResult(0, "cpm_all_opcode.ds has keep alive", ev_GetMSDPatternHasKeepAlive());
	fx1->PatternCurrent("DPMSplit");
 	TestResult(0, "CPM/DPM has keep alive", !ev_GetMSDPatternHasKeepAlive());

 	TestResult(0, "CPM/DPM exec mode", ev_GetMSDPatternExecMode(0) == EVP_ExecuteNormal);

	fx1->PatternLoad("CPM_DVMBurstTest");
 	TestResult(0, "DVM exec mode", ev_GetMSDPatternExecMode(0) == EVP_ExecuteDVM);	
}
