// curi_extra_init.cpp : Some of the class functions for curi are being placed here as
//                       they are referencing the network functions and I did not want t
//                       polute cmos_curi.cpp with these extra headers and defines.
//
//
#include "cmos_curi_internal.h"
#include "cmos_curi_interface.h"


#if (defined(WIN32) || defined(_WINDOWS))
// #include <Winsock2.h>
// #include <afxsock.h>

#define OS_NETWORK_DATA WSADATA
#define OS_NETWORK_PREP(d) { \
	WORD l_wVersionRequested; \
	l_wVersionRequested = MAKEWORD(2, 2); \
	WSAStartup(l_wVersionRequested, &d); \
	}
#define OS_NETWORK_CLEANUP(d) { WSACleanup(); }

#define OS_HOSTENT_PTR LPHOSTENT
#define OS_HOST_ID 0

#else
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/utsname.h>
#include <netdb.h> // For hostent structure

// The following is just so I don't get unused variable warnings at compile time.

#define OS_HOSTENT_PTR struct hostent *
#define OS_HOST_ID gethostid()
#endif


void cmos_curi::resetTopLevelTies(void)
{
	bool newToken = false;

	m_curiVars.clearTies();
	m_curiVars.set("Lot ID", "", newToken);
	m_curiVars.set("SubLot ID", "", newToken);
	m_curiVars.set("Map ID", "", newToken);
	m_curiVars.set("Current Equipment", "", newToken);
	m_curiVars.set("Driver ID", "", newToken);
	m_curiVars.set("Driver Revision", "", newToken);
	m_curiVars.set("Equipment Library Name", "", newToken);
	m_curiVars.set("runStatus", "init", newToken);

	static bool first = true;

	if (first) {
#if (defined(WIN32) || defined(_WINDOWS))
		OS_NETWORK_DATA l_wsa;
		OS_NETWORK_PREP(l_wsa);
#endif
		char buffer[2048];
		if (gethostname(buffer, sizeof(buffer)) == 0) { // Unix is having an issue here, will review further for FQN.
			char *p = strchr(buffer, '.');
			if (p) *p = '\0';
			m_curiVars.set("Hostname", buffer, newToken);
			if (p) *p = '.'; // set back for gethostbyname

			OS_HOSTENT_PTR l_Host = gethostbyname(buffer);
			if ((OS_HOSTENT_PTR) NULL != l_Host) {
				m_curiVars.set("FQN Hostname", l_Host->h_name, newToken);
				in_addr ia;
				memcpy( &ia, l_Host->h_addr_list[0], l_Host->h_length);
				char *ip = inet_ntoa(ia);
				if (ip) m_curiVars.set("Host IP", ip, newToken);
			}
		}


		int32_t hid = OS_HOST_ID;
		if (hid) {
			sprintf(buffer, "0x%08X", (uint32_t) hid);
			m_curiVars.set("Host ID", buffer, newToken);
		}
		else m_curiVars.set("Host ID", "", newToken);

		m_curiVars.set("Host Type", "", newToken);
		first = false;
#if (defined(WIN32) || defined(_WINDOWS))
		OS_NETWORK_CLEANUP(l_wsa);
#endif
	}
}

