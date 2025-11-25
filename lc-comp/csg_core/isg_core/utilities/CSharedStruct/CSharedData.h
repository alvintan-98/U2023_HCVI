#ifndef __CSHARED_DATA_H_INCLUDED__

#define WM_CIM_GET_SKIP_FILE      (WM_USER + 2000)


void set_kph_share_skip_info(int cimCode, char *product, char *lot, int waf, char *skipCodes);
int get_kph_share_code(void);
int get_kph_share_wafer(void);
void get_kph_share_product(char *buffer, int bufSize);
void get_kph_share_lot(char *buffer, int bufSize);
void get_kph_share_skipCodes(char *buffer, int bufSize);
void get_kph_share_response(char *buffer, int bufSize);
void set_kph_share_response(char *buffer, int bufSize);

#define __CSHARED_DATA_H_INCLUDED__
#endif // __CSHARED_DATA_H_INCLUDED__
