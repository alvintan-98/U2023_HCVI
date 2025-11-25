#include <cmos_curi_platform.h>
#include <curi_utils_thread.h>
#include <curi_utils_stack.h>
#include "curi_utils_serial.h"
#include <iostream>

int main()
{
	curi::utilities::CSerialPort m_serialPort;
	unsigned long m_wait_ms = 10;

	m_serialPort.termination("");

	m_serialPort.baud("9600");
	m_serialPort.parity("NONE");
	m_serialPort.stopBit("ONE");
	m_serialPort.dataSize("8");

//	m_serialPort.stxEtx(false);
    m_serialPort.stxEtx(true);

	m_serialPort.startPort();

	m_serialPort.clearPort();

	bool breakout = false;

	std::string reply("");

	do {
		if (m_serialPort.read(reply, m_wait_ms) != 0) {
			if (reply.length() > 0) std::cout << reply;
			if (reply.compare("CE") == 0) {
				std::cout << " <= 1;2";
				m_serialPort.write("1;2");
			}
			if (reply.length() > 0) std::cout << std::endl;
		}
	} while (!breakout);

	m_serialPort.stopPort();

	return 0;
}
