#include <stdio.h>
#include <unistd.h>
#include <memory.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <stdlib.h>
#if !defined(LINUX)
#include <sys/sockio.h>
#include <sys/systeminfo.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <netinet/if_ether.h>
#else
#include <fcntl.h>
// #include <iwlib.h>
#include <net/if.h>
#include <sys/time.h>
#endif
#include <errno.h>
#include <netdb.h>
#include <strings.h>

extern int errno;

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
    close(sock);
#else
   ret = gethostid();
#endif
    return ret;
}

static void decode_key(char *buff, int len, int key, int *arr, int num)
{
    if ((buff != NULL) && (arr != NULL)) {
        int pass = arr[0];
        int sz = (num >= len) ? len - 1 : num - 1;
        int ii;
        for (ii = 0; ii < sz; ii++)
            buff[ii] = arr[ii + 1] / (key % ((ii + 1973) * pass));
        buff[sz] = '\0';
    }
}

static int NibbleInvert(int orig)
{
    int ret = 0;
    for (int ii = 0; ii < 8; ii++)
	ret += ((orig >> ((7 - ii) * 4)) << (ii * 4));
    return ret;
}

#if defined(LINUX)

static int evPrimeMulti[] = { 15787, 15803, 16843, 15823, 15881, 15901, 15919, 15959, 
    15991, 16033, 16253, 16063, 16073, 16097, 16127, 16183, 16229, 16301, 16193, 16339, 16651, 16363, 
    16411, 16451, 16481, 16519, 16553, 16631, 16673, 16427, 16699, 16741, 16763, 16823, 16883, 16903 }; 

static int GML()
{
    int fd, ret;
    int Arr[256];
    char buff[256];

    fd = open("/dev/ltxkey", O_RDONLY);

    if (fd < 0) {
	fprintf(stdout, "Unable to open the ltxkey device driver.\nPlease install the LTXkey package.\n");
	exit(0);
    }

    int key = 0;
    struct timeval value;
    if (gettimeofday(&value, NULL) == 0)  {
        key = value.tv_usec % 38873;
  	if (key < 16)
	    key = value.tv_usec & 0x7FFF;
    }
// fprintf(stdout, "key = %d\n", key);

    /* First element of the integer array is the key. */
    Arr[0] = key;

    ret = ioctl(fd, 1, Arr);
    close(fd);
    if (ret < 0)
	return NibbleInvert(LHostId() + 8443);

    decode_key(buff, 256, key, Arr, ret);
    int len = strlen(buff);
    ret = 0;
    for (int ii = 0; ii < len; ii++)
	ret += (buff[ii] * evPrimeMulti[ii & 0x1F]);
// printf("buff = \"%s\"\n", buff);
    return ret;
}

#endif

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

static unsigned char evHex(char msb, char lsb)
{
    return (evHex(msb) * 0x10) + evHex(lsb);
}

static int GM2()
{
    char buff[1024];
    FILE *fd = NULL;

    sprintf(buff, "/usr/sbin/prtconf -vp | /usr/bin/grep idprom: | /usr/bin/awk '{print $2}' | /usr/bin/awk -F. '{ print $1 $2 $3 $4}'");
    if ((fd = popen(buff, "r")) != NULL) {
	fgets(buff, sizeof buff, fd);
	buff[ strlen(buff)-1 ] = '\0';
      	pclose(fd);
        
	unsigned char ea[6];
	memset(ea, 0, sizeof(ea));
	for (int ii = 0; ii < sizeof(ea); ii++)
	    ea[ii] = evHex(buff[4 + (ii * 2)], buff[5 + (ii * 2)]);
	unsigned long ret = (ea[0] * 17807) + (ea[1] * 18353) + (ea[2] * 19069) + (ea[3] * 19937) + (ea[4] * 20693) + (ea[5] * 21059);
  	return ret;
    }
    return 0;
}

/*
 * Display an individual arp entry
 */
static int GM()
{
#if !defined(LINUX)
    char hostn[1024];
    hostn[0] = '\0';
    if (gethostname(hostn, 1024) == 0) {
    	unsigned char *ea = NULL;

    	struct arpreq ar;
    	memset((caddr_t)&ar, 0, sizeof (ar));
	ar.arp_pa.sa_family = AF_INET;

	struct sockaddr_in *sin = (struct sockaddr_in *)&ar.arp_pa;
	sin->sin_family = AF_INET;
	sin->sin_addr.s_addr = inet_addr(hostn);
	if (sin->sin_addr.s_addr == -1) {
		char buf_host[1024];
		int rc, err;
		struct hostent hbuf;
		struct hostent *hp;

                hp = gethostbyname_r(hostn, &hbuf, buf_host, 1024, &err);

		if (NULL == hp)
		{
//              fprintf(stdout, "gethostbyname_r(%s) failed\n", hostn);
		return 0;
	    }

	    memcpy((char *)&sin->sin_addr, (char *)hp->h_addr, sizeof (sin->sin_addr));
	}
	int sstat = socket(AF_INET, SOCK_DGRAM, 0);
	if (sstat < 0) {
//	    fprintf(stdout, "socket(AF_INET, SOCK_DGRAM, 0) returned %d\n", sstat);
	    return 0;
	}

	if (ioctl(sstat, SIOCGARP, (caddr_t)&ar) < 0) {
//	    fprintf(stdout, "ioctl() returned < 0.\n");
	    return 0;
	}
	close(sstat);
	ea = (unsigned char *)ar.arp_ha.sa_data;

	if (ar.arp_flags & ATF_COM) {
	    unsigned long ret = (ea[0] * 17807) + (ea[1] * 18353) + (ea[2] * 19069) + (ea[3] * 19937) + (ea[4] * 20693) + (ea[5] * 21059);
	    return ret;
	}
//	fprintf(stdout, "arp_flags = 0x%08X, arp_flags & ATF_COM = 0x%08X\n", ar.arp_flags, ar.arp_flags & ATF_COM);
    }
#endif /* LINUX */
    return 0;
}

int evGenCombo(char *buff, int len)
{
    if (buff != NULL) {
#if defined(LINUX)
	int code1 = GML() & 0x7FFFFFFF;
#else
    	int code1 = GM() & 0x7FFFFFFF;
	if (code1 == 0)
	    code1 = GM2() & 0x7FFFFFFF;
#endif
    	long hid = LHostId() & 0x7FFFFFFF;
    	char b1[256];
	sprintf(b1, "%d", code1);
	char b2[256];
	sprintf(b2, "%d", hid);
	int l1 = strlen(b1);
	int l2 = strlen(b2);
	if ((l1 + l2) <= len) {
	    int ret = l1 + l2;
	    int c1 = 0, c2 = 0, nc = 0;
	    for (int ii = 0; ii < ret; ii++) {
		if (c1 < l1)
		    buff[nc++] = b1[c1++];
		if (c2 < l2)
		    buff[nc++] = b2[c2++];
	    }
	    buff[ret] = '\0';
	    return ret;
	}
	buff[0] = '\0';
    }
    return 0;
}

int main(int, char **)
{
   char buff[512];
   int len = evGenCombo(buff, 512);
   if (len > 0)
       fprintf (stdout, "lhostid = %08x : hwid = %s\n", LHostId(), buff);
   return 0;
}

