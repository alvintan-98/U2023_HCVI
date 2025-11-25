#ifndef SIZE_H
#define SIZE_H
/* various buffer size */
#define NAMESIZE 	80
#define LINELEN		132
#define BUFSIZE		256
#define TIMELEN		50

/* test program record tpa bit field definitions */
#define NO_TPA          0
#define TPA_0           1
#define TPA_1           2
#define TPA_2           4
#define TPA_3           8
#define TPA_4           16
#define TPA_5           32
#define TPA_6           64
#define TPA_7           128
 
/* test program record mode bit field definitions */
#define NO_TP_MODE      0
#define TESTER          1
#define SIMULATION      2
#define DEVELOP_LOG     4
#define STORE_STATE     8
#define TOTAL_MODE_BITS 4

#endif


