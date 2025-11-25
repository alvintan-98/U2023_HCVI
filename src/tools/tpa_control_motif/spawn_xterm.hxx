#ifndef SPAWN_XTERM_HXX
#define SPAWN_XTERM_HXX

#include <stdio.h>
#include <string.h>


class TPA_control_xterm {
    private:
	char *tty_term_port;
	int xterm_pid;
        
    public:
	TPA_control_xterm( const char *tty );
	~TPA_control_xterm();

	int still_alive();
	void Display();
	void Start(int readonly = 0);
	void Stop();
        char * SetTTY(char *name, int verbose = 1);
		
};

#endif /* SPAWN_XTERM_HXX */
