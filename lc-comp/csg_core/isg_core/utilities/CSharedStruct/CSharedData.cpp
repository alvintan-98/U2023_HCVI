#include <CSharedStruct.h>
#include <CSharedData.h>



typedef struct 
{
   int _CIM_CODE;
   char _product[128];
   char _lot[128];
   int  _wafer;
   char _skipCodes[128];
   char _response[4096];
} shareCimData;



CSharedStruct<shareCimData> kph_spooler_share("kph_spooler_shared_data");

void set_kph_share_skip_info(int cimCode, char *product, char *lot, int waf, char *skipCodes)
{
	kph_spooler_share->_CIM_CODE = cimCode;
	strcpy(kph_spooler_share->_product, product);
	strcpy(kph_spooler_share->_lot, lot);
	kph_spooler_share->_wafer = waf;
	strcpy(kph_spooler_share->_skipCodes, skipCodes);
}


int get_kph_share_code(void)
{
	return  kph_spooler_share->_CIM_CODE;
}

int get_kph_share_wafer(void)
{
	return  kph_spooler_share->_wafer;
}

void get_kph_share_product(char *buffer, int bufSize)
{
	if (!buffer) return;

	if (bufSize > 128) bufSize = 128;

	strncpy(buffer, kph_spooler_share->_product, bufSize);
}

void get_kph_share_lot(char *buffer, int bufSize)
{
	if (!buffer) return;

	if (bufSize > 128) bufSize = 128;

	strncpy(buffer, kph_spooler_share->_lot, bufSize);
}

void get_kph_share_skipCodes(char *buffer, int bufSize)
{
	if (!buffer) return;

	if (bufSize > 128) bufSize = 128;

	strncpy(buffer, kph_spooler_share->_skipCodes, bufSize);
}

void get_kph_share_response(char *buffer, int bufSize)
{
	if (!buffer) return;

	if (bufSize > 4096) bufSize = 4096;

	strncpy(buffer, kph_spooler_share->_response, bufSize);
}

void set_kph_share_response(char *buffer, int bufSize)
{
	if (!buffer) return;

	if (bufSize > 4096) bufSize = 4096;

	strncpy(kph_spooler_share->_response, buffer, bufSize);
}
