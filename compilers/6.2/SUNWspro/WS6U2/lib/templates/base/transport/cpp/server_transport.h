class server_transport_c
{
	private:
		sc_data_c * load( server_c * sc, InputStream * i);
		void httpDeSerialize( sc_control_c * sc, char * toeol, DataInputStream * ds);
		void send_header( PrintWriter * pw, char * mimeType);
		int  splitLineAt( char c, char * line, char ** keyp, char ** eolp);
		void send_data( PrintWriter * pw, sc_data_c* sd);
		void httpSerialize( sc_control_c * control, PrintWriter * ps);


	public:
		int open()  { return 1; }
		int close() { return 1; }

		sc_data_c * receive( server_c * sc);
		void        send( sc_data_c* sd);
};
