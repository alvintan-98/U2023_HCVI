#include <bitset>

#include "CSCRegSimRegister.h"

using namespace std;
using namespace csc;

/*
Define a global default register dumper class instance
*/
DefaultRegisterDumper DefaultRegisterDumper::m_instance;

const DefaultRegisterDumper& DefaultRegisterDumper::getInstance()
{
    SKIP_DATAMAP_NOTUSED_WARNING;
    
    return m_instance;
}

void DefaultRegisterDumper::dump(
	IN Register& reg,
	OUT std::ostream& outStream,
	IN RegPage page,
	IN csc::UINT32 offset,
	IN csc::UINT32 length,
	IN unsigned int wordsPerLine,
	IN unsigned int maxLineCount
)
{
	
/*
Dump register data starting from offset.

    If register has bit-fields, output each bit-field separately on a single line in binary mode;
    If register channel type, display data for given channel(s) //Iterate on all given channels
*/
    int size = reg.getAttribute().getDescExt().getDesc().size;
 
	//Print Register General INfo
    outStream << "REGISTER NAME: " << reg.getAttribute().getDescExt().getDesc().name << endl;
    //TODO: print the string for setion
    //outStream << "CLASS: " << reg.getAttribute().getDescExt().getDesc().section << endl;
    outStream << "ADDRESS: " << "0x" << uppercase <<hex<<reg.getAttribute().getDescExt().getDesc().address <<dec<< endl;
    outStream << "MASK: " << "0x" << hex << uppercase <<reg.getAttribute().getDescExt().getDesc().mask <<dec<<endl;
    outStream << "ACCESS: ";
    //TODO: Check the the R/W options
    outStream <<( reg.getAttribute().getDescExt().getDesc().r_only ? "" : "R" );
    outStream << ( reg.getAttribute().getDescExt().getDesc().w_only ? "" : "W" )<< endl;
    outStream << "SIZE: " << size << endl;
    outStream << "CHANNEL: ";
    outStream << (reg.getAttribute().getDescExt().getDesc().chnl  ? "YES" : "NO" ) << endl<<endl;
		 
	outStream << "DATA: ";

    if(reg.getAttribute().getDescExt().getDesc().chnl  )
    {
 	    //outStream << "Skipped" << endl << endl << endl;
 	   // return;
    }		
	
	csc::UINT32* pData;
	csc::UINT32 dataCount;	
	csc::UINT32 outputDataCount;
	ChipType chipType;
    ChipId chipId;
    
	std::vector<short> channelList;
	RegSimManager::GetChipParams( page, chipType, chipId );
	
	channelList = reg.getQualChannels();
		
	if(channelList.size() == 0)
	{
		channelList.push_back(-1);
	}	
		
	for( unsigned int i = 0; i < channelList.size(); ++i)
	{
		if( false == reg.getDataByChipId( 
                            chipId,
                            offset,
                            channelList[i],
                            pData,
                            dataCount  
                        )
			)
		{
			cout << "Could not read data" << endl;;
			return;
		}
		
		outputDataCount = ( length < dataCount) ? length : dataCount;
			
		unsigned int line_count = 0;
		
		for( unsigned int j = 0; 
			 j < outputDataCount; 
			 j++ )
		{
				if( line_count > maxLineCount)
				{
					break;
				}
				
				if( j%wordsPerLine == 0 )
				{	
					if( line_count > 0 )
					{
						outStream << endl;
					}	
					outStream <<"\t";
					line_count++;					
				}
				else
				{
					outStream << " ";
				}
							
				outStream << "0x" <<uppercase << hex << setfill ('0') << setw(8) << *pData << dec;
				pData++;
			
		}	
	}		
	
	//Print BitFIled section
	std::vector<const RegisterDescExt* > bitFields;
	bitFields = reg.getAttribute().getBitFields();
	
	if(!bitFields.empty())
	{
        outStream << "Bit Fileds:" <<endl; 
	    std::vector<const RegisterDescExt* >::const_iterator iter;
	
        for(iter = bitFields.begin(); iter != bitFields.end(); ++iter )
	     {
           //outStream << "  Mask =" <<showbase<< hex<<(*iter)->mask << dec<<endl;
           outStream << " Bit(s): " << bitset<32>((*iter)->mask);
           outStream << "  " << (*iter)->name <<endl;
           //TODO: DATA for BitField
        }
    }	
	//Write Enable bit section
    std::vector<const WriteEnableBitData*> writeEnableBits;
    //writeEnableBits = reg.getAttribute().getDescExt().getEnableBitsData();
  
	if( !writeEnableBits.empty() )
	{
        std::vector<const WriteEnableBitData* >::const_iterator iter1;
  	    for(iter1 = writeEnableBits.begin(); iter1 != writeEnableBits.end(); ++iter1 )
        {
            outStream << "Write Enable Bit =" << (**iter1).m_enableBitNumber<< " wBits[" << (**iter1).m_enabledBitStart << ", " << (**iter1).m_enabledBitEnd << "]" << endl;
        }
	}
	
	
	outStream <<endl<<endl;
}
