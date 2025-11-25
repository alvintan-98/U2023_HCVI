#ifndef SELECT_h
#define SELECT_h

#include <pthread.h>
#include <stdio.h>
#include <vector>
#include <windows.h>
#include <stdlib.h>
#include <iostream.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/timeb.h>


#define MAXINT 2147483647

#define bzero(b,n)		memset( ( b ), 0, ( n ) )
#define isvalidsock(s)  ( ( s ) != SOCKET_ERROR )

#define u_int32_t unsigned int 

#define ACK 0x6
#define MRSZ 40

#define T1 3000
#define T2 5000
#define ACKSZ ( sizeof(u_int32_t) + 1 )

#define MAX_BUFFER_SIZE 128

#define NTIMERS 25


typedef struct
{
	u_int32_t len;
	u_int32_t cookie;
	char buf[MAX_BUFFER_SIZE];
} packet_t;

typedef struct
{
	packet_t pkt;
	int id;
} msgrec_t;


typedef struct tevent_t tevent_t;

struct tevent_t
{

    tevent_t   *next;

    struct timeval tv;

    void ( *func )( void * );

    void *arg;

    unsigned int id;

};

class Timer
{
	public:

		Timer();

		~Timer();

		tevent_t *allocate_timer( void );

		unsigned int timeout ( void ( *func ) ( void * ), void *arg, int ms );

		void untimeout( unsigned int id );

		int tselect( int maxp1, fd_set *re, fd_set *we, fd_set *ee );

		msgrec_t *getfreerec( void );

		msgrec_t *findmsgrec(   u_int32_t mid  );

		static void freemsgrec(   msgrec_t   *mp   );		

		static void drop( void *mp );

		static void lost_ACK( void *mp );

	private:

		msgrec_t m_mr[MRSZ];

		tevent_t *m_active;

		tevent_t *m_freeList;
};

#endif // #ifndef SELECT_h