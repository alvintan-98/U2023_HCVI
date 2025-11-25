/**********************************************************************
     Created:   Ted Johns
     Module:    FX1_EVe_SerdesWaveform.cxx
     Description:
     History:
***********************************************************************/
#include <etic/EVe_SerdesWaveform.hxx>

#ifdef TPA
#include <etic/FX1_EVe_SerdesUtilities.hxx>
#include "include/evHsioIterators.hxx"
#endif

#if TPA

void EVe_SerdesWaveform::LoadPatternData()
{ 
  
  int section_size = 0;
  int read_data_index = 0;
  bool isFirstWrite = false;

  int32 addr; 
   
  ev_SiteIterator sIter( cxt->ActiveSites );
  int num_active_sites = cxt->ActiveSites.NumberOfSites();
  int first_site = sIter.Start();
  
  int current_site = ( isMultiArray ) ?  first_site : -1; 
         
  evHsioIterator rxItr(PinDef, evHsioIterator::ev_hsio_chan_grp_2_rx);
  bool isTxPins = ( rxItr.Start() == TR_NULL_PIN ) ? true : false ;
    
  do{   
    read_data_index = ReadDataIndex;  // set read index since previous loop could modify
    int data_read = 0;                      // count of vector data words found in the FIFO
    // Wait for the section size while checking for reset
      
    while ((!ev_tpa_pause_flag && !abort_load) && data_read < 1) 
    {
      if (read_data_index < WriteDataIndex)
      {  // read one word
          read_data_index++;
          data_read++;
      }
    }                       
    if (ev_tpa_pause_flag || abort_load) break;

    section_size = DataBuffer[ReadDataIndex % DATA_BUFFER_SIZE];      
    ReadDataIndex = read_data_index;
          
    if (section_size > 0) 
    {
      // read the data for this section from the buffer
      data_read = 0;
      // Wait for the section data while checking for reset
      while ((!ev_tpa_pause_flag && !abort_load) && data_read < section_size)
      {
         if (read_data_index < WriteDataIndex) 
         {  // read one word 
            read_data_index++;
            data_read++;
         }
      }     
      // Outside the while loop: At here data_read = section_size;
      if (ev_tpa_pause_flag || abort_load) break;
      
      // process the data for the seciton
      for (int data_index = ReadDataIndex; data_index < read_data_index; data_index++)
      {      
        if( false == isFirstWrite )
        {
          isFirstWrite = true;
          addr = loadAddr;              
           
        }       
        else
        {
	    addr = ( memoryType == HSIO_SDRAM ) ? ((current_site == first_site)? addr+1:addr) : -1;        
        }
                
        if( memoryType == HSIO_BRAM )                  
        {               
          if( isTxPins  )
          {
            loadTxBram( PinDef, DataBuffer[data_index % DATA_BUFFER_SIZE], addr, current_site);            
          }
          else
          {
            loadRxBram( PinDef, DataBuffer[data_index % DATA_BUFFER_SIZE], addr, current_site);
          }                               
        }
        else
        { 
          loadSdram(PinDef, DataBuffer[data_index % DATA_BUFFER_SIZE], addr, current_site);
        } 
        
        if( isMultiArray && num_active_sites > 1 )
	{
	    current_site = sIter.Next(); 
	    if(sIter.Done()) 
                current_site = sIter.Start();
	}                     
      }  
        
      ReadDataIndex = read_data_index;  // make room for another section of data to be sent from evtc.       
    } 
  
  }while (section_size > 0); 
}

void EVe_SerdesWaveform::Execute()
{
    LoadPatternData();
}  


/*

EVe_SerdesWaveformDCV

*/
void EVe_SerdesWaveformDCV::LoadDCVPatternData()
{ 
  int section_size = 0;
  int read_data_index = 0;
  boolean isFirstWrite = FALSE;
  int32 addr; 
  HSIO_SDRAM_TYPE mode;
    
  do{   
    read_data_index = ReadDataIndex;  // set read index since previous loop could modify
    int data_read = 0;                      // count of vector data words found in the FIFO
    // Wait for the section size while checking for reset
      
    while ((!ev_tpa_pause_flag && !abort_load) && data_read < 1)
    {
      if (read_data_index < WriteDataIndex)
      {  
         // read one word
         read_data_index++;
         data_read++;
      }
    }                   
    if (ev_tpa_pause_flag || abort_load) break;

    section_size = DataBuffer[ReadDataIndex % DATA_BUFFER_SIZE];
      
    ReadDataIndex = read_data_index;
          
    if (section_size > 0) 
    {
      // read the data for this section from the buffer
      data_read = 0;
      // Wait for the section data while checking for reset
      while ((!ev_tpa_pause_flag && !abort_load) && data_read < section_size) 
      {
         if (read_data_index < WriteDataIndex)
         {  // read one word 
           read_data_index++;
           data_read++;
         }
      }     
      // Outside the while loop: At here data_read = section_size;
      if (ev_tpa_pause_flag || abort_load) break;
        
      // process the data for the seciton
      for (int data_index = ReadDataIndex; data_index < read_data_index; data_index++)
      { 
        if( FALSE == isFirstWrite )
        {
          isFirstWrite = TRUE;
          addr = startLoadAddr;       
          if(FALSE == isBram )
          { 
            mode = ( Action == SEND) ? HSIO_SDRAM_DRV : ( (isCompare) ? HSIO_SDRAM_CMP : HSIO_SDRAM_ACQ ) ;
            configSdramByTch(tChannel, mode, addr);
          } 
        }       
        else
        {
          addr = -1;
        }               
        if( isBram )                  
        {           
          if( Action == SEND ) 
          {    
            loadTxBramByTch(tChannel,DataBuffer[data_index % DATA_BUFFER_SIZE], addr);  
          }
          else
          {
            loadRxBramByTch(tChannel,DataBuffer[data_index % DATA_BUFFER_SIZE], addr);
          }     
        }
        else
        {         
          loadSdramByTch(tChannel, DataBuffer[data_index % DATA_BUFFER_SIZE], addr);          
        } 
      }        
      ReadDataIndex = read_data_index;  // make room for another section of data to be sent from evtc.       
    } 
  
  }while (section_size > 0); 
}


void EVe_SerdesWaveformDCV::Execute()
{     
    LoadDCVPatternData();
}  
 

void EVe_SerdesWaveformCopy::Execute()
{
  int addr = destAddr;
  int rptCnt = repeatCnt;
  
  if( destMemType == HSIO_SDRAM )
  {
    evHsioIterator rxItr(pgId, evHsioIterator::ev_hsio_chan_grp_2_rx);
    HSIO_SDRAM_TYPE mode = ( ( rxItr.Start() == TR_NULL_PIN ) ) ? HSIO_SDRAM_DRV : HSIO_SDRAM_ACQ;
    configSdram( pgId, destAddr, mode );    
    
    if( srcMemType == HSIO_SDRAM )  
    {           
      while ( rptCnt > 0 )
      {
        copySdramWaveform( pgId, srcAddr, dataSize, addr);  
        addr += dataSize;
        rptCnt--;
      }         
    }       
  } 
}  
  
#endif          // #if define(TPA)

