// HSIO Diagnostic Pattern Loader Module

#include <rtts_stubs.h>
#include <HSIO_diagPatternLdr.hxx>
#include <diagFindFile.hxx>
#include <fstream>

using namespace std;

extern int UTL_GetFirstHsioResource();
extern int UTL_GetLastHsioResource();

HsioDiagPatternLoader* HsioDiagPatternLoader::instance = 0;
	
HsioDiagPatternLoader::HsioDiagPatternLoader()
	 : parser(0),
	 	 returnState(ERR_SUCCESS),
	 	 dummySeqList(0)
{
}

HsioDiagPatternLoader::~HsioDiagPatternLoader() 
{
	if (instance) 
	{
	 	DiagPatternParser::kill(); 
 		delete instance; 
 		instance = 0;
 	}
}
 	
typedef struct {
	bool isTx ;
	int tCh;
	int wordCount;
	int32* pDataArray;
	bool isBram;
	unsigned int loadAddr;

} hsioDataPacket ;
static hsioDataPacket packet ;

static diag_err_type_enum
txBramChan()
{
	int32* ptr = packet.pDataArray ;
	tr_write_int(STXBRIX, ~(packet.tCh), packet.loadAddr, 0 ) ;
	for(int i = 0 ; i < packet.wordCount ; i++ )
		tr_write_int(STXBRD, ~(packet.tCh), *ptr++, 0 ) ;
	return ERR_SUCCESS ;
}
static diag_err_type_enum
txSdramChan()
{
	int32* ptr = packet.pDataArray ;
	tr_write_int(SSDRIX, ~(packet.tCh), packet.loadAddr, 0 ) ;
	for(int i = 0 ; i < packet.wordCount ; i++ )
		tr_write_int(SSDRDA, ~(packet.tCh), *ptr++, 0 ) ;
	return ERR_SUCCESS ;

}
static diag_err_type_enum
rxBramChan()
{
	int32* ptr = packet.pDataArray ;
	tr_write_int(STXBRIX, ~(packet.tCh), packet.loadAddr, 0 ) ;
	for(int i = 0 ; i < packet.wordCount ; i++ )
		tr_write_int(SRXBRD, ~(packet.tCh), *ptr++, 0 ) ;
	return ERR_SUCCESS ;

}
static diag_err_type_enum
rxSdramChan()
{
	return txSdramChan() ;

}
static diag_err_type_enum
txHsioChan()
{
	if ( packet.isBram ) return txBramChan();
	else return txSdramChan();
}
static diag_err_type_enum
rxHsioChan()
{
	if ( packet.isBram ) return rxBramChan();
	else return rxSdramChan();
}
static diag_err_type_enum
dcvDataLoader()
{
	if ( packet.isTx  )
		return txHsioChan();
	else
		return rxHsioChan();
}

diag_err_type_enum 
HsioDiagPatternLoader::load(const char* name)
{
	diag_err_type_enum stat ;
	HsioPattern* hsioPattern;
	HsioPatternRow*	 hsioRow;
	int boardNum;
//	UTL_RESOURCE_MANAGER* utl = UTL_RESOURCE_MANAGER::instance();

	int numOfHsioInstrumentsInTester = ( UTL_GetLastHsioResource() -  UTL_GetFirstHsioResource() + 1 ) / HSIO_NUM_RESOURCE_PER_INSTRUMENT ;
	numOfHsioInstrumentsInTester -= 1 ; //board index 0-based
	name = removeLeadingWhiteSpace(name);
 	if(name && *name)
 	 	DiagPatternParser::kill();
 	ifstream ifile(name);
 	if(!ifile) {
 	 	fprintf(stdout, "*** Cannot open diagnostic file ***\n");
 	 	return ERR_PARSE_FILE;
 	}
 	delete dummySeqList; dummySeqList = new List;
	parser = DiagPatternParser::create(*dummySeqList);
	if(! parser->ParseFile( (char*) name)) {
		DiagPatternParser::kill();
		parser = 0;
		return ERR_PARSE_FILE;
	}
	HsioPatternListIterator hsioPatIt(parser->hsioPatList);
	//Iterate on all hsio_pattern blockes of file
	for (hsioPattern = hsioPatIt.startLoop(); hsioPattern; hsioPattern = hsioPatIt.nextNode()) {
		packet.isBram = (hsioPattern->type == HsioPattern::sTx || hsioPattern->type == HsioPattern::sRx) ? TRUE : FALSE;
		packet.isTx  = (hsioPattern->type == HsioPattern::sTx || hsioPattern->type == HsioPattern::dTx) ? TRUE : FALSE;
		//No load Address specified
		if(hsioPattern->loadAddr < 0 )
			continue;
		else
			packet.loadAddr = hsioPattern->loadAddr;

		int boardCount = ( hsioPattern->dupPins ) ? numOfHsioInstrumentsInTester : 0;
		boardNum = 0;
		//if DublicatePins is specified data will be duplicated to all present instruments
		while( boardNum <= boardCount) {
			//Iterate on all hsio lines/lanes
			for( int i = 0; i < hsioPattern->lineCount; i++ ) { //line is lane, really.
				// if( hsioPattern->lines[i] < 0 || hsioPattern->lines[i] > 7) continue;
				packet.tCh = hsioPattern->lines[i]*4 + UTL_GetFirstHsioResource() + ( (packet.isTx )?0:2 ) + boardNum*32; //add 2 if rx
#if 0
				if (utl->IsResourceInstalled(packet.tCh) ) 
#else
#endif
				{
					HsioPatRowListIterator hsioRowListIt(hsioPattern->rowList);
					packet.wordCount = hsioPattern->rowCount / 2  ;
					if ( !i && ( ( packet.wordCount%2 ) || ( packet.wordCount < 8 ) ) ) { 
						if ( packet.wordCount ) return ERR_INVALID_LOAD ; //allow 0
						else continue ; // if load count 0 nothing to do
					}
					packet.pDataArray = new int32[packet.wordCount]; // hsioPattern->rowCount];
					int32 twoSyms(0);
					int pDataArrayIdx = 0;
					for( hsioRow = hsioRowListIt.startLoop(); hsioRow; hsioRow = hsioRowListIt.nextNode() ) {
	 					if( hsioRow->GetVectorData(i) != -1){
	 						if( pDataArrayIdx % 2 ) {
								twoSyms  |=  ( hsioRow->GetVectorData(i) << 16 ) ;
								packet.pDataArray[pDataArrayIdx/2] = twoSyms  ;
	 						}
							else {
								twoSyms  = hsioRow->GetVectorData(i) ;
							}
							pDataArrayIdx++;
	 					}
	 				}
					stat = dcvDataLoader();
					if ( stat != ERR_SUCCESS ) return stat ;
					delete[] packet.pDataArray;
				}
			}
			boardNum++; 
		}
	}
	return returnState;
}
