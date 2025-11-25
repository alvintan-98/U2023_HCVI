#include <stdio.h>
#include <unistd.h>
#include <memory.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#if !defined(LINUX)
#include <sys/sockio.h>
#include <sys/systeminfo.h>
#endif
#include <errno.h>
#include <netdb.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <netinet/if_ether.h>
#include <strings.h>

extern int errno;

static int evHex(char ch)
{
    if ((ch >= '0') && (ch <= '9'))
	return ch - '0';
    if ((ch >= 'a') && (ch <= 'f'))
	return (ch - 'a') + 10;
    if ((ch >= 'A') && (ch <= 'F'))
	return (ch - 'A') + 10;
    return 0;
}

static const char *eth_names[] = {
    "eth0",
    "eno0",
    "em1",
    "eth1",
    "eno1",
    "eno2",
    "em2"
};

static long LHostId()
{
    long ret = 0;
#if defined(LINUX)
    int sock;
    struct ifreq dev;
    unsigned char ea[6];

    int ii = 0;
    bool found = false;
    for (ii = 0; ii < (sizeof(eth_names)/sizeof(eth_names[0])); ii++) {
	sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock < 0)
	    return 0;
    	strcpy(dev.ifr_name, eth_names[ii]);
    	if (ioctl(sock, SIOCGIFHWADDR, &dev) < 0)
	    close(sock);
	else {
	    found = true;
	    break;
	}
    }
    if (found == false)
        return 0;

    for (ii = 0; ii < 6; ii++)
        ea[ii] = dev.ifr_hwaddr.sa_data[ii] & 0xFF;

    char buff[32] = "";
    char buff1[8];
    int mask = 15683 + ea[1] + (ea[0] << 8);
    for (ii = 2; ii < 6; ii++) {
        for (int zz = ii - 2; zz < 16; zz += 4)
            ea[ii] += ((mask & (1 << zz)) ? 1 : 0);
	int shift = (5 - ii) * 8;
	ret += (ea[ii] << shift);
    }
#else
   ret = gethostid();
#endif
    return ret;
}

int main(int, char **)
{
   long hid = LHostId();
   if (hid != 0)
	fprintf(stdout, "%08x\n", hid);
   return 0;
}

