/* Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved */

#pragma inline (ext_inline_code)

void
ext_inline_code(int n)
{
	volatile long x;
	int jmax;
	int j;

	jmax = n * 2000000;
	x = 0;
	for(j=0; j<jmax; j++) {
		 x = x + 1;
	}
}
