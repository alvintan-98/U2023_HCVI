
#define _IN_(a,b,c)  (((a) <= (b)) && ((b) <= (c)))

#define DOUBLE_POWER_NONE   0
#define DOUBLE_POWER_UNIT   1
#define DOUBLE_POWER_FLOAT  2
#define DOUBLE_POWER_ANY    3

extern int _errflag;
extern int _novalue;

extern double strtof ( char * source, int power, char * units );
extern char * ftostr ( double value, int power, int length, char * units );
extern unsigned long strbtol ( char * source );
extern unsigned long strdtol ( char * source );
extern unsigned long strhtol ( char * source );
extern char * ltostrb ( unsigned long data, int base );
extern char * ltostrd ( unsigned long data, int base );
extern char * ltostrh ( unsigned long data, int base );
extern char * ltostr ( unsigned long data, int format, int base );
extern unsigned long _strtol ( char * value, int format );










