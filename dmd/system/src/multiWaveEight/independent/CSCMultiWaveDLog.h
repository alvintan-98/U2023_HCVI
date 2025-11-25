 /******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       CSCMultiWaveDLog.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2006-02-21 13:26:17 +0100 (Tue, 21 Feb 2006) $
\version    1.0
\par        $Revision: 508 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef CSC_MULTI_WAVE_8_DLOG_H
#define CSC_MULTI_WAVE_8_DLOG_H

#include <stdio.h>
#include <vector>
#include <iostream>
#include <sstream>
#include <string>

#include "CSCMultiWaveSingletonManager.h"

#ifdef DEBUG_MODE      		// is set by bldd, not in the release version 
	#define MW_LOG_ENABLE  
#endif

namespace multiwave
{
	namespace extended
	{
		#ifdef MW_LOG_ENABLE
			#define MW_LOG 		*multiwave::extended::CSCMWDLogManager::getInstance()->dlog() << "MW_DLOG: "
			#define MW_LOG_END	multiwave::extended::CSCMWDLog::end;
		#else
			#define MW_LOG if(0) { *multiwave::extended::CSCMWDLogManager::getInstance()->dlog() << "MW_DLOG: "
			#define MW_LOG_END multiwave::extended::CSCMWDLog::end; }
		#endif
	
	  	class CSCMWDLog
		{
			public:		CSCMWDLog();
						virtual ~CSCMWDLog();

						virtual void setSeperator(std::string seperator);
						virtual void setTerminator(std::string terminator);
						
						typedef enum{}				CSCMWDLog_t;
						static CSCMWDLog_t 			end;			// global sentinel
						                                  
						virtual CSCMWDLog& operator<<(bool v);	
						virtual CSCMWDLog& operator<<(char v);	
						virtual CSCMWDLog& operator<<(short v);
						virtual CSCMWDLog& operator<<(int v);
						virtual CSCMWDLog& operator<<(long v);
						
						virtual CSCMWDLog& operator<<(unsigned char v);
						virtual CSCMWDLog& operator<<(unsigned short v);
						virtual CSCMWDLog& operator<<(unsigned int v);
						virtual CSCMWDLog& operator<<(unsigned long v);
												
						virtual CSCMWDLog& operator<<(const char *v);
						virtual CSCMWDLog& operator<<(std::string v);
						virtual CSCMWDLog& operator<<(void *v);
						virtual CSCMWDLog& operator<<(double v);
						virtual CSCMWDLog& operator<<(long double v);
						virtual CSCMWDLog& operator<<(CSCMWDLog_t&);
			private:
						std::string m_content;
						std::string m_seperator;
						std::string m_terminator;
						
						template <class C_INPUT_TYPE> class x2o
						{
							public:	static std::string c(C_INPUT_TYPE &v)
									{
										std::ostringstream o;
										o << v;
										return o.str();
									}
						};
		};
		
		class CSCMWDlogDummy : public CSCMWDLog
		{
			public:		CSCMWDlogDummy();
						virtual ~CSCMWDlogDummy();

						void setSeperator(std::string seperator);
						void setTerminator(std::string terminator);
						
						CSCMWDlogDummy& operator<<(bool v);	
						CSCMWDlogDummy& operator<<(char v);	
						CSCMWDlogDummy& operator<<(short v);
						CSCMWDlogDummy& operator<<(int v);
						CSCMWDlogDummy& operator<<(long v);
						
						CSCMWDlogDummy& operator<<(unsigned char v);
						CSCMWDlogDummy& operator<<(unsigned short v);
						CSCMWDlogDummy& operator<<(unsigned int v);
						CSCMWDlogDummy& operator<<(unsigned long v);
						
						CSCMWDlogDummy& operator<<(const char *v);
						CSCMWDlogDummy& operator<<(std::string v);
						CSCMWDlogDummy& operator<<(void *v);
						CSCMWDlogDummy& operator<<(double v);
						CSCMWDlogDummy& operator<<(long double v);
						CSCMWDlogDummy& operator<<(CSCMWDLog_t&);
		};  
		
		class CSCMWDLogManager : public singeltonAbstract
		{
			public:
					~CSCMWDLogManager();
					static CSCMWDLogManager *getInstance();	
					
					void forbid();
					void permit();
					
					bool isPermit();
					
					CSCMWDLog *dlog();
					
			private:
			
					bool m_permit;
			
					CSCMWDLogManager();
					static CSCMWDLogManager *m_instance;
					
					CSCMWDLog *m_dlog;
		};
	};
};

#endif

