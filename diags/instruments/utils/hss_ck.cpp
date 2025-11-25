/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "DCVBase.h"

#include <stdio.h>
#include <unistd.h>
#include "hss_driver/eeio.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "config/xseries_config/StepBus3Hss.h"
using namespace LTXC;
//constants
const int array_len = 300;
const int all_hss_boxes_len = 256;

const WORD ALL_HSS_BOXES[] ={
	0x0,0x1,0x2,0x3,0x4,0x5,0x6,0x7,0x8,0x9,0xa,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0x1d,0x1e,0x1f,
	0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2a,0x2b,0x2c,0x2d,0x2e,0x2f,0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x3a,0x3b,0x3c,0x3d,0x3e,0x3f,
	0x40,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4a,0x4b,0x4c,0x4d,0x4e,0x4f,0x50,0x51,0x52,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x5a,0x5b,0x5c,0x5d,0x5e,0x5f,
	0x60,0x61,0x62,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x6a,0x6b,0x6c,0x6d,0x6e,0x6f,0x70,0x71,0x72,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7a,0x7b,0x7c,0x7d,0x7e,0x7f,
	0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8a,0x8b,0x8c,0x8d,0x8e,0x8f,0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9a,0x9b,0x9c,0x9d,0x9e,0x9f,
	0xa0,0xa1,0xa2,0xa3,0xa4,0xa5,0xa6,0xa7,0xa8,0xa9,0xaa,0xab,0xac,0xad,0xae,0xaf,0xb0,0xb1,0xb2,0xb3,0xb4,0xb5,0xb6,0xb7,0xb8,0xb9,0xba,0xbb,0xbc,0xbd,0xbe,0xbf,
	0xc0,0xc1,0xc2,0xc3,0xc4,0xc5,0xc6,0xc7,0xc8,0xc9,0xca,0xcb,0xcc,0xcd,0xce,0xcf,0xd0,0xd1,0xd2,0xd3,0xd4,0xd5,0xd6,0xd7,0xd8,0xd9,0xda,0xdb,0xdc,0xdd,0xde,0xdf,
	0xe0,0xe1,0xe2,0xe3,0xe4,0xe5,0xe6,0xe7,0xe8,0xe9,0xea,0xeb,0xec,0xed,0xee,0xef,0x100,0x110,0x120,0x130,0x140,0x150,0x160,0x170,0x180,0x190,0x1a0,0x1b0,0x1c0,0x1d0,0x1e0,0x1f0
};

const unsigned short HSS_PCI8_CMD_REG       = 0;
const unsigned short HSS_PCI8_STAT_REG      = 3;
const unsigned short HSS_PCI8_STAT_POL_REG  = 4;
const unsigned short HSS_PCI8_CONFIG1_REG   = 0x0F;
const unsigned short HSS_PCI8_TLK_ENB_REG   = 0x3C;
const unsigned short HSS_PCI8_TLK_SETUP_1_0 = 0x3E;
const unsigned short HSS_PCI8_TLK_SETUP_3_2 = 0x3F;
const unsigned short HSS_PCI8_BOARD_ID_REG  = 0x7F;

const unsigned short HSS_PCI32_MAIN_STS_REG  = 0x00;
const unsigned short HSS_PCI32_MAIN_CTRL_REG = 0x04;
const unsigned short HSS_PCI32_INTERPT_REG   = 0x08;
const unsigned short HSS_PCI32_INTERPT_REG_POP = 0x18;
const unsigned short HSS_PCI32_LAST_PEEK_REG = 0x0c;

const unsigned short HSS_BCSR_CTRL_STS 			 = 0;
const unsigned short HSS_BCMD_REG0               = 0x00;
const unsigned short HSS_BCMD_READONLY_76543210  = 0x04;
const unsigned short HSS_BCMD_REG8               = 0x08;
const unsigned short HSS_BCMD_BLOCK_CNTR         = 0x0C;
const unsigned short HSS_BCMD_XOFF_XON_LIMITS    = 0x10;
const unsigned short HSS_BCMD_ISPD_RDWAIT        = 0x14;
const unsigned short HSS_BCMD_INC_BLK_CNTR       = 0x18;
const unsigned short HSS_BCMD_BLKWR_CHECKSUM     = 0x1C;

const unsigned short HSS_SLAVE_TEST16_INT_REG    = 0x00;
const unsigned short HSS_SLAVE_TEST16_EXT_REG    = 0x02;
const unsigned short HSS_SLAVE_TEST32_REG        = 0x04;
const unsigned short HSS_SLAVE_READONLY_DCBA3210 = 0x08;
const unsigned short HSS_SLAVE_MEM_ADDR_COUNTER  = 0x10;
const unsigned short HSS_SLAVE_BLOCK_CNTR        = 0x14;
const unsigned short HSS_SLAVE_READ_WAITSTATES   = 0x20;
const unsigned short HSS_SLAVE_INC_BLOCK_CNTR    = 0x24;
const unsigned short HSS_SLAVE_BLKWR_CHECKSUM    = 0x28;
const unsigned short HSS_SLAVE_MEM_DATAPORT      = 0x30;

const unsigned short HSS_PEEK_POKE_SUN_SWAP = 0x10;
const unsigned short HSS_DMA_SUN_SWAP       = 0x9;

const unsigned short HSS_PCI_MAX_PORTS = 4;

const int BLEN = 32*1024;// 256K max for now!!!
const int NUM_TAGS = 4;
const int RAMP_OFFSET = 0x0;
BOOL USING_CPU = TRUE;
BOOL TEST_SRAM = FALSE;
//
//Global names
namespace
{
	int results_arr[1024][20];
	std::string box_names[1024];
};

DiagRegistry HSS_Registry[]
= {
   // Title                     First  Last+1
   // -----------------------   -----  ------
   { "HSS Check",      2000001,      2000100 }, // empty range disables DLog()
   { "", 0, 0 } // Array terminator
};

using namespace std;

class UTILS_HSS_Check : public DCVBase
{
public :
	virtual void InitParams() { };
    virtual void TaskSetup() { };
    virtual void TaskCleanup(bool /*is_reset*/) { };
    virtual void DCVTaskExecute();
    virtual void UpdateCharParams() { };
};

UDSTASK_CLASS(UTILS_HSS_Check)

int SetHssPCI8( unsigned short chan, const unsigned short address, WORD toWord);
int SetHssPCI32( unsigned short chan, const unsigned short address, unsigned int toWord);
int SetHssSCMD( unsigned short chan, const unsigned short address, unsigned int toWord);
int SetHssSCMDW( unsigned short chan, const unsigned short address, WORD toWord);
int SetHssSCSR( unsigned short chan, const unsigned short address,unsigned int toWord);
int ReadHssReep(unsigned short chan, WORD eeprom_block, string &box_name);
int ReadHssRCMD(unsigned short chan, const unsigned short address,unsigned int &result);
int ReadHssRCMDW(unsigned short chan, const unsigned short address,WORD &result);
int ReadHssRCSR(unsigned short chan, const unsigned short address,unsigned int &result);
void w_gen_ramp(WORD *warray, int size);

void UTILS_HSS_Check::DCVTaskExecute()
{

	bool pass_flag = true;
	unsigned int blen;
	unsigned int first, last;
	int h, i, j, box_count;
	int pci_port;
	std::string box_routing_string[1024], pci_string,box_string;
	WORD possible_hss_boxes[array_len], hss_boxes_found[array_len]/*, hung_box_list[array_len]*/;
	unsigned int lwbak, lwbak1, lwbak2, sts, saved_csr;
	WORD box_no, hub_no, wbak1, wbak2;
	WORD warray[BLEN*2], wramp[BLEN*2], wsine[BLEN];
	unsigned int lwarray[BLEN], lwramp[BLEN], lwsine[BLEN];
	float  farray[BLEN*2];
	float  t1, t2, t3, t4, t5, t6;
	int tag1, tag2, tags[10];
	std::string box_ee[1024][4], bname;
	WORD test_result[1];
	BOOL Test_boolean = FALSE;
	int TestID = 0;
	char             tempMessage[256];
    m_dlog->useRegistry(HSS_Registry);
    m_dlog->DLogTestTitle("HSS Check");

    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || testerType != "Xseries")
        return;
    if (StepBus3Hss::checkForStepBus3())
        return;

    char const *devName1 = "/dev/edt0";

    if(access(devName1, F_OK))
    {
        printf("No HSS PCI device %s found, Halting\n", devName1);
        m_dlog->DLogFailMessage( -1, 0, 0, "", "");
        return;
    }
    else
      m_dlog->DLogPassMessage( -1, 0, 0, "", ""); // to clear a fail condition in PDB.

    // Re-initialize the PCI board's firmware by disabling and re-enabling it
	unsigned short chan = 0;
	SetHssPCI8( chan,HSS_PCI8_CMD_REG,(WORD)0);
    SetHssPCI8( chan,HSS_PCI8_CMD_REG,(WORD)8);

    // Restore the peek timeout value (cleared by the re-initialization)
    SetHssPCI32( chan,HSS_PCI32_MAIN_CTRL_REG,(unsigned int)0x000FF);

    // Enable all four of the pci cards TLK1501 ports, as well as set the Big endian peek/poke byte swapping bit
    SetHssPCI8( chan,HSS_PCI8_TLK_ENB_REG,(WORD)0x0F);

    // Make sure the byte swapping of the PCI fpga is configured for Big-Endian DMA Byte swapping operation
    SetHssPCI8( chan,HSS_PCI8_CONFIG1_REG,(WORD)0x0);



	   for (int i=0; i < array_len; i++)
	   {
		  hss_boxes_found[i] = 0xFFFF;
		  possible_hss_boxes[i] =0xFFFF;
		  //hung_box_list[i] =0xFFFF;
	   }

	  for(int i =0; i< all_hss_boxes_len; i++)
	  {
		possible_hss_boxes[i] = ALL_HSS_BOXES[i];
	  }

	  for(int i =0; i< 1024; i++)
	  {
		  box_names[i]= "";
		  for (int j= 0;j<4; j++)
		  {
			  box_ee[i][j] = "";
		  }
	  }
	  int hss_box_found_len = 0;
	  int hung_box_list_len = 0;
 	  for (int i = 0; i< array_len; i++)
 	  {
 		SetHssSCMD( possible_hss_boxes[i], HSS_BCMD_READONLY_76543210,(unsigned int)0x0);
 		ReadHssRCMD(possible_hss_boxes[i], HSS_BCMD_READONLY_76543210,lwbak1);
 		ReadHssRCSR(possible_hss_boxes[i], HSS_BCSR_CTRL_STS,lwbak2);
 		if (lwbak2!= 0xdeaddead)
 		{
 			hss_boxes_found[hss_box_found_len] = possible_hss_boxes[i];
 			hss_box_found_len++;
 			if (lwbak1!= 0x76543210)
 	 		{
 				//hung_box_list[hss_box_found_len] = possible_hss_boxes[i];
 				hung_box_list_len++;

 	 		}
		}
          }

 	  //m_dlog->printf("\nHSS Bus : HSS Box Inventory\n");

// 	    --Set_test_result (test_result[1],PASSED)
// 	    --Print_test_result (test_result,"HSS Bus Inventory")
 	   if (hss_box_found_len == 0)
 	   {
 	        Test_boolean = FALSE;
 	        printf("No HSS boxes found, Halting");
 	        return ;
 	   }
 	    else
 	        {
				Test_boolean = TRUE;
				printf("Found HSS Box Numbers %d",hss_boxes_found[0]);

				for( int i = 0; i< hss_box_found_len; i++)
				{
					ReadHssReep(hss_boxes_found[i],0, box_names[hss_boxes_found[i]]);
					// -- the first block of the EEPROM should contain the string "LTX EEPROM 1" (format # 1)
					if (box_names[hss_boxes_found[i]].find("LTX EEPROM 1") != std::string::npos)
					{
						ReadHssReep(hss_boxes_found[i],1, box_ee[hss_boxes_found[i]][0]);
						ReadHssReep(hss_boxes_found[i],2, box_ee[hss_boxes_found[i]][1]);
						ReadHssReep(hss_boxes_found[i],3, box_ee[hss_boxes_found[i]][2]);
						ReadHssReep(hss_boxes_found[i],4, box_ee[hss_boxes_found[i]][3]);
						box_names[hss_boxes_found[i]] = box_ee[hss_boxes_found[i]][0]+"-"+ box_ee[hss_boxes_found[i]][1]+"-"+box_ee[hss_boxes_found[i]][2]+"-"+box_ee[hss_boxes_found[i]][3];
					}
					else
						box_names[hss_boxes_found[i]] = "UN-IDENTIFIED";

				}
			   // end_for
 	      }
 	  // end_if
 		 TestID = m_dlog->getTestID();
  		 pass_flag &= m_dlog->DLog(TestID,"HSS Bus : ",Test_boolean,TRUE,TRUE,U_NULL,"HSS Box Inventory",0,0);


		// m_dlog->printf("\nHSS Bus : HSS Hung Boxes\n");
		 TestID++;
  		 pass_flag &= m_dlog->DLog(TestID,"HSS Bus : ",hung_box_list_len,0,0,U_NULL,"HSS Hung Boxes",0,0);

//////////////////////////////////////////////////////////////////
//		   if Test_list (hung_box_list) <> PASSED then
//		        println(stdout, "@nBox(es)", hung_box_list, " is/(are) non-responsive to BCMD type frames,")
//		        println(stdout, "excluding from the remaining tests.")
//		        hss_boxes_found = hss_boxes_found - hung_box_list
//		    end_if
///////////////////////////////////////////////////////////////

		 for(int i=0; i< 1024;i++)
		 {
			 box_routing_string[i] = "";
		 }
	    box_count=0;

	    m_dlog->printf("\nHSS Bus Cable Routing Summary:\n");
	    for( pci_port = 1; pci_port<= 4; pci_port++)
	    {
	        //  -- Enable each of the pci card's four ports and see which of initially found boxes
	        //  -- and determine where they are located.
	    	SetHssPCI8( 0, HSS_PCI8_TLK_ENB_REG,(WORD)(1 << (pci_port-1)));
	       	sprintf(tempMessage,"hss_pci:%d --",pci_port);
	       	pci_string = tempMessage;
	    	//  HUB is not supported
	    	//  if not hub_found then
	    	//  -- check for any boxes directly connected to the pci card

	             box_string = "---------------";

	             for(int i = 0;i< hss_box_found_len; i++)
	             {
	            	 ReadHssRCMD(hss_boxes_found[i], HSS_BCMD_READONLY_76543210,lwbak1);
	            	 ReadHssRCMD(hss_boxes_found[i], HSS_BCMD_READONLY_76543210,lwbak2);
	            	 if (lwbak1 == 0x76543210 && lwbak2 == 0x76543210 )
	            	 {
	                	 sprintf(tempMessage,"\n%s --------------- > hss_box%d (%s)\n",
	            				 pci_string.c_str(),
	            				 hss_boxes_found[i],
	            				 box_names[hss_boxes_found[i]].c_str()
	            				           );
	                     box_routing_string[hss_boxes_found[i]]= tempMessage;
	                     printf( box_routing_string[hss_boxes_found[i]].c_str());
	                     box_count = box_count + 1;
	            	 }
//	                 end_if
	             }
//	             end_for
	    }
	    SetHssPCI8( 0, HSS_PCI8_TLK_ENB_REG,(WORD)0x0F);//Re-enable all ports

//	    Define_integer_test_criteria ("HSS BOX Count Cross-Check",len(hss_boxes_found), len(hss_boxes_found), len(hss_boxes_found) , HEX)
//	     Define_uut_name (sprint("HSS BUS "))
	    if( box_count > hss_box_found_len)
	    {
	    	Test_boolean = FALSE;
            TestID++;
            pass_flag &= m_dlog->DLog(TestID,"HSS Bus : ",Test_boolean,TRUE,TRUE,U_NULL,"HSS BOX Count Cross-Check",0,0);

	        printf("\nDuplicated HSS Box numbers found during the bus probing process???");
	        printf(" Halting...\n");
	        return;
	    }
	     else
	    	 if (box_count < hss_box_found_len)
	    	  {
	    		 Test_boolean = FALSE;
	    		 TestID++;
	    		 pass_flag &= m_dlog->DLog(TestID,"HSS Bus : ",Test_boolean,TRUE,TRUE,U_NULL,"HSS BOX Count Cross-Check",0,0);
	    		// m_dlog->incrementTestID();
	    		 printf("\n%d  HSS Box(es) has/(have)'dropped-out@' during the bus probing process???", hss_box_found_len - box_count);
	    		 printf(" Halting...@n");
	    		 return;
	    	  }

//	      end_if
	     Test_boolean = TRUE;
	     TestID++;
	     pass_flag &= m_dlog->DLog(TestID,"HSS Bus : ",Test_boolean,TRUE,TRUE,U_NULL,"HSS BOX Count Cross-Check",0,0);

/////////////////////////////////////////////////////
//	     --println(stdout, "@nHSS BCSR Space Tests ")
////////////////////////////////////////////////////
	      for (int i = 0;i< hss_box_found_len;i++)
	      {
	    	  ReadHssRCSR(hss_boxes_found[i], HSS_BCSR_CTRL_STS,saved_csr);
	    	  SetHssSCSR( hss_boxes_found[i], HSS_BCSR_CTRL_STS,(unsigned int)0xAAAA0000);
	          ReadHssRCSR(hss_boxes_found[i], HSS_BCSR_CTRL_STS,lwbak);
	          //Define_lword_test_criteria ("HSS BCSR 32 bit peek/poke AAAA_0000 Test",0xAAAA_0000, 0xAAAA_0000, 0xAAAA_0000 , HEX)
	         // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	          //Test_lword(lwbak)
	          sprintf (tempMessage,"HSS Box %d HSS BCSR 32 bit peek/poke AAAA_0000 Test",hss_boxes_found[i]);
	          TestID++;
	          pass_flag &= m_dlog->DLog(TestID,0,0,lwbak,0xAAAA0000,0xAAAA0000,0xAAAA0000,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);


	          SetHssSCSR( hss_boxes_found[i], HSS_BCSR_CTRL_STS,(unsigned int)0x55550000);

	          ReadHssRCSR(hss_boxes_found[i], HSS_BCSR_CTRL_STS,lwbak);
	         // Define_lword_test_criteria ("HSS BCSR 32 bit peek/poke 5555_0000 Test",0x5555_0000, 0x5555_0000, 0x5555_0000 , HEX)
	         // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	         // Test_lword(lwbak)
	          sprintf (tempMessage,"HSS Box %d HSS BCSR 32 bit peek/poke 5555_0000 Test",hss_boxes_found[i]);
	          TestID++;
	          pass_flag &= m_dlog->DLog(TestID,0,0,lwbak,0x55550000,0x55550000,0x55550000,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);

	          SetHssSCSR( hss_boxes_found[i], HSS_BCSR_CTRL_STS,(unsigned int)(saved_csr & 0x00010000));//-- restore the MUX mode bit

	      }
	     //  end_for

	     // --println(stdout, "@nHSS BCMD Space peek/poke 32 bit Tests ")
	        for (int i = 0;i< hss_box_found_len;i++)
	        {
	        	SetHssSCMD( hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,(unsigned int)0xAAAAAAAA);
	        	ReadHssRCMD(hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,lwbak);

	           // Define_lword_test_criteria ("HSS BCMD 32 bit peek/poke AAAA_AAAA Test",0xAAAA_AAAA, 0xAAAA_AAAA, 0xAAAA_AAAA , HEX)
	           // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	           // Test_lword(lwbak)
	        	sprintf (tempMessage,"HSS Box %d HSS BCMD 32 bit peek/poke AAAA_AAAA Test",hss_boxes_found[i]);
	        	TestID ++;
	        	pass_flag &= m_dlog->DLog(TestID,0,0,lwbak,0xAAAAAAAA,0xAAAAAAAA,0xAAAAAAAA,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);


	        	SetHssSCMD( hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,(unsigned int)0x55555555);
	        	ReadHssRCMD(hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,lwbak);
	            //Define_lword_test_criteria ("HSS BCMD 32 bit peek/poke 5555_5555 Test",0x5555_5555, 0x5555_5555, 0x5555_5555 , HEX)
	           // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	            //Test_lword(lwbak)
	        	sprintf (tempMessage,"HSS Box %d HSS BCMD 32 bit peek/poke 5555_5555 Test",hss_boxes_found[i]);
	        	TestID ++;
	        	pass_flag &= m_dlog->DLog(TestID,0,0,lwbak,0x55555555,0x55555555,0x55555555,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);

	        }
	       // end_for
	      //  --println(stdout, "@nHSS BCMD Space peek/poke 16 bit Tests ")
	         for (int i = 0; i< hss_box_found_len;i++)
	         {
	        	 SetHssSCMDW( hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,(WORD)0xAAAA);
	        	 ReadHssRCMDW(hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,wbak1);
	             //Define_word_test_criteria ("HSS BCMD 16 bit peek/poke AAAA Test",0xAAAA, 0xAAAA, 0xAAAA, HEX)
	             //Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	             //Test_word(wbak1)
	        	 sprintf (tempMessage,"HSS Box %d HSS BCMD 16 bit peek/poke AAAA Test",hss_boxes_found[i]);
	        	 TestID ++;
	        	 pass_flag &= m_dlog->DLog(TestID,0,0,wbak1,0xAAAA,0xAAAA,0xAAAA,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX16,tempMessage);
	        	// m_dlog->incrementTestID();

	        	 SetHssSCMDW( hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,(WORD)0x5555);
		         ReadHssRCMDW(hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,wbak1);
	            // Define_word_test_criteria ("HSS BCMD 16 bit peek/poke 5555 Test",0x5555, 0x5555, 0x5555 , HEX)
	            // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	            // Test_word(wbak1)
		        sprintf (tempMessage,"HSS Box %d HSS BCMD 16 bit peek/poke 5555 Test",hss_boxes_found[i]);
	        	TestID++;
	        	pass_flag &= m_dlog->DLog(TestID,0,0,wbak1,0x5555,0x5555,0x5555,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX16,tempMessage);

	         }
	       //  end_for
	       //  --println(stdout, "@nGenerating Ramps of Length ", BLEN)

	         w_gen_ramp(wramp,BLEN);
	         for (int i=0; i< BLEN; i++)
	        	 farray[i]=(float)i;// farray[1:BLEN] = generate_ramp(BLEN, 0., float(BLEN-1))
			for (int i=0; i< BLEN; i++)
				lwramp[i] = (static_cast<unsigned int>(static_cast<int>(farray[i]))) & 0x7fff; // lwramp = float_to_lword(farray[1:BLEN],lword(log(float(BLEN))/log(2.)),float(BLEN-1))
	         blen = BLEN/2;
	         for (int i = 0;i< hss_box_found_len;i++)
	         {
	        	 for (int k=0; k<BLEN;k++ )
	        		 lwarray[k] = 0x3232;
	             for(int j =0; j< blen; j++)
	            	 SetHssSCMD( hss_boxes_found[i], HSS_BCMD_INC_BLK_CNTR,lwramp[j]);
	             SetHssSCMD( hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,(unsigned int)RAMP_OFFSET);
	             for(int j =0; j< blen; j++)
	            	 ReadHssRCMD(hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,lwarray[j]);
	             ReadHssRCMD(hss_boxes_found[i],  HSS_BCMD_BLOCK_CNTR,lwbak);
	            // Define_boolean_test_criteria ("HSS BCMD Block Read 32 bit transfer",true,PASS_FAIL)
	            // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	            // Test_boolean (lwarray[1:blen] == (lwramp[1:blen] + RAMP_OFFSET))
	             Test_boolean = TRUE;
	             for(int j=0; j< blen; j++)
	             {
	            	 if(lwarray[j] != (lwramp[j]+RAMP_OFFSET ))
	            		Test_boolean = FALSE;
	             }
	             sprintf (tempMessage,"HSS Box %d ",hss_boxes_found[i]);
	             TestID++;
	             pass_flag &= m_dlog->DLog(TestID,tempMessage,Test_boolean,TRUE,TRUE,U_NULL,"HSS BCMD Block Read 32 bit transfer",0,0);


	             //Define_lword_test_criteria ("HSS BCMD Block Read 32 first value",(RAMP_OFFSET + lwramp[1]), (RAMP_OFFSET + lwramp[1]), (RAMP_OFFSET + lwramp[1]) , HEX)
	             //Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	             //Test_lword(lwarray[1])
	             sprintf (tempMessage,"HSS Box %d HSS BCMD Block Read 32 first value",hss_boxes_found[i]);
	             TestID ++;
	             pass_flag &= m_dlog->DLog(TestID,0,0,lwarray[0],(RAMP_OFFSET + lwramp[0]),(RAMP_OFFSET + lwramp[0]),(RAMP_OFFSET + lwramp[0]),DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);
	            // m_dlog->incrementTestID();

	             //Define_lword_test_criteria ("HSS BCMD Block Read 32 last value",(RAMP_OFFSET + lwramp[blen]), (RAMP_OFFSET + lwramp[blen]), (RAMP_OFFSET + lwramp[blen]) , HEX)
	             //Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	             //Test_lword(lwarray[blen])
	             sprintf (tempMessage,"HSS Box %d HSS BCMD Block Read 32 last value",hss_boxes_found[i]);
	             TestID++;
	             pass_flag &= m_dlog->DLog(TestID,0,0,lwarray[blen-1],(RAMP_OFFSET + lwramp[blen-1]),(RAMP_OFFSET + lwramp[blen-1]),(RAMP_OFFSET + lwramp[blen-1]),DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);


	             // Define_lword_test_criteria ("HSS BCMD Block Read 32 ending count",(RAMP_OFFSET + blen), (RAMP_OFFSET + blen), (RAMP_OFFSET + blen) , HEX)
	             //Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	             //Test_lword(lwbak)
	             sprintf (tempMessage,"HSS Box %d HSS BCMD Block Read 32 ending count",hss_boxes_found[i]);
	             TestID++;
	             pass_flag &= m_dlog->DLog(TestID,0,0,lwbak,(RAMP_OFFSET + blen),(RAMP_OFFSET + blen),(RAMP_OFFSET + blen),DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);
	            // m_dlog->incrementTestID();
	          //   end_for
	         }
	         blen = BLEN;
	         for (int i = 0; i< hss_box_found_len;i++)
	         {
	        	 for (int k=0; k<BLEN*2;k++ )
	        	     warray[k] = 0x1616;
	              SetHssSCMD( hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,(unsigned int)RAMP_OFFSET);
	              for(int j =0; j< blen; j++)
	        	    ReadHssRCMDW(hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR, warray[j]);
	              ReadHssRCMD(hss_boxes_found[i],  HSS_BCMD_BLOCK_CNTR,lwbak);

	              //Define_boolean_test_criteria ("HSS BCMD Block Read 16 bit transfer",true,PASS_FAIL)
	              //Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	              //Test_boolean (warray[1:blen] == (wramp[1:blen] + RAMP_OFFSET))
	              Test_boolean = TRUE;
	              for(int j=0; j< blen; j++)
	              {
	            	  if(warray[j] != (warray[j]+RAMP_OFFSET ))
	            		  Test_boolean = FALSE;
	              }
	              sprintf (tempMessage,"HSS Box %d ",hss_boxes_found[i]);
	              TestID ++;
	              pass_flag &= m_dlog->DLog(TestID,tempMessage,Test_boolean,TRUE,TRUE,U_NULL,"HSS BCMD Block Read 16 bit transfer",0,0);



	             //Define_word_test_criteria ("HSS BCMD Block Read 16 first value",(RAMP_OFFSET + wramp[1]), (RAMP_OFFSET + wramp[1]), (RAMP_OFFSET + wramp[1]) , HEX)
	             // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	             // Test_word(warray[1])
	              sprintf (tempMessage,"HSS Box %d HSS BCMD Block Read 16 first value",hss_boxes_found[i]);
	              TestID++;
	              pass_flag &= m_dlog->DLog(TestID,0,0,wramp[0],(RAMP_OFFSET + wramp[0]),(RAMP_OFFSET + wramp[0]),(RAMP_OFFSET + wramp[0]),DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX16,tempMessage);



	             // Define_word_test_criteria ("HSS BCMD Block Read 16 last value",(RAMP_OFFSET + wramp[blen]), (RAMP_OFFSET + wramp[blen]), (RAMP_OFFSET + wramp[blen]) , HEX)
	             // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	              //Test_word(warray[blen])
	              sprintf (tempMessage,"HSS Box %d HSS BCMD Block Read 16 last value",hss_boxes_found[i]);
	              TestID++;
	              pass_flag &= m_dlog->DLog(TestID,0,0,warray[blen-1],(RAMP_OFFSET + wramp[blen-1]),(RAMP_OFFSET + wramp[blen-1]),(RAMP_OFFSET + wramp[blen-1]),DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX16,tempMessage);


	             // Define_lword_test_criteria ("HSS BCMD Block Read 16 ending count",(RAMP_OFFSET + blen), (RAMP_OFFSET + blen), (RAMP_OFFSET + blen) , HEX)
	             // Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	              //Test_lword(lwbak)
	              sprintf (tempMessage,"HSS Box %d HSS BCMD Block Read 16 ending count",hss_boxes_found[i]);
	              TestID++;
	              pass_flag &= m_dlog->DLog(TestID,0,0,lwbak,(RAMP_OFFSET + blen),(RAMP_OFFSET + blen),(RAMP_OFFSET + blen),DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX16,tempMessage);


	         // end_for
	         }
	         blen = 2*1024;
	         unsigned int sum =0;
	         // --println(stdout, "@nHSS BCMD Block", blen, " Write 32 bit Tests ")
	         for (int i=0; i< hss_box_found_len;i++)
	         {
	        	 SetHssSCMD( hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,(unsigned int)0);
	        	 SetHssSCMD( hss_boxes_found[i], HSS_BCMD_BLKWR_CHECKSUM,(unsigned int)0);
	        	 for(int j =0; j< blen; j++)
	        		 SetHssSCMD( hss_boxes_found[i], HSS_BCMD_INC_BLK_CNTR,(unsigned int)lwramp[j]);
	        	 ReadHssRCMD(hss_boxes_found[i],  HSS_BCMD_BLOCK_CNTR,lwbak1);
	        	 ReadHssRCMD(hss_boxes_found[i],  HSS_BCMD_BLKWR_CHECKSUM,lwbak2);
	        	// Define_lword_test_criteria ("HSS BCMD Block Write 32 bit Count",blen, blen, blen , HEX)
	        	// Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	        	// Test_lword(lwbak1)
	             sprintf (tempMessage,"HSS Box %d HSS BCMD Block Write 32 bit Count",hss_boxes_found[i]);
	             TestID ++;
	             pass_flag &= m_dlog->DLog(TestID,0,0,lwbak1,blen,blen,blen,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);


	             //Define_lword_test_criteria ("HSS BCMD Block Write 32 bit CheckSum", sum(lwramp[1:blen]), sum(lwramp[1:blen]), sum(lwramp[1:blen]), HEX)
	             //Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	             //Test_lword(lwbak2)
	             sprintf (tempMessage,"HSS Box %d HSS BCMD Block Write 32 bit CheckSum",hss_boxes_found[i]);
	             TestID++;

	             for (int j=0; j<blen; j++)
	            	 sum = sum + lwramp[j];

	             pass_flag &= m_dlog->DLog(TestID,0,0,lwbak2,sum,sum,sum,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);

	          // end_for
	         }
	         //--println(stdout, "@nHSS BCMD Block", blen, " Write 16 bit Tests ")
	         blen = 2*1024;
	         for (int i=0; i< hss_box_found_len;i++)
	         {
	        	 SetHssSCMD( hss_boxes_found[i], HSS_BCMD_BLOCK_CNTR,(unsigned int)0);
	        	 SetHssSCMD( hss_boxes_found[i], HSS_BCMD_BLKWR_CHECKSUM,(unsigned int)0);
	        	 for(int j =0; j< blen; j++)
	        		 SetHssSCMDW( hss_boxes_found[i],HSS_BCMD_INC_BLK_CNTR,wramp[j]);
	        	 sleep( 0.100); /*100 msecs*/
	        	 ReadHssRCMD(hss_boxes_found[i],  HSS_BCMD_BLOCK_CNTR,lwbak1);
	        	 ReadHssRCMD(hss_boxes_found[i],  HSS_BCMD_BLKWR_CHECKSUM,lwbak2);

	            //   Define_lword_test_criteria ("HSS BCMD Block Write 16 bit Count",blen, blen, blen , HEX)
	            //   Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	            //   Test_lword(lwbak1)
	             sprintf (tempMessage,"HSS Box %d HSS BCMD Block Write 16 bit Count",hss_boxes_found[i]);
	             TestID++;
	             pass_flag &= m_dlog->DLog(TestID,0,0,lwbak1,blen,blen,blen,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX16,tempMessage);


	            //   Define_lword_test_criteria ("HSS BCMD Block Write 16 bit CheckSum", sum(lwramp[1:blen] & 0xffff), sum(lwramp[1:blen] & 0xffff), sum(lwramp[1:blen] & 0xffff), HEX)
	            //   Define_uut_name (sprint("HSS Box ", hss_boxes_found[i]))
	            //   Test_lword(lwbak2)
	             sprintf (tempMessage,"HSS Box %d HSS BCMD Block Write 16 bit CheckSum",hss_boxes_found[i]);
	             TestID++;
	             sum =0;
	             for (int j=0; j<blen; j++)
	            	 sum = sum + (lwramp[j]& 0xffff);

	             pass_flag &= m_dlog->DLog(TestID,0,0,lwbak2,sum ,sum ,sum ,DCV::DLOG_SCALE_NONE,DCV::DLOG_UNIT_HEX32,tempMessage);

	         //  end_for
	         }

	         // Dlog to -1 slot so that SMC+ can log a timestamp and keep track of pass fail history.
	         // SMC+ will look at the status in the non-slot PDB file (non_slot.xml)
	         if (pass_flag)
	             m_dlog->DLogPassMessage( -1, 0, 0, "", "");
	         else
	             m_dlog->DLogFailMessage( -1, 0, 0, "", "");

}

static Core::RegisterBus *getBus(const char *name)
{
	static LTXC::Core::Instrument *ssbi(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(1));
	if (!ssbi)
		return 0;
	return ssbi->getBus().findRegisterBus(name);
}

int SetHssPCI8( unsigned short chan, const unsigned short address, WORD toWord)
{
	if (chan > 0x3ff)
		return FALSE;
	Core::RegisterBus *eBus(getBus("Edt8"));
	if(!eBus)
		return FALSE;
	Core::HwAccess reg;
	reg.setRegisterBus(*eBus);
	reg.write(address, toWord);
	return TRUE;
}

int SetHssPCI32( unsigned short chan, const unsigned short address, unsigned int toWord)
{
	if (chan > 0x3ff)
		return FALSE;
	Core::RegisterBus *eBus(getBus("Edt32"));
        if(!eBus)
                return FALSE;
        Core::HwAccess reg;
        reg.setRegisterBus(*eBus);
        reg.write(0xf00000 | (address & 0xfc), toWord);
	return TRUE;
}

int SetHssSCMD( unsigned short chan, const unsigned short address, unsigned int toWord)
{
	if (chan > 0x3ff)
		return FALSE;
        Core::RegisterBus *eBus(getBus("Edt32"));
        if(!eBus)
                return FALSE;
        Core::HwAccess reg;
        reg.setRegisterBus(*eBus);
        reg.write(0xf40000|(chan<<8)| (address & 0xfc), toWord);
	return TRUE;
}

int ReadHssReep(unsigned short chan, WORD eeprom_block, string &box_name)
{
	if (chan > 0x3ff)
		return FALSE;
	Core::RegisterBus *eBus(getBus("Edt32"));
        if(!eBus)
                return FALSE;
        Core::HwAccess reg;
        reg.setRegisterBus(*eBus);
 
	eeio eeprom(reg, 0xf40000|(chan<<8));
	unsigned char bytes[32];	
	eeprom.ReadBlock(eeprom_block*32,bytes);
        eeprom.ReadBlock(eeprom_block*32+16,bytes+16);
        unsigned int i,j;
        for(i=0,j=0;i<29;i++) j+=bytes[i];
        if(bytes[30]!=(j&0xff00)>>8) return FALSE;
        if(bytes[31]!=(j&0xff)) return FALSE;
        bytes[30]=0;

	box_name = (char*)bytes;
	return TRUE;
}

int ReadHssRCMD(unsigned short chan, const unsigned short address, unsigned int &result)
{
	if (chan > 0x3ff)
		return FALSE;
	Core::RegisterBus *eBus(getBus("Edt32"));
        if(!eBus)
                return FALSE;
        Core::HwAccess reg;
        reg.setRegisterBus(*eBus);
        result = reg.read(0xf40000|(chan<<8)| (address & 0xfc));
	return TRUE;
}

int ReadHssRCSR(unsigned short chan, const unsigned short address, unsigned int &result)
{
	if (chan > 0x3ff)
		return FALSE;
	Core::RegisterBus *eBus(getBus("Edt32"));
        if(!eBus)
                return FALSE;
        Core::HwAccess reg;
        reg.setRegisterBus(*eBus);
        result = reg.read(0xf80000|(chan<<8)| (address & 0xfc));
	return TRUE;
}
int SetHssSCMDW( unsigned short chan, const unsigned short address, WORD toWord)
{
	if (chan > 0x3ff)
		return FALSE;
	Core::RegisterBus *eBus(getBus("Edt16"));
        if(!eBus)
                return FALSE;
        Core::HwAccess reg;
        reg.setRegisterBus(*eBus);
        reg.write(0xf40000|(chan<<8)| (address & 0xfc), toWord);
	return TRUE;
}
int ReadHssRCMDW(unsigned short chan, const unsigned short address, WORD &result)
{
	if (chan > 0x3ff)
		return FALSE;
	Core::RegisterBus *eBus(getBus("Edt16"));
        if(!eBus)
                return FALSE;
        Core::HwAccess reg;
        reg.setRegisterBus(*eBus);
        result = reg.read(0xf40000|(chan<<8)| (address & 0xfc));
	return TRUE;
}
int SetHssSCSR( unsigned short chan, const unsigned short address,unsigned int toWord)
{
	if (chan > 0x3ff)
		return FALSE;
	Core::RegisterBus *eBus(getBus("Edt32"));
        if(!eBus)
                return FALSE;
        Core::HwAccess reg;
        reg.setRegisterBus(*eBus);
        reg.write(0xf80000|(chan<<8)| (address & 0xfc), toWord);
	return TRUE;
}

void w_gen_ramp(WORD *warray, int size)
{
    for(int index = 0;index< size; index++)
         warray[index] = (WORD)index;
}
