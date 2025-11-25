#include <iostream>
#include <string>
#include <WinSock2.h>

#include "UnitTest.h"
#include "SMLMsg.h"
#include "SECS2MSG.h"

class TestAll : public Sapphire::SapLib::UnitTest
{
public:
	void Run();
private:	
	void mainTesting();
	void mainTesting2();
	void testingExceptions();
	void testingAgain();
	void testingValidateSML();
	void testingSML();	
	void process(SECS2MsgEncode& obj, SECS2ToSML& obj1);
	void process1(SECS2MsgEncode& obj, SECS2ToSML& obj1);
	void testingSECS2GetCount();
	void testingValidateSECS2();

};

void TestAll::Run()
{
	mainTesting();	
	mainTesting2();	
	testingExceptions();
	testingAgain();
	testingValidateSML();
	testingSML();
	testingSECS2GetCount();
	testingValidateSECS2();
}

void TestAll::process(SECS2MsgEncode& obj, SECS2ToSML& obj1)
{	
	int i = 0;
	UT_CONFIRM((int)obj1.getFunction() == 12);
	UT_CONFIRM((int)obj1.getStream() == 5);
	UT_CONFIRM((int)obj1.getW() == 1);
	
	UT_CONFIRM(SECS2Msg::validate(obj.getMsgStartPtr(),obj.getMsgLength()) == true);
													
	std::string ans = obj1.getSmlMsgFull();
		
	SMLToSECS2 fromString(ans,'\t','\n',16);
	SMLToSECS2 fromString1(ans,'\t','\n',16);
	SMLToSECS2 fromString2(ans,'\t','\n',16);
	SMLToSECS2 fromString3(ans,'\t','\n',16);
	SMLToSECS2 fromString4(ans,'\t','\n',16);
	SMLToSECS2 fromString5(ans,'\t','\n',16);	
	SMLToSECS2 fromString6(ans,'\t','\n',16);	
	
	SECS2MsgEncode ansH = fromString4.getSECS2Msg();	
	SECS2MsgEncode ansY;		
	ansY = ansH;
	ansH.setCurrToMsgStart();
	
	SECS2MsgEncode ansX;
	char* py = new char[256*280];
	for (i=0;i<256*280;i++)
		py[i] = 0;
	
	ansX.setData(ASCII,256*270,py);	
	ansX.setData(ASCII,5000,py);	
	

	SECS2Msg::validate(ansX.getMsgStartPtr(),ansX.getMsgLength());
	SECS2MsgDecode obDec(ansX.getMsgStartPtr(),ansX.getMsgLength());

	int countU = obDec.getDataCount();	
	UT_CONFIRM(countU == 256*270);	
	obDec.getData(py,countU);	
	countU = obDec.getDataCount();		
	UT_CONFIRM(countU == 5000);	
	obDec.getData(py,countU);


	UT_CONFIRM(fromString1.getFunction() == 12);
	UT_CONFIRM(fromString2.getStream() == 5);
	UT_CONFIRM(fromString3.getW() == 1);
	UT_CONFIRM(fromString5.getSECS2MsgCount() == 93);

	UT_CONFIRM(SMLToSECS2::validate(ans,'\t','\n') == false);
	UT_CONFIRM((int)fromString.getFunction() == 12);
	UT_CONFIRM((int)fromString.getStream() == 5);
	UT_CONFIRM((int)fromString.getW() == 1);
	
	
	unsigned char* answer = new unsigned char[fromString.getSECS2MsgCount()];
	
	fromString6.getSECS2Msg(answer,fromString5.getSECS2MsgCount());
	
	UT_CATCH_OR_FAIL(OutOfSECS2MsgRangesError,
		  fromString.getSECS2Msg(answer,fromString.getSECS2MsgCount()+3));
	
	fromString.getSECS2Msg(answer,fromString.getSECS2MsgCount());	
	SECS2ToSML obj2(answer,fromString.getSECS2MsgCount(),'\t',5,10);
	
	obj2.setRowDelimiter('\n');
	
	UT_CONFIRM(SECS2Msg::validate(answer,fromString.getSECS2MsgCount()) == true);
	
	std::string y = obj2.getSmlMsgRows(0,2);
	
	ans = obj2.getSmlMsgFull();		
	char* charAns =  new char[ans.size()+1];
	for (i=0;i<=ans.size();i++)
		charAns[i] = ans[i];	

	UT_PASS(charAns);
	UT_CATCH_OR_FAIL(OutOfSMLMsgRangesError,
		  obj2.getSmlMsgRows(0,100));		
	
	delete [] py;
	delete [] answer;
	delete [] charAns;	
}

void TestAll::process1(SECS2MsgEncode& obj, SECS2ToSML& obj1)
{	
	int i;
	UT_CONFIRM((int)obj1.getFunction() == 12);
	UT_CONFIRM((int)obj1.getStream() == 5);
	UT_CONFIRM((int)obj1.getW() == 0);
	
	UT_CONFIRM(SECS2Msg::validate(obj.getMsgStartPtr(),obj.getMsgLength()) == true);
													
	std::string ans = obj1.getSmlMsgFull();
		
	SMLToSECS2 fromString(ans,'\t','\n',16);
	SMLToSECS2 fromString1(ans,'\t','\n',16);
	SMLToSECS2 fromString2(ans,'\t','\n',16);
	SMLToSECS2 fromString3(ans,'\t','\n',16);
	SMLToSECS2 fromString4(ans,'\t','\n',16);
	SMLToSECS2 fromString5(ans,'\t','\n',16);	
	SMLToSECS2 fromString6(ans,'\t','\n',16);	
	
	SECS2MsgEncode ansH = fromString4.getSECS2Msg();	
	SECS2MsgEncode ansY;		
	ansY = ansH;
	ansH.setCurrToMsgStart();
	
	SECS2MsgEncode ansX;
	char* py = new char[256*280];
	for (i=0;i<256*280;i++)
		py[i] = 0;
	
	ansX.setData(ASCII,256*270,py);
	ansX.setData(ASCII,5000,py);

	SECS2Msg::validate(ansX.getMsgStartPtr(),ansX.getMsgLength());
	SECS2MsgDecode obDec(ansX.getMsgStartPtr(),ansX.getMsgLength());

	int countU = obDec.getDataCount();
	obDec.getData(py,countU);	
	countU = obDec.getDataCount();	
	obDec.getData(py,countU);


	UT_CONFIRM(fromString1.getFunction() == 12);
	UT_CONFIRM(fromString2.getStream() == 5);
	UT_CONFIRM(fromString3.getW() == 0);	

	UT_CONFIRM(SMLToSECS2::validate(ans,'\t','\n') == true);
	UT_CONFIRM((int)fromString.getFunction() == 12);
	UT_CONFIRM((int)fromString.getStream() == 5);
	UT_CONFIRM((int)fromString.getW() == 0);
	
	
	unsigned char* answer = new unsigned char[fromString.getSECS2MsgCount()];
	
	fromString6.getSECS2Msg(answer,fromString5.getSECS2MsgCount());
	
	UT_CATCH_OR_FAIL(OutOfSECS2MsgRangesError,
		  fromString.getSECS2Msg(answer,fromString.getSECS2MsgCount()+3));
	
	fromString.getSECS2Msg(answer,fromString.getSECS2MsgCount());	
	SECS2ToSML obj2(answer,fromString.getSECS2MsgCount(),'\t',5,10);
	
	obj2.setRowDelimiter('\n');
	
	UT_CONFIRM(SECS2Msg::validate(answer,fromString.getSECS2MsgCount()) == true);
	
	std::string y = obj2.getSmlMsgRows(0,2);
	
	ans = obj2.getSmlMsgFull();		
	
	char * charAns =  new char[ans.size()+1];
	
	for (i=0;i<=ans.size();i++)
		charAns[i] = ans[i];

	UT_PASS(charAns);
	UT_CATCH_OR_FAIL(OutOfSMLMsgRangesError,
		  obj2.getSmlMsgRows(0,100));		

	delete [] py;
	delete [] answer;
	delete [] charAns;
}

void TestAll::mainTesting2()
{		
	
	SECS2MsgEncode obj;	
	obj.setDeviceID(321);
	obj.setW(0);
	obj.setStream(5);	
	obj.setFunction(12);
	obj.setPtype(10);
	obj.setStype(1);
	obj.setSystemBytes(0);

	

	char *b=new char;
	*b=5;

	short int *tiv=new short int[2];
	tiv[0]=17;
	tiv[1]=-17;

	const char *tr="Eduard";

	int* g = new int[1];
	g[0] = 10;

	__int64* g8 = new __int64[1];
	g8[0] = 10;

	char* r = new char[2];
	r[0] = 123;
	r[1]=  21;

	float* fl = new float[2];
	fl[0] = 123;

	bool* c=new bool[7];
	c[0]=0;
	c[1]=1; 
	c[2]=0;
	c[3]=1;
	c[4]=0; 
	c[5]=1;
	c[6]=1;		

	obj.setData(List,9);		
	obj.setData(List,3);			
	obj.setData(List,1);
	obj.setData(Bool,7,c);	
	obj.setData(Bin,2,r);
	obj.setData(Sint1,1,b);	
	obj.setData(Sint2,2,tiv);
	obj.setData(JIS8,6,tr);	
	obj.setData(Uint1,1,b);	
	obj.setData(Uint2,1,tiv);
	obj.setData(Uint4,1,g);
	obj.setData(Uint8,1,g8);
	obj.setData(Sint8,1,g8);
	obj.setData(Float4,1,fl);

	
	SECS2ToSML obj1(obj.getMsgStartPtr(),obj.getMsgLength(),'\t',10,16);

	
	SECS2ToSML obj2(obj.getMsgStartPtr(),obj.getMsgLength(),'\t',10,8);
	
	
	SECS2ToSML obj3(obj.getMsgStartPtr(),obj.getMsgLength(),'\t',10,10);
	
	
	
	process1(obj,obj1);

	
	process1(obj,obj2);

	
	process1(obj,obj3);
		
	delete b;
	delete [] tiv;	
	delete [] g;
	delete [] g8;
	delete [] r;
	delete [] fl;
	delete [] c;
}

void TestAll::mainTesting()
{
	
	SECS2MsgEncode obj;	
	obj.setDeviceID(321);
	obj.setW(1);
	obj.setStream(5);	
	obj.setFunction(12);
	obj.setPtype(10);
	obj.setStype(1);
	obj.setSystemBytes(0);

	UT_CONFIRM((int)obj.getDeviceID()	 == 321);	
	UT_CONFIRM((int)obj.getW()			 == 1  );
	UT_CONFIRM((int)obj.getStream()		 == 5  );
	UT_CONFIRM((int)obj.getFunction()	 == 12 );
	UT_CONFIRM((int)obj.getPtype()       == 10 );
	UT_CONFIRM((int)obj.getStype()       == 1  );		
	UT_CONFIRM((int)obj.getSystemBytes() == 0  );			

	UT_CONFIRM((int)SECS2Msg::getDeviceID(obj.getMsgStartPtr(),obj.getMsgLength())	  == 321);	
	UT_CONFIRM((int)SECS2Msg::getW(obj.getMsgStartPtr(),obj.getMsgLength())			  == 1  );
	UT_CONFIRM((int)SECS2Msg::getStream(obj.getMsgStartPtr(),obj.getMsgLength())	  == 5  );
	UT_CONFIRM((int)SECS2Msg::getFunction(obj.getMsgStartPtr(),obj.getMsgLength())	  == 12 );
	UT_CONFIRM((int)SECS2Msg::getPtype(obj.getMsgStartPtr(),obj.getMsgLength())       == 10 );
	UT_CONFIRM((int)SECS2Msg::getStype(obj.getMsgStartPtr(),obj.getMsgLength())       == 1  );		
	UT_CONFIRM((int)SECS2Msg::getSystemBytes(obj.getMsgStartPtr(),obj.getMsgLength()) == 0  );			

	
	char *b=new char;
	*b=5;
	char *tiv=new char;
	*tiv=17;
	char *tr="EduardPiliposyan1";
	double* r = new double[2];
	r[0] = 123.123;
	r[1]=  21.578;
	int* c=new int[7];
	c[0]=11259375;
	c[1]=1193046; 
	c[2]=2;
	c[3]=4;
	c[4]=8; 
	c[5]=16;
	c[6]=1024;		
	obj.setData(List,4);		
	obj.setData(List,3);			
	obj.setData(List,1);
	obj.setData(Sint4,7,c);	
	obj.setData(Float8,2,r);	
	obj.setData(List,0);
	obj.setData(Sint8,0,r);	
	obj.setData(ASCII,17,tr);	
	obj.setData(ASCII,0,tr);	

	UT_CONFIRM(obj.getMsgLength() == 93);
	UT_CONFIRM(obj.getMsgDataLength() == 83);	

	SECS2ToSML obj1(obj.getMsgStartPtr(),obj.getMsgLength(),'\t',5,16);

	SECS2ToSML obj2(obj.getMsgStartPtr(),obj.getMsgLength(),'\t',5,8);

	SECS2ToSML obj3(obj.getMsgStartPtr(),obj.getMsgLength(),'\t',5,10);
	
	process(obj,obj1);
	
	process(obj,obj2);

	process(obj,obj3);
	
	
	delete b;	
	delete [] tiv;	
	delete [] r;	
	delete [] c;
	
}
void TestAll::testingExceptions()
{
	int i = 0;
	SECS2MsgEncode obj;
	char* r = new char[110000];	
	for (i=0;i<110000;i++)
		r[i] = 0;

	UT_CATCH_OR_FAIL(MaxBufferLengthExceeded,obj.setData(ASCII,99984,r));
		
	unsigned char* ptr = new unsigned char[100];
	for (i=0;i<100;i++)
		r[i] = 0;

	SECS2MsgEncode obj1(ptr,100);
	UT_CATCH_OR_FAIL(OutBuffLengthExceeded,obj1.setData(ASCII,84,r));
	
	obj1.setData(ASCII,83,r);
	SECS2MsgDecode objDec(obj1.getMsgStartPtr(),obj1.getMsgLength());

	SECS2MsgType type = objDec.getDataType();
	int count = objDec.getDataCount();		

	UT_CATCH_OR_FAIL(SetCountError,objDec.getData(ptr,count+1));
	
	objDec.getData(ptr,count);
	UT_CATCH_OR_FAIL(DecodeFinishError,objDec.getDataType());

	UT_CATCH_OR_FAIL(DecodeFinishError,objDec.getDataCount());	

	UT_CATCH_OR_FAIL(DecodeFinishError,objDec.getData(ptr,0));	
		
	delete [] ptr;
	delete [] r;
}

void TestAll::testingAgain()
{
	unsigned char* pt = new unsigned char[100];
	
	for(int i=0;i<100;i++)
		pt[i] = 0;

	SECS2MsgDecode objDec2(pt,100);
	
	UT_CATCH_OR_FAIL(DataLengthZeroError,objDec2.getDataCount());
	
	delete [] pt;
}

void TestAll::testingValidateSECS2()
{	
	int i = 0;
	SECS2MsgEncode obj;	
	unsigned char* ptr =  new unsigned char [72000];
	for (i=0;i<72000;i++)
		ptr[i] = 0;
	UT_CONFIRM(SECS2Msg::validate(ptr,30) == false);	
	for (i=0;i<10;i++)
		ptr[i] = 1;
	UT_CONFIRM(SECS2Msg::validate(ptr,10) == false);	
	for (i=0;i<10;i++)
		ptr[i] = 2;
	UT_CONFIRM(SECS2Msg::validate(ptr,10) == false);	
	for (i=0;i<5000;i++)
		ptr[i] = 4;
	UT_CONFIRM(SECS2Msg::validate(ptr,5000) == false);	
	ptr[0] = 1;			
	for (i=1;i<10;i++)
		ptr[i] = 0;
	UT_CONFIRM(SECS2Msg::validate(ptr,10) == false);	

	char *b=new char;
	*b=5;
	char *tiv=new char;
	*tiv=17;
	char *tr="EduardPiliposyan1";
	double* r = new double[2];
	r[0] = 123.123;
	r[1]=  21.578;
	int* c=new int[7];
	c[0]=11259375;
	c[1]=1193046; 
	c[2]=2;
	c[3]=4;
	c[4]=8; 
	c[5]=16;
	c[6]=1024;		
	obj.setData(List,4);		
	obj.setData(List,3);			
	obj.setData(List,1);
	obj.setData(Sint4,7,c);	
	obj.setData(Float8,2,r);	
	obj.setData(List,0);
	obj.setData(Sint8,0,r);	
	obj.setData(ASCII,17,tr);	
	obj.setData(ASCII,0,tr);	

	for (i=0;i<=obj.getMsgLength();i++)
		SECS2Msg::validate(obj.getMsgStartPtr(),i);

	delete [] ptr;
	delete [] r;	
	delete [] c;
	delete [] tiv;
	delete b;
}

void TestAll::testingValidateSML()
{	
	std::string SMLmessage = "";	
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);

	SMLmessage = "S5F12\n\t<L [1]\n\t\t<U1>\n\t>.";	
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == true);
	
	SMLmessage = "S5F12\n\t<L [2]\n\t\t<U1>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);
	
	SMLmessage = "S5F12\n\t<L [0]\n\t\t<U1>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);
	
	SMLmessage = "S5F12\n\t<L [1]\n\t\t<U3>\n\t>.";	
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);
	
	SMLmessage = "S5F12\n\t<L [1]\n\t\t<U1 [2p]>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);
	
	SMLmessage = "S5F12\n\t<L [1p]\n\t\t<U1 [2]>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);
	
	SMLmessage = "S5F12\n\t<L [1]\n\t\t<U1 [2] 1 2 3>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);
	
	SMLmessage = "S5F12\n\t<L [1]\n\t\t<U1 [2] 1 2>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == true);
	
	std::string S1 = "";
	for (int k = 0; k < SMLmessage.size(); k++)
	{
		S1 = S1 + SMLmessage[k];
		SMLToSECS2::validate(S1,'\n','\t');		
	}

	SMLmessage = "S5F12\n\t<L [1]\n\t\t<U1 [2] 1 2>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == true);
	
	SMLmessage = "S5F12\n\t<L \n\t\t<U1 [2] 1 2>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == true);

	SMLmessage = "S5F12\n\t<L>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == true);

	SMLmessage = "S5F12\n\t<L>\n\t\t<U1 [2] 1 2>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);

	SMLmessage = "S5F12\n\t<L<\n\t\t<U1 [2] 1 2>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);

	SMLmessage = "S5F12\n\t<L p\n\t\t<U1 [2] 1 2>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == false);

}

void TestAll::testingSML()
{
	std::string SMLmessage = "S5F12    \n\t<L \n\t\t<U1 [2] 1 2>\n\t>.";
	UT_CONFIRM(SMLToSECS2::validate(SMLmessage,'\n','\t') == true);

	SMLToSECS2 obj(SMLmessage,'\n','\t',10);
	unsigned char* ptr =  new unsigned char [110];
	obj.getSECS2Msg(ptr,obj.getSECS2MsgCount());
	SECS2ToSML obj1(ptr,obj.getSECS2MsgCount(),'\t');
	std::string ans = obj1.getSmlMsgFull();
	UT_CONFIRM(SMLToSECS2::validate(ans,'\n','\t') == true);	

	delete [] ptr;
}

void TestAll::testingSECS2GetCount()
{
	SECS2MsgEncode ansX;
	char* py = new char[256*280];
	for (int i =0;i<256*280;i++)
		py[i] = 0;
	ansX.setData(ASCII,70000,py);
	ansX.setData(ASCII,5000,py);	
	SECS2MsgDecode obDec(ansX.getMsgStartPtr(),ansX.getMsgLength());

	UT_CONFIRM(obDec.getDataType() == 16);

	int countU = obDec.getDataCount();
	UT_CONFIRM(countU == 70000);	

	obDec.getData(py,countU);	
	UT_CONFIRM(obDec.getDataType() == 16);	
	
	countU = obDec.getDataCount();	
	UT_CONFIRM(countU == 5000);		
	
	obDec.getData(py,countU);
	
	delete [] py;
}

int main()
{
	TestAll test;
	test.DoRun();
	return 0;
}
