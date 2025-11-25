#ifndef _REG_SIM_DUMP_H_
#define _REG_SIM_DUMP_H_

#include "CSCRegSimManager.h"

/**********************************************************************/
//>>Dumper classes
/*
Interface for a single register dump. Each Register should support this interface
*/
class IDumpSingleReg
{
public:
        virtual ~IDumpSingleReg() {}

	virtual void dump(
		IN Register& reg,
		OUT std::ostream& outStream,
		IN RegPage page,
		IN csc::UINT32 offset,
		IN csc::UINT32 length,
		IN unsigned int wordsPerLine,
		IN unsigned int maxLineCount
	) = 0 ;
};


/*
The default implementation of dump for all registers.
If any register will require new dump format, a special class must be defined which should implement the IDumpSingleReg.
The single instance of that class need to be created and during the register construction, the address of that instance should be provided to the constructor.
*/
class DefaultRegisterDumper : public IDumpSingleReg //Singleton class
{
public:
    /*
	Dump register data starting from offset.
	If register has bit-fields, output each bit-field separately on a single line in binary mode;
	If register channel type, display data for given channel(s)
	*/
	void dump(
		IN Register& reg,
		OUT std::ostream& outStream,
		IN RegPage page,// = RegPage_NONE, //-1 by default
		IN csc::UINT32 offset,// = 0, //0 by default
		IN csc::UINT32 length,// = 0xFFFFFFFFF,//some max value by default
		IN unsigned int wordsPerLine,// = A_NEGATIVE_NUMBER, //-1 by default
		IN unsigned int maxLineCount// = A_NEGATIVE_NUMBER,  //-1 by default
	);

    static const DefaultRegisterDumper& getInstance();

private:
    //Singletone mechanism
	DefaultRegisterDumper(){}
	static DefaultRegisterDumper m_instance;
};

//<<Dumper classes
/**********************************************************************/
#endif //_REG_SIM_DUMP_H_
