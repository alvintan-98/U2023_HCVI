/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCardMux.h
\par        Project:
               Multiwave
\brief      mux
\author     Marten Wobst
\par        $Date: 2007-09-25 16:01:55 +0200 (Tue, 25 Sep 2007) $
\version    1.0
\par        $Revision: 2614 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_CARD_8_MUX_IMP_H
#define MULTIWAVE_CARD_8_MUX_IMP_H

// mw

#include "CSCMultiWaveEightParts.h"
#include "CSCMultiWaveEightCardRegister.h"

// dmd

#include "CscDmdApi.h"

// std

#include <vector>
#include <map>

class CSCMultiWaveEightCard; 

class CSCMultiWaveEightCardMux : public  CSCMultiWaveCardParts
{
	public:
				CSCMultiWaveEightCardMux(multiwave::CSCMultiWaveCardPartsParamter_t *);
				virtual ~CSCMultiWaveEightCardMux();
				
				// chan_type =  0 : Both ADC and DAC channels
				//           =  1 : ADC channels only
				//           = -1 : DAC channels only
				virtual void connect(csc::UINT32 signalId,CSC::DMD::CSCLinkPath path,CSC::DMD::CSCMuxPath mode, int chan_type=0);
				virtual void getConnection(csc::UINT32 channel,CSC::DMD::CSCLinkPath path,CSC::DMD::CSCMuxPath &mode);

				virtual void initRegister();
				virtual void init();
				std::string className() { return "CSCMultiWaveEightCardMux"; }

	protected:
					virtual void initRelaySetups();

		// sf save
	
				typedef std::map<CSC::DMD::CSCLinkPath,CSC::DMD::CSCMuxPath>	pathToMode_t;
				typedef std::map<csc::UINT32,pathToMode_t>						channelToPath_t;
	            typedef std::map<unsigned int,channelToPath_t>					boardChannelToPath_t;
				
				typedef pathToMode_t::iterator 		pathToModeIt_t;
				typedef channelToPath_t::iterator	channelToPathIt_t;
				
				static boardChannelToPath_t		*m_saveMux;
				
				// hw                                                             
				
	
				typedef enum
				{ 
					ADC_MUX, 
					DAC_MUX	
					
				} PartType_t;

				void connect(PartType_t type,CSC::DMD::CSCLinkPath path,CSC::DMD::CSCMuxPath mode);

				//void relayAccessOptimizer(opVector_t &);
		
				typedef struct 
				{
					bool							set;    	// clear / set
					multiwave::mw_register_t		adr;		// address
					csc::UINT32						value;		// value
					
				} CSCMultiWaveRelayOpData_t;
				
				class CSCMultiWaveRelayOp
				{
					public:	CSCMultiWaveRelayOp();
							CSCMultiWaveRelayOp(multiwave::mw_register_t adr,csc::UINT32 value,bool set);
							~CSCMultiWaveRelayOp();
							
							multiwave::mw_register_t getAddress();
							csc::UINT32 getValue();
							void setValue(csc::UINT32 value);
							bool isSet();
							
					private:
						
							CSCMultiWaveRelayOpData_t	m_data;
				};
				
				class CSCMultiWaveRelayOptimizer
				{
					typedef std::map<csc::UINT32,CSCMultiWaveRelayOp>	opMap_t;
					typedef opMap_t::iterator							opMapIt_t;
				
					private:
								opMap_t m_opMap;
								
								unsigned int m_in;
								unsigned int m_count;
					
					public:	  	CSCMultiWaveRelayOptimizer();
								~CSCMultiWaveRelayOptimizer();
								
								void insert(CSCMultiWaveRelayOp op);
								std::vector<CSCMultiWaveRelayOp*> getDataAsVector();
				};
	
				typedef std::map<CSC::DMD::CSCMuxPath,CSCMultiWaveRelayOptimizer>		pathOpMap_t;
				typedef std::map<CSC::DMD::CSCLinkPath,pathOpMap_t>						signalPathOpMap_t;
				typedef std::map<PartType_t,signalPathOpMap_t>							muxSingalPathOpMap_t;
				
				typedef pathOpMap_t::iterator			pathOpMapIt_t;
				typedef signalPathOpMap_t::iterator 	signalPathOpMapIt_t;
				typedef muxSingalPathOpMap_t::iterator	muxSingalPathOpMapIt_t;
				
				muxSingalPathOpMap_t    m_muxSingalPathOpMap;
};


#endif


