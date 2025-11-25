#include <hwp.h>

/* Mei-Mei Su */


/*************************** Trace ability for Register Read/Writes ************************************/

typedef struct {
	int valid;
	char CheckData;
	char CheckAddress;
	char IsAddressRange;
	char IsDataRange;
	unsigned int Address[2];
	unsigned int Data[2];
} evRegTraceStruct;

evRegTraceStruct evRegTraceArray[] = {
	{ 1,	0,	1,	0,	0,		{ 0xD10080F4, 0x00000000 },	{0x00000000,	0x00000000} },
	{ 0,	0,	0,	0,	0,		{ 0x00000000, 0x00000000 },	{0x00000000,	0x00000000} },
	{ 0,	0,	0,	0,	0,		{ 0x00000000, 0x00000000 },	{0x00000000,	0x00000000} },
	{ 0,	0,	0,	0,	0,		{ 0x00000000, 0x00000000 },	{0x00000000,	0x00000000} },
	{ 0,	0,	0,	0,	0,		{ 0x00000000, 0x00000000 },	{0x00000000,	0x00000000} },
	{ 0,	0,	0,	0,	0,		{ 0x00000000, 0x00000000 },	{0x00000000,	0x00000000} },
	{ 0,	-1,	-1,	-1,	-1,		{ 0x00000000, 0x00000000 },	{0x00000000,	0x00000000} },
};

evRegTraceStruct *evRegTracePtr = evRegTraceArray;
int evRegTraceSize = sizeof(evRegTraceArray)/sizeof(evRegTraceStruct);
