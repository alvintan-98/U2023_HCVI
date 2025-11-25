/* ***************************************************************************** */
#include <stdio.h>
#include <unistd.h>
#include <strings.h>
#include <stdlib.h>
#include <ctype.h>
#include <memory.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#if !defined(LINUX)
#include <sys/sockio.h>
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
#if !defined(LINUX)
#include <sys/systeminfo.h>
#endif
#include "pp.hxx"
#include "pp2.h"

static int evPR2[] = { 2 , 3 , 5 , 7 , 11 , 13 , 17 , 19 , 23 , 29 , 31 , 37 , 41 , 43 , 47
, 53 , 59 , 61 , 67 , 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131 };

static int evCharSet[] = { 't', 'u', 'v', 'w', 'A', 'B', 'C', 'D', 'X', 'Y', 'Z', '_', 
    'f', 'g', 'h', 'i', 'j', '5', '6', '7', '8', '9', '0', '1', '2', '3', '4', 
    'N', 'O', 'P', 'Q', 'R', 'p', 'q', 'r', 's', 'k', 'l', 'm', 'n', 'o' , 
    'S', 'T', 'U', 'V', 'W', 'a', 'b', 'c', 'd', 'e', 'I', 'J', 'K', 'L', 'M', 
    'E', 'F', 'G', 'H', 'x', 'y' };
#define EV_CH_SIZE	(sizeof(evCharSet)/sizeof(int))

static int* evCharLookup = NULL;

static void evCheckLookup()
{
    if (evCharLookup == NULL) {
	evCharLookup = new int[256];
	memset (evCharLookup, char(-1), 256 * sizeof(int));
	for (int ii = 0; ii < EV_CH_SIZE; ii++)
	    evCharLookup[evCharSet[ii]] = ii;
    }
}

static int evValidChar(char Ch)
{
    evCheckLookup();
    if (evCharLookup[Ch] >= 0)
	return 1;
    return 0;
}

static int evCh2Int(char Ch)
{
    evCheckLookup();
    return evCharLookup[Ch];
}

static char evInt2Ch(int Int)
{
    evCheckLookup();
    if ((Int >= 0) && (Int < EV_CH_SIZE))
	return (char) evCharSet[Int];
    return '?';
}

static int evGetSeed(long codenum)
{
    int seed = 0;
    for (int ii = 0; ii < sizeof(evPR2)/sizeof(evPR2[0]); ii++)
	if (codenum & (1 << ii))
	    seed += evPR2[ii];
    int ret = seed % 61;                /* first prime below 63 used characters */
    if (ret == 0)
        ret = seed % 59;                /* second prime below 63 used characters */
    return ret;
}

static int evValidStr(const char *str)
{
    if (str != NULL) {
	int len = strlen(str);
	for (int ii = 0; ii < len; ii++)
	    if (evValidChar(str[ii]) == 0)
		return 0;
	return 1;
    }
    return 0;
}

int evStripString(const char *str, char *buff, int blen)
{
    if ((str != NULL) && (buff != NULL)) {
	int len = strlen(str);
	if (len <= blen) {
	    int offs = 0;
	    for (int ii = 0; ii < len; ii++) {
		if (evValidChar(str[ii]))
		    buff[offs++] = str[ii];
		else if (str[ii] != ',')
		    buff[offs++] = '_';
	    }
	    buff[offs] = '\0';
	    return offs;
	}
    }
    return 0;
}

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
    ret &= 0xFFFFFFFF; // m64 support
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

    if (fd < 0)
	return NibbleInvert(LHostId() + 8443);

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

static int GM()
{
#if defined(LINUX)
    int sock;
    struct ifreq dev;
    unsigned char ea[6];

    bool found = false;
    int ii = 0;
    for (ii = 0; ii < (sizeof(eth_names)/sizeof(eth_names[0])); ii++) {
	sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock<0)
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

    for (ii=0; ii<6; ii++)
        ea[ii] = dev.ifr_hwaddr.sa_data[ii] & 0xFF;
	   
#if 0
    for (int ii=0; ii<6; ii++)
        printf("%02x ", ea[ii]);
    printf("\n");
#endif

    unsigned long ret = (ea[0] * 17807) + (ea[1] * 18353) +
      (ea[2] * 19069) + (ea[3] * 19937) + (ea[4] * 20693) + (ea[5] * 21059);
    return ret;

#else
    char hostn[1024];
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
			perror("GM : gethostbyname_r");
			return 0;
		}
	    memcpy((char *)&sin->sin_addr, (char *)hp->h_addr, sizeof (sin->sin_addr));
	}
	int sstat = socket(AF_INET, SOCK_DGRAM, 0);
	if (sstat < 0)
	    return 0;

	if (ioctl(sstat, SIOCGARP, (caddr_t)&ar) < 0)
	    return 0;
	close(sstat);
	ea = (unsigned char *)ar.arp_ha.sa_data;

	if (ar.arp_flags & ATF_COM) {
	    unsigned long ret = (ea[0] * 17807) + (ea[1] * 18353) + (ea[2] * 19069) + (ea[3] * 19937) + (ea[4] * 20693) + (ea[5] * 21059);
	    return ret;
	}
    }
    return 0;
#endif /* LINUX */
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

#define EV_NUM_NIB	8
#define EV_BLENGTH	32768

static int evDecodeStr(long codeid, const char *inbuff, char *outbuff, int outlen, long encodeid = 0)
{
    if ((inbuff == NULL) || (outbuff == NULL) || (evValidStr(inbuff) == 0))
	return 0;

    int len = strlen(inbuff);
    if ((len < EV_NUM_NIB) || (outlen < (len - EV_NUM_NIB)))
	return 0;

    int seed = (codeid != 0) ? evGetSeed(codeid) : (encodeid != 0) ? evGetSeed(encodeid) : 0;
    unsigned long uhid = 0;
    int ii = 0;
    for (ii = 0; ii < EV_NUM_NIB; ii++) {
	int val1 = evCh2Int(inbuff[ii]) - seed - ii;
	while (val1 < 0)
	    val1 += EV_CH_SIZE;
	uhid += ((unsigned long)val1 * (1 << (4 * ii)));
    }
    long hid = 0;
    *((unsigned long *)&hid) = uhid;
    if (codeid == 0)
	seed = evGetSeed(hid);
    if ((codeid == 0) || (hid == codeid)) {
	for (ii = EV_NUM_NIB; ii < len; ii++) {
	    int val1 = evCh2Int(inbuff[ii]) - seed - ii + EV_NUM_NIB;
	    while (val1 < 0)
		val1 += EV_CH_SIZE;
	    outbuff[ii - EV_NUM_NIB] = evInt2Ch(val1 % EV_CH_SIZE);
 	}
	outbuff[len-EV_NUM_NIB] = '\0';
        int ret = len-EV_NUM_NIB;
        if (codeid == 0) {
            long code1 = 0;
            for (ii = 0; ii < ret; ii++)
                code1 += (long) outbuff[ii];
            if (code1 != hid)
                return 0;
        }
        return ret;
    }
    return 0;
}

static int evDecodeConfig(long hostid, const char *inbuff, char *outbuff, int outlen)
{
    char buff[EV_BLENGTH];
    int len = evDecodeStr(0, inbuff, buff, EV_BLENGTH, hostid);
    if (len > 0) {
	len = evDecodeStr(hostid, buff, outbuff, outlen);
    }
    return len;
}

/* ***************************************************************************** */

static int evValidateStr(const char *str, const char *encoded)
{
    if ((str != NULL) && (encoded != NULL)) {
	char buff[EV_BLENGTH];
	int len = evDecodeConfig(LHostId(), encoded, buff, EV_BLENGTH);
	if (len > 0) {
	    char buff2[EV_BLENGTH];
	    int clen = 0;
	    if ((clen = evGenCombo(buff2, EV_BLENGTH)) > 0) {
	    	int slen = strlen(str);
		if ((slen >= clen) && (strncmp(str, buff2, clen) == 0)) {
	            if ((len == slen) && (strcmp(buff, str) == 0))
		    	return 1;
		}
	    }
	}
    }
    return 0;
}

/* ***************************************************************************** */

static struct {
    int Bits;
    const char *Name;
} ev_PP_option_names[] = {
    { ev_PP_scan_option,	"Scan Option" },
    { ev_PP_mto_option,		"Memory Test Option" },
    { ev_PP_chfm_option,	"Source Sync Option" },
    { ev_PP_dsp_option,		"DSP Test Option" },
    { ev_PP_rth_option,         "Real Time Histogramming Option (FX1)" },
    { ev_PP_d3g_option,         "DigRF 3G Option (FXHS)" },
    { ev_PP_diag_option,        "Diagnostic Internal User" },
    { ev_PP_ssp_option,         "Swept S-Parameter Option" }
};

static const char *evFindOptionName(int bit)
{
    for (int ii = 0; ii < sizeof(ev_PP_option_names) / sizeof(ev_PP_option_names[0]); ii++)
	if (ev_PP_option_names[ii].Bits == bit)
	    return ev_PP_option_names[ii].Name;
    return NULL;
}

// ***************************************************************************** 

static const int ev_PP_min_value = 1;
static const int ev_PP_max_value = 2;

static struct {
    int EnumVal;
    int Group;
    int Flags;
    const char *Name;
} ev_PP_enum_option_info[] = {
	/* Enum group 1 */
    { ev_PP_hb_chan2,  0, ev_PP_min_value,   "HBird 2 Channel Option" },
    { ev_PP_hb_chan4,  0, 0,                 "HBird 4 Channel Option" },
    { ev_PP_hb_chan8,  0, ev_PP_max_value,   "HBird 8 Channel Option" },
	/* Enum group 2 */
    { ev_PP_hb_250,    1, ev_PP_min_value,   "HBird 250MHz Option" },
    { ev_PP_hb_400,    1, ev_PP_max_value,   "HBird 400MHz Option" }
};

static const char *evFindEnumOptionName(int enum_val)
{
    for (int ii = 0; ii < sizeof(ev_PP_enum_option_info) / sizeof(ev_PP_enum_option_info[0]); ii++)
	if (ev_PP_enum_option_info[ii].EnumVal == enum_val)
	    return ev_PP_enum_option_info[ii].Name;
    return NULL;
}

static int evGetEnumGroupNum(int enum_val)
{
    for (int ii = 0; ii < sizeof(ev_PP_enum_option_info) / sizeof(ev_PP_enum_option_info[0]); ii++)
	if (ev_PP_enum_option_info[ii].EnumVal == enum_val)
	    return ev_PP_enum_option_info[ii].Group;
    return -1;
}

static int evGetEnumNumGroups()
{
    int mask = 0, ngroups = 0;
    for (int ii = 0; ii < sizeof(ev_PP_enum_option_info) / sizeof(ev_PP_enum_option_info[0]); ii++) {
	int gr = ev_PP_enum_option_info[ii].Group;
        if ((mask & (1 << gr)) == 0) {
            mask |= (1 << gr);
            ngroups++;
        }
    }
    return ngroups;
}

static int evGetEnumGroupMin(int gr)
{
    for (int ii = 0; ii < sizeof(ev_PP_enum_option_info) / sizeof(ev_PP_enum_option_info[0]); ii++)
	if ((ev_PP_enum_option_info[ii].Group == gr) && (ev_PP_enum_option_info[ii].Flags & ev_PP_min_value))
            return ii;
    return -1;
}

static int evGetEnumGroupMax(int gr)
{
    for (int ii = 0; ii < sizeof(ev_PP_enum_option_info) / sizeof(ev_PP_enum_option_info[0]); ii++)
	if ((ev_PP_enum_option_info[ii].Group == gr) && (ev_PP_enum_option_info[ii].Flags & ev_PP_max_value))
            return ii;
    return -1;
}

static void evSetEnumEnable(int enum_val, bool *enum_options)
{
    if ((enum_val >= 0) && (enum_val < ev_PP_max_enum_options) && (enum_options != NULL)) {
        int gr = evGetEnumGroupNum(enum_val);
        for (int ii = 0; ii < sizeof(ev_PP_enum_option_info) / sizeof(ev_PP_enum_option_info[0]); ii++)
            if (ev_PP_enum_option_info[ii].Group == gr)
                enum_options[ev_PP_enum_option_info[ii].EnumVal] = (ev_PP_enum_option_info[ii].EnumVal == enum_val) ? true : false;
    }
}

// ***************************************************************************** 

static struct {
    int Level;
    int Group;
    const char *Name;
} ev_PP_bd_license_info[] = {
	/* Enum group 1 */
    { utl_PP_memory_8M,   0, "8M Vector Memory" },
    { utl_PP_memory_16M,  0, "16M Vector Memory" },
    { utl_PP_memory_32M,  0, "32M Vector Memory" },
    { utl_PP_memory_64M,  0, "64M Vector Memory" },
    { utl_PP_memory_128M, 0, "128M Vector Memory" },
    { utl_PP_memory_256M, 0, "256M Vector Memory" },
    { utl_PP_memory_512M, 0, "512M Vector Memory" },
    { utl_PP_memory_1G,   0, "1G Vector Memory" },
    { utl_PP_memory_2G,   0, "2G Vector Memory" },
    { utl_PP_freq_25M,    1, "25MHz Frequency" },
    { utl_PP_freq_50M,    1, "50MHz Frequency" },
    { utl_PP_freq_100M,   1, "100MHz Frequency" },
    { utl_PP_freq_200M,   1, "200MHz Frequency" },
    { utl_PP_freq_400M,   1, "400MHz Frequency" },
    { utl_PP_freq_800M,   1, "800MHz Frequency" }
};

const char *evGetBoardLicenseDesc(int level)
{
    for (int ii = 0; ii < sizeof(ev_PP_bd_license_info) / sizeof(ev_PP_bd_license_info[0]); ii++)
	if (ev_PP_bd_license_info[ii].Level == level)
	    return ev_PP_bd_license_info[ii].Name;
    return "    ";
}

static int evGetBdLicenseGroupNum(int level)
{
    for (int ii = 0; ii < sizeof(ev_PP_bd_license_info) / sizeof(ev_PP_bd_license_info[0]); ii++)
	if (ev_PP_bd_license_info[ii].Level == level)
	    return ev_PP_bd_license_info[ii].Group;
    return -1;
}

static int evGetBdLicenseNumGroups()
{
    int mask = 0, ngroups = 0;
    for (int ii = 0; ii < sizeof(ev_PP_bd_license_info) / sizeof(ev_PP_bd_license_info[0]); ii++) {
	int gr = ev_PP_bd_license_info[ii].Group;
        if ((mask & (1 << gr)) == 0) {
            mask |= (1 << gr);
            ngroups++;
        }
    }
    return ngroups;
}

// ***************************************************************************** 

struct evTokInfo {
    const char *Name;
    int Bits;
    ev_PP_token_groups Field;
    ev_PP_flags Flags;
};

static evTokInfo evVX4PortToks[] = {
    { "VX4",		ev_PP_VX4_port,		ev_PP_dig_type,		ev_PP_no_flag },
    { "SCAN",		ev_PP_scan_option,	ev_PP_options,		ev_PP_no_flag },
    { "MTO",		ev_PP_mto_option,	ev_PP_options,		ev_PP_no_flag },
    { "DSP",		ev_PP_dsp_option,	ev_PP_options,		ev_PP_no_flag },
    { "VX156",		ev_PP_SVM_Rate,		ev_PP_frequency,	ev_PP_no_flag },
    { "VX312",		ev_PP_DVM_Rate,		ev_PP_frequency,	ev_PP_no_flag },
    { "VX625",		ev_PP_DVM2_Rate,	ev_PP_frequency,	ev_PP_no_flag },
    { "VX1250",		ev_PP_DVM4_Rate,	ev_PP_frequency,	ev_PP_no_flag },
    { "FVX312",		ev_PP_DVM_Rate,		ev_PP_floating,		ev_PP_no_flag },
    { "FVX625",		ev_PP_DVM2_Rate,	ev_PP_floating,		ev_PP_no_flag },
    { "FVX1250",	ev_PP_DVM4_Rate,	ev_PP_floating,		ev_PP_no_flag }
};

static evTokInfo evVX5PortToks[] = {
    { "VX5",		ev_PP_VX5_port,		ev_PP_dig_type,		ev_PP_no_flag },
    { "SCAN",		ev_PP_scan_option,	ev_PP_options,		ev_PP_no_flag },
    { "MTO",		ev_PP_mto_option,	ev_PP_options,		ev_PP_no_flag },
    { "DSP",		ev_PP_dsp_option,	ev_PP_options,		ev_PP_no_flag },
    { "CHFM",		ev_PP_chfm_option,	ev_PP_options,		ev_PP_no_flag },
    { "VX156",		ev_PP_SVM_Rate,		ev_PP_frequency,	ev_PP_no_flag },
    { "VX312",		ev_PP_DVM_Rate,		ev_PP_frequency,	ev_PP_no_flag },
    { "VX625",		ev_PP_DVM2_Rate,	ev_PP_frequency,	ev_PP_no_flag },
    { "VX1250",		ev_PP_DVM4_Rate,	ev_PP_frequency,	ev_PP_no_flag },
    { "VX2500",		ev_PP_DVM8_Rate,	ev_PP_frequency,	ev_PP_no_flag },
    { "FVX312",		ev_PP_DVM_Rate,		ev_PP_floating,		ev_PP_no_flag },
    { "FVX625",		ev_PP_DVM2_Rate,	ev_PP_floating,		ev_PP_no_flag },
    { "FVX1250",	ev_PP_DVM4_Rate,	ev_PP_floating,		ev_PP_no_flag },
    { "FVX2500",	ev_PP_DVM8_Rate,	ev_PP_floating,		ev_PP_no_flag }
};

static evTokInfo evVX6PortToks[] = {
    { "VX6",		ev_PP_VX6_port,		ev_PP_dig_type,		ev_PP_no_flag },
    { "SCAN",		ev_PP_scan_option,	ev_PP_options,		ev_PP_no_flag },
    { "MTO",		ev_PP_mto_option,	ev_PP_options,		ev_PP_no_flag },
    { "DSP",		ev_PP_dsp_option,	ev_PP_options,		ev_PP_no_flag },
    { "CHFM",		ev_PP_chfm_option,	ev_PP_options,		ev_PP_no_flag },
    { "VX200",		ev_PP_SVM_Rate,		ev_PP_frequency,	ev_PP_no_flag },
    { "VX400",		ev_PP_DVM_Rate,		ev_PP_frequency,	ev_PP_no_flag },
    { "VX800",		ev_PP_DVM2_Rate,	ev_PP_frequency,	ev_PP_no_flag },
    { "VX1600",		ev_PP_DVM4_Rate,	ev_PP_frequency,	ev_PP_no_flag },
    { "VX3200",		ev_PP_DVM8_Rate,	ev_PP_frequency,	ev_PP_no_flag },
    { "FVX400",		ev_PP_DVM_Rate,		ev_PP_floating,		ev_PP_no_flag },
    { "FVX800",		ev_PP_DVM2_Rate,	ev_PP_floating,		ev_PP_no_flag },
    { "FVX1600",	ev_PP_DVM4_Rate,	ev_PP_floating,		ev_PP_no_flag },
    { "FVX3200",	ev_PP_DVM8_Rate,	ev_PP_floating,		ev_PP_no_flag },
    { "UDS",		ev_PP_diag_option,	ev_PP_options,		ev_PP_no_flag }
};

static evTokInfo evFX1PortToks[] = {
    { "FX1",		ev_PP_FX1_port,		ev_PP_dig_type,		ev_PP_omit_freq_display },
    { "SCAN",		ev_PP_scan_option,	ev_PP_options,		ev_PP_no_flag },
    { "MTO",		ev_PP_mto_option,	ev_PP_options,		ev_PP_no_flag },
    { "DSP",		ev_PP_dsp_option,	ev_PP_options,		ev_PP_no_flag },
    { "RTH",		ev_PP_rth_option,	ev_PP_options,		ev_PP_no_flag },
    { "D3G",		ev_PP_d3g_option,	ev_PP_options,		ev_PP_no_flag },
    { "VX100",		ev_PP_SVM_Rate,		ev_PP_frequency,	ev_PP_no_flag },
    { "VX200",		ev_PP_DVM_Rate,		ev_PP_frequency,	ev_PP_no_flag },
    { "FVX200",		ev_PP_DVM_Rate,		ev_PP_floating,		ev_PP_no_flag },
    { "UDS",		ev_PP_diag_option,	ev_PP_options,		ev_PP_no_flag },
    { "HBC2",           ev_PP_hb_chan2,         ev_PP_enum_options,     ev_PP_no_flag },
    { "HBC4",           ev_PP_hb_chan4,         ev_PP_enum_options,     ev_PP_no_flag },
    { "HBC8",           ev_PP_hb_chan8,         ev_PP_enum_options,     ev_PP_no_flag },
    { "HBF250",         ev_PP_hb_250,           ev_PP_enum_options,     ev_PP_no_flag },
    { "HBF400",         ev_PP_hb_400,           ev_PP_enum_options,     ev_PP_no_flag },
    { "SSP",		ev_PP_ssp_option,	ev_PP_options,		ev_PP_no_flag }
};

static evTokInfo evUTLPortToks[] = {
    { "GEN",		ev_PP_UTL_port,		ev_PP_dig_type,		ev_PP_omit_freq_display },
    { "SCAN",		ev_PP_scan_option,	ev_PP_options,		ev_PP_no_flag },
    { "MTO",		ev_PP_mto_option,	ev_PP_options,		ev_PP_no_flag },
    { "DSP",		ev_PP_dsp_option,	ev_PP_options,		ev_PP_no_flag },
    { "RTH",		ev_PP_rth_option,	ev_PP_options,		ev_PP_no_flag },
    { "D3G",		ev_PP_d3g_option,	ev_PP_options,		ev_PP_no_flag },
    { "M8M",		utl_PP_memory_8M,	ev_PP_board_license,	ev_PP_no_flag },
    { "M16M",		utl_PP_memory_16M,	ev_PP_board_license,	ev_PP_no_flag },
    { "M32M",		utl_PP_memory_32M,	ev_PP_board_license,	ev_PP_no_flag },
    { "M64M",		utl_PP_memory_64M,	ev_PP_board_license,	ev_PP_no_flag },
    { "M128M",		utl_PP_memory_128M,	ev_PP_board_license,	ev_PP_no_flag },
    { "M256M",		utl_PP_memory_256M,	ev_PP_board_license,	ev_PP_no_flag },
    { "M512M",		utl_PP_memory_512M,	ev_PP_board_license,	ev_PP_no_flag },
    { "M1G",		utl_PP_memory_1G,	ev_PP_board_license,	ev_PP_no_flag },
    { "M2G",		utl_PP_memory_2G,	ev_PP_board_license,	ev_PP_no_flag },
    { "F25M",		utl_PP_freq_25M,	ev_PP_board_license,	ev_PP_no_flag },
    { "F50M",		utl_PP_freq_50M,	ev_PP_board_license,	ev_PP_no_flag },
    { "F100M",		utl_PP_freq_100M,	ev_PP_board_license,	ev_PP_no_flag },
    { "F200M",		utl_PP_freq_200M,	ev_PP_board_license,	ev_PP_no_flag },
    { "F400M",		utl_PP_freq_400M,	ev_PP_board_license,	ev_PP_no_flag },
    { "F800M",		utl_PP_freq_800M,	ev_PP_board_license,	ev_PP_no_flag },
    { "UDS",		ev_PP_diag_option,	ev_PP_options,		ev_PP_no_flag },
    { "HBC2",           ev_PP_hb_chan2,         ev_PP_enum_options,     ev_PP_no_flag },
    { "HBC4",           ev_PP_hb_chan4,         ev_PP_enum_options,     ev_PP_no_flag },
    { "HBC8",           ev_PP_hb_chan8,         ev_PP_enum_options,     ev_PP_no_flag },
    { "HBF250",         ev_PP_hb_250,           ev_PP_enum_options,     ev_PP_no_flag },
    { "HBF400",         ev_PP_hb_400,           ev_PP_enum_options,     ev_PP_no_flag },
    { "SSP",		ev_PP_ssp_option,	ev_PP_options,		ev_PP_no_flag }
};

static struct {
    evTokInfo *Tok;
    int NTok;
    int NGroups;
    int ChansPerGroup;
    int ChansPerBoard;
} evPortToks[] = {
    { evVX4PortToks,	sizeof(evVX4PortToks)/sizeof(evTokInfo),	16,	64, 	16 },	/* ev_PP_VX4_port */
    { evVX5PortToks,	sizeof(evVX5PortToks)/sizeof(evTokInfo),	16,	64,	16 },	/* ev_PP_VX5_port */
    { evVX6PortToks,	sizeof(evVX6PortToks)/sizeof(evTokInfo),	16,	64,	16 },	/* ev_PP_VX6_port */
    { evFX1PortToks,	sizeof(evFX1PortToks)/sizeof(evTokInfo),	16,	32,	16 },	/* ev_PP_FX1_port */
    { evUTLPortToks,	sizeof(evUTLPortToks)/sizeof(evTokInfo),	16,	32,	16 },	/* ev_PP_UTL_port */
};

#define EVP_NUM_PORT_TOKS	(sizeof(evPortToks)/sizeof(evPortToks[0]))

static int evGetMaxValue(int port, int field)
{
    if ((port >= 0) && (port < EVP_NUM_PORT_TOKS)) {
	int max = 0;
	for (int ii = 0; ii < evPortToks[port].NTok; ii++) {
	    if ((evPortToks[port].Tok[ii].Field == field) && (evPortToks[port].Tok[ii].Bits > max))
		max = evPortToks[port].Tok[ii].Bits;
	}
	return max;
    }
    return 0;
}

/* ***************************************************************************** */

int evNumDigitals()
{
    return EVP_NUM_PORT_TOKS;
}

int evFindDigital(const char *str)
{
    if (str != NULL) {
  	for (int ii = 0; ii < EVP_NUM_PORT_TOKS; ii++) {
	    int num = evPortToks[ii].NTok;
	    for (int zz = 0; zz < num; zz++) {
		if (evPortToks[ii].Tok[zz].Field == ev_PP_dig_type)
		    if (strcmp(str, evPortToks[ii].Tok[zz].Name) == 0)
			return ii;
	    }
	}
    }
    return -1;
}

const char *evGetDigitalName(int dig)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS)) {
	int num = evPortToks[dig].NTok;
	for (int zz = 0; zz < num; zz++) {
	    if (evPortToks[dig].Tok[zz].Field == ev_PP_dig_type)
		return evPortToks[dig].Tok[zz].Name;
	}
    }
    return "";
}

int evGetNumGroups(int dig)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS))
	return evPortToks[dig].NGroups;
    return 0;
}

int evGetNumChansPerGroup(int dig)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS))
	return evPortToks[dig].ChansPerGroup;
    return 16;
}

int evGetNumChansPerBoard(int dig)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS))
	return evPortToks[dig].ChansPerBoard;
    return 16;
}

int evNumTokens(int dig, ev_PP_token_groups type)
{
    int ret = 0;
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS)) {
    	int num = evPortToks[dig].NTok;
	for (int ii = 0; ii < num; ii++)
	    if (evPortToks[dig].Tok[ii].Field == type)
		ret++;
    }
    return ret;
}

int evGetToken(int dig, ev_PP_token_groups type, int which)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS)) {
    	int cnt = 0;
    	int num = evPortToks[dig].NTok;
	for (int ii = 0; ii < num; ii++) {
	    if (evPortToks[dig].Tok[ii].Field == type) {
		if (cnt == which)
		    return ii;
		cnt++;
	    }
	}
    }
    return -1;
}

int evFindToken(int dig, const char *str)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS) && (str != NULL)) {
    	int num = evPortToks[dig].NTok;
	for (int ii = 0; ii < num; ii++)
	    if (strcmp(str, evPortToks[dig].Tok[ii].Name) == 0)
		return ii;
    }
    return -1;
}

int evFindOptionBits(int dig, const char *str)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS) && (str != NULL)) {
    	int num = evPortToks[dig].NTok;
	for (int ii = 0; ii < num; ii++)
	    if (strcmp(str, evPortToks[dig].Tok[ii].Name) == 0)
		return evPortToks[dig].Tok[ii].Bits;
    }
    return 0;
}

const char *evGetTokenInfo(int dig, int token, int &bits, ev_PP_token_groups &type)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS)) {
    	int num = evPortToks[dig].NTok;
	if ((token >= 0) && (token < num)) {
	    bits = evPortToks[dig].Tok[token].Bits;
	    type = evPortToks[dig].Tok[token].Field;
	    return evPortToks[dig].Tok[token].Name;
	}
    }
    bits = 0;
    type = ev_PP_max_token_groups;
    return NULL;
}

int evGetNumEnumOptionGroups()
{
    return evGetEnumNumGroups();
}

int evGetEnumOptionGroup(int group)
{
    return evGetEnumGroupNum(group);
}

const char *evGetUserLevelName(int level)
{
    switch(level) {
	case ev_PP_DVM_Rate:		return "evX2";
	case ev_PP_DVM2_Rate:		return "evX4";
	case ev_PP_DVM4_Rate:		return "evX8";
	case ev_PP_DVM6_Rate:		return "evX12";
	case ev_PP_DVM8_Rate:		return "evX8E";
	case ev_PP_SVM_Rate:
	case ev_PP_MaxFrequencyLevel:
	default:
	    break;
    }
    return "evX1";
}

static char evSCBuffer[512];
const char *evShowChanInfo(int dig, int level, int nbds)
{
    if ((dig >= 0) && (dig < EVP_NUM_PORT_TOKS)) {
	int CPB = evPortToks[dig].ChansPerBoard;
	sprintf(evSCBuffer, "[ %3d pins @ %5s ]", nbds * CPB, evGetUserLevelName(level));
	return evSCBuffer;
    }
    return "";
}

/* ***************************************************************************** */

#define EVP_NUM_CHANS		4096
#define EVP_CHANS_PER_GROUP	16
#define EVP_MAGIC_NUM		0x13472345
#define EVP_MAGIC_NUM2		0x17315423

struct evPPXStruct {
    int Magic;
    ev_PP_error_codes EStat;
    int DType;
    int Port;
    int InSim;
    int InDiags;
    int FileFound;
    int NChans;
    int PinShift;
    int NGroups;
    int DiagOverride;
    int NFloating;
    int CertNum;
    ev_PP_frequency_levels MaxFLevel; 
    ev_PP_frequency_levels MaxFloating; 
    bool EnumOptions[ev_PP_max_enum_options];
    ev_PP_test_options Options;
    ev_PP_frequency_levels FLevel[EVP_NUM_CHANS/EVP_CHANS_PER_GROUP];
    short int Floating[ev_PP_MaxFrequencyLevel];
    short int BoardLicense[utl_PP_MaxBoardLicense];
    bool EnumOptionsHW[ev_PP_max_enum_options];		// What came from HW license
    ev_PP_test_options OptionsHW;
    short int BoardLicenseHW[utl_PP_MaxBoardLicense];
    int Magic2;
};

static evPPXStruct *evGetPtr(const evPricePerfStruct *ptr)
{
    if (ptr != NULL) {
        static evPPXStruct *Cache = NULL;
        if (Cache == NULL) {
    	    int off = 23 + ((LHostId() & 0x7fffffff) % 41);
	    int *arr = (int *)ptr;
	    Cache = (evPPXStruct *) &(arr[off]);
        }
        return Cache;
    }
    return NULL;
}

void writeDescriptionFile( const evPricePerfStruct *pps, const char *ltx, const char *tester) {
    char buff[32768];
    char idbuff[32768];
     int nbytes = pps->Id(idbuff, 32768);
     sprintf(buff, "%s/testers/%s/user_data/license_description", (ltx == NULL) ? "/opt/ltx" : ltx, tester);
     FILE *fp = fopen(buff, "w");
     if (fp != NULL) {
	     if (nbytes > 0)
             	fprintf(fp, "%s", idbuff);
             fclose(fp);
             chmod(buff, 438);		// 438 decimal is 1B6 hex which is 666 octal
     }
}

static void evCopyHW2User(evPPXStruct *Ptr)
{
    if (Ptr != NULL) {
        int ii = 0;
        Ptr -> Options = Ptr -> OptionsHW;
        for (ii = 0; ii < utl_PP_MaxBoardLicense; ii++)
            Ptr -> BoardLicense[ii] = Ptr -> BoardLicenseHW[ii];
        for (ii = 0; ii < ev_PP_max_enum_options; ii++)
            Ptr -> EnumOptions[ii] = Ptr -> EnumOptionsHW[ii];
    }
}

static void evCopyUser2HW(evPPXStruct *Ptr)
{
    if (Ptr != NULL) {
        int ii = 0;
        Ptr -> OptionsHW = Ptr -> Options;
        for (ii = 0; ii < utl_PP_MaxBoardLicense; ii++)
            Ptr -> BoardLicenseHW[ii] = Ptr -> BoardLicense[ii];
        for (ii = 0; ii < ev_PP_max_enum_options; ii++)
            Ptr -> EnumOptionsHW[ii] = Ptr -> EnumOptions[ii];
    }
}

#define evTokens  " -|'`\n\r;,"
#define evOpenPar '('
#define evClosePar ')'

ev_PP_error_codes evPricePerfStruct::
Init(int port, int issim, int nchans, int pmod)
{
    int ii = 0;
    int *arr = (int *)this;
    if (pmod != 0) {		/* initial call to init the structure */
#if defined(LINUX)
	unsigned int s = LHostId();
        int code = rand_r(&s) & 7;
        int next = (rand_r(&s) & 15) + 7;
#else			// SUNOS
	srand(LHostId());
	int code = rand() & 7;		// Please do not covert this to rand_r. It is not supported on Solaris but this code is. This part of the file does not run multi-threaded.
	int next = (rand() & 15) + 7;
#endif
    	for (ii = 0; ii < sizeof(evPricePerfStruct) / sizeof(int); ii++) {
	    if (ii == next) {
#if defined(LINUX)
		code = rand_r(&s) & 7;
		next = ii + ((rand_r(&s) & 15) + 7);
#else			// SUNOS
		code = rand() & 7;
		next = ii + ((rand() & 15) + 7);
#endif
	    }
	    arr[ii] = code;
	}
	arr[0] = nchans;
	arr[3] = pmod;
  	arr[7] = EVP_MAGIC_NUM;
  	arr[11] = EVP_MAGIC_NUM2;
	return ev_PP_no_errors;
    }
    evPPXStruct *Ptr = evGetPtr(this);
    if ((Ptr -> Magic == EVP_MAGIC_NUM) && (Ptr -> Magic2 == EVP_MAGIC_NUM2))
	return ev_PP_no_errors;		/* Already initialized */

    nchans = ((arr[7] == EVP_MAGIC_NUM) && (arr[11] == EVP_MAGIC_NUM2)) ? arr[0] : EVP_NUM_CHANS;
    pmod = ((arr[7] == EVP_MAGIC_NUM) && (arr[11] == EVP_MAGIC_NUM2)) ? arr[1] : 64;

    arr[3] = arr[4]; arr[0] = arr[7] = arr[8]; arr[11] = arr[12];

    if ((port < 0) || (port >= EVP_NUM_PORT_TOKS))
	return ev_PP_no_errors;			/* licensing not supported on this port */

    if ((sizeof(evPPXStruct) + (sizeof(int) * 64)) > (sizeof(double) * EV_PRICE_PERF_STRUCT_SIZE))
	return ev_PP_software_issue;

    Ptr -> Magic = EVP_MAGIC_NUM;
    Ptr -> Magic2 = EVP_MAGIC_NUM2;
    Ptr -> Port = port;
    Ptr -> DType = ev_PP_unknown_port;
    Ptr -> EStat = ev_PP_no_errors;
    Ptr -> InSim = issim & 1;
    Ptr -> InDiags = (issim & 0x20) ? 1 : 0;
    Ptr -> CertNum = -1;
    Ptr -> NChans = (nchans < EVP_NUM_CHANS) ? nchans : EVP_NUM_CHANS;
    Ptr -> NGroups = 0;
    int lpmod = evGetNumChansPerGroup(Ptr -> Port);
    Ptr -> PinShift = 6;		/* 64 pin groups */
    if (lpmod == 16)
	Ptr -> PinShift = 4;
    else if (lpmod <= 32)
	Ptr -> PinShift = 5;
    else if (lpmod <= 64)
	Ptr -> PinShift = 6;
    else if (lpmod <= 128)
	Ptr -> PinShift = 7;
    else
	Ptr -> PinShift = 8;
    Ptr -> DiagOverride = (getenv("EV_OVERRIDE_DIAG_LICENSE") != NULL) ? 1 : 0;
    Ptr -> NFloating = 0;

    bool EnableAll = ((Ptr -> InSim != 0) || (Ptr -> InDiags != 0));
    evTokInfo *rtoks = evPortToks[Ptr -> Port].Tok;
    int nrtoks = evPortToks[Ptr -> Port].NTok;
    Ptr -> MaxFLevel = ev_PP_frequency_levels (evGetMaxValue(Ptr -> Port, 1));

    Ptr -> Options = EnableAll ? ev_PP_all_options : ev_PP_no_test_options;
    Ptr -> OptionsHW = ev_PP_no_test_options;
    for (ii = 0; ii < (sizeof(Ptr -> FLevel)/sizeof(ev_PP_frequency_levels)); ii++)
	Ptr -> FLevel[ii] = EnableAll ? Ptr -> MaxFLevel : ev_PP_SVM_Rate;
    for (ii = 0; ii < (sizeof(Ptr -> Floating)/sizeof(short int)); ii++)
	Ptr -> Floating[ii] = 0;
    for (ii = 0; ii < (sizeof(Ptr -> BoardLicense)/sizeof(short int)); ii++) {
	Ptr -> BoardLicense[ii] = EnableAll ? 100 : 0;
        Ptr -> BoardLicenseHW[ii] = 0;
    }
    for (ii = 0; ii < sizeof(Ptr -> EnumOptions)/sizeof(bool); ii++) {
        int gr = evGetEnumGroupNum(ii);
        int comp_min = evGetEnumGroupMin(gr);
        int comp = EnableAll ? evGetEnumGroupMax(gr) : comp_min;
        Ptr -> EnumOptions[ii] = (ii == comp) ? true : false;
        Ptr -> EnumOptionsHW[ii] = (ii == comp_min) ? true : false;
    }

					/* Open the license file and stuff all the fields */
    char *ltx = getenv("LTX");
    char *tester = getenv("LTX_TESTER");
    if (tester == NULL) {
	if (EnableAll)
	    Ptr -> EStat = ev_PP_no_errors;
	else {
	    Ptr -> EStat = ev_PP_missing_file;
	    Ptr -> DiagOverride = 1;		/* force maximum diagnostic testing */
	}
        if (EnableAll)
            evCopyUser2HW(Ptr);
	return Ptr -> EStat;
    }

    char buff[32768];
    sprintf(buff, "%s/testers/%s/unison_pwrup/ev_license.dat", (ltx == NULL) ? "/opt/ltx" : ltx, tester);
    FILE *fp = fopen(buff, "r");
    if (fp == NULL) {
    	sprintf(buff, "%s/testers/%s/pwrup/ev_license.dat", (ltx == NULL) ? "/opt/ltx" : ltx, tester);
    	fp = fopen(buff, "r");
     }
    if (fp == NULL) {
    	Ptr -> FileFound = 0;
	if (EnableAll)
	    Ptr -> EStat = ev_PP_no_errors;
	else {
	    Ptr -> EStat = ev_PP_missing_file;
	    Ptr -> DiagOverride = 1;		/* force maximum diagnostic testing */
	}
        if (EnableAll)
            evCopyUser2HW(Ptr);
        writeDescriptionFile(this, ltx, tester);
	return Ptr -> EStat;
    }

    Ptr -> FileFound = 1;
    int ntoks = 0;
    char toks[1024][32];
    char code[1024];
    code[0] = '\0';
    int code_open = 0;
    int done = 0;
    char* l;
    while((done == 0) && (fgets(buff, 32768, fp) != NULL)) {
#if defined(LINUX)
	char *tok = strtok_r(buff, evTokens, &l);
#else
        char *tok = strtok(buff, evTokens);		// SUNOS
#endif
	if (tok != NULL) {
	    if (tok[0] != '#') {		/* not a comment line */
		while((done == 0) && (tok != NULL)) {
		    if (strchr(tok, evOpenPar) != NULL) {
			char *endp = strchr(tok, evClosePar);
			if (endp != NULL) {
			    *endp = '\0';
			    done = 1;
			}
			else
			    code_open = 1;
			if (strlen (tok) > 1)
			    strcat(code, ++tok);
		    }
		    else if (code_open != 0) {
			char *endp = strchr(tok, evClosePar);
			if (endp != NULL) {
			    *endp = '\0';
			    done = 1;
			    code_open = 0;
			}
			if (strlen (tok) > 1)
			    strcat(code, ++tok);
		    }
		    else if (strlen(tok) > 0)
			strcpy(toks[ntoks++], tok);
#if defined(LINUX)
		    tok = strtok_r(NULL, evTokens, &l);
#else
		    tok = strtok(NULL, evTokens);
#endif
		}
	    }
	}
    }
    fclose(fp);

    if (ntoks < 1) {
	Ptr -> EStat = EnableAll ? ev_PP_no_errors : ev_PP_invalid_file;
        if (EnableAll)
            evCopyUser2HW(Ptr);
        writeDescriptionFile(this, ltx, tester);
	return Ptr -> EStat;
    }
 
    if (EnableAll == false) {			/* need to validate encoding */
	char buff2[8192];
	strcpy (buff2, toks[0]);
	for (int zz = 1; zz < ntoks; zz++) {
	    strcat(buff2, "_");
	    strcat(buff2, toks[zz]);
	}
	if (evValidateStr(buff2, code) == 0) {
	    Ptr -> EStat = ev_PP_invalid_file;
            if (EnableAll)
                evCopyUser2HW(Ptr);
            writeDescriptionFile(this, ltx, tester);
	    return Ptr -> EStat;
	}
    }

    Ptr -> CertNum = -1;
    int startl = 1;
    if ((ntoks > 1) && isdigit(toks[1][0])) {
	int certnum = atoi(toks[1]);
	if (certnum > 0)
	    Ptr -> CertNum = certnum;
	startl++;
    }
						/* now just covert the tokens */
    int opts = 0;;
    int flevel[(EVP_NUM_CHANS/EVP_CHANS_PER_GROUP) + 1];
    memset(flevel, char(-1), sizeof(flevel));

    int last_slot = -1; 
    int last_flevel = -1;
    int last_board = -1;
    for (ii = startl; ii < ntoks; ii++) {
	if (isdigit(toks[ii][0])) {
	    if ((last_slot >= 0) && (rtoks[last_slot].Field == ev_PP_frequency)) {
	    	int oper = atoi(toks[ii]);
	    	if ((oper >= 0) && (oper < (sizeof(flevel)/sizeof(int))))
		    flevel[oper] = rtoks[last_slot].Bits;
	    }
	    if ((last_flevel >= 0) && (last_flevel < ev_PP_MaxFrequencyLevel)) {
	    	int num_ch = atoi(toks[ii]);
		if ((num_ch > 0) && (num_ch < Ptr -> NChans))
		    Ptr -> Floating[last_flevel] = num_ch;
	    }
	    if ((last_board >= 0) && (last_board < utl_PP_MaxBoardLicense)) {
	    	int num_bd = atoi(toks[ii]);
		if ((num_bd > 0) && (num_bd < 512))		// arbitrary limit
		    Ptr -> BoardLicenseHW[last_board] = num_bd;
	    }
	}
	else {
	    last_slot = -1;
	    last_flevel = -1;
	    last_board = -1;
	    for (int zz = 0; zz < nrtoks; zz++) {
		if (strcmp(toks[ii], rtoks[zz].Name) == 0) {
		    switch (rtoks[zz].Field) {
			case ev_PP_options:
			    opts |= rtoks[zz].Bits;
			    break;
                        case ev_PP_enum_options:
                            evSetEnumEnable(rtoks[zz].Bits, Ptr -> EnumOptionsHW);
                            break;
		    	case ev_PP_frequency:
			    last_slot = zz;
			    break;
		    	case ev_PP_dig_type:
			    Ptr -> DType = rtoks[zz].Bits;	// file overrides default
			    break;
			case ev_PP_floating:
			    last_flevel = rtoks[zz].Bits;
			    break;
			case ev_PP_board_license:
			    last_board = rtoks[zz].Bits;
			    break;
			default:
			    break;
		    }
		    break;
		}
	    }
	}
    }

    Ptr -> OptionsHW = (ev_PP_test_options) opts;
    int nslots = Ptr -> NChans >> Ptr -> PinShift;
    if (flevel[0] >= 0) {
	for (ii = 0; ii < nslots; ii++)
	    Ptr -> FLevel[ii] = (ev_PP_frequency_levels) flevel[0];
    }
    else {
	for (ii = 0; ii < nslots; ii++) {
	    if (flevel[ii + 1] >= 0) {
		Ptr -> NGroups = ii + 1;
	    	Ptr -> FLevel[ii] = (ev_PP_frequency_levels) flevel[ii + 1];
	    }
	}
    }
    int maxfl = 0;
    int nfl = 0;
    for (ii = 0; ii < ev_PP_MaxFrequencyLevel; ii++) {
	if (Ptr -> Floating[ii] > 0) {
	    nfl += Ptr -> Floating[ii];
	    maxfl = ii;
	}
    }
    Ptr -> NFloating = nfl;
    Ptr -> MaxFloating = ev_PP_frequency_levels(maxfl);
    
    evCopyHW2User(Ptr);

    writeDescriptionFile(this, ltx, tester);
    return ev_PP_no_errors;
}

ev_PP_error_codes evPricePerfStruct::
DownGrade(const char *path_file)
{
    if (path_file != NULL) {
        FILE *fp = fopen(path_file, "r");
        if (fp != NULL) {
            char buff[32768];
            int ii = 0;
            evPPXStruct *Ptr = evGetPtr(this);
            if ((Ptr -> Magic != EVP_MAGIC_NUM) || (Ptr -> Magic2 != EVP_MAGIC_NUM2))
                return ev_PP_software_issue;
            if (Ptr -> InDiags)
                return ev_PP_no_errors;
            evTokInfo *rtoks = evPortToks[Ptr -> Port].Tok;
            int nrtoks = evPortToks[Ptr -> Port].NTok;
            int ntoks = 0;
            char toks[1024][32];
            char code[1024];
            code[0] = '\0';
            int code_open = 0;
            int done = 0;
            char* l;
            while((done == 0) && (fgets(buff, 32768, fp) != NULL)) {
#if defined(LINUX)
        	char *tok = strtok_r(buff, evTokens, &l);
#else
        	char *tok = strtok(buff, evTokens);
#endif
        	if (tok != NULL) {
        	    if (tok[0] != '#') {		/* not a comment line */
        		while((done == 0) && (tok != NULL)) {
        		    if (strchr(tok, evOpenPar) != NULL) {
        			char *endp = strchr(tok, evClosePar);
        			if (endp != NULL) {
        			    *endp = '\0';
        			    done = 1;
        			}
        			else
        			    code_open = 1;
        			if (strlen (tok) > 1)
        			    strcat(code, ++tok);
        		    }
        		    else if (code_open != 0) {
        			char *endp = strchr(tok, evClosePar);
        			if (endp != NULL) {
        			    *endp = '\0';
        			    done = 1;
        			    code_open = 0;
        			}
        			if (strlen (tok) > 1)
        			    strcat(code, ++tok);
        		    }
        		    else if (strlen(tok) > 0)
        			strcpy(toks[ntoks++], tok);
#if defined(LINUX)
        		    tok = strtok_r(NULL, evTokens, &l);
#else
        		    tok = strtok(NULL, evTokens);
#endif
        		}
        	    }
        	}
            }
            fclose(fp);
            int startl = 1;
            if (ntoks < 1)
                return ev_PP_invalid_file;

            if ((ntoks > 1) && isdigit(toks[1][0])) {
        	int certnum = atoi(toks[1]);
        	startl++;
            }
						/* now just covert the tokens */
            int opts = 0;;
            int last_slot = -1; 
            int last_flevel = -1;
            int last_board = -1;
            short int bd_license[utl_PP_MaxBoardLicense];
            memset(bd_license, char(0), sizeof(bd_license));
            bool enum_opts[ev_PP_max_enum_options];
            memset(enum_opts, char(false), sizeof(enum_opts));
            int ngroups = evGetEnumNumGroups();
            for (ii = 0; ii < ngroups; ii++) {
                int enum_val = evGetEnumGroupMin(ii);
                if (enum_val >= 0)
                    enum_opts[enum_val] = true;
            }
            for (ii = startl; ii < ntoks; ii++) {
        	if (isdigit(toks[ii][0])) {
        	    if ((last_board >= 0) && (last_board < utl_PP_MaxBoardLicense)) {
        	    	int num_bd = atoi(toks[ii]);
        		if ((num_bd > 0) && (num_bd < 512))		// arbitrary limit
        		    bd_license[last_board] = num_bd;
        	    }
        	}
        	else {
        	    last_slot = -1;
        	    last_flevel = -1;
        	    last_board = -1;
        	    for (int zz = 0; zz < nrtoks; zz++) {
        		if (strcmp(toks[ii], rtoks[zz].Name) == 0) {
        		    switch (rtoks[zz].Field) {
        			case ev_PP_options:
        			    opts |= rtoks[zz].Bits;
        			    break;
                                case ev_PP_enum_options:
                                    evSetEnumEnable(rtoks[zz].Bits, enum_opts);
                                    break;
        			case ev_PP_board_license:
        			    last_board = rtoks[zz].Bits;
        			    break;
        			default:
        			    break;
        		    }
        		    break;
        		}
        	    }
        	}
            }

            evCopyHW2User(Ptr);		// Initialize user area to HW settings, allows this method to be called more than once
			// Take the minimum of this file and the HW file
            Ptr -> Options = (ev_PP_test_options) (Ptr -> OptionsHW & opts);
            for (ii = 0; ii < utl_PP_MaxBoardLicense; ii++)
                if ((Ptr -> BoardLicenseHW[ii] > 0) && (bd_license[ii] < Ptr -> BoardLicenseHW[ii]))
                    Ptr -> BoardLicense[ii] = bd_license[ii];
            int num_groups = evGetEnumNumGroups();
            for (int gr = 0; gr < num_groups; gr++) {
                for (ii = 0; ii < ev_PP_max_enum_options; ii++) {
                    if (evGetEnumGroupNum(ii) == gr) {
                        if (Ptr -> EnumOptionsHW[ii])	// If I get here first, HW is lower
                            break;
                        if (enum_opts[ii]) {		// If I get here first, enum_opt is lower
                            evSetEnumEnable(ii, Ptr -> EnumOptions);
                            break;
                        }
                    }
                }
            }
            Ptr -> FileFound = 1;
            return ev_PP_no_errors;
        }
    }
    return ev_PP_missing_file;
}

ev_PP_frequency_levels intPricePerfStruct::
GetFreqLevel(int channel) const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if ((Ptr -> Magic == EVP_MAGIC_NUM) && (channel >= 0) && (channel < Ptr -> NChans))
	return Ptr -> FLevel[channel >> Ptr -> PinShift];
    return ev_PP_SVM_Rate;
}

ev_PP_test_options evPricePerfStruct::
GetTestOptions() const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if (Ptr -> Magic == EVP_MAGIC_NUM)
    	return Ptr -> Options;
    return ev_PP_no_test_options;
}

bool evPricePerfStruct::
TestOptionByName(const char *name) const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if ((Ptr -> Magic == EVP_MAGIC_NUM) && (name != NULL) && (strlen(name) > 0)) {
        evTokInfo *rtoks = evPortToks[Ptr -> Port].Tok;
        int nrtoks = evPortToks[Ptr -> Port].NTok;
	for (int zz = 0; zz < nrtoks; zz++) {
	    if ((rtoks[zz].Field == ev_PP_options) && (strcmp(rtoks[zz].Name, name) == 0)) {
	        if ((rtoks[zz].Bits > 0) && (rtoks[zz].Bits & Ptr -> Options))
                    return true;
                return false;
            }
	    if ((rtoks[zz].Field == ev_PP_enum_options) && (strcmp(rtoks[zz].Name, name) == 0)) {
                if ((rtoks[zz].Bits >= 0) && (rtoks[zz].Bits < ev_PP_max_enum_options))
                    return Ptr -> EnumOptions[rtoks[zz].Bits];
                return false;
            }
        }
    }
    return false;
}

int evPricePerfStruct::
GetNumBoardsLicensed(const char *name) const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if ((Ptr -> Magic == EVP_MAGIC_NUM) && (name != NULL) && (strlen(name) > 0)) {
        evTokInfo *rtoks = evPortToks[Ptr -> Port].Tok;
        int nrtoks = evPortToks[Ptr -> Port].NTok;
	for (int zz = 0; zz < nrtoks; zz++) {
	    if ((rtoks[zz].Field == ev_PP_board_license) && (strcmp(rtoks[zz].Name, name) == 0)) {
		int ind = rtoks[zz].Bits;
		if ((ind >= 0) && (ind < utl_PP_MaxBoardLicense))
		    return Ptr -> BoardLicense[ind];
		return 0;
	    }
	}
    }
    return 0;
}

int intPricePerfStruct::
GetNumFloatingBds() const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if (Ptr -> Magic == EVP_MAGIC_NUM)
	return Ptr -> NFloating;
    return 0;
}

int evPricePerfStruct::
GetCertificationNum() const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if (Ptr -> Magic == EVP_MAGIC_NUM)
	return Ptr -> CertNum;
    return -1;
}

int intPricePerfStruct::
GetNumFloatingBds(ev_PP_frequency_levels freq) const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if ((Ptr -> Magic == EVP_MAGIC_NUM) && (freq > ev_PP_SVM_Rate) && (freq < ev_PP_MaxFrequencyLevel))
	return Ptr -> Floating[freq];
    return 0;
}

ev_PP_frequency_levels intPricePerfStruct::
GetMaxFloatingLevel() const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if (Ptr -> Magic == EVP_MAGIC_NUM)
	return Ptr -> MaxFloating;
    return ev_PP_SVM_Rate;
}

ev_PP_frequency_levels evPricePerfStruct::
GetDiagFreqLevel(int channel) const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if ((Ptr -> Magic == EVP_MAGIC_NUM) && (channel >= 0) && (channel < Ptr -> NChans)) {
	ev_PP_frequency_levels lev = Ptr -> FLevel[channel >> Ptr -> PinShift];
	if (lev < Ptr -> MaxFloating)
	    lev = Ptr -> MaxFloating;
	return (Ptr -> DiagOverride) ? Ptr -> MaxFLevel : lev;
    }
    return ev_PP_SVM_Rate;
}

ev_PP_test_options evPricePerfStruct::
GetDiagTestOptions() const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if (Ptr -> Magic == EVP_MAGIC_NUM)
    	return (Ptr -> DiagOverride) ? ev_PP_all_options : Ptr -> Options;
    return ev_PP_no_test_options;
}

void evPricePerfStruct::
DisplayErrors(FILE *fp) const
{
    if (fp == NULL)
	fp = stderr;
    evPPXStruct *Ptr = evGetPtr(this);
    if ((Ptr -> Magic == EVP_MAGIC_NUM) && (Ptr -> EStat != ev_PP_no_errors))  {
	char buff[8192];
	char *ltx = getenv("LTX");
	char *ltester = getenv("LTX_TESTER");
	sprintf(buff, "%s/testers/%s/pwrup/ev_license.dat", (ltx != NULL) ? ltx : "/opt/ltx",
			(ltester != NULL) ? ltester : "???");
	switch(Ptr -> EStat) {
	    case ev_PP_invalid_file:
		fprintf(fp, "***************************************************************************\n");
		fprintf(fp, "* WARNING!  Hardware license file is either corrupt or invalid.           *\n");
		fprintf(fp, "*           %-62s*\n", buff);
		fprintf(fp, "*           Minimum license configuration will be enabled!                *\n");
		fprintf(fp, "***************************************************************************\n");
		break;
	    case ev_PP_missing_file:			// Silent for UTL
	    case ev_PP_software_issue:
		break;
	}
    }
}

int evPricePerfStruct::
Id(char *str, int blen) const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if ((Ptr -> Magic == EVP_MAGIC_NUM) && (str != NULL)) {
	str[0] = '\0';
	char buff[16384];
    	evTokInfo *rtoks = evPortToks[Ptr -> Port].Tok;
    	int nrtoks = evPortToks[Ptr -> Port].NTok;
	int ii = 0, zz = 0;
	const char *dname = NULL;
	int omit_freq = 0;
	for (ii = 0; ii < nrtoks; ii++) {
	    if (rtoks[ii].Field == ev_PP_dig_type) {
		dname = rtoks[ii].Name;
		omit_freq = rtoks[ii].Flags & ev_PP_omit_freq_display ? 1 : 0;
		break;
	    }
	}
	if ((Ptr -> EStat == ev_PP_no_errors) && (Ptr -> FileFound != 0)) {
	    if (Ptr -> Port == ev_PP_UTL_port)
		sprintf(buff, "HW License: ");
	    else
	    	sprintf(buff, "%s %s: ", (Ptr -> EStat == ev_PP_no_errors) ? "Licensed" : "Unlicensed", 
				(dname != NULL) ? dname : "???");
	    int first_done = 0;
	    if (Ptr -> Options != ev_PP_no_test_options) {
	    	for (ii = 0; ii < nrtoks; ii++) {
		    if ((rtoks[ii].Field == ev_PP_options) && (rtoks[ii].Bits & Ptr -> Options)) {
		    	const char *oname = evFindOptionName(rtoks[ii].Bits);
		    	if (oname != NULL) {
		    	    if (first_done) strcat(buff, ", "); else first_done = 1;
		    	    strcat(buff, oname);
		    	}
		    }
	    	}
	    }
            for (ii = 0; ii < nrtoks; ii++) {
                if ((rtoks[ii].Field == ev_PP_enum_options) && (rtoks[ii].Bits < sizeof(Ptr -> EnumOptions)) && Ptr -> EnumOptions[rtoks[ii].Bits]) {
		    const char *oname = evFindEnumOptionName(rtoks[ii].Bits);
                    if (oname != NULL) {
                        if (first_done) strcat(buff, ", "); else first_done = 1;
                        strcat(buff, oname);
                    }
                }
            }
	    if (Ptr -> CertNum >= 100000) {
	    	if (first_done) strcat(buff, ", "); else first_done = 1;
	    	strcat(buff, "Factory License"); 
	    }
	    else if (Ptr -> CertNum >= 0) {
	    	if (first_done) strcat(buff, ", "); else first_done = 1;
	    	strcat(buff, "Certificate ");
	    	char buffx[32];
	    	sprintf(buffx, "%d", Ptr -> CertNum);
	    	strcat(buff, buffx);
	    }
  	    strcat(buff, "\n");

	    if (omit_freq == 0) {
	    	int GFlags[ev_PP_MaxFrequencyLevel][EVP_NUM_CHANS/(EVP_CHANS_PER_GROUP * 32)];
	    	memset(GFlags, 0, sizeof(GFlags));
	    	int NG[ev_PP_MaxFrequencyLevel];
	    	memset(NG, 0, sizeof(NG));
	    	int num_slots = Ptr -> NChans >> Ptr -> PinShift;
	    	int pins_per_slot = 1 << Ptr -> PinShift;
	    	if (Ptr -> NGroups < 1) {
		    int lev = Ptr -> FLevel[0];
		    for (ii = 0; ii < num_slots; ii++)
		    	GFlags[lev][ii >> 5] |= (1 << (ii & 0x1F));
		    NG[lev] = num_slots;
	    	}
	    	else {
		    for (ii = 0; ii < Ptr -> NGroups; ii++) {
		    	int lev = Ptr -> FLevel[ii];
		    	GFlags[lev][ii >> 5] |= (1 << (ii & 0x1F));
		    	NG[lev]++;
		    }
	    	}
	     	int first = 1;
	     	for (ii = 0; ii < ev_PP_MaxFrequencyLevel; ii++) {
		    if (NG[ii] > 0) {
		    	if (first) {
			    strcat(buff, "     Frequency: ");
			    first = 0;
		    	}
		    	else
			    strcat(buff, "\n                ");
		        for (zz = 0; zz < nrtoks; zz++) {
			    if ((rtoks[zz].Field == ev_PP_frequency) && (rtoks[zz].Bits == ii)) {
			    	char buffy[128];
			    	sprintf(buffy, "%12s (%5s) ", rtoks[zz].Name, evGetUserLevelName(ii));
			    	strcat(buff, buffy);
			    	break;
			    }
		    	}

		    	int open = -1;
		    	int ndone = 0;
		    	for (zz = 0; zz < num_slots; zz++) {
			    if (GFlags[ii][zz >> 5] & (1 << (zz & 0x1F))) {
			    	if (open < 0)
				    open = zz;
			    }
			    else if (open >= 0) {
			    	if (ndone > 0)
				    strcat(buff, ", ");
			    	char buffx[128];
			    	if (ndone > 0)
				    sprintf(buffx, "%d .. %d", open * pins_per_slot, (zz * pins_per_slot) - 1);
			    	else
				    sprintf(buffx, "%3d .. %d", open * pins_per_slot, (zz * pins_per_slot) - 1);
			    	strcat(buff, buffx);
			    	open = -1;
			    	ndone++;
			    }
		    	}
		    }
	    	}
	    	if (Ptr -> NFloating > 0) {
		    first = 1;
		    for (ii = 0; ii < ev_PP_MaxFrequencyLevel; ii++) {
		    	if (Ptr -> Floating[ii] > 0) {
			    if (first) {
			    	strcat(buff, "\n      Floating: ");
			    	first = 0;
			    }
			    else
			    	strcat(buff, "\n                ");
			    for (zz = 0; zz < nrtoks; zz++) {
			    	if ((rtoks[zz].Field == ev_PP_frequency) && (rtoks[zz].Bits == ii)) {
				    char buffy[128];
				    sprintf(buffy, "%12s (%5s) %3d board/s (%d pins)", rtoks[zz].Name, 
					evGetUserLevelName(ii), Ptr -> Floating[ii], 
					Ptr -> Floating[ii] * evGetNumChansPerBoard(Ptr -> Port));
				    strcat(buff, buffy);
				    break;
			        }
			    }
		    	}
		    }
	    	}
	    }
	    int first = 1;
	    for (ii = 0; ii < utl_PP_MaxBoardLicense; ii++) {
		if (Ptr -> BoardLicense[ii] > 0) {
		    for (zz = 0; zz < nrtoks; zz++) {
			if ((rtoks[zz].Field == ev_PP_board_license) && (rtoks[zz].Bits == ii)) {
  		    	    if (first) {
			    	strcat(buff, "\n      Board Licenses: ");
			    	first = 0;
		    	    }
		    	    else
			    	strcat(buff, "\n                      ");
			    char buffy[128];
			    sprintf(buffy, "%12s - %3d board/s - %s", rtoks[zz].Name, Ptr -> BoardLicense[ii], evGetBoardLicenseDesc(ii));
			    strcat(buff, buffy);
			    break;
			}
		    }
		}
	    }

	    int len = strlen(buff);
	    if (len > blen) {
	        strncpy(str, buff, blen-1);
	        str[blen-1] = '\0';
	        return blen - 1;
	    }
	    strcpy(str, buff);
	    return len;
	}
    }
    return 0;
}

void intPricePerfStruct::
DebugDump(FILE *fp, int) const
{
    evPPXStruct *Ptr = evGetPtr(this);
    if (Ptr -> Magic == EVP_MAGIC_NUM) {
	fprintf(fp, "        Dump of Price Performance config\n");
    	evTokInfo *rtoks = evPortToks[Ptr -> Port].Tok;
    	int nrtoks = evPortToks[Ptr -> Port].NTok;
	int ii = 0;
	fprintf(fp, "        Digital : ");
	for (ii = 0; ii < nrtoks; ii++) {
	    if (rtoks[ii].Field == ev_PP_dig_type) {
		fprintf(fp, "%s", rtoks[ii].Name);
		break;
	    }
	}
	fprintf(fp, "\n");

	if (Ptr -> Options != ev_PP_no_test_options) {
	    fprintf(fp, "        Options :");
	    for (ii = 0; ii < nrtoks; ii++)
		if ((rtoks[ii].Field == ev_PP_options) && (rtoks[ii].Bits & Ptr -> Options))
		    fprintf(fp, " %s", rtoks[ii].Name);
	}
        for (ii = 0; ii < nrtoks; ii++)
            if ((rtoks[ii].Field == ev_PP_enum_options) && (Ptr -> EnumOptions[rtoks[ii].Bits]))
		fprintf(fp, " %s", rtoks[ii].Name);
	fprintf(fp, "\n        Frequency Modes :\n");
    	int nslots = Ptr -> NChans >> Ptr -> PinShift;
	for (ii = 0; ii < nslots; ii++) {
	    for (int zz = 0; zz < nrtoks; zz++) {
		if ((rtoks[zz].Field == ev_PP_frequency) && (rtoks[zz].Bits == Ptr -> FLevel[ii])) {
		    fprintf(fp, "            Slot %2d = %s\n", ii, rtoks[zz].Name);
		    break;
		}
	    }
	}
	fprintf(fp, "\n        Floating Licenses : %d\n", Ptr -> NFloating);
  	if (Ptr -> NFloating > 0) {
	    for (ii = 0; ii <= Ptr -> MaxFloating; ii++) {
		if (Ptr -> Floating[ii] > 0) {
	    	    for (int zz = 0; zz < nrtoks; zz++)
			if ((rtoks[zz].Field == ev_PP_floating) && (rtoks[zz].Bits == ii))
		    	    fprintf(fp, "            %15s = %3d boards\n", rtoks[zz].Name, Ptr -> Floating[ii]);
		    break;
		}
	    }
	}
	fprintf(fp, "\n        Floating Licenses : %d\n", Ptr -> NFloating);
	for (ii = 0; ii < utl_PP_MaxBoardLicense; ii++) {
	    if (Ptr -> BoardLicense[ii] > 0) {
	    	for (int zz = 0; zz < nrtoks; zz++)
		    if ((rtoks[zz].Field == ev_PP_board_license) && (rtoks[zz].Bits == ii))
		    	fprintf(fp, "            %15s = %3d boards\n", rtoks[zz].Name, Ptr -> BoardLicense[ii]);
		break;
	   }
	}
    }
}

