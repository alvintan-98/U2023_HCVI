- This RTH SQA program is for EX tester type.
- It does not need any loadboard.
- The used digital channels are from 0 to 31.
- The single site program takes about 120 seconds.After this it takes about 50s.
- The R15.2.X.SJ20080922 is the latest build that this pgm is verified with single site adapter board.


How To Run

1. Load the program "Histogram_SQA.eva" under PGM directory on EX tester type.
2. Start the program.
3. Check the bintool and if failure happen, then turn on the
   datalog and check the dataviewer for failure analysis.
4. If single site adpater board is passing, then change the adapter board to dual and check again.
