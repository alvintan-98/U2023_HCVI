////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  dcvPlotFile.cxx
//
// Purpose: External plotting functions for general dcv use
//
// History:
//          080207 -nbg- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <dcvPlotFile.hxx>
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include <include/strlib.h>

// ========================= DCV_PlotFile Class =========================
DCV_PlotFile::DCV_PlotFile()
{
   grids       = FALSE;
   mode        = 0;
//    pin_passed = NULL;
//    pin_used = NULL;

   SetNumPts(5);
   SetPlotDataFormat(0);

   char *testerName = getenv("LTX_TESTER");
   char testerPathName[1024];

   if (testerName != NULL)
      snprintf (testerPathName, 1024, "/ltx/testers/%s/plot", testerName);
   else
      snprintf (testerPathName, 1024, "/tmp");

   SetPathName(testerPathName);
   SetFileName("plotfile.xyp");
   int ii = 0;

//    pin_passed = new boolean[ev_GetMaxTesterPin()];
//    pin_used   = new boolean[ev_GetMaxTesterPin()];
   for(ii = 0; ii < ev_GetMaxTesterPin(); ii++)
   {
      pin_passed[ii] = FALSE;
      pin_used[ii] = FALSE;
   }
}

DCV_PlotFile::DCV_PlotFile(int file_fmt)
{
   grids       = FALSE;
   mode        = 0;
//    pin_passed = NULL;
//    pin_used = NULL;

   SetNumPts(5);

   char *testerName = getenv("LTX_TESTER");
   char testerPathName[1024];

   if (testerName != NULL)
      snprintf (testerPathName, 1024, "/ltx/testers/%s/plot", testerName);
   else
      snprintf (testerPathName, 1024, "/tmp");

   SetPathName(testerPathName);
   SetFileName("plotfile.xyp");
   SetPlotDataFormat(file_fmt);
   int ii = 0;
//    pin_passed = new boolean[ev_GetMaxTesterPin()];
//    pin_used   = new boolean[ev_GetMaxTesterPin()];
   for(ii = 0; ii < ev_GetMaxTesterPin(); ii++)
   {
      pin_passed[ii] = FALSE;
      pin_used[ii] = FALSE;
   }
}

DCV_PlotFile::DCV_PlotFile(const char *fn)
{
   grids       = FALSE;
   mode        = 0;
//    pin_passed = NULL;
//    pin_used = NULL;

   SetNumPts(5);
   SetPlotDataFormat(0);

   char *testerName = getenv("LTX_TESTER");
   char testerPathName[1024];

   if (testerName != NULL)
      snprintf (testerPathName, 1024, "/ltx/testers/%s/plot", testerName);
   else
      snprintf (testerPathName, 1024, "/tmp");

   SetPathName(testerPathName);
   SetFileName(fn);
   int ii = 0;
//    pin_passed = new boolean[ev_GetMaxTesterPin()];
//    pin_used   = new boolean[ev_GetMaxTesterPin()];
   for(ii = 0; ii < ev_GetMaxTesterPin(); ii++)
   {
      pin_passed[ii] = FALSE;
      pin_used[ii] = FALSE;
   }
}

DCV_PlotFile::~DCV_PlotFile(){
//    if(pin_used != NULL)   delete [] pin_used;
//    if(pin_passed != NULL)  delete [] pin_passed;
//    pin_used = NULL;
//    pin_passed = NULL;
}

void DCV_PlotFile::CreateDCV_PlotFile()
{
   int     pin_index     = 0, card_index = 0, channel_index = 0, ii = 0;
   double  ch_error      = 0.0;
   boolean print_heading = TRUE;
   char full_name[1024];

   TenDeepBackUp(file_name, path_name);
   sprintf(full_name, "%s/%s", path_name, file_name);

   FILE * file_ptr = fopen(full_name, "w");

   switch(mode)
   {
      case 1: //noise
      fprintf(file_ptr, "plot_title Noise vs. Channel\n");
      if(comment !=NULL) fprintf(file_ptr, "comment %s\n", comment);
      fprintf(file_ptr, "x_title pin channel\n");
      fprintf(file_ptr, "y_title noise\n");
      fprintf(file_ptr, "y_unit mV\n");
//      fprintf(file_ptr, "point 8\n");//marker style ('+')//doesn't work for multiple sets for some reason
      fprintf(file_ptr, "number_sets %d\n\n", ev_GetMaxTesterPin()/PINS_PER_PE);

      for(card_index = 0; card_index < ev_GetMaxTesterPin()/PINS_PER_PE; card_index++)
      {
         print_heading = TRUE;
         for(pin_index = 0; pin_index < PINS_PER_PE; pin_index++)
         {
            channel_index = pin_index + (card_index * PINS_PER_PE);
            if(pin_passed[channel_index])
            {
               if(print_heading)
               {
                  fprintf(file_ptr, "data Crd%d\n", card_index);// dataset header
                  print_heading = FALSE;
               }
               fprintf(file_ptr, "%d\t%.8e\n", pin_index, 1000 * fabs(data[1][channel_index] - data[0][channel_index]));
            }
         }
      }
      break;
      case 2: //accuracy lower
      fprintf(file_ptr, "plot_title Error vs. Channel\n");
      if(comment !=NULL) fprintf(file_ptr, "comment %s\n", comment);
      fprintf(file_ptr, "x_title pin channel\n");
      fprintf(file_ptr, "y_title error\n");
      fprintf(file_ptr, "y_unit mV\n");
      fprintf(file_ptr, "number_sets %d\n\n", ev_GetMaxTesterPin()/PINS_PER_PE);

      for(card_index = 0; card_index < ev_GetMaxTesterPin()/PINS_PER_PE; card_index++)
      {
      print_heading = TRUE;
      for(pin_index = 0; pin_index < PINS_PER_PE; pin_index++)
      {
            channel_index = pin_index + (card_index * PINS_PER_PE);
            if(pin_passed[channel_index])
            {
               if(print_heading)
               {
                  fprintf(file_ptr, "data Crd%d\n", card_index);// dataset header
                  print_heading = FALSE;
               }

//                if(fabs(data[1][channel_index] - expected[0][channel_index]) > fabs(data[0][channel_index] - expected[0][channel_index]))
//                   ch_error  = fabs(data[1][channel_index] - expected[0][channel_index]);
//                else
                  ch_error  = fabs(data[0][channel_index] - expected[0][channel_index]);

               fprintf(file_ptr, "%d\t%.8e\n", pin_index, 1000 * ch_error);
            }
         }
      }
      break;
      case 3: //accuracy upper
      fprintf(file_ptr, "plot_title Error vs. Channel\n");
      if(comment !=NULL) fprintf(file_ptr, "comment %s\n", comment);
      fprintf(file_ptr, "x_title pin channel\n");
      fprintf(file_ptr, "y_title error\n");
      fprintf(file_ptr, "y_unit mV\n");
      fprintf(file_ptr, "number_sets %d\n\n", ev_GetMaxTesterPin()/PINS_PER_PE);

      for(card_index = 0; card_index < ev_GetMaxTesterPin()/PINS_PER_PE; card_index++)
      {
         print_heading = TRUE;
         for(pin_index = 0; pin_index < PINS_PER_PE; pin_index++)
         {
            channel_index = pin_index + (card_index * PINS_PER_PE);
            if(pin_passed[channel_index])
            {
               if(print_heading)
               {
                  fprintf(file_ptr, "data Crd%d\n", card_index);// dataset header
                  print_heading = FALSE;
               }
               ch_error  = fabs(data[1][channel_index] - expected[0][channel_index]);

               fprintf(file_ptr, "%d\t%.8e\n", pin_index, 1000 * ch_error);
            }
         }
      }
      break;
      case 10: //multi cal data
      break;
      default: //simple error plot
      fprintf(file_ptr, "plot_title Error vs. Expected Value\n");
      if(comment !=NULL) fprintf(file_ptr, "comment %s\n", comment);
      fprintf(file_ptr, "x_title Expected Value\n");
      fprintf(file_ptr, "y_title Error\n");
      if(x_unit !=NULL)
         fprintf(file_ptr, "x_unit %s\n", x_unit);
      if(y_unit !=NULL)
         fprintf(file_ptr, "y_unit %s\n", y_unit);
      fprintf(file_ptr, "lines\n\n");
      fprintf(file_ptr, "number_sets %d\n\n", ev_GetMaxTesterPin());

      for(pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++){
         if(pin_passed[pin_index]){
            fprintf(file_ptr, "data C%d\n",pin_index);
            for(ii = 0; ii < num_pts; ii++)
               fprintf(file_ptr, "%.8e\t%.8e\n", expected[ii][0], 1000 * (data[ii][pin_index] - expected[ii][0]));
         }
      }
      break;
   }//end switch
   fclose(file_ptr);
}

void DCV_PlotFile::GeneratePlotFiles()
{//call this to generate plot/data files
   switch( plotDataFormat )
   {
//       case( Gnuplot ): //gnuplot format
      case( 2 ): //gnuplot format
      GeneratePlotHeaderFile();
      GeneratePlotDataFile();
      break;

//       case( XYplot ): //xyplot format
      case( 3 ): //xyplot format
      CreateDCV_PlotFile();
      break;

      default: //CSV (Comma Separated Values) for spreadsheets, etc
      GeneratePlotDataFile();
   }
}

void DCV_PlotFile::GeneratePlotHeaderFile()//used for GnuPlot
{
   char fullName[1024];
   char fileName[1024];
   int  columnX = 1, columnY = 2;  //to specify which columns of data to plot
   int  pin_index = 0;

   snprintf(fileName, sizeof(fileName), "%s%s", file_name, ".gnp");
   TenDeepBackUp(fileName, path_name);
   snprintf(fullName, sizeof(fullName), "%s/%s", path_name, fileName);

   FILE * file_ptr = fopen(fullName, "w");

   if(plot_title !=NULL)
      fprintf(file_ptr, "set title \"%s\"\n", plot_title);

   if(x_title !=NULL)
      fprintf(file_ptr, "set xlabel \"%s\"\n", x_title);
   if(y_title !=NULL)
      fprintf(file_ptr, "set ylabel \"%s\"\n", y_title);

      fprintf(file_ptr, "set grid\n");

   for(pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++){
      if(pin_passed[pin_index]){
	 if( columnY == 2 ) //first plot statement
	    fprintf(file_ptr, "plot \"%s%s\" using %d:%d title \"CH%d\" with linespoints", file_name, ".dat", columnX, columnY, pin_index);
	 else
	    fprintf(file_ptr, ",\\\n \"%s%s\" using %d:%d title \"CH%d\" with linespoints", file_name, ".dat", columnX, columnY, pin_index);
	 columnY++;
      }
   }
   fclose(file_ptr);
}

void DCV_PlotFile::GeneratePlotDataFile()//Used for GnuPlot and CSV files
{
   int     pin_index     = 0;  //, card_index = 0, channel_index = 0;
   int ii = 0;
//   double  ch_error      = 0.0;
//   boolean print_heading = TRUE;
   char fullName[1024];
   char fileName[1024];

   switch( plotDataFormat )
   {
      case( 2 ): //gnuplot format
      snprintf(fileName, sizeof(fileName), "%s%s", file_name, ".dat");
      break;

      case( 3 ): //xyplot format
      snprintf(fileName, sizeof(fileName), "%s%s", file_name, ".xyp");
      break;

      default: //CSV (Comma Separated Values) for spreadsheets, etc
      snprintf(fileName, sizeof(fileName), "%s%s", file_name, ".csv");
   }

   TenDeepBackUp(fileName, path_name);
   snprintf(fullName, sizeof(fullName), "%s/%s", path_name, fileName);

   FILE * file_ptr = fopen(fullName, "w");

   switch(plotDataFormat)
   { // tell it which format (ie.- gnuplot or CSV)

//       case (plotGnuplot): //gnuplot format
      case( 2 ): //gnuplot format
      fprintf(file_ptr, "#Expected");
      for(pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++)
      {
	 if(pin_passed[pin_index])
         {
	    fprintf(file_ptr, "\tCH%d", pin_index);
	 }
      }

      for(ii = 0; ii < num_pts; ii++)
      {
	 fprintf(file_ptr, "\n%.8e", expected[ii][0]);
	 for(pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++)
         {
	    if(pin_passed[pin_index])
	       fprintf(file_ptr, "\t%.8e", (data[ii][pin_index] - expected[ii][0]));
	 }
      }
      break;

      default: //CSV for spreadsheets, etc
      fprintf(file_ptr, "Expected");
      for(pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++)
      {
	 if(pin_passed[pin_index])
         {
	    fprintf(file_ptr, ", CH%d",pin_index);
	 }
      }

      for(ii = 0; ii < num_pts; ii++)
      {
	 fprintf(file_ptr, "\n%.8e", expected[ii][0]);
	 for(pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++)
         {
	    if(pin_passed[pin_index])
	       fprintf(file_ptr, ", %.8e", (data[ii][pin_index] - expected[ii][0]));
	 }
      }
      break;
   }//end switch
   fclose(file_ptr);
}

void DCV_PlotFile::
GenerateCornersDataFile()// for generating CSV file in the hsio FI corners test
{
    int     pin_index     = 0;  //, card_index = 0, channel_index = 0,
    int ii = 0;
//   double  ch_error      = 0.0;
   char fullName[1024];
   char fileName[1024];


   snprintf(fileName, sizeof(fileName), "%s%s", file_name, ".csv");


   TenDeepBackUp(fileName, path_name);
   snprintf(fullName, sizeof(fullName), "%s/%s", path_name, fileName);

   FILE * file_ptr = fopen(fullName, "w");


   fprintf(file_ptr, "Vload");
   fprintf(file_ptr, ", Expected");
   for(pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++){
      if(pin_passed[pin_index]){
	 fprintf(file_ptr, ", CH%d",pin_index);
      }
   }

   for(ii = 0; ii < num_pts; ii++){
      fprintf(file_ptr, "\n%.8e", addData[ii][0]);
      fprintf(file_ptr, ", %.8e", expected[ii][0]);
      for(pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++){
	 if(pin_passed[pin_index])
	    fprintf(file_ptr, ", %.8e", (data[ii][pin_index]));
      }
   }
   fclose(file_ptr);
}


// void DCV_PlotFile::
// CalcCalRepeatStats(int refselect)
// {
//    int32 pin_index, loopcnt;
//    int32 num_meas = 0, num_pins = 0;
//    double tmpval = 0.0;
//    double sum = 0.0;
//    double sumsquare = 0.0;
//    double minval = 999.0, maxval = -999.0;
//    double ave_val = 0.0, stddev_val = 0.0;
//    double unit_multi = 1.0;

//    double pinMin[PINS_PER_TPA], pinMax[PINS_PER_TPA], pinSpread;


//    if ((refselect == 1) || (refselect == 3))
//       unit_multi = 1000.0;

//    switch(refselect)
//    {
//       case 0: printf("DVH Gain statistics for");    break;
//       case 1: printf("DVH Offset statistics for");  break;
//       case 2: printf("DVL Gain statistics for");    break;
//       case 3: printf("DVL Offset statistics for");  break;
//    }

//    for (loopcnt = 1; loopcnt < ((num_pts<=50)?num_pts:50); loopcnt++)
//    {
//       for (pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++)
//       {
//          if (!pin_used[pin_index])
//             continue;

//          if (loopcnt == 1)
//          {
//             pinMin[pin_index] = 999.0;
//             pinMax[pin_index] = -999.0;
//             pinSpread = 0.0;
//          }
//          if (loopcnt == 1)
//             num_pins++;

//          switch(refselect)
//          {
//             case 0:  tmpval = caldat[loopcnt][pin_index].dvh.gain;    break;
//             case 1:  tmpval = caldat[loopcnt][pin_index].dvh.offset;  break;
//             case 2:  tmpval = caldat[loopcnt][pin_index].dvl.gain;    break;
//             case 3:  tmpval = caldat[loopcnt][pin_index].dvl.offset;  break;
//             default:
//             tmpval = -999;
//          }

//          sum += tmpval;
//          sumsquare += (tmpval * tmpval);
//          if (tmpval < minval)
//             minval = tmpval;
//          if (tmpval > maxval)
//             maxval = tmpval;

//          if ((refselect == 1) || (refselect == 3))
//          {
//             if (tmpval < pinMin[pin_index])
//                pinMin[pin_index] = tmpval;
//             if (tmpval > pinMax[pin_index])
//                pinMax[pin_index] = tmpval;
// //            printf("Loop %d, Channel %d offset = %fmV, min = %fmV, max = %fmV\n",
// //                   loopcnt, pin_index, tmpval * 1000, pinMin[pin_index] * 1000, pinMax[pin_index] * 1000);
//          }

//          num_meas++;
//       }
//    }

//    printf(" %d measurements (%d loops of recal) over %d pins:\n", num_meas, num_pts - 1, num_pins);
//    //Compute standard deviation
//    stddev_val = sqrt(((num_meas * sumsquare) - (sum * sum)) / (num_meas * (num_meas - 1)));

//    //Compute average
//    ave_val = sum / num_meas;
//    if ((refselect == 1) || (refselect == 3))
//    {
//       printf("  min = %fmV, max = %fmV, spread = %fmV\n", minval * unit_multi, maxval * unit_multi, (maxval - minval) * unit_multi);
//       printf("  average = %fmV, standard deviation = %fmV\n\n", ave_val * unit_multi, stddev_val * unit_multi);
//    }
//    else
//    {
//       printf("  min = %f, max = %f, spread = %f\n", minval, maxval, (maxval - minval));
//       printf("  average = %f, standard deviation = %f\n\n", ave_val, stddev_val);
//    }

//    if ((refselect == 1) || (refselect == 3))
//    {
//       for (pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++)
//       {
//          if (!pin_used[pin_index])
//             continue;

//          printf("Channel %d offset spread = %fmV, min = %fmV, max = %fmV\n",
//                 pin_index, pinMin[pin_index]  * unit_multi, pinMax[pin_index]  * unit_multi, (pinMax[pin_index] - pinMin[pin_index]) * unit_multi);
//       }
//    }

// }


// void DCV_PlotFile::
// GenerateGainOffFile(int refselect, int maxCalloops)
// {
//    int32 pin_index, loopcnt;
//    char fullName[1024];
//    char fileName[1024];
//    FILE *file_ptr = NULL;

//    int32 srchcnt;

//    switch (refselect)
//    {
//       case 0:  //DVH/DVL
//       printf("Generating gain/offset data file for DVH/DVL\n");
//       sprintf(fileName, "gainoff_data_DVH_DVL");
//       TenDeepBackUp(fileName, path_name);
//       sprintf(fullName, "%s/%s", path_name, fileName);

//       file_ptr = fopen(fullName, "w");

//       if (file_ptr != NULL)
//       {
//          fprintf(file_ptr, "DVH GAIN    DVH OFF         DVL GAIN    DVL OFF\n");
//          for (loopcnt = 0; loopcnt < ((num_pts<=50)?num_pts:50); loopcnt++)
//          {
//             for (pin_index = 0; pin_index < ev_GetMaxTesterPin(); pin_index++)
//             {
//                if (!pin_used[pin_index])
//                   continue;

//                fprintf(file_ptr, "%10.5f,   %10.5f,   %10.5f,   %10.5f,   \n",
//                        caldat[loopcnt][pin_index].dvh.gain,
//                        caldat[loopcnt][pin_index].dvh.offset * 1000,
//                        caldat[loopcnt][pin_index].dvl.gain,
//                        caldat[loopcnt][pin_index].dvl.offset * 1000);

//             }

//             if (loopcnt == 0)
//                fprintf(file_ptr, "---------------------------------------------\n");
//          }

//          fclose(file_ptr);

//          CalcCalRepeatStats(0);
//          CalcCalRepeatStats(1);
//          CalcCalRepeatStats(2);
//          CalcCalRepeatStats(3);
//       }
//       break;
//    }
// }

void DCV_PlotFile::TenDeepBackUp (char * file, char * pathname)
{
   char buf[4096];
   char buff[4096];
   char bak_path[4096];
   if(pathname == NULL)  strcpy(bak_path, "/tmp");
   else  strcpy(bak_path, pathname);

   FILE * deep_ptr;
   for(int ii = 10; ii>=0; ii--)
   {
      switch(ii)
      {
         case 10:
         snprintf(buff, sizeof(buff), "%s/%s.bak.%d", bak_path, leafname(file), ii);
         snprintf(buf, sizeof(buf), "rm -f %s/%s.bak.10", bak_path, leafname(file));  //just delete it
         break;

         case 0:
         snprintf(buff, sizeof(buff), "%s/%s", bak_path, file);
         snprintf(buf, sizeof(buf), "cp -pf %s/%s %s/%s.bak.1",bak_path, file, bak_path, leafname(file)); //copy it in needs to be there in Sol's file
         break;

         default:     //move the lower to the higher
         snprintf(buff, sizeof(buff), "%s/%s.bak.%d", bak_path, leafname(file), ii);
         snprintf(buf, sizeof(buf), "mv -f %s/%s.bak.%d %s/%s.bak.%d", bak_path, leafname(file), ii,bak_path, leafname(file), ii+1);
         break;
      }

      if ((deep_ptr = fopen(buff, "r")) != NULL)
      {
         fclose(deep_ptr);
         system( buf ); // run command
      }
   }  //Version Loop
}  //TenDeepBackUp

// ========================= END DCV_PlotFile Class =========================
