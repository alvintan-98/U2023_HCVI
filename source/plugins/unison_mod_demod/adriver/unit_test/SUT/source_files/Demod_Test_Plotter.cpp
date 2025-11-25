#include "Demod_Test_Plotter.h"
#include <Unison.h>
// #include <unit_test/LtxSutMacros.h>
// #include <dev/unit_test_plus_plus/UnitTest++.h>
#include <UTL_ModDemod.h> // for plotting APIs

using namespace UTL::APPS;

void generateWaveform( FloatM1D &myvarx, IntS cycles, FloatS phase )
{
    float ampl = 1.0;
    
    myvarx.SetValue((cycles)*2,   cos(MATH.Rad(phase-90)) * ampl);
    myvarx.SetValue((cycles)*2+1, sin(MATH.Rad(phase-90)) * ampl);
    myvarx = MATH.InverseFFT(myvarx);
}

void generateWaveformM ( FloatM1D &myvarx, IntM cycles, FloatM phase )
{
    double ampl = 1.0;
    
    for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site )
    {
        myvarx[*site][10] = MATH.Cos(MATH.Rad((phase[*site])-90.0) * ampl);
        myvarx[*site][11] = MATH.Sin(MATH.Rad((phase[*site])-90.0) * ampl);
    }

    myvarx = MATH.InverseFFT(myvarx);
}

void generate_sin_waveform( FloatS1D &myvarx, IntS smpls )
{
    int scalex = 1;

    for (int idx=0; idx<smpls; ++idx) 
    {  
       myvarx[idx] = (sin ( (double)(idx * scalex) ) * 7.0) + 8.0;
    }
}

void generate_cos_waveform( FloatS1D &myvarx, IntS smpls )
{
    int scalex = 1;
    for (int idx=0; idx<smpls; ++idx) 
    {  
 	   myvarx[idx] = (cos ( (double)(idx * scalex) ) * 7.0) + 8.0;
 	}
}

void  generate_tan_waveform( FloatS1D &myvarx, IntS smpls )
{
    int scalex = 1;

    for (int idx=0; idx<smpls; ++idx) 
	{  
 	   myvarx[idx] = (tan ( (double)(idx * scalex) ) * 7.0) + 8.0;
 	}
}

/**
 * UNIT TEST
 */
TEST(Test_Plotters)
{
    std::cout << "\nBegin of TEST(Demod_Test_Plotter)" << std::endl;

    FloatS1D n_a(1024, 0.0); 
 
    for (int idx=0; idx < 1024; ++idx)
         n_a[idx] = MATH.Rnd() * 1.0;

    /*
    * SINE WAVES
    */
    IntS size_1k   = 1024;
    IntS size_4k   = 4096;
    IntS size_16k  = 16384;
    IntS size_128k = 128*1024;
    IntS size_256k = 256*1024;
    IntS size_512k = 512*1024;

    FloatM1D ary_1k   (size_1k,  0);
    FloatM1D ary_4k   (size_4k,  0);
    FloatM1D ary_16k  (size_16k, 0);
    FloatM1D ary_128k (size_128k,0);
    FloatM1D ary_256k (size_256k,0);
    FloatM1D ary_512k (size_512k,0);
    
    FloatS1D spike(size_4k, -10);
    spike[1024] = 10.0;

    // Generate different phases & frequencies per site
    IntM cycles(1);
    FloatM phase(0.0);

    for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site )
    {
        int count = 0;
        cycles[*site] = 10   + count;
        phase [*site] = 5.0 * double(count++);
    }
   
    generateWaveformM ( ary_1k,   cycles,  0.0 );
    generateWaveformM ( ary_4k,   cycles, 90.0 );
    generateWaveformM ( ary_16k,       5,  phase );
    generateWaveform  ( ary_128k,     10,  0.0 );
    generateWaveform  ( ary_256k,     10,  0.0 );
    generateWaveform  ( ary_512k,     10,  0.0 );

    // HOW TO SKIP POINTS
    // Use NaN or INF to plot blank spaces
    
    // Set slice to NaN
    for (int i=200; i<500; ++i){
      ary_1k.SetValue(i, sqrt(-1));
//    ary_1k.SetValue(i, __builtin_nan(""));    // gnu built-in
    }

    // Set slice to inf
    for (int i=800; i<1000; ++i){
      ary_1k.SetValue(i, log(0));
//    ary_1k.SetValue(i, __builtin_inf());      // gnu built-in
    }
    
    // Syntax to plot sinewaves
    //               workspace       plot         trace   SV data array
    // std::cout << "- Plotting sine waves" << std::endl;
    VSAPlotter::PLOT.BasicLine("Sine waves", "With skip",    "1k",    ary_1k);
    VSAPlotter::PLOT.TimeArray("Sine waves", "4k with time", "4k",    ary_4k, 10e6);  // Allows for a sample rate to scale x-axis
    VSAPlotter::PLOT.BasicLine("Sine waves", "16k",          "16k",   ary_16k);
    VSAPlotter::PLOT.BasicLine("Sine waves", "128k",         "128k",  ary_128k);
    VSAPlotter::PLOT.BasicLine("Sine waves2", "4k",   "4k", ary_4k);
    VSAPlotter::PLOT.BasicLine("Sine waves2", "16k", "16k", ary_16k*20000);

    // Override a "Basic" plot with a custom config
    VSAPlotter::PlotConfiguration mypconfig = VSAPlotter::PLOT.GetConfigLine();     // Start with a config for a line plot
    mypconfig.yaxisconfig.Label = "A really long label";    // Custom y-axis label
    VSAPlotter::PLOT.Basic    ("Sine waves3", "16k1", "16k", ary_16k*20000, mypconfig);
    
    VSAPlotter::PLOT.TimeArray("Sine waves3", "16k2", "16k", ary_16k*20000, 1e6);
    
    // Cleanup (set breakpoint to see workspaces disappear in real-time)
    // std::cout << "- Deleting workspace Sine waves2" << std::endl;
    VSAPlotter::PLOT.DeleteWorkspace("Sine waves2");

    // std::cout << "- calling DeleteAllWorkspaces()" << std::endl;
    VSAPlotter::PLOT.DeleteAllWorkspaces();
    TIME.Wait((0.0));   // Breakpoint
    
    // Test size of plot object (8648)
    // This will tell us if the class size changed and broke compatibility
    // std::cout << "- Checking for binary compatibility: 8648" << std::endl;
    // std::cout << "    Plot object size: " << sizeof(VSAPlotter::PLOT) << std::endl;
    CHECK(sizeof(VSAPlotter::PLOT) == 8648);


    FloatS1D big_sine(4096,333.333);
    FloatS1D med_sine(512, 123.123);
    FloatS1D mysin(16,0.0);
    FloatS1D mycos(16,0.0);
    FloatS1D mytan(16,0.0), bigtan(512,1.23456);
    FloatS1D myramp("Ramp(16, 0, 15, 1)");

    generate_sin_waveform( big_sine, 4096 );
    generate_sin_waveform( med_sine, 512 );
    generate_sin_waveform( mysin, 16 );
    generate_cos_waveform( mycos, 16 );
    generate_tan_waveform( mytan, 16 );
    generate_tan_waveform( bigtan, 512 );
 
    ++mysin;

   /*
    * HTML DISPLAYS
    */
    // In-line string example
    StringS htmlString ("<p>Check out this <a href=\"http://www.google.com\" target=\"_blank\">new search engine</a>.</p>");
    VSAPlotter::PLOT.BasicHTML("HTML", "Simple Link", htmlString);

    VSAPlotter::PLOT.ClearText("HTML", "Simple Link");

    // std::cout << "- Checking ClearText API" << std::endl;
    StringS htmlRead = VSAPlotter::PLOT.GetText("HTML", "Simple Link");
    CHECK(htmlRead == "");

   /* -------------------------------------------------------
    * LOCKED WORKSPACE EXAMPLE
    * Display plots at specific locations
    * Gives more control over placement and relative sizes
    * The user isn't allowed to remove or add plots in the gui
    * -------------------------------------------------------
    */
    StringS workspaceName = "Locked Workspace";
    StringS htmlText ("<p>Check out this <a href=\"http://www.google.com\" target=\"_blank\">new search engine</a>.</p>");
    
    VSAPlotter::PlotConfiguration config = VSAPlotter::PLOT.GetConfigConstellation();
    config.dataconfig.Type = PAIRS_PLUSES_PLOT;
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Constellation",        "constellation",        mycos,        0,  0, 20, 50, config);
    config.dataconfig.Type = PAIRS_CIRCLES_PLOT;
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Constellation",        "constellation ideal",  mysin,        0,  0, 20, 50, config);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Time Domain",          "time domain",          ary_1k,      21,  0, 25, 50);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Complex Measured",     "iMeasured",            mysin,        0, 50, 46, 50);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Complex Measured",     "qMeasured",            mycos,        0, 50, 46, 50);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Time1",                "time1",                ary_128k,    47,  0, 23, 33);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Time2",                "time2",                ary_16k,     47, 33, 23, 33);
    VSAPlotter::PLOT.LockedLine    (workspaceName, "Time3",                "time3",                ary_4k,      47, 66, 23, 34);
    VSAPlotter::PLOT.LockedHTML    (workspaceName, "Results",                                      htmlText,    71,  0, 28, 100);

    // Delete the locked workspace
    // std::cout << "- Deleting locked workspace" << std::endl;
    VSAPlotter::PLOT.DeleteWorkspace(workspaceName);

   /* -------------------------------------------------------
    * 3D PLOTTING
    * Surface plots
    * Can be rotated in the gui with the middle mouse button (mousewheel)
    * -------------------------------------------------------
    */

    // std::cout << "- Creating 3D plots" << std::endl;

   /*  3D MATH SINGLE SITE
    *  Gaussian curves
    */
    int XPTS   = 50;
    int YPTS   = 50;
    int i, j;
    FloatS2D z1(XPTS, YPTS);    // This will be our surface
    double x_phi, y_phi, ampl;
    double xx, yy;
    x_phi = 4.0;    // Spread in the x-direction
    y_phi = 4.0;    // Spread in the y-direction
    for (int x=0; x<XPTS; ++x){
        for (int y=0; y<YPTS; ++y){
            z1[x][y] = 6.0  * exp(-1.0*( pow((double)x-XPTS/2,   2)/pow((2*x_phi),   2) + pow((double)y-YPTS/2,   2)/pow((2*y_phi),   2)))
                      -6.0  * exp(-1.0*( pow((double)x-XPTS/4,   2)/pow((2*x_phi),   2) + pow((double)y-YPTS/3,   2)/pow((2*y_phi),   2)))
                      -6.0  * exp(-1.0*( pow((double)x-XPTS*3/4, 2)/pow((2*x_phi/2), 2) + pow((double)y-YPTS/2,   2)/pow((2*y_phi/2), 2)))
                      +3.0  * exp(-1.0*( pow((double)x-XPTS/4,   2)/pow((2*x_phi/2), 2) + pow((double)y-YPTS*2/3, 2)/pow((2*y_phi/2), 2)));
        }
    }
    VSAPlotter::PLOT.Basic3D("3D math", "Gaussian mesh", "mesh", z1);


   /*
    *  3D Sinkhole
    *  z = -1/((x-25)^2 + (y-25)^2)
    */
    XPTS = 50;
    YPTS = 50;
    FloatS2D z2(XPTS, YPTS);
    
    for (i=0; i<XPTS; ++i){
        for (j=0; j<YPTS; ++j){
            z2[i][j] = -1.0/(pow( (double) (i-XPTS/2), 2 ) + pow( (double) (j-YPTS/2), 2 ) );
        }
    }
    VSAPlotter::PLOT.Basic3D("3D math", "Sink hole", "mesh", z2);


   /*
    *  3D Sombrero
    */
    XPTS = 40;
    YPTS = 40;
    FloatS2D z3(XPTS, YPTS);
    
    FloatS1D x_1d = MATH.GenerateRamp(XPTS, FloatS(-1.0), FloatS(1.0));
    FloatS1D y_1d = x_1d;
    
    for (i=0; i<XPTS; ++i){
        for (j=0; j<YPTS; ++j){
            double r = sqrt(pow(x_1d[i], 2.0) + pow(y_1d[j], 2.0));
            z3[i][j] = 0.4*(exp(-r*r)*cos(2*3.1415*r));
        }
    }
    VSAPlotter::PLOT.Basic3D("3D math", "Sombrero", "mesh", z3);


   /*
    *  3D Petal
    */
    XPTS = 50;
    YPTS = 50;
    FloatS2D z4(XPTS, YPTS);
    
    for (i=0; i<XPTS; ++i){
        for (j=0; j<YPTS; ++j){
            xx = -1.0 + (i*2.0/XPTS);
            yy = -1.0 + (j*2.0/YPTS);
            z4[i][j] = 4.0*cos(fabs(xx)+fabs(yy))*(fabs(xx)+fabs(yy));
        }
    }
    VSAPlotter::PLOT.Basic3D("3D math", "Petal", "mesh", z4);


   /*
    *  3D Plplot example 11
    */
    XPTS   = 35;
    YPTS   = 46;
    FloatS2D z5(XPTS, YPTS);
    x_1d.Resize(XPTS);
    y_1d.Resize(YPTS);

    for ( i = 0; i < XPTS; i++ )
        x_1d[i] = 3. * (double) ( i - ( XPTS / 2 ) ) / (double) ( XPTS / 2 );

    for ( j = 0; j < YPTS; j++ )
        y_1d[j] = 3. * (double) ( j - ( YPTS / 2 ) ) / (double) ( YPTS / 2 );

    for ( i = 0; i < XPTS; i++ )
    {
        xx = x_1d[i];
        for ( j = 0; j < YPTS; j++ )
        {
            yy       = y_1d[j];
            z5[i][j] = 3. * ( 1. - xx ) * ( 1. - xx ) * exp( -( xx * xx ) - ( yy + 1. ) * ( yy + 1. ) ) -
                      10. * ( xx / 5. - pow( (double) xx, 3. ) - pow( (double) yy, 5. ) ) * exp( -xx * xx - yy * yy ) -
                      1. / 3. * exp( -( xx + 1 ) * ( xx + 1 ) - ( yy * yy ) );
        }
    }
    VSAPlotter::PLOT.Basic3D("3D math", "Asymmetrical Gaussian", "mesh", z5);


   /*
    *  3D scatter plot
    */
    XPTS   = 50;
    YPTS   = 50;
    FloatS2D z6(XPTS*YPTS, 3);
    x_phi = 4.0;    // Spread in the x-direction
    y_phi = 4.0;    // Spread in the y-direction
    int count = 0;
    for (int x=0; x<XPTS; ++x){
        for (int y=0; y<YPTS; ++y){
            z6[count][0] = x;
            z6[count][1] = y;
            z6[count][2] = 6.0  * exp(-1.0*( pow((double)x-XPTS/2,   2)/pow((2*x_phi),   2) + pow((double)y-YPTS/2,   2)/pow((2*y_phi),   2)))
                          -6.0  * exp(-1.0*( pow((double)x-XPTS/4,   2)/pow((2*x_phi),   2) + pow((double)y-YPTS/3,   2)/pow((2*y_phi),   2)))
                          -6.0  * exp(-1.0*( pow((double)x-XPTS*3/4, 2)/pow((2*x_phi/2), 2) + pow((double)y-YPTS/2,   2)/pow((2*y_phi/2), 2)))
                          +3.0  * exp(-1.0*( pow((double)x-XPTS/4,   2)/pow((2*x_phi/2), 2) + pow((double)y-YPTS*2/3, 2)/pow((2*y_phi/2), 2)));
            ++count;
        }
    }
    // Customize PlotConfiguration for scatter 3D
    mypconfig = VSAPlotter::PLOT.GetConfig3D();
    mypconfig.dataconfig.Type = SCATTER_3D_PLOT;
    VSAPlotter::PLOT.Basic3D("3D math", "Scatter", "mesh", z6, mypconfig);


   /*
    *  3D MULTI-SITE EXAMPLE
    *  Gaussian curves
    *  Control viewing with site selector in gui
    */
    XPTS = 50;
    YPTS = 50;
    FloatM2D z_ms1(XPTS, YPTS);
    x_phi = 4.0;    // Spread in the x-direction
    y_phi = 4.0;    // Spread in the y-direction

    // Create multisite data set
    for ( SiteIter site = ActiveSites.Begin(); !site.End(); ++site )
    {
        for (int x=0; x<XPTS; ++x)
        {
            for (int y=0; y<YPTS; ++y)
            {
                z_ms1[*site][x][y] = 
                           6.0 * exp(-1.0*( pow((double)x-XPTS/2,   2)/pow((2*x_phi),     2) + pow((double)y-YPTS/2, 2)/pow((2*y_phi),     2)))
                          -6.0 * exp(-1.0*( pow((double)x-10,       2)/pow((2*x_phi*1.5), 2) + pow((double)y-10,     2)/pow((2*y_phi*1.5), 2)))
                          -6.0 * exp(-1.0*( pow((double)x-10,       2)/pow((2*x_phi*1.5), 2) + pow((double)y-40,     2)/pow((2*y_phi*1.5), 2)))
                          -3.0 * exp(-1.0*( pow((double)x-XPTS*3/4, 2)/pow((2*x_phi),     2) + pow((double)y-YPTS/2, 2)/pow((2*y_phi),     2)));
                // Add site-specific features
                if      (*site == SITE_1){
//                  z_ms1[*site][x][y] +=  2.0 * exp(-1.0*( pow(((double)x-20), 2)/pow((2*x_phi/2), 2) + pow((double)y-25, 2)/pow((2*y_phi/2), 2)));
                    z_ms1[*site][x][y] +=  3.0 * exp(-1.0*( pow(((double)x-46), 2)/pow((2*x_phi/2), 2) + pow((double)y-15, 2)/pow((2*y_phi/2), 2)));
                    z_ms1[*site][x][y] +=  3.0 * exp(-1.0*( pow(((double)x-46), 2)/pow((2*x_phi/2), 2) + pow((double)y-35, 2)/pow((2*y_phi/2), 2)));
                }
                else if (*site == SITE_2)
                    z_ms1[*site][x][y] -=  3.5 * exp(-1.0*( pow(((double)x-32), 2)/pow((2*x_phi/2), 2) + pow((double)y-8,  2)/pow((2*y_phi/2), 2)));
                else if (*site == SITE_3)
                    z_ms1[*site][x][y] +=  4.0 * exp(-1.0*( pow(((double)x-46), 2)/pow((2*x_phi*0.75), 2) + pow((double)y-25, 2)/pow((2*y_phi*0.75), 2)));
                else if (*site == SITE_4){
                    z_ms1[*site][x][y] +=  3.0 * exp(-1.0*( pow(((double)x-46), 2)/pow((2*x_phi/2), 2) + pow((double)y-8,  2)/pow((2*y_phi/2), 2)));
                    z_ms1[*site][x][y] +=  3.0 * exp(-1.0*( pow(((double)x-46), 2)/pow((2*x_phi/2), 2) + pow((double)y-42, 2)/pow((2*y_phi/2), 2)));
                }
            }
        }
    }

    VSAPlotter::PLOT.Basic3D("3D multisite", "Gaussian nighthawk", "mesh", z_ms1);
}
