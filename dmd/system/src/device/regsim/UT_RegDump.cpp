#include <iostream>
#include "rt_common.h"
#include "dmd_addr.h"
#include "dmd_addr_impl.h"
#include "CSCRegSimManager.h"


using namespace std;

int main()
{ 	
    SKIP_DATAMAP_NOTUSED_WARNING;
    
    RegSimManager& regSimMgr = RegSimManager::getInstance();

	csc::UINT16 module;
	csc::UINT16 slot;

    std::string name;
	RegPage page;

   	
    module = 0;
    slot = 0;	
	regSimMgr.RegisterBoard( 
			csc::keInstrumentType_DPin96,
			module,
			slot
		);
	page = 0x4;
/*
    csc::UINT32 addr;
    csc::UINT32 changeData;
    csc::UINT32 retDataCount;     
    addr = 0xA001A0;
    addr =0xD00380;
    	
    addr = 0x814000;

	//addr = 0xA00620;


	
   	changeData = 0x1234;
	for(    unsigned short offset = 0;
                        offset < 3;
                        ++offset
                )
				
	{
		cout << hex << "Write DAta " << offset  <<"data = " << changeData << endl;
		retDataCount = regSimMgr.write( module, slot, addr + (offset << 2), &changeData, 1, page );
	
		//retDataCount = regSimMgr.write( module, slot, addr, &changeData, 1, page );
		if(retDataCount > 0)
		{
			cout << "Write Error" <<endl;
		}
	}	
	
	vector<csc::UINT32>::iterator iter;
	vector<csc::UINT32> addrVec;
	
	//regSimMgr.addChannels("-1");
	                
	//addrVec.push_back(0x000190);
	//addrVec.push_back(0xa00600);	
	//addrVec.push_back(0x000010);
	//addrVec.push_back(0xA00100);
	//addrVec.push_back(addr);
*/

/*
	regSimMgr.setPage( 0x0 );   
	
	for ( iter = addrVec.begin();
			iter != addrVec.end();
			++iter
			)    
	{   
		regSimMgr.dump( *iter,0,0,10);
	                  
	}	
*/   
 
	regSimMgr.setBoardParams(module,slot);
	regSimMgr.setRedirectFile("registers.txt",1);
    regSimMgr.setPage( 0x0 );
	regSimMgr.dump( "PG_SF_CLCT", 0, 0, 8);	    
    regSimMgr.dump( "PG_SF_BACK_DEL", 0, 0, 8);	
    regSimMgr.dump( "PG_ANC_ACML_OVFL", 0, 0, 8); 
    regSimMgr.dump( "PG_ERL_FF_REF", 0, 0, 8); 
    regSimMgr.dump( "PG_DEL_MX", 0, 0, 8); 
    regSimMgr.dump( "OM_PG_STRT", 0, 0, 8); 
    regSimMgr.dump( "PG_MD_LD_SEL", 0, 0, 8);
    regSimMgr.dump( "PG_MD_SET0", 0, 0, 8);

    //return 0;
    regSimMgr.setPage( 0x8 );
    regSimMgr.dump( "MC_CRC_FC", 0, 0, 8); 
    regSimMgr.dump( "VMC_STAT_FLG", 0, 0, 8);
    regSimMgr.dump( "VMC_VLC_CSR", 0, 0, 8); 
    regSimMgr.dump( "VMC_VLD_CSR", 0, 0, 8); 
    regSimMgr.dump( "VMC_VLD_PTR", 0, 0, 8); 

    
    regSimMgr.dumpBoard();
    
    
/*

	regSimMgr.setPage( RegPage_NONE );
	regSimMgr.dump( "BI_ADDR_PAGE_DBG", 0, 0, 1);		
   
    regSimMgr.dumpBoard();                   
*/ 	return 0;
                
}
                          
                           
                           
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            
                            


















