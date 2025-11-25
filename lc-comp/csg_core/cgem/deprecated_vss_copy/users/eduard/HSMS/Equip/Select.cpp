#include "Select.h"
#include "HSMShelper.h"

Timer::~Timer()
{
}

Timer::Timer()
{
	m_active = NULL;

	m_freeList = NULL;

	msgrec_t *mp;
	
	for (mp = m_mr;mp < m_mr + MRSZ;mp++)
		mp -> pkt.len = -1;
}

tevent_t* Timer::allocate_timer( void )
{	

     tevent_t *tp;
	 		 
     if ( m_freeList == NULL )
     {	
		 m_freeList = (tevent_t*) malloc( NTIMERS * sizeof( tevent_t ));
		 for ( tp = m_freeList; tp < m_freeList + NTIMERS - 1; tp ++ )
			 tp->next = tp + 1;
		 tp->next = NULL;
	 }
	 tp = m_freeList; 	  
	 m_freeList = tp->next; 	   
	 return tp;
}

unsigned int Timer::timeout ( void ( *func ) ( void * ), void *arg, int ms )
{

	tevent_t *tp;

	tevent_t *tcur;

	tevent_t **tprev;

	static unsigned int id = 1; 

	tp = allocate_timer();

	tp->func = func;

	tp->arg = arg;

	if (gettimeofday(&tp->tv,NULL) <0){}

	tp->tv.tv_usec += ms * 1000;

	if ( tp->tv.tv_usec > 1000000 )
	{

		tp->tv.tv_sec += tp->tv.tv_usec / 1000000;
		tp->tv.tv_usec %= 1000000;
	}

	for ( tprev = &m_active, tcur = m_active;
		tcur && !timercmp( &tp->tv, &tcur->tv, < ); 

		tprev = &tcur->next, tcur = tcur->next ) {;}

	*tprev = tp;

	tp->next   =   tcur;

	tp->id =  id++; 

	return  tp->id;

}

void Timer::untimeout( unsigned int id )
{

    tevent_t **tprev;

    tevent_t *tcur;

    for ( tprev = &m_active, tcur = m_active;

      tcur && id != tcur->id;

      tprev = &tcur->next, tcur = tcur->next);

    if ( tcur == NULL )  
       return;

   *tprev = tcur->next;

   tcur->next = m_freeList;

   m_freeList = tcur;
}

int Timer::tselect( int maxp1, fd_set *re, fd_set *we, fd_set *ee )
{	
	fd_set rmask;

    fd_set wmask;

    fd_set emask;

    struct timeval now;

    struct timeval tv;

    struct timeval *tvp;

    tevent_t *tp;

    int n;

    if ( re )
      rmask = *re;

    if ( we )
     wmask = *we;

    if ( ee )
      emask = *ee;

    for ( ; ; )
    {
		if (gettimeofday(&now,NULL)<0){}

		while ( m_active && !timercmp( &now, &m_active->tv, < ) )
		{		  
			m_active->func( m_active->arg );
			tp = m_active;
			m_active = m_active->next;
			tp->next = m_freeList;
			m_freeList = tp;
		}		  
		if ( m_active )
		{		  
			tv.tv_sec = m_active->tv.tv_sec - now.tv_sec;
			tv.tv_usec = m_active->tv.tv_usec - now.tv_usec;
			if ( tv.tv_usec < 0 )
			{
				tv.tv_usec += 1000000;
				tv.tv_sec--;
			}
			tvp = &tv;
		}
		else if ( re == NULL && we == NULL && ee == NULL )
			return 0;
		else		
			return MAXINT;

	 n = select ( maxp1, re, we, ee, tvp );

	 if ( n < 0 )
      return -1;

     if ( n > 0 )
      return n;

     if ( re )
      *re = rmask;

     if ( we )
      *we = wmask;

     if ( ee )
      *ee = emask;
	}
}

msgrec_t* Timer::getfreerec( void )
{
	msgrec_t *mp;
    for ( mp = m_mr; mp < m_mr + MRSZ; mp++ )
      if ( mp->pkt.len == -1 ) 
		  return mp;
    return NULL; 

}

msgrec_t* Timer::findmsgrec(u_int32_t mid)
{
    msgrec_t *mp;
    for ( mp = m_mr; mp < m_mr + MRSZ; mp++ )
		if ( mp->pkt.len != -1 && mp->pkt.cookie == mid )
			return mp;		
   return NULL;
}

void Timer::freemsgrec(msgrec_t   *mp)
{   
   mp->pkt.len  =   -1;
}

void Timer::drop( void *mp )
{
	cout << "Soobshenie otbrasivaetsya:   " <<  ((msgrec_t*)mp)->pkt.cookie << endl;	
	freemsgrec( (msgrec_t*)mp );
}

