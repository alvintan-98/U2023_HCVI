#ifndef _REG_SIM_MANAGER_DUMP_PARAMS_H_
#define _REG_SIM_MANAGER_DUMP_PARAMS_H_

#include <string>
#include <vector>
#include "CSCRegDump.h"

/**********************************************************************/
class CSCRegSimManagerDumpParams
{
public:
	CSCRegSimManagerDumpParams();
	
	~CSCRegSimManagerDumpParams();
	
    bool setRedirectFile(
	    const std::string& filePath,
		bool isAppend  = false
    );

	bool openRedirectFile( std::ofstream& fout  );
	bool closeRedirectFile(  std::ofstream& fout );

	bool setBoardID(
        unsigned short boardID
        
	);
	
	bool setBoardParams(
        unsigned short module,
        unsigned short slot
	);


    bool setOutputParams(
		unsigned int wordCount,
		unsigned int lineCount
	);


    void setPage( RegPage page );
	
	bool addChannels(
        const std::string& channelList
	);
	
	void AddAllChannels();
	
	void AddInvalidChannelNum();
    
    void ClearChannels();

    unsigned short getBoardID()const;    
    
    unsigned int getWordCount()const;

    unsigned int getLineCount()const;
	
    RegPage getPage()const;
   
private:		
		std::string	m_redirectFile;
		bool m_isFileAppend;
			
		RegPage m_dumpPage;
		
		unsigned short m_dumpModule;
		unsigned short m_dumpSlot;
		unsigned short m_dumpBoardID;
		
		unsigned int m_dumpWordCount;
	 	unsigned int m_dumpLineCount;
		
		std::vector<short> m_channelList;
		
		
};
/**********************************************************************/
#endif //_REG_SIM_MANAGER_DUMP_PARAMS_H_
