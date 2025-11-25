#ifdef HP_TARGET
#include <util/ltx_trans_path.h>
#include <unistd.h>
#endif /* HP_TARGET */
#include <iostream>

#include "include/timer.hxx"

int
main ()
{
using std::cout;
using std::endl;
    TIMER timer;
    for (int i = 1; i <= 50; i++)
        {
        int var = 0;
        for (int j = 1; j <= 10000 * i; j++)
            var += i * j;
        INTERVAL interval = timer.interval();
        cout << "Loop " << i << " took " 
             << interval.wall() << " wall seconds and "
	     << interval.cpu()  << " cpu seconds." 
             << endl;
        }

    TIMER timer1;
    for (int j = 1; j <= 10; j++)
        {
        sleep (j);
	INTERVAL interval = timer1.interval();
        cout << "The last sleep of " << j << " seconds took " 
	     << interval.wall() << " wall seconds and "
	     << interval.cpu()  << " cpu seconds."  << endl;
        };
}
