#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <curi_utils_thread.h>
#include <utility> // for std::pair
#include <iostream>
#include <curi_utils_stack.h>
#include "curi_utils_serial.h"

class testThread : public curi::utilities::CThreadCallback {
private:
	curi::utilities::CThread m_thread;
public:
	testThread() {}
	~testThread() {}
	bool init(void) {
		m_thread.setCallback(this);
		return true;
	}

	bool run(void) {
		while (!stopRequested()) {
			_SLEEP_MSEC_(1);
			std::cout << ".";
		}
		return true;
	}

	bool stopped(void) {
		std::cout << std::endl;
		std::cout << "Thread stopped" << std::endl;
		return true;
	}
	curi::utilities::CThread& thread(void) { return m_thread; }
};


class testStack : public curi::utilities::CStack<std::string> {
	bool cleanup(std::string& d) {
		std::cout << "My cleanup" << std::endl;
		return true;
	}
};



class pairStack : public curi::utilities::CStack<std::pair<size_t, char * > > {
	bool cleanup(std::pair <size_t, char *>& d) {
		std::cout << "My pair cleanup:" << d.second << std::endl;
		delete [] d.second;
		d.first = 0;
		return true;
	}
};


int main (int argc, char *argv[])
{
#if 0
	testThread myThread;
	myThread.init();
	myThread.thread().start();
	for (int i = 0; i < 10; i++ ) { std::cout << "*"; usleep(500); }
	myThread.thread().stop();

	testStack myStack;

	std::cout << "Starting stack test:" << std::endl;
	std::string s1("Hello world"), s2("");
	myStack.push(s1);

	if (myStack.peek(s2)) {
		std::cout << "Stack response: " << s2 << std::endl;
		myStack.pop(); // Goto cleanup function
	}
	else std::cout << "Stack pop failed." << std::endl;

	pairStack myPairStack;

	std::cout << "Starting pair stack test:" << std::endl;
	char *ptr = NULL;
	ptr = new char[256];

	std::pair<size_t, char * > p1 (sizeof(char) * 256, ptr), p2;
	memset(p1.second, 0, p1.first);
	strcpy(p1.second, "Pair Hello World");

	myPairStack.push(p1);

	if (myPairStack.peek(p2)) {
		std::cout << "Stack response: " << p2.first << " : " << p2.second << std::endl;
		myPairStack.pop(); // Goto cleanup function
	}
	else std::cout << "Stack pop failed." << std::endl;
#endif 
#if 1
	std::cout << "Starting CDataStack test:" << std::endl;
	curi::utilities::CDataStack myDataStack;
	// myDataStack.termination("\r\n");
	myDataStack.termination("");

	std::string testData("Testing the data\r\nString 2 for testing\r\n"), result("");

	myDataStack.push(testData);

	while (myDataStack.pop(result, 10)) {
			std::cout << "CDataStack response: " << result << std::endl;
	}

//----------------

	char strangeString[256];
	memset(strangeString, 0, sizeof(strangeString));

	char *s = strangeString;

	myDataStack.termination("");
	s += 10;

	memcpy(s, "look at 1\r\n", sizeof("look at 1\r\n"));

	s += sizeof("look at 2") + 10;
	memcpy(s, "look at 2", sizeof("look at 2"));

	s += sizeof("look at 3\r\n\n") + 10;
	memcpy(s, "look at 3\r\n\n", sizeof("look at 3\r\n\n"));

	s += sizeof("look at 4\n") + 10;
	memcpy(s, "look at 4\n", sizeof("look at 4\n"));

	std::cout << "Starting CDataStack multi term test:" << std::endl;

	char *p = strangeString;
	for (size_t idx = 0; idx < sizeof(strangeString); idx+=16, p+= 16) myDataStack.push(p, 16);


	while (myDataStack.pop(result, 10)) {
			std::cout << "CDataStack response: " << result << std::endl;
	}
#endif
//----------------
#if 0
	testData = "Test another string to see char buffer removal over multiple pops.";
	myDataStack.push(testData);


	char buffer[16];
	memset(buffer, 0, sizeof(buffer));

	while (myDataStack.pop(buffer, 8, 10)) {
			std::cout << "CDataStack buffer response: " << buffer << std::endl;
	}
#endif
#if 0
	curi::utilities::CSerialPort mySerialPort;

	mySerialPort.readBeforeWrite(">");
	mySerialPort.startPort("COM2");
//	mySerialPort.startPort("/dev/ttyS1");
	mySerialPort.termination("\r");

	std::string myStr("Hello World\r\n");
	for (int idx = 0; idx < 10; idx++) {
		std::cout << "Try writing." << std::endl;
		mySerialPort.write(myStr);
		_SLEEP_MSEC_(1000);
	}
	for (int idx = 0; idx < 2; idx++) {
		if (mySerialPort.read(myStr) > 0) std::cout << "Read: " << myStr << std::endl;
		_SLEEP_MSEC_(1000);
	}
	mySerialPort.stopPort();
#endif    
	return(0);
}

