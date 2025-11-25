#ifndef _REG_DUMP_H_
#define _REG_DUMP_H_

#include <string>

const short A_NEGATIVE_NUMBER = -1;
const short INVALID_CHANNEL_NUMBER = A_NEGATIVE_NUMBER;

typedef unsigned int RegPage;
const RegPage RegPage_NONE = A_NEGATIVE_NUMBER;
const RegPage RegPage_BI = 0x10;
const RegPage RegPage_ASICS = 0x1F;
const RegPage RegPage_MAX_COUNT = 2;


class IDumpReg
{
public:
    virtual ~IDumpReg() {}

	/*
	The function redirects the output data to the specified file. If no file path is specified, the data will be output in the console. If the file cannot be open, the message will be shown. By default the file will be rewritten after each dump command. This can be change with isAppend paremetr set to TRUE. The DumpRedirect function effects on all dump functions which have non-console output.
    */
    virtual bool setRedirectFile(
	    const std::string& filePath,
		bool isAppend   //FALSE by default
	) = 0;


	/*
	The function sets the board params wchi will be used by dump functions to identify board
	*/
    virtual bool setBoardParams(
        unsigned short module,
        unsigned short slot
	) = 0;

	/*
	The function sets output data params. The params effect only registers greater than 1-word(4 bytes or 32 bits) and
	output which is not redirected to file( This is safe and we won't get file overflows, because there is no DRAM, OMNI, HRAM and other memories currently implemented).
	The wordCount is number of max words per line,
	the lineCount is number of lines per output
	*/
    virtual bool setOutputParams(
		unsigned int wordCount,  //by default the value is 32
		unsigned int lineCount  //by default the number is 7
	) = 0;

	/*
	The function sets page(s) number which will be used by dump functions to identify MCFPGA or OMNI page
	*/
    virtual void setPage(
       RegPage page   //RegPaging_BOTH by default
	) = 0;

	/*
	The function adds the channel(s) to be dumped for channle registers
	*/
    virtual bool addChannels(
       const std::string& channels   
	) = 0;
	
    /*
    The two functions to dump a single register by its address value or by its name. By default into the redirect file. If none is selected, an error message will be shown. Or by setting the isRedirect  to FALSE, on the screen. In that case of redirect, if no file is set, the error message will be displayed. If the register size is bigger then 1 word, the limited number of lines(see DumpSetOutputLineCount) will be output (either on the display or in the file). Each line will contain by default 7 of 32-bit words (see DumpSetOutputWordsCountPerLine )
	The register content should have
	    1) bitfield section(s) in binary format
		2) enable bit section(s) in binary format
		3) data in hexadecimal
	*/
	/*
	virtual void dump(
	    unsigned int address,
		bool isRedirect,
		unsigned int offset, //0 by default
		unsigned int length //0xFFFFFFFFF by default		

	) = 0;
	*/
		
	virtual void dump(
	    const std::string& regName,
		bool isRedirect,
		unsigned int offset, //0 by default
		unsigned int length //0xFFFFFFFFF by default	

	) = 0;


    /*
    Dumps all registers of all pages of the set module-slot: setPage params won't have effect
	*/
	virtual void dumpBoard() = 0;

	/*
	The function dumps all register data of all boards into redirected file. If no file is set, prints error message.
	The setBoardParams and setPage params won't have effect
	*/
	virtual void dumpAll() = 0;

    virtual void dumpRawDRAM( unsigned int startVector, unsigned int vectorCount ) = 0;
	/*TODO: This interface tends to be extended: new methods dumpDRAM() dumpOMNI(), dumpHRAM() dump... memories will be introduced*/
};

#endif //REG_DUMP_H_
