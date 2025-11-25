GDB Version: 7.3.1
Compiled with
gcc (GCC) 4.4.6 20110731 (Red Hat 4.4.6-3) stock version with Centos 6)
	With Python support: (--with-python)

Warning: Before changing GDB version please be sure that newer version 
will work with TestTool.

NOTE:  At one point we were shipping our own python because the
on on Centos 4 didn't work for the interface between gdb and
our debugger front end.  Once we stopped shipping on CentOS 4, we
got rid of the LTXCpython package and shipped a gdb that was built
against the stock python.

