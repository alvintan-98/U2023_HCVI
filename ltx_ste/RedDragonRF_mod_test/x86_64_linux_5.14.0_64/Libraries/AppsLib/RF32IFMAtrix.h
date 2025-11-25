// Connections to be tested in the RF32 Module Support Board
// The test will check all the paths for op-amps as well as the GALI Gain block.
// A path only needs to be checked once.
// Check the order to minimize the amount of cable changes if using manual method.
// 
// The physical layout of the SMA output connectors froM top to bottom (J7, J9, J8, J12, J2, J13, J1, J14)
// The Paths without the <----- have already been tested. 

// J3 - J7 OP-AMP PATH       <-----RFDIAG.SetIFMatrix(BRICK, 1, 1, false, 1);
// J3 - J7 GALI GAIN PATH   
// J4 - J7  GALI PATH        <-----RFDIAG.SetIFMatrix(BRICK, 2, 1, true, 1);
// J6 - J7  GALI PATH        <-----RFDIAG.SetIFMatrix(BRICK, 4, 1, true, 1);

// J4 - J9 OP-AMP PATH
// J5 - J9  GALI PATH        <-----RFDIAG.SetIFMatrix(BRICK, 3, 2, true, 2);

// J3 - J8 OP-AMP PATH
// J5 - J8  OP-AMP PATH      <-----RFDIAG.SetIFMatrix(BRICK, 3, 1, false, 1);


// J4 - J12 OP-AMP PATH      <-----RFDIAG.SetIFMatrix(BRICK, 2, 2, false, 1);
// J4 - J12 GALI GAIN PATH   <-----RFDIAG.SetIFMatrix(BRICK, 2, 2, true, 1);
// J3 - J12 OP-AMP PATH      <-----RFDIAG.SetIFMatrix(BRICK, 1, 2, false, 1);

// J5 - J2 OP-AMP PATH       <-----RFDIAG.SetIFMatrix(BRICK, 3, 3, false, 1);
// J5 - J2 GALI GAIN PATH
// J4 - J2  OP-AMP PATH      <-----RFDIAG.SetIFMatrix(BRICK, 2, 3, false, 1);
// J6 - J2  GALI PATH        <-----RFDIAG.SetIFMatrix(BRICK, 4, 3, true, 1);

// J6 - J13 OP-AMP PATH      <-----RFDIAG.SetIFMatrix(BRICK, 4, 4, false, 2);
// J5 - J13  OP-AMP PATH

// J5 - J1 OP-AMP PATH       <-----RFDIAG.SetIFMatrix(BRICK, 3, 3, false, 2);

// J6 - J14 OP-AMP PATH      <-----RFDIAG.SetIFMatrix(BRICK, 4, 4, false, 1);
// J6 - J14 GALI GAIN PATH   <-----RFDIAG.SetIFMatrix(BRICK, 4, 4, true, 1);
// J5 - J14 OP-AMP PATH      <-----RFDIAG.SetIFMatrix(BRICK, 3, 4, false, 1);


// const char *IFMatrixSetup[pathIndex]= {"4,1,1,false,1",};
