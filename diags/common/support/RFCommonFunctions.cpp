#include "UnisonDiag.h"
#include "AwgHsb.h"
#include "UnisonDlog.h"
#include "common/support/DiagCommonSupport.h"
#include "RFMacrosFunctions.h"
#include "RFCommonFunctions.h"
#include "testerbus/manager/TesterBusIf.h"

#include <gsl/gsl_math.h>
#include <gsl/gsl_fit.h>
#include <gsl/gsl_multifit.h>

using namespace std;

namespace RFFunctions
{
    BoolS Trace;           // assign in RFFunctions::Initialize
    BoolS UseAppsDlog;     // assign in RFFunctions::Initialize
    BoolS ExpandedDatalog; // assign in RFFunctions::Initialize

    int getChanFromPinM( const PinM  &pinm )
    {
        int chan = pinm.GetResourceInstance()[SITE_1]; 
        return chan;
    } // getChanFromPinM

    //--------------------------------------------------------------------------------------------------------
    void plotFloatS2DArray(
                                       const UTL::FloatS2D& inArray,          // the S2D inArray
                                       const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
                                       const UTL::IntS length,                // dim2, Rows, length of inArray
                                       const UTL::FloatS emptyVal,            // initial value to be used to identify empty rows
                                       const UTL::StringS plotFileName,       // plotFileName,
                                       const UTL::StringS plotTitle,          // plotTitle,
                                       const UTL::StringS plotXLabel,         // XLabel,
                                       const UTL::StringS plotYLabel,         // YLabel,
                                       const UTL::StringS plotDescription,    // Series 0 description
                                       const UTL::StringS plotSeriesPrefix,   // SeriesPrefix,
                                       const UTL::BoolS plotShowGrid,         // Show Grid
                                       const UTL::IntS plotLinesPointsStyle,  // LinesPointsStyle
                                       const UTL::StringS1D& plotSeriesSuffixArray,
                                       const UTL::BoolS enablePlot
                                    )
    {
        // Create a new array without the empty rows and plot it
    
        // count the rows that are not empty
        int rowCount = 0;
        for( int i_row = 0; i_row < length; i_row++ )
        {
            if(inArray[0][i_row] != emptyVal)
            {
                rowCount++;
                // RAVEN_TRACE("count i_row", i_row)
            }
        }
        //RAVEN_TRACE("rowCount", rowCount)
        // don't try to plot unless there at least 2 non-empty rows
        if(rowCount >= 2)
        {
            // create and fill the new array
            FloatS2D plotArray(width, rowCount);
            int i_plot_row = 0;
            for( int i_row = 0; i_row < length; i_row++ )
            {
    
                if(inArray[0][i_row] != emptyVal)
                {
                    for( int i_col = 0; i_col < width; i_col++ )
                    {
                        if(i_plot_row < rowCount) plotArray[i_col][i_plot_row] =  inArray[i_col][i_row];
                    }
                    i_plot_row++;
                }
            }
            // Plot the new array
            StringS TesterNameString = getenv("LTX_TESTER");
            GNUPlotSV  plotSV(plotFileName + StringS("_") + TesterNameString);
            plotSV.SetTitle(plotTitle);
            plotSV.SetBinaryDataFileMode(false);  // Hardware engineers have scripts to analyze the text files that are generated
            plotSV.SetPersist(true);
            plotSV.SetXLabel(plotXLabel  + StringS(" (") + TesterNameString + StringS(")"));
            plotSV.SetYLabel(plotYLabel);
            StringS1D seriesLabels(width);
            seriesLabels[0] = plotDescription;
            if(plotSeriesSuffixArray.Valid())
            {
                for( IntS i = 1; i < (width - 2); ++i ) seriesLabels[i] = plotSeriesPrefix + i.GetText() + plotSeriesSuffixArray[i];
            }
            else
            {
                for( IntS i = 1; i < (width - 2); ++i ) seriesLabels[i] = plotSeriesPrefix + i.GetText();
            }
            seriesLabels[width - 2] = "LoLimit";
            seriesLabels[width - 1] = "HiLimit";
            plotSV.SetGrid(plotShowGrid);
            plotSV.SetLinesPointsStyle(plotLinesPointsStyle); // 0=line, 1=point, 2=linepoint
            if(enablePlot) plotSV.PlotXY(plotArray, seriesLabels);
            WriteSVArray(plotArray, seriesLabels, StringS("/tmp/") + plotFileName + StringS("_") + TesterNameString  + ".txt");
    //      plotSV.DoPlot(StringS("/tmp/") + plotFileName + ".png"); // running this line causes the on-screen plot to be frozen
    //      plotSV.PlotXY( plotArray, seriesLabels, "", StringS("/tmp/") + plotFileName + ".png");
            plotSV.Close();
        } // if( rowCount>2 )
        else
        {
            cout << " Skipping Plot since Array has less than 2 rows of data." << endl;
        }
    
     } // PlotFloatS2DArray()


    void multiplyS1D (FloatS1D A1, FloatS1D A2)
    {
        FloatS1D A3 = A1 * A2;
        cout << A1 << endl;
        cout << A2 << endl;
        cout << A3 << endl;  
    }

    void workS2D (FloatS1D nomGns, FloatS1D nomGnsFqs, FloatS specFq) // enter  Array(g1,g2,g3,g4 etc) and Array(f1,f2,f3,g4 etc) in testtool
    {
        //the findexs that specificFreq is between
        UnsignedS hI = 1;
        UnsignedS lI = 0;
        
        FloatS specGn = (specFq-nomGnsFqs[lI])/( nomGnsFqs[hI] - nomGnsFqs[lI] ) * ( nomGns[hI] - nomGns[lI]) + nomGns[lI];
        
        cout << "specGn=" << specGn << endl;
    }



    //-----------------------------
    // RFFunctions Global Variables
    //-----------------------------

    RFDIAGDigitizer *pRFDiagDig = NULL;   
    CSVFile *pcsvFile = NULL;

    //-------------------------------------------------------------------------------------------------
    // RFDIAGDigitizer CSVFile
    //-------------------------------------------------------------------------------------------------


       // Properties
      // StringS1D ColumnHeadingsS1D;
      // FloatS1D RowDataS1D;
      // int NumColumns;
       
       // Methods
       CSVFile::CSVFile( int  numColumns)
       { 
            IsOpen = false;  
            ColumnHeadingsS1D.Resize( numColumns);
            RowDataS1D.Resize(numColumns);
            CurrentColumnIndex = 0;
            NumColumns = numColumns;
            HeadingsHaveBeenWritten = false;
            Clear();
       }
       
       CSVFile::~CSVFile()
       {
       }
         
       void CSVFile::Clear()
       {  // sets ColumnHeadings blank  for 10 columns and -999.9 for Row data for 10 columns
            if( IsOpen==false) return;
            
            for( int colIdx=0; colIdx<NumColumns; colIdx++)
            {
                ColumnHeadingsS1D[colIdx] = " ";
                RowDataS1D[colIdx] = 0.0;
            }
            CurrentColumnIndex = 0;
            HeadingsHaveBeenWritten = false;
       }
       
       bool CSVFile::Open( StringS fullPathFileName )
       { // opens file for appending
            
            ofs.open( fullPathFileName.GetText());
            if( ofs.is_open() )
            {
                IsOpen = true;
            }
            else
            {
                // try closing and try openning again
                ofs.close();
            ofs.open( fullPathFileName.GetText());
            if( ofs.is_open() )
            {
                IsOpen = true;
            }
            else
            {
                IsOpen = false;
                cout << "Error: CSVFile did not Open" << endl;
            }
            }
                
            return IsOpen;
       }
       
       void CSVFile::SetNextHeadingData( StringS columnStr, FloatS columnData)
       { // increments the columnIndex from the current columnIndex
            if( IsOpen==false) return;
            
            CurrentColumnIndex++;
            
            if( CurrentColumnIndex>=NumColumns)
            {
                NumColumns += 10;
                ColumnHeadingsS1D.Resize( NumColumns);
                RowDataS1D.Resize(NumColumns);
            }
            
            // Set the heading if it hasn't been written yet
            if( HeadingsHaveBeenWritten==false)
                ColumnHeadingsS1D[CurrentColumnIndex] = columnStr;
            
            // Always set the column data for the row
            RowDataS1D[CurrentColumnIndex] = columnData;
       }

       
       void CSVFile::SetHeading( UnsignedS columnIndex, StringS columnStr)
       { // sets the columnIndex starting at zero
            if( IsOpen==false) return;
             
            ColumnHeadingsS1D[columnIndex] = columnStr;
       }
       
       void CSVFile::WriteHeadings()
       { // writes ColumnHeadingsS1D to file in CSV format once
            if( IsOpen==false) return;
       
            // Don't write the heading again if it has been written already.
            if( HeadingsHaveBeenWritten==true)
                return;
                
            for( int colIdx=0; colIdx<NumColumns; colIdx++)
            {
                //  write on column: ColumnHeadingsS1D[colIdx] followed by ",";
                ofs << ColumnHeadingsS1D[colIdx] << ", " ;
                
            } 
            // write \n 
            ofs << endl; 
            HeadingsHaveBeenWritten = true;    
       }
       
       void CSVFile::SetRowData( UnsignedS columnIndex, FloatS columnData)
       {
            if( IsOpen==false) return;
            
            RowDataS1D[columnIndex] = columnData;
       }
        
       void CSVFile::WriteRowData()
       {  // writes RowDataS1D to file in CSV format
            if( IsOpen==false) return;
             
            for( int colIdx=0; colIdx<NumColumns; colIdx++)
            {
                //  write on column: ColumnHeadingsS1D[colIdx] followed by ",";
                ofs << RowDataS1D[colIdx] << ", " ;
                
            } 
            // write \n 
            ofs << endl;
            ClearRowData(); 
            CurrentColumnIndex = 0;        
       } 
       
       void CSVFile::ClearRowData()
       {  // clear RowDataS1D called inside WriteRowData
            if( IsOpen==false) return;
            
            for( int colIdx=0; colIdx<NumColumns; colIdx++)
            {
                RowDataS1D[colIdx] = 0.0;
            }
 
       }
       
       void CSVFile::Close( )
       { // closes fullPathFileName
            ofs.close();
            IsOpen = false;
            Clear();
       }


    //-------------------------------------------------------------------------------------------------
    // RFDIAGDigitizer Methods
    //-------------------------------------------------------------------------------------------------


    //-------------------------------------------------------------------------------------------------
    RFDIAGDigitizer::RFDIAGDigitizer() // construct with default settings
    {
        SetDefaults();
        return;
    }
    
    void RFDIAGDigitizer::SetDefaults()
    {
        // Determine if tester type is DMDx or Xseries
        std::string const& systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
        BoolS isDMDx = systemType.compare("PHX") == 0;
        BoolS is2ndBrickOnly = (RFDIAG.GetNumBricks() == 1 && RFDIAG.GetBrickSlot(RF_BRICK_2) != -1) ? true: false;

        SetProperties(
                       PinML(is2ndBrickOnly ? (isDMDx ? "Slot21_RF_2" : "Slot229_RF_2") :
                                              (isDMDx ? "Slot20_RF_1" : "Slot228_RF_1")),
                       
                       // RF.SetDigitizer
                       FloatS( 150.0e6), //FloatS ConverterRate,
                       UnsignedS( 1), //UnsignedS DecimationRatio,
                       UnsignedS( 4096), //UnsignedS Samples,
                       FloatS( 50.0e6), //FloatS FilterFrequency,
                       DSP_FILTER_BYPASS, // DSPFilterTypeS DSPFilterType,
                       RF_HIGH_PRECISION, // RFPrecisionS Precision,
                       UnsignedS( 1), //UnsignedS Loops,
                       UnsignedS( 1), //UnsignedS Averages,
                       RF_AVERAGE_UTP, //RFAverageModeS AverageMode,
                       BoolS( false), //BoolS LowSampling,
                       UTL_VOID, //FloatS Carrier,

                       RF_IF_FREQUENCY, //RFFrequencyTypeS FrequencyType,
                       FloatS( 1.0e9), //FloatS Frequency,
                       BoolS( false), //BoolS SyncDDC,
                       BoolS( false), //BoolS UTPSync,
                       DSP_CONVERTER_AUTO, //DSPConverterSelectionS ConverterSelection,

                       // RFDIAG.SetMeasureUser
                       RF_RCV_PATH_1, //RFRcvPathS Path,
                       RF_SCALAR, //RFMeasureModeS Mode,
                       FloatM1D( 1, 10.0), //FloatM1D Level,
                       FloatM1D( 1, 1.0e9), //FloatM1D RFFrequency,
                       FloatM1D( 1, 1.101e6), //FloatM1D LOOffset,
                       RF_FILTER_LOW_PASS, //RFFilterTypeS FilterType,  
                       FloatM1D( 1, 800.0e6), //FloatM1D IFFilterFrequency,
                       FloatM1D( 1, 200.0e6), //FloatM1D DiplexerFrequency,
                       RF_IF_PATH_AUTO, //RFIFPathS if_path, // default = RF_IF_PATH_AUTO,
                       UnsignedS( 1) //UnsignedS Harmonic // default = 1
                   );
            this->IsDDC =  false;                
    
    }

    //-------------------------------------------------------------------------------------------------
//    RFDIAGDigitizer* RFDIAGDigitizer::Instance()
//    {
//        if( pInstance==NULL)
//        {
//            pInstance = new RFDIAGDigitizer;
//        }
//        return pInstance;
//    }
//
    //-------------------------------------------------------------------------------------------------
    void RFDIAGDigitizer::SetProperties(
    
                                   PinML Pins,
                                   
                                   // RF.SetDigitizer
                                   FloatS ConverterRate,
                                   UnsignedS DecimationRatio,
                                   UnsignedS Samples,
                                   FloatS FilterFrequency,
                                   DSPFilterTypeS DSPFilterType,
                                   RFPrecisionS Precision,
                                   UnsignedS Loops,
                                   UnsignedS Averages,
                                   RFAverageModeS AverageMode,
                                   BoolS LowSampling,
                                   FloatS Carrier,

                                   RFFrequencyTypeS FrequencyType,
                                   FloatS Frequency,
                                   BoolS SyncDDC,
                                   BoolS UTPSync,
                                   DSPConverterSelectionS ConverterSelection,

                                   // RFDIAG.SetMeasureUser
                                   RFRcvPathS Path,
                                   RFMeasureModeS Mode,
                                   FloatM1D Level,
                                   FloatM1D RFFrequency,
                                   FloatM1D LOOffset,
                                   RFFilterTypeS FilterType,  
                                   FloatM1D IFFilterFrequency,
                                   FloatM1D DiplexerFrequency,
                                   RFIFPathS if_path, // default = RF_IF_PATH_AUTO,
                                   UnsignedS Harmonic // default = 1
                               )
    {

    //    if( pRFDiagDig!=NULL) 
    //     pRFDiagDig = new RFDIAGDigitizer; 

        //------------------------------------------
        // Set the SetDigitizer arguments 
        //------------------------------------------

        this->Pins = Pins;
        this->ConverterRate = ConverterRate;
        this->DecimationRatio = DecimationRatio;
        this->Samples = Samples;
        this->FilterFrequency = FilterFrequency;
        this->DSPFilterType = DSPFilterType;
        this->Precision = Precision;
        this->Loops = Loops;
        this->Averages = Averages;
        this->AverageMode = AverageMode;
        this->LowSampling = LowSampling;
        this->Carrier = Carrier;

        this->FrequencyType = FrequencyType;
        this->Frequency = Frequency;
        this->SyncDDC = SyncDDC;
        this->UTPSync = UTPSync;
        this->ConverterSelection = ConverterSelection;

        //------------------------------------------
        // Set the SetMeasureUser arguments
        //------------------------------------------

        //pRFDiagDig->Pins,
        this->Path = Path;
        this->Mode = Mode;
        this->Level = Level;
        this->RFFrequency = RFFrequency;
        this->LOOffset = LOOffset;
        this->FilterType = FilterType;
        this->IFFilterFrequency = IFFilterFrequency;
        this->DiplexerFrequency = DiplexerFrequency;
        this->if_path = if_path; 
        this->Harmonic =  Harmonic; 

        return;
    } // RFDIAGDigitizer::SetProperties


    //-------------------------------------------------------------------------------------------------
    void RFDIAGDigitizer::DumpProperties( bool dump)
    {
        if( dump)
        {
            cout 
            << "SET DIGITIZER PROPERTIES:" 
            << " Pins=" << this->Pins
            << " ConverterRate=" << this->ConverterRate
            << " DecimationRatio=" << this->DecimationRatio
            << " Samples=" << this->Samples
            << " FilterFrequency=" << this->FilterFrequency
            << " Precision=" << this->Precision 
            << " Loops=" << this->Loops 
            << " Averages=" << this->Averages
            << " AverageMode=" << this->AverageMode 
            << " LowSampling=" << this->LowSampling
            << " Carrier=" << this->Carrier     
            << " FrequencyType=" << this->FrequencyType
            << " Frequency=" << this->Frequency
            << " SyncDDC=" << this->SyncDDC
            << " UTPSync=" << this->UTPSync 
            << " ConverterSelection=" << this->ConverterSelection 
            << endl
            << "SET MEASURE USER PROPERTIES:" 
            << " Path=" << this->Path 
            << " Mode=" << this->Mode
            << " Level=" << this->Level 
            << " RFFrequency=" << this->RFFrequency 
            << " LOOffset=" << this->LOOffset 
            << " FilterType=" << this->FilterType
            << " IFFilterFrequency=" << this->IFFilterFrequency 
            << " DiplexerFrequency=" << this->DiplexerFrequency
            << " if_path=" << this->if_path 
            << " Harmonic=" << this->Harmonic  
            << endl;
        } 
    }
    
    //-------------------------------------------------------------------------------------------------
    void RFDIAGDigitizer::SetDigitizer()
    {
        if (Carrier == UTL_VOID)   // not DDC
        {
            this->IsDDC = false;
            RF.SetDigitizer(
                            Pins,
                            ConverterRate,
                            DecimationRatio,
                            Samples,
                            DSPFilterType,
                            FilterFrequency,
                            Precision,
                            Averages,
                            AverageMode,
                            Loops,
                            LowSampling,
                            SyncDDC,
                            UTPSync
            );
        }
        
        else   // DDC
        { 
            this->IsDDC = true; 
            FloatM CarrierM = Carrier;
            FloatM FrequencyM = Frequency;
        RF.SetDigitizer(
                            Pins,
                            ConverterRate,
                            DecimationRatio,
                            Samples,
                            DSPFilterType,
                            FilterFrequency,
                            Precision,
                            Averages,
                            AverageMode,
                            Loops,
                            CarrierM,
                            //LowSampling,
                            FrequencyType,
                            FrequencyM,
                            SyncDDC,
                            UTPSync
            );
        }


        return;
    } // RFDIAGDigitizer.SetDigitizer

    //-------------------------------------------------------------------------------------------------
    void RFDIAGDigitizer::SetMeasureUser()
    {
        RFDIAG.SetMeasureUser(
           Pins,
           Path,
           Mode,
           Level,
           RFFrequency,
           LOOffset,
           FilterType,
           IFFilterFrequency,
           DiplexerFrequency,
           if_path, // default = RF_IF_PATH_AUTO,
           Harmonic // default = 1
           );
        return;
    } // RFDIAGDigitizer::SetMeasureUser

    //-------------------------------------------------------------------------------------------------
    void RFDIAGDigitizer::SetDigMeasUser()
    {
        SetMeasureUser();
        SetDigitizer();
        return;
    } // RFDIAGDigitizer::SetDigMeasUser()

    //-------------------------------------------------------------------------------------------------
    void RFDIAGDigitizer::Prepare( )
    {
            TRACE_COUT << "RF.Prepare();" << endl;
            RF.Prepare();
    }
    
    //-------------------------------------------------------------------------------------------------
    void RFDIAGDigitizer::SetIFDSA( FloatS IFDSAAtten)
    {
        int numPins = this->Pins.GetNumPins();
        for( int pIndex = 0; pIndex<numPins; pIndex++)
        {
            PinM msrPin = this->Pins[pIndex];
            
            RF_BRICK brickNum = RF_BRICK_1;
            IF_TESTER brickNum = RFDIAG.GetBrick(msrPin);
            RF_MODULE portModuleNum = RF_MODULE_1;
            IF_TESTER portModuleNum = RFDIAG.GetPortModule(msrPin);
        
            RF_PORT_FILTER ifFilter = RF_PORT_FILTER_LP_200MHZ;
            double dsaAtten = IFDSAAtten; // 4.0;  //(double)(RF_DSA_31_50_dB) / 4.0;
         
            // IF DSA    
            IF_TESTER RFDIAG.SetPortRcvIF(brickNum, portModuleNum, RF_PORT_DIPLEXER_400MHZ, dsaAtten, ifFilter);
        }
    }
    
    //-------------------------------------------------------------------------------------------------
    FloatM1D RFDIAGDigitizer::ReadPower( FloatS meterDelay, RFDataModeS rawTimeDomain, int ddcBin)
    {
        //TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
        TIME.Wait(meterDelay);
                
        int numPins = this->Pins.GetNumPins();
        FloatM1D powerM1D( numPins, -99.99);
        
        for( int pIndex=0; pIndex<numPins; pIndex++)
        {
            PinM msrPin = this->Pins[pIndex]; 
        
            // Start Measure     
            RF.StartMeasure( msrPin);
        
            // Settings
            RF.SetTimeout(5.0);
     
            FloatS loOffset = this->LOOffset[SITE_1][0]; //301e6; 
            UnsignedS powAvg = 1;
            if( this->AverageMode==RF_AVERAGE_POWER) ///// TODO PWR Averaging here ...UTP averaging in RF api
                powAvg = Averages;  // 48 100;
            IntS DecimationRatio = this->DecimationRatio;
            if (DecimationRatio == UTL_VOID)
              DecimationRatio = 1;
            FloatS DigFs = this->ConverterRate / DecimationRatio; //400e6;
            UnsignedS DigN = Samples; //10000;
            FloatS DigFF = DigFs/DigN;
            IntS toneBin = this->IsDDC ? IntS(ddcBin) : this->BinNumberReal(MATH.Abs(loOffset), DigFs, DigN);   //MATH.Round(MATH.Abs(loOffset)/DigFF);
            FloatS DigFilt = 100e6; 
            
            // ReadTimeDomain 
            FloatM1D timeDomain;
            RF.ReadTimeDomain( msrPin, rawTimeDomain, timeDomain, UTL_VOID);   
            
            int cplex = this->IsDDC ? 2 : 1;
            
            // Test number of samples read
            if(timeDomain.GetSize()!=DigN*powAvg*cplex)
            {
                std::cout<<"ERROR invalid number of samples"<<std::endl;
                FloatM1D junk (1, 0.0);
                return(junk);
            
            }
            
            // Power FFT
            FloatM1D pfft((this->IsDDC ? (int)DigN : (int)(DigN/2+1)),10.0e-20);
            if(!this->IsDDC)
                for(int i = 0;i<powAvg;++i)
                {
                    pfft+=MATH.PowerFFT(timeDomain.Slice((int)(i*DigN), (int)(i*DigN + DigN -1)));
                }
            else
                for(int i = 0;i<powAvg;++i)
                {
                    pfft+=MATH.ComplexPowerFFT(timeDomain.Slice((int)(i*DigN*2), (int)(i*DigN*2 + DigN*2 -1)));
                }
            pfft/=(double)powAvg;
       
            // Convert to dBm
            FloatM1D fd = CONV.VoltsTodBm(MATH.Sqrt(pfft/2.0), 50.0);
            
            // Power of fundamental
            FloatM tonePower = fd[toneBin];
            
            if(Trace)
            {
                // Misc Trace Info
                int startBin = 0;
                int numNoiseBins = pfft.GetSize()-1;
                if(!this->IsDDC)
                {
                    startBin = 1; 
                    numNoiseBins-=1;  
                }    
                FloatM totPower = MATH.Sum(pfft.Slice(startBin, pfft.GetSize()-1));
                FloatM nPower = totPower-pfft[toneBin];
                FloatM tPowerPerBin = nPower/numNoiseBins;
                FloatM snr = pfft[toneBin]/nPower;
                FloatM snrdB = 10.0*MATH.Log(snr + 1e-19);
            
                printf("SigPower = ");CONV.VoltsTodBm(MATH.Sqrt(pfft[toneBin]/2.0), 50.0).Print();
                printf("N Power Per Bin = ");CONV.VoltsTodBm(MATH.Sqrt(tPowerPerBin/2.0), 50.0).Print();
            }  
        
            powerM1D.SetValue( pIndex, tonePower);
        } 
        
        TRACE_VAR( powerM1D )       
        return powerM1D;

    } // ReadPower
    
    
    //-------------------------------------------------------------------------------------------------
    FloatM1D RFDIAGDigitizer::RFReadPower( FloatS meterDelay)
    {
        int numPins = this->Pins.GetNumPins();
        FloatM1D powerM1D( numPins, -99.99);

        TRACE_COUT << "TIME.Wait(" << meterDelay << ");" << endl;
        IF_TESTER TIME.Wait( meterDelay );

        TRACE_COUT << "RF.StartMeasure(" << Pins << ");" << endl;
        IF_TESTER RFDIAG.StartMeasure( Pins);

        // Settings
        TRACE_COUT << "RF.SetTimeout(5.0);"<< endl;
        RF.SetTimeout(5.0);

        TRACE_COUT << "RF.ReadPower( " << Pins << ",  powerM1D, " << this->Level << " );" << endl;
        IF_TESTER RF.ReadPower( this->Pins, powerM1D, this->Level );
        
        //*******************************************
        //Debug storage of new captures, last capture
        int powAvg = 1; //For now no concept of power averaging in this class
        UnsignedS deciNs = this->Samples;
                
        if (tdAryPrior_pwrAvgsLoc.GetSize(1) != powAvg || tdAryPrior_pwrAvgsLoc.GetSize(2) != 2*deciNs)
            tdAryPrior_pwrAvgsLoc.Resize(powAvg, 2*deciNs, 0.0);
        if (tdAryLast_pwrAvgsLoc.GetSize(1) != powAvg || tdAryLast_pwrAvgsLoc.GetSize(2) != 2*deciNs)
            tdAryLast_pwrAvgsLoc.Resize(powAvg, 2*deciNs, 0.0);
    
        //Store the "Last" capture as prior
        tdAryPrior_pwrAvgsLoc    = tdAryLast_pwrAvgsLoc;
        
        FloatM1D timeDomain, timeDomainSim(UTL_VOID);
        if(IS_SIM)
          timeDomainSim.Resize(deciNs*powAvg*2, 0.1);
        RF.ReadTimeDomain( this->Pins[0], RF_DATA_RAW, timeDomain, timeDomainSim);
                        
        //Debug vars
        tdAryLast_pwrAvgsLoc.SetValue(0, timeDomain);  //Force at 0 for no power averages
        //*********************************************        
    
        TRACE_VAR( powerM1D )
        return powerM1D;
    }
    
    //-------------------------------------------------------------------------------------------------
    FloatM1D RFDIAGDigitizer::RFReadEnvelopePower( FloatS meterDelay)
    {
        int numPins = this->Pins.GetNumPins();
        FloatM1D powerM1D( numPins, -99.99);

        TRACE_COUT << "TIME.Wait(" << meterDelay << ");" << endl;
        IF_TESTER TIME.Wait( meterDelay );

        TRACE_COUT << "RF.StartMeasure(" << Pins << ");" << endl;
        IF_TESTER RFDIAG.StartMeasure( Pins);

        // Settings
        TRACE_COUT << "RF.SetTimeout(5.0);"<< endl;
        RF.SetTimeout(5.0);

        TRACE_COUT << "RF.ReadPower( " << Pins << ",  powerM1D, " << this->Level << " );" << endl;
        IF_TESTER RF.ReadEnvelopePower( this->Pins, powerM1D, this->Level );

        TRACE_VAR( powerM1D )
        return powerM1D;
    }
    
    //-------------------------------------------------------------------------------------------------
    IntS RFDIAGDigitizer::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
    {
        double Nyquist = sample_rate/2.0;
        double Fourier = sample_rate/FloatS((double)num_samples);
        double aliasfreq;
        int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));
        if((NyquistBand % 2) == 0)
            aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
        else
            aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());
    
        return(MATH.Round(FloatS(aliasfreq/Fourier)));
    }   
    
    
    //-------------------------------------------------------------------------------------------------
    bool RFDIAGDigitizer::ReadOverRangeTimeDomainFreqDomain( bool enableTD, bool enableFD, bool plot, StringS optMessage)
    {
        // OverRange Check
        bool passed(true);
        BoolM1D overrangeM1D;
        IF_TESTER RF.ReadDigitizerOverrangeFlag( this->Pins, overrangeM1D, UTL_VOID); // SelectedDig == 0 is detector
        if( overrangeM1D.AnyEqual(true) && IS_TESTER) 
        {
            int overRangeCount = 0;
            for( int i = 0; i < overrangeM1D.GetSize(); ++i )
            {
                if(overrangeM1D[i] == true) ++overRangeCount;
            }
            //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
            cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << optMessage << endl;
            passed = false;
        }
       
        UnsignedS numPorts = this->Pins.GetNumPins();
        int numSamples = 4096; //TODO use class value
        FloatM2D time_domain; 
        FloatM2D frequency_domain;
        
        // Time Domain
        if( enableTD)
        {                   
            IF_TESTER RF.ReadTimeDomain( this->Pins, RF_DATA_RAW, time_domain, UTL_VOID);
            cout << "Time Domain: time_domain" <<  time_domain << endl;
            
            if(plot)
            {
                // plot time domain
                PinM msrPort1 = this->Pins[0];
                IntS Port1Num=IntS(getChanFromPinM(msrPort1));
                StringS plotTitle = StringS("Time Domain: Port") +  Port1Num.GetText() + StringS(" ");
                GNUPlotSV  timePlotSV( "time_domain_plot_name");
                timePlotSV.SetTitle( plotTitle );
                timePlotSV.SetBinaryDataFileMode(false);
                timePlotSV.SetPersist(true);
                timePlotSV.PlotYSeries( 0, time_domain[SITE_1][0] ); // FloatS X_Increment = 1, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true
                timePlotSV.Close();
        
                if(numPorts>1) // if there are multiple ports there will only be two
                { 
                    PinM msrPort2 = this->Pins[1];
                    IntS Port2Num=IntS(getChanFromPinM(msrPort2));
                    StringS plotTitle = StringS("Time Domain: Port") +  Port2Num.GetText() + StringS(" ");
                    GNUPlotSV  timePlotSV( "time_domain_plot_name");
                    timePlotSV.SetTitle( plotTitle );
                    timePlotSV.SetBinaryDataFileMode(false);
                    timePlotSV.SetPersist(true);
                    timePlotSV.PlotYSeries( 0, time_domain[SITE_1][1] ); // FloatS X_Increment = 1, StringS SeriesName = "", StringS FileName = "", BoolS PlotNow = true
                    timePlotSV.Close();
                }
            } // if(plot)
        } // if( enableTD)
        
        // Freq Domain
        if( enableFD)
        {
            // measure frequency domain

            IF_TESTER RF.ReadFrequencyDomain( this->Pins, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);
            cout << "frequency_domain = " << frequency_domain << endl;
            
            if( plot)
            {   
                // plot frequency domain
                PinM msrPort1 = this->Pins[0];
                IntS Port1Num=IntS(getChanFromPinM(msrPort1));
                StringS plotTitle  = StringS("Frequency Domain: Port") +  Port1Num.GetText() +StringS(" ");
                GNUPlotSV freqPlotSV( "plofreq_domain_plot_name" );
                freqPlotSV.SetTitle( plotTitle);
                freqPlotSV.SetBinaryDataFileMode(false);
                freqPlotSV.SetPersist(true);
                freqPlotSV.PlotYSeries( 0, frequency_domain[SITE_1][0] );
                freqPlotSV.Close();
            
                if(numPorts>1) // if there are multiple ports there will only be two
                { 
                    PinM msrPort2 = this->Pins[1];
                    IntS Port2Num=IntS(getChanFromPinM(msrPort2));
                    plotTitle  = StringS("Frequency Domain: Port") +  Port2Num.GetText() +StringS(" ");
                    GNUPlotSV freqPlotSV( "plofreq_domain_plot_name" );
                    freqPlotSV.SetTitle(plotTitle);
                    freqPlotSV.SetBinaryDataFileMode(false);
                    freqPlotSV.SetPersist(true);
                    freqPlotSV.PlotYSeries( 0, frequency_domain[SITE_1][1] );
                    freqPlotSV.Close();
                }        
            } // if( plot) 
        } // if( enableFD)

        return passed;
    } // RFDIAGDigitizer::ReadOverRangeTimeDomainFreqDomain
    
    FloatM2D RFDIAGDigitizer::digGetTdAryPrior_pwrAvgs()
    {
        return tdAryPrior_pwrAvgsLoc;
    }
    
    FloatM2D RFDIAGDigitizer::digGetTdAryLast_pwrAvgs()
    {
        return tdAryLast_pwrAvgsLoc;
    }
    
    // finds the minimum distance from point (x,y) to line (x1, y1) - (x2, y2)
    double GetMinimumDistance(double x, double y, double x1, double y1, double x2, double y2)
    {
        double a = y1-y2;
        double b = x2-x1;
        double c = x1 * y2 - x2 * y1;
        
        double denominator = sqrt(a*a + b*b);
        if (denominator == 0)
        {
            denominator = 1;
            std::cout << "Warning: Dividing by Zero" << std::endl;
        }
            
        return fabs(a * x + b * y + c) / denominator;
    }
    
    FloatS2D GetOutlierPoints(FloatS2D calData, int degree, float deviationValue, bool plotEnable, StringS graphTitle)
    {
        // FloatS2D calData: represents the data we are fitting to a line/curve to determine outliers. 
        //                   First row should represent the x values and the second row should represent the y values
        // int degree: highest order plus 1 of an equation you want to fit the calData to. 
        //             For example, if degree = 2, then you are fitting data to a line because a line highest order is of degree 1 (y = a + bx^1)
        //                          if degree = 3, fitting to a parabola (y = a + bx + cx^2)
        //                          if degree = 4, fitting to cubic (y = a + bx + cx^2 + dx^3)
        // float deviationValue: if any points deviate from the fitted line more than this deviationValue, that point is considered an outlier.
        
        int numPoints = calData.GetSize(1); // number of points (size)
        
        //std::cout << "pyoon data: " << calData << std::endl;
    
        double* x_arr = &calData[0][0]; // array of x values
        double* y_arr = &calData[1][0]; // array of y values
        
        // fitting to the highest degree polynomial:
        
        gsl_multifit_linear_workspace *ws; // gsl workspace
        gsl_matrix *cov, *X; // initialize the matrices cov and X
        gsl_vector *y, *c; // initialize the vectors y and c
        double chisq; // chi-squared value
         
        // The idea of multifit function is to fit some vector y to some matrix X as such: y = Xc
        X = gsl_matrix_alloc(numPoints, degree); // X Matrix, for example if degree = 3: X = (1, x0, x0^2)
                                                 //                                          (1, x1, x1^2)
                                                 //                                          (1, x2, x2^2)
                                                 //                                          (    ...    )
                                                 //                                          (1, xn, xn^2)
        y = gsl_vector_alloc(numPoints); // y vector, set to our given y-values
        c = gsl_vector_alloc(degree); // the constant terms a.k.a. our coeficients for equation fitted to data points
        cov = gsl_matrix_alloc(degree, degree); // covariance matrix (not used below but needed as parameter for multifit function)
        
        // building the X matrix and y vector
        for(int i=0; i < numPoints; i++) {
          for(int j=0; j < degree; j++) {
            gsl_matrix_set(X, i, j, pow(x_arr[i], j));
          }
          gsl_vector_set(y, i, y_arr[i]);
        }
         
        ws = gsl_multifit_linear_alloc(numPoints, degree);
        gsl_multifit_linear(X, y, c, cov, &chisq, ws); // the function that fits the data to a curve
         
         
        
        double coeff[degree];
         
        /* store coeff result ... */
        for(int i=0; i < degree; i++)
        {
          coeff[i] = gsl_vector_get(c, i);
        }
        
        // frees memory
        gsl_multifit_linear_free(ws);
        gsl_matrix_free(X);
        gsl_matrix_free(cov);
        gsl_vector_free(y);
        gsl_vector_free(c);
        
        
        // determining outliers
        FloatS2D outliers(0, 2);
        
        int j = 0;
        // iterate through each points to check whether that point is an outlier
        for (int i = 0; i < numPoints; i++)
        {
            // finding tangent line to curve at that x point to determine the minimum distance
            double smalldist = 1e-3;
            
            double x1 = x_arr[i]-smalldist;
            double predicted1 = 0;
            
            double x2 = x_arr[i]+smalldist;
            double predicted2 = 0;
            
            for (int k = 0; k < degree; k++) 
            {
                predicted1 += (coeff[k] * pow(x1, k));
                predicted2 += (coeff[k] * pow(x2, k));
            }
            // predicted1 and predicted2 helps us find the slope of the tangent line (using fundamental theorem of calculus)
            
            double min_dist = GetMinimumDistance(x_arr[i], y_arr[i], x1, predicted1, x2, predicted2);
            
            if (min_dist > deviationValue)
            {
                outliers.Resize(2, j+1);
                outliers[0][j] = calData[0][i];
                outliers[1][j] = calData[1][i];
                j++;
            }
        }
        
        if(plotEnable)
        {
            GNUPlotSV plotSV(graphTitle);
            
            FloatS2D plotCalData(2, numPoints, 0);
            FloatS2D deltaData(2, numPoints, 0);
            for (int i = 0; i < numPoints; i++)
            {
                plotCalData[0][i] = calData[0][i];
                deltaData[0][i] = calData[0][i];
                
                double predicted = 0;
                for (int k = 0; k < degree; k++) 
                {
                    predicted += (coeff[k] * pow(plotCalData[0][i], k));
                }
                printf("y = %g, predicted = %g\n", calData[1][i], predicted);
                plotCalData[1][i] = predicted;
               
                double residual = calData[1][i] - predicted;
                deltaData[1][i] = residual;
            }
            StringS1D headers(2);
            headers[0] = StringS("X");
            headers[1] = StringS("Actual");
            plotSV.PlotXY(calData, headers);
            
            plotSV.SetTitle(graphTitle);
            headers[1] = StringS("Predicted");
            plotSV.PlotXY(plotCalData, headers);
            
            GNUPlotSV plotSV2(graphTitle);
            plotSV2.SetTitle(graphTitle + StringS(" Delta"));
            headers[1] = StringS("Delta");
            plotSV.PlotXY(deltaData, headers);
        } 
       
        
        return outliers;
    }
    
    
    
    
    
} // namespace RFFunctions



