
#ifndef EV_BUFF_HXX
#define EV_BUFF_HXX

#define EV_BUFFER_SIZE 256000

class EV_Buffer {					/* This class serves as a large semi-permanent storage area
							for strings. They remain persistent until overwritten
							(which will take a while) */
	private:
		static char *cur_ptr;
		static char buf[EV_BUFFER_SIZE];	/* 10000 is arbitrarily large */
		static int loop_count;			/* How many laps around the buffer. */
	public:
		EV_Buffer() {}
		~EV_Buffer() {}
		static const char *Submit(const char *);	
							/* string will be copied into the buffer,
							and its new address returned */
		static int LoopCount()	{ return loop_count; };
};

/* ***************************************************************************** */
/* This class works like the EV_Buffer class but is not a static class. If you
   need to have multiple buffers so you can operate in recursive loops, this is
   the class you need. */

#define EV_STR_BUF_DEF_SIZE    16384
 
class EV_StrBuff {
    public:
        EV_StrBuff (int size = EV_STR_BUF_DEF_SIZE);
        ~EV_StrBuff ();
 
        const char *Submit (const char *str);
    private:
        char *Buff;
        int BuffLen;
        int NextPos;
};


#endif
