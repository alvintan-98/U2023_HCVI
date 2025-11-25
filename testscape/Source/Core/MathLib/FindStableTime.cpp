int FindStableTimeIndex(unsigned short time_array[], int nwords, int ncbits, 
		int lower_valid_number, int upper_valid_number, unsigned short first_bit)

/*****************************************************************
Task:
Find the time it takes for the serial data from a receiver output at 1.2KB/S to stabilize when it turns on. 

The receiver output is a 101010.... continuous stream at 1.2KB/S. The definition of stable is ONE HUNDRED CONSECUTIVE BITS 
that have a pulse width within +/- 20% of the ideal bit width. The ideal bit width for a 1.2KB/S signal is 833.33us. 
So a valid bit width is from 666.66us (.8*833.33us) to 1000us (1.2*833.33us).

The time to report is defined as the time from when the receiver output is turned on to the beginning of the 
one hundred consecutive stable bits.


I will use a DDP to capture the Rx Output in SERIAL ACQUIRE 16 BIT MODE. 
6000 bytes will be captured. So 6000 X 16 = 96000 bits total.

Cadence Procedure definition is below. It should be as fast as possible. This procedure is 
defined so the programmer does not need to know "real time". Each bit is a certain amount of time 
and I will determine what that is with the pass in parameters. 

*/

/*
time_array is an array of words length 6000 passed to the procedure. This is the array from the serial capture above. If one looks at the array with a binary format, this array will represent the captured waveform. For example if time_array[1] = 65535, then the first 16 bits are all high.

nwords:		size of the passed time_array in words

ncbits:		number of consequitive bits to search

lower_valid_number is the lowest valid index count for a valid bit passed to the procedure. For example, if I capture the Rx Output at 24Khz, I will pass in 16. (24KHz/1.2KHz * 0.8) 

upper_valid_number is the highest valid index count for a valid bit passed to the procedure. For example, if I capture the Rx Output at 24Khz, I will pass in 24. (24KHz/1.2KHz * 1.2)

returns:	1-based index_location is the array index where the first of the 100 consecutive begins. 
		This is passed out from the procedure. I will convert this index_location to time.

		0 - if not found
*/

{

	int nbits = nwords*16;
	int i,j,k;
	int iword = 0;			// word index
	unsigned short  cbit,		// current bit
			sbit,		// stable bit
			cword,
			ishift;

	int wcount =0,			// width count
	    nvalids = 0;		// number of valid bits
	bool found = false;
	int index_location = 0;

	sbit = (time_array[0] & first_bit) ? 1:0;

	for (i = 0; i <nbits; i++)
	{
		if ( i & 0xf )
		{
			if (first_bit == 1)			// if lsb
				ishift++;			// lsb
			else
				ishift--;			// msb
		}else
		{
			cword = time_array[i>>4];
			if (first_bit == 0x1)
				ishift = 0;			// lsb
			else
				ishift = 15;			// msb:x

		}
		
		cbit = (cword >> ishift) & 0x1;			// current bit
		if (cbit == sbit) 
		{
			wcount++;
		}
		else	
		{
// test how many consequitive bits were in the sequence
			if ((wcount >= lower_valid_number) && (wcount <= upper_valid_number)) // valid bit
			{
				nvalids++;
				if (nvalids == ncbits) {
					found = true;
					break;			// match found !
				}
			}
			else  				 	// start over
			{					// got stable bit
				nvalids = 0;			// start new search
				index_location = i;

			}
			wcount = 1;			// start new
			sbit = cbit;			// switch bit
		}
		
	}

	if ((found) || (nvalids == ncbits))	// make sure that we did not the last sequence
		return index_location+1;	// 1-based index
	else 
	   return 0;
}
