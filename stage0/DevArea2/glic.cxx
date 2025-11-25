#include <stdio.h>
#include <unistd.h>
#include <strings.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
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

#define Tokens  " -|'`\n\r;"

static int evPR2[] = { 2 , 3 , 5 , 7 , 11 , 13 , 17 , 19 , 23 , 29 , 31 , 37 , 41 , 43 , 47
, 53 , 59 , 61 , 67 , 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131 };

static int evCharSet[] = { 't', 'u', 'v', 'w', 'A', 'B', 'C', 'D', 'X', 'Y', 'Z', '_', 
    'f', 'g', 'h', 'i', 'j', '5', '6', '7', '8', '9', '0', '1', '2', '3', '4', 
    'N', 'O', 'P', 'Q', 'R', 'p', 'q', 'r', 's', 'k', 'l', 'm', 'n', 'o' , 
    'S', 'T', 'U', 'V', 'W', 'a', 'b', 'c', 'd', 'e', 'I', 'J', 'K', 'L', 'M', 
    'E', 'F', 'G', 'H', 'x', 'y' };
#define EV_CH_SIZE	(sizeof(evCharSet)/sizeof(int))

#define EV_MAJREV	2
#define EV_MINREV	0

extern int evStripString(const char *str, char *buff, int blen);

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
    int ret = seed % 61;		/* first prime below 63 used characters */
    if (ret == 0)
        ret = seed % 59;		/* second prime below 63 used characters */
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

#define EV_NUM_NIB	8
#define EV_BLENGTH	32768

static int evEncodeStr(long codenum, const char *inbuff, char *outbuff, int outlen, long encodeid = 0)
{
    if (outbuff == NULL)
	return 0;
    int seed = evGetSeed(codenum);
    int idseed = (encodeid != 0) ? evGetSeed(encodeid) : seed;
    char buff[EV_BLENGTH];
    int offs = 0;
    int ii = 0;
    for (ii = 0; ii < EV_NUM_NIB; ii++) {
	int val1 = ((codenum >> (4 * ii)) & 0xF);
	buff[offs++] = evInt2Ch((idseed + val1 + ii) % EV_CH_SIZE);
    }
    if (inbuff != NULL) {
	if (evValidStr(inbuff) == 0)
	    return 0;

    	int len = strlen(inbuff);
    	for (ii = 0; ii < len; ii++) {
	    if (evValidChar(inbuff[ii]))
	    	buff[offs++] = evInt2Ch((seed + evCh2Int(inbuff[ii]) + ii) % EV_CH_SIZE);
	}
    }
    buff[offs] = '\0';
    if (offs > outlen) {
	outbuff[0] = '\0';
	return 0;
    }
    for (ii = 0; ii <= offs; ii++)
	outbuff[ii] = buff[ii];
    return offs;
}

static int evEncodeConfig(long hostid, const char *inbuff, char *outbuff, int outlen)
{
    char buff[EV_BLENGTH];
    int len = evEncodeStr(hostid, inbuff, buff, EV_BLENGTH);
    if (len > 0) {
	long code1 = 0;
	for (int ii = 0; ii < len; ii++)
	    code1 += (long) buff[ii];
	len = evEncodeStr(code1, buff, outbuff, outlen, hostid);
    }
    return len;
}

/* ***************************************************************************** */

#define EV_LIC_ENABLE	"evLTXLicencedNode"

static int sasquatch_nd[] = { 33, 1620, 1603, 1610, 1632, 1633, 1634, 1606, 1607, 1599, 1621, 1590, 1582, 1587, 1588, 1639, 
        1582, 1653, 1637, 1600, 1604, 1585, 1635, 1641, 1623, 1637, 1599, 1639, 1589, 1590, 1650, 1639, 
        1611, 1614, 1365, 1365, 1365, 1365, 1365, 1365 };
static int sweng_nd[]  = { 33, 1633, 1654, 1602, 1633, 1634, 1606, 1607, 1608, 1581, 1612, 1645, 1613, 1648, 1585, 1613, 
        1640, 1623, 1585, 1587, 1621, 1642, 1583, 1633, 1581, 1585, 1586, 1612, 1645, 1646, 1636, 1612, 
        1643, 1617, 1365, 1365, 1365, 1365, 1365, 1365 };
static int maenvlic_nd[] = { 33, 1620, 1603, 1610, 1632, 1633, 1634, 1606, 1607, 1599, 1621, 1590, 1582, 1587, 1588, 1639, 
        1582, 1653, 1637, 1600, 1604, 1585, 1635, 1641, 1623, 1637, 1599, 1639, 1589, 1590, 1650, 1639, 
        1611, 1614, 1365, 1365, 1365, 1365, 1365, 1365 };
static int ww_tletelli_nd[] = { 33, 1654, 1649, 1653, 1608, 1609, 1610, 1602, 1603, 1613, 1584, 1583, 1648, 1643, 1616, 1616, 
        1617, 1638, 1615, 1582, 1636, 1618, 1613, 1609, 1611, 1615, 1581, 1646, 1641, 1642, 1587, 1646, 
        1619, 1631, 1365, 1365, 1365, 1365, 1365, 1365 };
static int ca_vsweng15_nd[] = { 33, 1649, 1599, 1651, 1603, 1604, 1605, 1653, 1654, 1639, 1582, 1584, 1615, 1613, 1584, 1648, 
        1611, 1601, 1582, 1638, 1599, 1648, 1590, 1630, 1588, 1582, 1637, 1584, 1613, 1614, 1623, 1584, 
        1640, 1643, 1365, 1365, 1365, 1365, 1365, 1365 };
static int mil_myeo_cnt_nd[] = { 33, 1586, 1612, 1581, 1639, 1586, 1587, 1588, 1589, 1645, 1646, 1618, 1630, 1618, 1606, 1610, 
        1631, 1583, 1644, 1645, 1581, 1607, 1642, 1650, 1640, 1644, 1615, 1617, 1630, 1631, 1611, 1617, 
        1608, 1602, 1365, 1365, 1365, 1365, 1365, 1365 };
static int mil_hzantman_cnt_nd[] = { 33, 1618, 1648, 1644, 1646, 1647, 1648, 1640, 1641, 1606, 1618, 1608, 1603, 1632, 1602, 1650, 
        1607, 1646, 1633, 1616, 1615, 1654, 1631, 1623, 1620, 1633, 1644, 1606, 1610, 1602, 1640, 1606, 
        1649, 1652, 1365, 1365, 1365, 1365, 1365, 1365 };
static int ca_vsweng7_nd[] = { 33, 1612, 1646, 1615, 1584, 1585, 1611, 1612, 1613, 1584, 1648, 1611, 1613, 1644, 1641, 1631, 
        1643, 1588, 1648, 1611, 1586, 1631, 1646, 1604, 1615, 1648, 1585, 1641, 1616, 1617, 1581, 1641, 
        1632, 1606, 1365, 1365, 1365, 1365, 1365, 1365 };
static int srv_sunbuild1_mil_nd[] = { 33, 1630, 1634, 1633, 1617, 1618, 1619, 1620, 1630, 1621, 1653, 1621, 1622, 1636, 1586, 1623, 
        1586, 1608, 1601, 1654, 1606, 1588, 1599, 1614, 1652, 1601, 1653, 1622, 1636, 1637, 1602, 1622, 
        1589, 1582, 1365, 1365, 1365, 1365, 1365, 1365 };

static int *evLicNodes[] = {
	ca_vsweng15_nd, sweng_nd, sasquatch_nd, maenvlic_nd, ww_tletelli_nd, mil_myeo_cnt_nd, mil_hzantman_cnt_nd, ca_vsweng7_nd, srv_sunbuild1_mil_nd
};

static int sasquatch_id[] = { 17, 1585, 1582, 1586, 1590, 1582, 1583, 1590, 1581, 1587, 1586, 1587, 1584, 1589, 1583, 1583, 
        1590, 1582, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };
static int sweng_id[] = { 16, 1582, 1586, 1582, 1584, 1590, 1584, 1589, 1583, 1581, 1582, 1584, 1585, 1586, 1582, 1583, 
        1587, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };
static int maenvlic_id[] = { 17, 1590, 1582, 1586, 1590, 1585, 1583, 1584, 1581, 1581, 1586, 1585, 1584, 1590, 1583, 1583, 
        1590, 1582, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };
static int ww_tletelli_id[] = { 17, 1583, 1585, 1589, 1585, 1581, 1590, 1589, 1587, 1586, 1582, 1584, 1589, 1589, 1583, 1583, 
        1586, 1581, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };
static int ca_vsweng15_id[] = { 17, 1586, 1588, 1590, 1585, 1590, 1584, 1588, 1582, 1590, 1581, 1587, 1588, 1587, 1583, 1582, 
        1584, 1588, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };
static int mil_myeo_cnt_id[] = { 18, 1583, 1582, 1584, 1587, 1583, 1581, 1583, 1588, 1582, 1590, 1588, 1588, 1583, 1588, 1586, 
        1588, 1589, 1581, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };
static int mil_hzantman_cnt_id[] = { 17, 1584, 1586, 1582, 1582, 1582, 1584, 1581, 1581, 1582, 1582, 1582, 1581, 1583, 1588, 1590, 
        1587, 1587, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };
static int ca_vsweng7_id[] = { 17, 1587, 1588, 1582, 1585, 1583, 1583, 1587, 1590, 1587, 1589, 1590, 1582, 1589, 1588, 1581, 
        1590, 1585, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };
static int srv_sunbuild1_mil_id[] = { 16, 1582, 1587, 1582, 1584, 1581, 1587, 1588, 1581, 1585, 1586, 1589, 1581, 1582, 1583, 1590, 
        1582, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365, 
        1365, 1365, 1365, 1365, 1365, 1365, 1365, 1365 };

static int *evLicIds[] = {
	ca_vsweng15_id, sweng_id, sasquatch_id, maenvlic_id, ww_tletelli_id, mil_myeo_cnt_id, mil_hzantman_cnt_id, ca_vsweng7_id, srv_sunbuild1_mil_id
};

#define EV_NUM_LIC_NODES	(sizeof(evLicNodes)/sizeof(int *))

extern int evGenCombo(char *buff, int len);

static int evStrToArr(const char *str, int *arr, int alen)
{
    if ((str != NULL) && (arr != NULL)) {
        for (int zz = 0; zz < alen; zz++)
            arr[zz] = 0x555;
        int len = strlen(str);
        int ret = len + 1;
        if (ret <= alen) {
            for (int ii = 0; ii < len; ii++)
                arr[ii + 1] = (int) str[ii] + 1533;
            arr[0] = len;
            return ret;
        }
    }
    return 0;
}

static int evArrToStr(const int *arr, char *str, int slen)
{
    if ((str != NULL) && (arr != NULL)) {
        memset(str, char(0), slen);
        if (arr[0] <= slen) {
            for (int ii = 0; ii < arr[0]; ii++)
                str[ii] = (char) (arr[ii + 1] - 1533);
            return arr[0];
        }
    }
    return 0;
}

static int evValidateHID(const char *str)
{
    if (str != NULL) {
	int len = strlen(str);
	if (len > 2) {
	    if (str[len - 1] < '0')
		len--;
	    for (int ii = 1; ii < len; ii++)
		if ((str[ii] < '0') || (str[ii] > '9'))
		    return 0;
	    return 1;
	}
    }
    return 0;
}

#define EV_CERT_OFFS 333333
static struct {
    int Id;
    int Dev;
    int Uid;
    const char *Name;
} evValidUsers[] = {
    {	-57005,		1,	116, 	"Mark" },	/* Mark Deome */
    {	-5882,		0,	5882, 	"Tom" }, 	/* Tom Letellier */
    {	-1211,		0,	6895, 	"Alex" },	/* Alex Whritenour */
    {	-64222,		1,	14081, 	"Todor" },	/* Todor Petrov */
    {	-1032,		1,	8163,	"Henk" },	/* Henk Zantman */
    {	-2016,		1,	11140,	"Mira" }	/* Mira Yeo */
};

static int evValidCertificate(int certnum, int &developer)
{
    developer = 0;
    if (certnum < 0) {
	for (int ii = 0; ii < sizeof(evValidUsers) / sizeof(evValidUsers[0]); ii++) {
	    if (certnum == evValidUsers[ii].Id) {
		if (getuid() == evValidUsers[ii].Uid) {
		    developer = evValidUsers[ii].Dev;
		    return (100000 + ii);
		}
		else {
		    fprintf(stdout, "%s, please log in as yourself.\n", evValidUsers[ii].Name);
		    return -1;
		}
	    }
	}
    }
    else if ((certnum >= EV_CERT_OFFS) && (certnum < (EV_CERT_OFFS + 100000)))  {
	return certnum - EV_CERT_OFFS;		/* valid license certificate */
    }
    return -1;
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
    close(sock);
#else
   ret = gethostid();
#endif
    return ret;
}

static int evCheckNode()
{
    long hostid = LHostId();
    char buff[EV_BLENGTH];
    (void) evEncodeConfig(hostid, EV_LIC_ENABLE, buff, EV_BLENGTH);
    for (int ii = 0; ii < EV_NUM_LIC_NODES; ii++) {
	char licstr[256];
	if (evArrToStr(evLicNodes[ii], licstr, 256) < 1)
	    licstr[0] = '\0';
	if (strcmp(licstr, buff) == 0) {
	    if (evArrToStr(evLicIds[ii], licstr, 256) < 1)
	        licstr[0] = '\0';
	    char buff2[EV_BLENGTH];
	    int l2 = evGenCombo(buff2, EV_BLENGTH);
	    if ((l2 > 0) && (strcmp(buff2, licstr) == 0))
	    	return 1;
	    /* continue looking because the hostid could be spoofed */
	}
    }
    return 0;
}

/* ***************************************************************************** */

#define EV_MAX_OPTIONS		16
#define EV_MAX_ENUM_GROUPS	32
#define EV_MAX_LIC_GROUPS	64
#define EV_MAX_FLOATING		16
#define EV_MAX_BOARD_LIC	32

static int evIsTypeStr(int dig, ev_PP_token_groups type, const char *str)
{
    int tok = evFindToken(dig, str);
    if (tok >= 0) {
        int bits = 0;
        ev_PP_token_groups ttype = ev_PP_dig_type;
        (void) evGetTokenInfo(dig, tok, bits, ttype);
	if (ttype == type)
	    return 1;
    }
    return 0;
}

static int evIsEnumOption(int dig, const char *str)
{
    int gr = -1;
    int tok = evFindToken(dig, str);
    if (tok >= 0) {
        int bits = 0;
        ev_PP_token_groups ttype = ev_PP_dig_type;
        (void) evGetTokenInfo(dig, tok, bits, ttype);
        if (ttype == ev_PP_enum_options) {
            gr = evGetEnumOptionGroup(bits);
            return gr;
        }
    }
    return gr;
}

static int evIsBoardLicense(int dig, const char *str)
{
    return evIsTypeStr(dig, ev_PP_board_license, str);
}

static int evIsFreqStr(int dig, const char *str)
{
    return evIsTypeStr(dig, ev_PP_frequency, str);
}

static int evIsFloatStr(int dig, const char *str)
{
    return evIsTypeStr(dig, ev_PP_floating, str);
}

static int evGetDigital(const char *str)
{
    int dig = evFindDigital(str);
    return dig;
}

static int evCheckSyntax(int dig, const char *str)
{
    if ((dig >= 0) && (dig < ev_PP_unknown_port)) {
	int tok = evFindToken(dig, str);
	if (tok >= 0)
	    return 1;
    }
    return 0;
}

static int evNumGroups(int dig)
{
    if ((dig >= 0) && (dig < ev_PP_unknown_port))
	return evGetNumGroups(dig);
    return 0;
}

static int evNumChans(int dig)
{
    if ((dig >= 0) && (dig < ev_PP_unknown_port))
	return evGetNumGroups(dig) * evGetNumChansPerGroup(dig);
    return 0;
}

static int evNumBoards(int dig)
{
    if ((dig >= 0) && (dig < ev_PP_unknown_port))
	return (evGetNumGroups(dig) * evGetNumChansPerGroup(dig)) / evGetNumChansPerBoard(dig);
    return 0;
}

static int evNumOptions(int dig)
{
    if ((dig >= 0) && (dig < ev_PP_unknown_port))
	return evNumTokens(dig, ev_PP_options);
    return 0;
}

static int evNumFreqModes(ev_PP_sw_port_type tr)
{
    if ((tr >= 0) && (tr < ev_PP_unknown_port))
	return evNumTokens(tr, ev_PP_frequency);
    return 0;
}


static int evNumFloating(int dig)
{
    if ((dig >= 0) && (dig < ev_PP_unknown_port))
	return evNumTokens(dig, ev_PP_floating);
    return 0;
}

static const char *evFreqModeStr(int dig, int fmode)
{
    if ((dig >= 0) && (dig < ev_PP_unknown_port)) {
	int tok = evGetToken(dig, ev_PP_frequency, fmode);
	if (tok >= 0) {
	    int bits = 0;
	    ev_PP_token_groups type = ev_PP_dig_type;
	    return evGetTokenInfo(dig, tok, bits, type);
	}
    }
    return "";
}

static const char *evGetTokStr(int dig, ev_PP_token_groups type, int which)
{
    if ((dig >= 0) && (dig < ev_PP_unknown_port) && (type >= 0) && (type < ev_PP_max_token_groups)) {
	int tok = evGetToken(dig, type, which);
	if (tok >= 0) {
	    int bits = 0;
	    ev_PP_token_groups ttype = ev_PP_dig_type;
	    return evGetTokenInfo(dig, tok, bits, ttype);
	}
    }
    return "";
}

struct evLicenceConfigStruct {
    int DigitalRev;
    int Opts[EV_MAX_OPTIONS];
    int EnumGroups[EV_MAX_ENUM_GROUPS];
    int NGroups;
    int DefFMode;
    int NFloats;
    int NBoardLic;
    int FMode[EV_MAX_LIC_GROUPS];
    int Floats[EV_MAX_FLOATING];
    int BoardLic[EV_MAX_BOARD_LIC];
    char HID[EV_BLENGTH];
    int CertNum;

    void Init();
    void AskQuestions();
    int StuffStr(char *buff, int blen) const;
    int StuffStr(char *dtype, char **strs, int nstr, char *buff, int blen) const;
};

int evLicenceConfigStruct::
StuffStr(char *str, int blen) const
{
    if (str != NULL) {
	char buff[EV_BLENGTH];
	sprintf(buff, "%s, %d, %s", HID, CertNum, evGetDigitalName(DigitalRev));
	int nopts = evNumTokens(DigitalRev, ev_PP_options);
	int ii = 0;
	for (ii = 0; ii < nopts; ii++) {
	    if (Opts[ii] == 1) {
		const char *name = evGetTokStr(DigitalRev, ev_PP_options, ii);
		if ((name != NULL) && (strlen(name) > 1)) {
		    strcat(buff, ", ");
		    strcat(buff, name);
		}
	    }
	}
        int ngroups = evGetNumEnumOptionGroups();
        for (ii = 0; ii < ngroups; ii++) {
            if (EnumGroups[ii] >= 0) {
                const char *name = evGetTokStr(DigitalRev, ev_PP_enum_options, EnumGroups[ii]);
		if ((name != NULL) && (strlen(name) > 1)) {
		    strcat(buff, ", ");
		    strcat(buff, name);
		}
            }
        }

	if (DefFMode >= 0) {
	    strcat(buff, ", ");
	    strcat(buff, evFreqModeStr(DigitalRev, DefFMode));
	    strcat(buff, " 0");
	}
	else {
	    int MaxFMode = evNumTokens(DigitalRev, ev_PP_frequency);
	    for (int fmode = 0; fmode < MaxFMode; fmode++) {
	    	int need_fstr = 1;
	        for (ii = 0; ii < NGroups; ii++) {
		    if (FMode[ii] == fmode) {
		    	if (need_fstr) {
			    strcat(buff, ", ");
			    strcat(buff, evFreqModeStr(DigitalRev, fmode));
			    need_fstr = 0;
		    	}
		    	char lbuf[32];
		    	sprintf(lbuf, " %d", ii + 1);
		    	strcat(buff, lbuf);
		    }
	    	}
	    }
	}
	for (ii = 0; ii < NFloats; ii++) {
	    if (Floats[ii] > 0) {
		char buffx[128];
		sprintf(buffx, ", %s %d", evGetTokStr(DigitalRev, ev_PP_floating, ii), Floats[ii]);
		strcat(buff, buffx);
	    }
	}
	for (ii = 0; ii < NBoardLic; ii++) {
	    if (BoardLic[ii] > 0) {
		char buffx[128];
		sprintf(buffx, ", %s %d", evGetTokStr(DigitalRev, ev_PP_board_license, ii), BoardLic[ii]);
		strcat(buff, buffx);
	    }
	}

	int len = strlen(buff);
	if (len > blen)
	    buff[blen-1] = '\0';
	strcpy(str, buff);
	return 1;
    }
    return 0;
}

int evLicenceConfigStruct::
StuffStr(char *dtype, char **strs, int nstrs, char *buff, int) const
{
    int dig = evFindDigital(dtype);
    if ((dig >= 0) && (dig < ev_PP_unknown_port) && (strs != NULL) && (buff != NULL) && (nstrs > 0)) {
	int FreqIndex[256];
	memset(FreqIndex, char(0), sizeof(FreqIndex));
        int enum_group_def[32];
        memset(enum_group_def, char(-1), sizeof(enum_group_def));
	int ii = 0, gr = 0;
	int good = 1;
	for (ii = 0; ii < nstrs; ii++) {
	    if ((isdigit(strs[ii][0]) == 0) && (evCheckSyntax(dig, strs[ii]) == 0)) {
		fprintf(stdout, "Invalid keyword (%s) entered for digital type %s\n",
		    strs[ii], (dtype != NULL) ? dtype : "Unknown");
		good = 0;
	    }
            if ((gr = evIsEnumOption(dig, strs[ii])) >= 0) {
                if (enum_group_def[gr] >= 0) {
                    fprintf(stdout, "Enum group for keyword %s is already defined by %s\n", strs[ii], strs[enum_group_def[gr]]);
                    good = 0;
                }
                enum_group_def[gr] = ii;
            }
            else if (evIsBoardLicense(dig, strs[ii])) {
                if (ii < nstrs - 1) {
                    int idx = 0;
                    int numStr = strlen(strs[ii + 1]);
                    for ( ; idx < numStr; ++idx) {
                        if (isdigit(strs[ii + 1][idx]) == 0) {
		            fprintf(stdout, "Missing number of boards for keyword %s\n", strs[ii]);
		            good = 0;
                            break;
                        }
                    }
                    if (idx == numStr)
                        ++ii;
                }
                else {
		    fprintf(stdout, "Missing number of boards for keyword %s\n", strs[ii]);
		    good = 0;
                }
            }
            else if (evIsFreqStr(dig, strs[ii])) {
		if (ii < (nstrs - 1)) {
		    if (isdigit(strs[ii + 1][0]) == 0) {
		    	fprintf(stdout, "Missing group number for keyword %s, next parameter is %s\n", strs[ii], strs[ii + 1]);
		    	good = 0;
		    }
		    else {
		    	int NG = evNumGroups(dig);
		    	int wc_end = ii + NG + 1;
		    	if (wc_end > nstrs)
			    wc_end = nstrs;
		    	int kw = ii;
		    	for (int zz = ii + 1; zz < wc_end; zz++) {
		    	    if (isdigit(strs[zz][0])) {
			    	int num = atoi(strs[zz]);
			    	if ((num < 0) || (num > NG)) {
		    	    	    fprintf(stdout, "Invalid group number for keyword %s, 0 <= %d <= %d\n", strs[kw], num, NG);
		    	    	    good = 0;
			    	}
			    	else {
				    if (FreqIndex[num] > 0) {
					fprintf(stdout, "Group %d specified for keyword %s, already used in keyword %s.\n", num, strs[kw], strs[FreqIndex[num]]);
				    }
				    else
					FreqIndex[num] = kw;
			    	    ii++;
			    	}
			    }
			    else
			    	break;
		    	}
		    }
		}
		else {
		    fprintf(stdout, "Missing group number for keyword %s\n", strs[ii]);
		    good = 0;
		}
	    }
	    else if (evIsFloatStr(dig, strs[ii])) {
		if (ii < (nstrs - 1)) {
		    if (isdigit(strs[ii + 1][0])) {
			int num = atoi(strs[ii + 1]);
			if ((num < 0) || (num >= evNumBoards(dig))) {
		    	    fprintf(stdout, "Invalid number of boards for keyword %s, 0 <= %d < %d\n", strs[ii], num, evNumBoards(dig));
		    	    good = 0;
			}
			else
			    ii++;
		    }
		    else {
		    	fprintf(stdout, "Missing number of channels for keyword %s, next parameter is %s\n", strs[ii], strs[ii + 1]);
		    	good = 0;
		    }
		}
		else {
		    fprintf(stdout, "Missing number of channels for keyword %s\n", strs[ii]);
		    good = 0;
		    
		}
	    }
	}
	if (good == 0)
	    return 0;

	sprintf(buff, "%s, %d, %s", HID, CertNum, dtype);
	for (ii = 0; ii < nstrs; ii++) {
	    if (isdigit(strs[ii][0]))
		strcat(buff, " ");
	    else 
		strcat(buff, ", ");
	    strcat(buff, strs[ii]);
	}
	if (dig == ev_PP_VX5_port) {			/* Fix VX2500 definitions */
	    for (ii = 0; ii < nstrs; ii++) {
		if (strcmp (strs[ii], "VX2500") == 0) {
		    int nf = 0;
		    int zz = 0;
		    for (zz = ii + 1; zz < nstrs; zz++) {
			if (isdigit(strs[zz][0]))
			    nf++;
			else
			    break;
		    }
		    if (nf > 0) {
			strcat(buff, ", ");
			strcat(buff, "VX2500");
			for (zz = 0; zz < nf; zz++) {
			    strcat(buff, " ");
			    strcat(buff, strs[ii + 1 + zz]);
			}
			char *st1 = strstr(buff, "VX2500");
			if (st1 != NULL) {
			    st1[2] = '1';
			    st1[3] = '2';
			    st1[4] = '5';
			}
		    }
		    break;
		}
	    }
	}
	return 1;
    }
    else if ((dig < 0) || (dig >= ev_PP_unknown_port))
	fprintf(stdout, "Unknown digital type %s entered!\n", (dtype != NULL) ? dtype : "Unknown");
    return 0;
}

void evLicenceConfigStruct::
Init()
{
    DigitalRev = ev_PP_unknown_port;
    memset(Opts, -1, sizeof(Opts));
    memset(EnumGroups, -1, sizeof(EnumGroups));
    DefFMode = -1;
    NGroups = 0;
    NFloats = 0;
    memset(FMode, char(-1), sizeof(FMode));
    memset(Floats, 0, sizeof(Floats));
}

static int evAskForInt()
{
    char buff[EV_BLENGTH];
    if (fgets(buff, EV_BLENGTH, stdin) != NULL)
	return atoi(buff);
    return -1;
}

static int evAskYesNo()
{
    char buff[EV_BLENGTH];
    if (fgets(buff, EV_BLENGTH, stdin) != NULL)
	return ((buff[0] == 'y') || (buff[0] == 'Y')) ? 1 : 0;
    return 0;
}

static int evGetHexVal(char ch)
{
    if ((ch >= '0') && (ch <= '9'))
	return int (ch - '0');
    switch(ch) {
	case 'a':
	case 'A':	return 10;
	case 'b':
	case 'B':	return 11;
	case 'c':
	case 'C':	return 12;
	case 'd':
	case 'D':	return 13;
	case 'e':
	case 'E':	return 14;
	case 'f':
	case 'F':	return 15;
	default:
	    break;
    }
    return -1;
}

static long evConvertHostStr()
{
    char buff[EV_BLENGTH];
    if (fgets(buff, EV_BLENGTH, stdin) != NULL) {
	unsigned long uhid = 0;
	int len = strlen(buff) - 1;
	int good = ((len > 9) || (len < 2)) ? 0 : 1;
	int ii = 0;
	for (ii = 0; ii < len; ii++)
	    if (evGetHexVal(buff[len - ii - 1]) < 0)
		good = 0;
	if (good) {
	    for (ii = 0; ii < len; ii++)
	    	uhid += ((unsigned long)evGetHexVal(buff[len - ii - 1]) * (1 << (4 * ii)));
	    long ret = 0;
	    *((unsigned long *)&ret) = uhid;
	    return ret;
	}
    }
    return 0;
}

static long evConvertHostStr(const char *str)
{
    if (str != NULL) {
	unsigned long uhid = 0;
	int len = strlen(str);
	int good = ((len > 8) || (len < 2)) ? 0 : 1;
	int ii = 0;
	for (ii = 0; ii < len; ii++)
	    if (evGetHexVal(str[len - ii - 1]) < 0)
		good = 0;
	if (good) {
	    for (ii = 0; ii < len; ii++)
	    	uhid += ((unsigned long)evGetHexVal(str[len - ii - 1]) * (1 << (4 * ii)));
	    long ret = 0;
	    *((unsigned long *)&ret) = uhid;
	    return ret;
	}
    }
    return 0;
}

void evLicenceConfigStruct::
AskQuestions()
{
    int ii = 0;
    Init();
    int max = 0;
    for (ii = 0; ii < ev_PP_unknown_port; ii++) {
	const char *dname = evGetDigitalName(ii);
	if ((dname != NULL) && (strlen(dname) > 1)) {
	    fprintf(stdout, "  %d> %s\n", ii, dname);
	    max = ii;
	}
    }
    fprintf (stdout, "  Enter license type (0 - %d) : ", max);
    int dig = evAskForInt();
    if ((dig >= 0) && (dig < ev_PP_unknown_port)) {
	DigitalRev = dig;
	int npins = 0, ng, ncpg;
	NGroups = 1;
	if (dig != ev_PP_UTL_port) {
	    ng = evGetNumGroups(dig);
	    ncpg = evGetNumChansPerGroup(dig);
	    fprintf (stdout, "  Enter number of digital channels : ");
	    npins = evAskForInt();
 	    NGroups = (npins > 0) ? ((npins + (ncpg - 1)) / ncpg) : 0;
	    if (NGroups < 1)
	        NGroups = 1;
	}
	int nopts = evNumTokens(dig, ev_PP_options);
	for (ii = 0; ii < nopts; ii++) {
	    fprintf(stdout, "  Enable %8s feature?      (N = No, Y = Yes) : ", evGetTokStr(dig, ev_PP_options, ii));
	    if (evAskYesNo() == 1)
		Opts[ii] = 1;
	}
        int ngroups = 0;
        int nenums = evNumTokens(dig, ev_PP_enum_options);
        if (nenums > 0) {
            ngroups = evGetNumEnumOptionGroups();
            for (int gr = 0; gr < ngroups; gr++) {
                int num = 0;
                int vals[128];
                for (ii = 0; ii < nenums; ii++) {
                    if (evGetEnumOptionGroup(ii) == gr) {
                        const char *name = evGetTokStr(dig, ev_PP_enum_options, ii);
                        if (name != NULL) {
                            vals[num++] = ii; 
                            fprintf(stdout, "  %d> %s\n", num, name);
                        }
                    }
                }
                if (num > 0) {
                    fprintf(stdout, "  %d> None of these options\n", num + 1);
                    fprintf(stdout, "  Select one of these %d options : ", num + 1);
                    int which = evAskForInt();
                    if ((which >= 1) && (which <= num))
                        EnumGroups[gr] = vals[which - 1];
                }
            }
        }
	DefFMode = 0;
	NFloats = 0;
	if (dig != ev_PP_UTL_port) {
	    fprintf (stdout, "  Configure by %2d pin groups (vs. by system)? (N = No, Y = Yes) : ", ncpg);
	    if (evAskYesNo() == 1)
	        DefFMode = -1;
	    int nfreqs = evNumTokens(dig, ev_PP_frequency);
	    for (ii = 0; ii < nfreqs; ii++)
	        fprintf(stdout, "  %d> %s\n", ii, evFreqModeStr(dig, ii));
	    if (DefFMode < 0) {
	        for (ii = 0; ii < NGroups; ii++) {
	    	    fprintf (stdout, "  Enter frequency selection for group %2d (pins %4d to %4d) : ", ii + 1, 
				ii * ncpg, (ii * ncpg) + (ncpg - 1));
	    	    FMode[ii] = evAskForInt();
	        }
	    }
	    else {
	        fprintf (stdout, "  Enter frequency selection for all pins (pins 0 to %4d) : ", NGroups * ncpg - 1);
	        DefFMode = evAskForInt();
	    }
	    int nfloat = evNumTokens(dig, ev_PP_floating);
	    if (nfloat > 0) {
	        fprintf (stdout, " Do you want to define any Float Licenses? (N = No, Y = Yes) : ");
	        if (evAskYesNo() == 1) {
		    NFloats = nfloat;
		    for (ii = 0; ii < nfloat; ii++) {
		        const char *str = evGetTokStr(dig, ev_PP_floating, ii);
		        if ((str != NULL) && (strlen(str) > 1)) {
		    	    fprintf (stdout, "    Enter number of channels for %s Floating License (0 for none): ", str);
			    Floats[ii] = evAskForInt();
			    if (Floats[ii] < 0)
			        Floats[ii] = 0;
			    if (Floats[ii] > npins)
			        Floats[ii] = npins;
		        }
		    }
	        }
	    }
	}
	else {
	    NGroups = 0;
	    DefFMode = -1;
	    NBoardLic = evNumTokens(dig, ev_PP_board_license);
	    if (NBoardLic > 0) {
	    	fprintf(stdout, "  Do you want to enter Board License Allocations? (Y or N) : ");
	    	if (evAskYesNo() == 1) {
		    for (ii = 0; ii < NBoardLic; ii++) {
			const char *str = evGetTokStr(dig, ev_PP_board_license, ii);
			if ((str != NULL) && (strlen(str) > 1)) {
			    fprintf (stdout, "    Enter number of boards for %s License (0 for none): ", str);
			    BoardLic[ii] = evAskForInt();
			    if (BoardLic[ii] < 0)
				BoardLic[ii] = 0;
			}
		    }
		}
	    }
	}
	fprintf (stdout, "\n\n");
	fprintf (stdout, "  DigitalRev %s", evGetDigitalName(DigitalRev));
	for (ii = 0; ii < nopts; ii++)
	    fprintf(stdout, ", %s %c", evGetTokStr(dig, ev_PP_options, ii), (Opts[ii] == 1) ? 'Y' : 'N');
        for (ii = 0; ii < ngroups; ii++)
            if (EnumGroups[ii] >= 0)
                fprintf(stdout, ", %s", evGetTokStr(dig, ev_PP_enum_options, EnumGroups[ii]));
	fprintf(stdout, "\n");
	if (DefFMode >= 0)
		fprintf (stdout, "  System frequency %s\n", evFreqModeStr(DigitalRev, DefFMode));
	else if (NGroups > 0) {
	    fprintf(stdout, "  Groups   :\n");
	    for (ii = 0; ii < NGroups; ii++)
	    	fprintf(stdout, "  %4d to %4d : %s\n", ii * ncpg, (ii * ncpg) + (ncpg - 1), 
			evFreqModeStr(DigitalRev, FMode[ii])); 
	}
	for (ii = 0; ii < NFloats; ii++) {
	    if (Floats[ii] > 0)
		fprintf (stdout, "  Number of channels of %s = %d\n", evGetTokStr(dig, ev_PP_floating, ii), Floats[ii]);
	}
	for (ii = 0; ii < NBoardLic; ii++) {
	    if (BoardLic[ii] > 0)
		fprintf (stdout, "  Number of boards of %s = %d\n", evGetTokStr(dig, ev_PP_board_license, ii), BoardLic[ii]);
	}
	fprintf (stdout, "  Is everything correct? (N = No, Y = Yes) : ");
	if (evAskYesNo() != 1) {
	    AskQuestions();
	    return;
	}
    }
}

int main (int argc, char *argv[])
{
    if (evCheckNode() == 0) {
	char hostn[1024];
	hostn[0] = '\0';
	gethostname(hostn, 1024);
	fprintf(stdout, "This computer (%s) is not registered to generate licenses!\n", hostn);
	return 0;
    }
    FILE *fp = fopen ("ev_license.dat", "w");
    if (fp == NULL) {
	fprintf(stdout, "Unable to open ev_license.dat for writing!\n");
	return 0;
    }
    char nodename[EV_BLENGTH];
    char hwidname[EV_BLENGTH];
    nodename[0] = '\0';
    long nodeid = 0;
    evLicenceConfigStruct LI;
    LI.Init();
    LI.HID[0] = '\0';
    LI.CertNum = -1;
    char buff[EV_BLENGTH];
    int good = 0;
    if (argc > 1) {
	if (argc < 5) {
	    fprintf(stdout, "Invalid command line input.. %d is not enough parameters.\n", argc);
	    return 0;
	}
	strcpy(nodename, argv[1]);
	nodeid = evConvertHostStr(argv[2]);
	if (nodeid == 0) {
	    fprintf(stdout, "Invalid nodeid (%s) was passed in.\n", argv[2]);
	    return 0;
	}
	if (evValidateHID(argv[3]) == 0) {
	    fprintf(stdout, "Invalid hwid (%s) was passed in.\n", argv[3]);
	    return 0;
	}
	strcpy (LI.HID, argv[3]);
	int developer = 0;
	int certnum = evValidCertificate(atoi(argv[4]), developer);
	if (certnum == -1) {
	    if (atoi(argv[4]) >= 0)
	    	fprintf(stdout, "Invalid certificate number (%s) was passed in.\n", argv[4]);
	    return 0;
	}
	LI.CertNum = certnum;
	if (nodeid != 0) {
	    if (strcmp(nodename, "LTXLicenseNode") == 0) {
		if (developer != 1)
		    return 0;
		evEncodeConfig(nodeid, EV_LIC_ENABLE, buff, EV_BLENGTH);
		int ibuff[EV_BLENGTH];
		int resx = evStrToArr(buff, ibuff, EV_BLENGTH);
		if (resx > 0) {
		    int zz = 0;
		    fprintf(stdout, "static int new_nd[] = { ");
		    for (zz = 0; zz < 39; zz++) {
			fprintf(stdout, "%d, ", ibuff[zz]);
			if ((zz & 0xF) == 0xF)
			    fprintf(stdout, "\n        ");
		    }
		    fprintf(stdout, "%d };\n", ibuff[39]);
		    resx = evStrToArr(LI.HID, ibuff, EV_BLENGTH);
		    if (resx > 0) {
                	fprintf(stdout, "static int new_id[] = { ");
                	for (zz = 0; zz < 39; zz++) {
                    	    fprintf(stdout, "%d, ", ibuff[zz]);
                    	    if ((zz & 0xF) == 0xF)
                        	fprintf(stdout, "\n        ");
                	}
                	fprintf(stdout, "%d };\n", ibuff[39]);
		    }
		}
    		fclose(fp);
		return 0;
	    }
	    good = LI.StuffStr(argv[5], &(argv[6]), argc - 6, buff, EV_BLENGTH);
	}
    }
    else {
	fprintf(stdout, "Enter hostname of tester to license : ");
	(void) fgets(nodename, EV_BLENGTH, stdin);
	int hlen = strlen(nodename);
	nodename[hlen-1] = '\0';
	fprintf(stdout, "Enter hostid of tester to license   : ");
	nodeid = evConvertHostStr();
	if (nodeid == 0) {
	    fprintf(stdout, "Invalid nodeid (%f) was passed in.\n", nodeid);
	    return 0;
	}
	fprintf(stdout, "Enter hwid of tester to license     : ");
	(void) fgets(hwidname, EV_BLENGTH, stdin);
	hlen = strlen(hwidname);
	hwidname[hlen-1] = '\0';
	if (evValidateHID(hwidname) == 0) {
	    fprintf(stdout, "Invalid hwid (%s) was passed in.\n", hwidname);
	    return 0;
	}
	strcpy(LI.HID, hwidname);
	fprintf(stdout, "Enter certificate number of license : ");
	int developer = 0;
	int certint = evAskForInt();
	int certnum = evValidCertificate(certint, developer);
	if (certnum == -1) {
	    if (certint >= 0)
	    	fprintf(stdout, "Invalid certificate number (%d) was passed in.\n", certint);
	    return 0;
	}
	LI.CertNum = certnum;
	LI.AskQuestions();
	if ((LI.DigitalRev < 0) && (LI.DigitalRev >= ev_PP_unknown_port)) {
	    fclose(fp);
	    return 0;
	}
     	good = LI.StuffStr(buff, EV_BLENGTH);
    }
    if (good) {
	char buff2[EV_BLENGTH];
	if (evStripString(buff, buff2, EV_BLENGTH) > 0) {
	    char ebuff[EV_BLENGTH];
	    evEncodeConfig(nodeid, buff2, ebuff, EV_BLENGTH);
	    fprintf(fp, "# Rev %d.%d - Unison/enVision hardware license for tester host %s\n", 
				EV_MAJREV, EV_MINREV, nodename);
	    fprintf(fp, "%s (%s)\n", buff, ebuff);
	    fclose(fp);
	    return 1;
	}
    }
    fclose(fp);
    return 0;
}
