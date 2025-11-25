#include <linux/string.h>

#define	FIFO_ELEMS(name)		(sizeof((name).buffer)/sizeof((name).buffer[0]))
#define	FIFO_IS_EMPTY(name)		((name).low==(name).high)
#define	FIFO_IS_FULL(name)		((name).high-(name).low==FIFO_ELEMS(name))
#define	FIFO_COUNT(name)		((name).high-(name).low)
#define	FIFO_AVAIL(name)		(FIFO_ELEMS(name)-FIFO_COUNT(name))
#define	FIFO_IN(name)			((name).buffer[(name).high++%FIFO_ELEMS((name))])
#define	FIFO_OUT(name)			((name).buffer[(name).low++ %FIFO_ELEMS((name))])
#define	FIFO_RESET(name)		((name).low=(name).high)
#define	FIFO_INIT()			{ 0, 0 }
#define FIFO_STRUCT(name,type,size)	struct { volatile unsigned low; volatile unsigned high; type buffer[size]; } name

#define	_FIFO_INC_IN(name,elems)	(name).high+=(elems);
#define	_FIFO_N_IN(name,data,elems,off)													\
(void)({																\
 	register unsigned		__h=(off+(name).high)%FIFO_ELEMS(name);								\
	register unsigned		__e=elems;											\
	register unsigned char *	__d=(unsigned char *)(data);									\
	register unsigned		__c;												\
																	\
	if ((__h<((name).low%FIFO_ELEMS(name)))||((__c=FIFO_ELEMS(name)-__h)>=__e))							\
		memcpy(&(name).buffer[__h],__d,__e*sizeof((name).buffer[0]));								\
	else {																\
		memcpy(&(name).buffer[__h],__d,__c*sizeof((name).buffer[0]));								\
		memcpy(&(name).buffer[  0],__d+__c*sizeof((name).buffer[0]),(__e-__c)*sizeof((name).buffer[0]));			\
	}																\
})
#define	FIFO_N_IN(name,data,elems)	(void)({ _FIFO_N_IN(name,data,elems,0); _FIFO_INC_IN(name,elems); })

#define	_FIFO_INC_OUT(name,elems)	(name).low+=(elems);
#define	_FIFO_N_OUT(name,data,elems,off)												\
(void)({																\
 	register unsigned		__l=(off+(name).low)%FIFO_ELEMS(name);								\
	register unsigned		__e=elems;											\
	register unsigned char *	__d=(unsigned char *)(data);									\
	register unsigned		__c;												\
																	\
	if ((__l<((name).high%FIFO_ELEMS(name)))||((__c=FIFO_ELEMS(name)-__l)>=__e))							\
		memcpy(__d,                             &(name).buffer[__l],__e*sizeof((name).buffer[0]));				\
	else {																\
		memcpy(__d,                             &(name).buffer[__l],__c*sizeof((name).buffer[0]));				\
		memcpy(__d+__c*sizeof((name).buffer[0]),&(name).buffer[  0],(__e-__c)*sizeof((name).buffer[0]));			\
	}																\
})
#define	FIFO_N_OUT(name,data,elems)	(void)({ _FIFO_N_OUT(name,data,elems,0); _FIFO_INC_OUT(name,elems); })

#define	_FIFO_N_FROMUSER(name,data,elems,off)												\
({																	\
 	register unsigned		__h=(off+(name).high)%FIFO_ELEMS(name);								\
	register unsigned		__e=elems;											\
	register unsigned char *	__d=(unsigned char *)(data);									\
	register unsigned		__c;												\
	int				__ret;												\
																	\
	if ((__h<((name).low%FIFO_ELEMS(name)))||((__c=FIFO_ELEMS(name)-__h)>=__e))							\
		__ret=copy_from_user(&(name).buffer[__h],__d,__e*sizeof((name).buffer[0]));						\
	else {																\
		__ret=copy_from_user(&(name).buffer[__h],__d,__c*sizeof((name).buffer[0]));						\
       		if (!__ret)														\
			__ret=copy_from_user(&(name).buffer[  0],__d+__c*sizeof((name).buffer[0]),(__e-__c)*sizeof((name).buffer[0]));	\
	}																\
 	__ret;																\
})

#define	_FIFO_N_TOUSER(name,data,elems,off)												\
({																	\
 	register unsigned		__l=(off+(name).low)%FIFO_ELEMS(name);								\
	register unsigned		__e=elems;											\
	register unsigned char *	__d=(unsigned char *)(data);									\
	register unsigned		__c;												\
	int				__ret;												\
																	\
	if ((__l<((name).high%FIFO_ELEMS(name)))||((__c=FIFO_ELEMS(name)-__l)>=__e))							\
		__ret=copy_to_user(__d,                             &(name).buffer[__l],__e*sizeof((name).buffer[0]));			\
	else {																\
		__ret=copy_to_user(__d,                             &(name).buffer[__l],__c*sizeof((name).buffer[0]));			\
       		if (!__ret)														\
			__ret=copy_to_user(__d+__c*sizeof((name).buffer[0]),&(name).buffer[  0],(__e-__c)*sizeof((name).buffer[0]));	\
	}																\
 	__ret;																\
})

#if 0
#include <stdio.h>

int main(void)
{
	int	i;
	char	buf[10];

	FIFO_STRUCT(test,int,16)=FIFO_INIT();

	printf("-----%u\n",test.high);

	for(i=0;i!=10;i++)
		FIFO_IN(test)=i+5;

	while(!FIFO_IS_EMPTY(test))
		printf("%d:\n",FIFO_OUT(test));

	printf("-----%u\n",test.high);

	for(i=0;i!=9;i++)
		FIFO_IN(test)=i;

	while(!FIFO_IS_EMPTY(test))
		printf("%d:\n",FIFO_OUT(test));

	printf("-----%u\n",test.high);

	i=0;

	while(!FIFO_IS_FULL(test)) {
		FIFO_IN(test)=++i;

		printf("%u ",FIFO_COUNT(test));
	}
	printf("\n");

	while(!FIFO_IS_EMPTY(test))
		printf("%d:\n",FIFO_OUT(test));

	FIFO_N_IN(test,"test1",6);
	FIFO_N_IN(test,"test2",6);
	FIFO_N_OUT(test,buf,6);
	printf("buf:%s\n",buf);
	FIFO_N_OUT(test,buf,6);
	printf("buf:%s\n",buf);
	FIFO_N_IN(test,"test3",6);
	FIFO_N_IN(test,"test4",6);
	FIFO_N_OUT(test,buf,6);
	printf("buf:%s\n",buf);
	FIFO_N_IN(test,"test5",6);
	FIFO_N_OUT(test,buf,6);
	printf("buf:%s\n",buf);
	FIFO_N_OUT(test,buf,6);
	printf("buf:%s\n",buf);
	FIFO_N_IN(test,"test6",6);
	FIFO_N_OUT(test,buf,6);
	printf("buf:%s\n",buf);

	return 0;
}
#endif

