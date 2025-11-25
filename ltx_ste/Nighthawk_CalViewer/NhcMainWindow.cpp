#include "NhcMainWindow.h"

#include <QtGui>
#include <qregexp.h>
#include <qapplication.h>
#include <qtoolbar.h>
#include <qtoolbutton.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qstatusbar.h>
#include <qprinter.h>
#include <qpicture.h>
#include <qpainter.h>
#include <qfiledialog.h>
#include <qsvggenerator.h>
#include <qprintdialog.h>
#include <qfileinfo.h>

#include <iostream>
#include <iomanip>
#include <sstream>


///QWT Stuff
#include <qwt_plot.h>
#include <qwt_counter.h>
#include <qwt_plot_zoomer.h>
#include <qwt_picker_machine.h>
#include <qwt_plot_panner.h>
#include <qwt_text.h>
#include <qwt_math.h>
#include <qwt_legend.h>

#include "pixmaps.h"

#include "NhcPlot.h"

//#include "snp_file.h"
#include "DetectorCalfactor.h"


MainWin::MainWin(QWidget *parent):
    QMainWindow(parent)
{




    caltable = NULL;
    xdata=NULL;
    ydata=NULL;
    ydata2=NULL;

    keyToIndexMap.clear();

    setWindowTitle("NightHawk (CT) Calibration Table Viewer");


    QTabWidget *notebook = new QTabWidget(this);
    pageGeneral = new QWidget();
    pageSource = new QWidget();
    pageSourceDsa = new QWidget();
    pageDSA3 = new QWidget();
    pageDigitizer = new QWidget();
    pageAwg = new QWidget();
    pageRX = new QWidget();
    pageIfFlat = new QWidget();
    pageIfDsa  = new QWidget();
    pageLJC  = new QWidget();


    QVBoxLayout *genLayout = new QVBoxLayout();
    QVBoxLayout *digLayout = new QVBoxLayout();

    digPathGain = new QLabel();
    digPathGainHiz = new QLabel();

    offsetDacCodePerVolt= new QLabel();
    offsetDacCodePerVoltHiz= new QLabel();
    offsetDacInterceptCode   = new QLabel();
    offsetDacInterceptCodeHiz = new QLabel();
    offsetDacGain = new QLabel();
    offsetDacIntercept= new QLabel();
    offsetDacGainHiz= new QLabel();
    offsetDacInterceptHiz= new QLabel();
    digChannelLabel = new QLabel();

    digGainComboBox = new QComboBox();
    digGainComboBox->addItem( "x16");
    digGainComboBox->addItem( "x4");
    digGainComboBox->addItem( "x1.55");

    digGainComboBox->setCurrentIndex(0);

    digLayout->addWidget(digGainComboBox);
    digLayout->addWidget(digChannelLabel);
    digLayout->addWidget(offsetDacGain);
    digLayout->addWidget(offsetDacGainHiz);
    digLayout->addWidget(offsetDacIntercept);
    digLayout->addWidget(offsetDacInterceptHiz);
    digLayout->addWidget(offsetDacInterceptCode);
    digLayout->addWidget(offsetDacInterceptCodeHiz);
    digLayout->addWidget(offsetDacCodePerVolt);
    digLayout->addWidget(offsetDacCodePerVoltHiz);
    digLayout->addWidget(digPathGain);
    digLayout->addWidget(digPathGainHiz);

    digLayout->addStretch(10);
    pageDigitizer->setLayout(digLayout);


    //////////////////////////
    //AWG Page
    //////////////////////////
    awgText = new QTextEdit(pageAwg);
    QVBoxLayout *awgLayout = new QVBoxLayout();
    awgText->setReadOnly(true);
    awgText->setStyleSheet("font: 9pt \"Courier\";");
    awgLayout->addWidget(awgText);
    awgText->setLineWrapMode(QTextEdit::NoWrap);

    pageAwg->setLayout(awgLayout);

    unitInfo = new QLabel();
    unitInfo->setText("Unit Info: ");
    unitInfo->setScaledContents(true);

    baseboardInfo = new QLabel();
    baseboardInfo->setText("Baseboard Info: ");
    //baseboardInfo->setAlignment(Qt::AlignJustify);
    baseboardInfo->setScaledContents(true);
    // baseboardInfo->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);


    sourceInfo = new QLabel();
    sourceInfo->setText("Source Info: ");
    //sourceInfo->setAlignment(Qt::AlignJustify);
    sourceInfo->setScaledContents(true);

    femInfo = new QLabel();
    femInfo->setText("Fem Info: ");
    // femInfo->setAlignment(Qt::AlignJustify);
    femInfo->setScaledContents(true);

    synthInfo = new QLabel();
    synthInfo->setText("Synth Info: ");

    synthInfo->setScaledContents(true);

    digInfo = new QLabel();
    digInfo->setText("Dig Info: ");

    digInfo->setScaledContents(true);


    awgInfo = new QLabel();
    awgInfo->setText("Awg Info: ");
    awgInfo->setScaledContents(true);

    ledInfo = new QLabel();
    ledInfo->setText("Led Info: ");
    ledInfo->setScaledContents(true);


    instrumentTemp = new QLabel();
    calVersion = new QLabel();
    calGenerator = new QLabel();
    calDMM = new QLabel();
    calDuration = new QLabel();
    calStart = new QLabel();




    genLayout->addWidget(unitInfo);
    genLayout->addWidget(baseboardInfo);
    genLayout->addWidget(sourceInfo);
    genLayout->addWidget(femInfo);
    genLayout->addWidget(synthInfo);
    genLayout->addWidget(digInfo);
    genLayout->addWidget(awgInfo);
    genLayout->addWidget(ledInfo);
    genLayout->addWidget(instrumentTemp);
    genLayout->addWidget(calVersion);
    genLayout->addWidget(calDMM);
    genLayout->addWidget(calGenerator);
    genLayout->addWidget(calStart);
    genLayout->addWidget(calDuration);

    genLayout->addStretch(10);



    pageGeneral->setLayout(genLayout);



    ///////////////////////////////////////////
    //Source Over Frequency
    ///////////////////////////////////////////
    QHBoxLayout *sourceLayout = new QHBoxLayout();
    QVBoxLayout *sourceLeftSide = new QVBoxLayout();
    QGridLayout *checkboxLayout = new QGridLayout();

    dsaSettings = new QListWidget();
    dsaSettings->setMinimumWidth(0);

    //dsaSettings ->setStyleSheet("background: #202020");



    sourcePlot = new Plot(pageSource);
    sourcePlot->setMinimumWidth(800);

    //Setup the DSA list
    for(unsigned i=0; i<=62; i++)
    {
        int r, g,b;
        sourcePlot->IndexToRgb(i, r, g, b);
        new QListWidgetItem(tr(unsigned_to_string(i).c_str()), dsaSettings);
        QListWidgetItem *theitem = dsaSettings->item ( i) ;
        theitem->setForeground(QColor(r, g, b, 255));
        theitem->setFlags(theitem->flags()|Qt::ItemIsUserCheckable);
        theitem->setCheckState(Qt::Checked); // AND initialize check state


    }

    //dsaSettings->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    dsaSettings->setMaximumWidth(150);
    //sourcePlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    enableAllDsa = new QPushButton("Enable All");
    disableAllDsa = new QPushButton("Disable All");

    sourceGainGain = new QCheckBox("GG");
    sourceGainThru = new QCheckBox("GT");
    sourceThruGain = new QCheckBox("TG");
    sourceThruThru = new QCheckBox("TT");

    sourceThruGain->setCheckState(Qt::Checked);

    //   sourceGainThru;
    //  sourceThruGain;
    //QCheckBox *sourceThruThru;

    // enableAllDsa->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    // disableAllDsa->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);



    //Setup the zoom for the plot
    sourcePlot ->SetYAxisLabel("Power [dBm]");
    sourceZoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  sourcePlot->canvas());
    sourceZoomer->setRubberBand(QwtPicker::RectRubberBand);
    sourceZoomer->setRubberBandPen(QColor(Qt::green));
    sourceZoomer->setTrackerMode(QwtPicker::ActiveOnly);
    sourceZoomer->setTrackerPen(QColor(Qt::white));

    //Setup the panning and picking
    sourcePanner = new QwtPlotPanner(sourcePlot->canvas());
    sourcePanner->setMouseButton(Qt::MidButton);

    sourcePicker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                     QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
                                     sourcePlot->canvas());
    sourcePicker->setRubberBandPen(QColor(Qt::green));
    sourcePicker->setRubberBand(QwtPicker::CrossRubberBand);
    sourcePicker->setTrackerPen(QColor(Qt::white));
    sourcePicker->setEnabled(true);



    QLabel *dsaLabel = new QLabel("Attenuation [dB]");
    dsaLabel->setAlignment(Qt::AlignJustify|Qt::AlignBottom);


    sourceLeftSide->addWidget(dsaLabel);
    sourceLeftSide->addWidget(dsaSettings);
    sourceLeftSide->addWidget(enableAllDsa);
    sourceLeftSide->addWidget(disableAllDsa);
    checkboxLayout->addWidget(sourceGainGain, 0, 0);
    checkboxLayout->addWidget(sourceThruGain, 1, 0);
    checkboxLayout->addWidget(sourceGainThru, 0, 1);
    checkboxLayout->addWidget(sourceThruThru, 1, 1);
    sourceLeftSide->addLayout(checkboxLayout);





    sourceLayout->addLayout(sourceLeftSide);
    sourceLayout->addWidget(sourcePlot);

    pageSource->setLayout(sourceLayout);


    ////////////////////////////////////////////
    //Source over DSA attenuation
    ////////////////////////////////////////////
    QHBoxLayout *sourceDsaLayout = new QHBoxLayout();
    QVBoxLayout *sourceDsaLeftSide = new QVBoxLayout();
    QGridLayout *checkboxDsaLayout = new QGridLayout();

    sourceFrequenciesList = new QListWidget();
    sourceFrequenciesList->setMinimumWidth(0);
    sourceDsaPlot = new Plot(pageSourceDsa);
    sourceDsaPlot->setMinimumWidth(800);



    sourceFrequenciesList->setMaximumWidth(150);

    enableAllFreq = new QPushButton("Enable All");
    disableAllFreq = new QPushButton("Disable All");

    sourceDsaGainGain = new QCheckBox("GG");
    sourceDsaGainThru = new QCheckBox("GT");
    sourceDsaThruGain = new QCheckBox("TG");
    sourceDsaThruThru = new QCheckBox("TT");
    sourceDsaError = new QCheckBox("Show Error");

    sourceDsaThruGain->setCheckState(Qt::Checked);


    //Setup the zoom for the plot
    sourceDsaPlot ->SetYAxisLabel("Power [dBm]");
    sourceDsaPlot ->SetXAxisLabel("Attenuation [dB]");
    sourceDsaZoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  sourceDsaPlot->canvas());
    sourceDsaZoomer->setRubberBand(QwtPicker::RectRubberBand);
    sourceDsaZoomer->setRubberBandPen(QColor(Qt::green));
    sourceDsaZoomer->setTrackerMode(QwtPicker::ActiveOnly);
    sourceDsaZoomer->setTrackerPen(QColor(Qt::white));

    //Setup the panning and picking
    sourceDsaPanner = new QwtPlotPanner(sourceDsaPlot->canvas());
    sourceDsaPanner->setMouseButton(Qt::MidButton);

    sourceDsaPicker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                        QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
                                        sourceDsaPlot->canvas());
    sourceDsaPicker->setRubberBandPen(QColor(Qt::green));
    sourceDsaPicker->setRubberBand(QwtPicker::CrossRubberBand);
    sourceDsaPicker->setTrackerPen(QColor(Qt::white));
    sourceDsaPicker->setEnabled(true);



    QLabel *freqLabel = new QLabel("Frequency [MHz]");
    freqLabel->setAlignment(Qt::AlignJustify|Qt::AlignBottom);


    sourceDsaLeftSide->addWidget(freqLabel);
    sourceDsaLeftSide->addWidget(sourceFrequenciesList);
    sourceDsaLeftSide->addWidget(enableAllFreq);
    sourceDsaLeftSide->addWidget(disableAllFreq);
    checkboxDsaLayout->addWidget(sourceDsaGainGain, 0, 0);
    checkboxDsaLayout->addWidget(sourceDsaThruGain, 1, 0);
    checkboxDsaLayout->addWidget(sourceDsaGainThru, 0, 1);
    checkboxDsaLayout->addWidget(sourceDsaThruThru, 1, 1);
    checkboxDsaLayout->addWidget(sourceDsaError, 2, 0);
    sourceDsaLeftSide->addLayout(checkboxDsaLayout);

    sourceDsaLayout->addLayout(sourceDsaLeftSide);
    sourceDsaLayout->addWidget(sourceDsaPlot);

    pageSourceDsa->setLayout(sourceDsaLayout);


    //////////////////////////////////////////////
    //Max Pout DSA1
    /////////////////////////////////////////////

    //QWidget *pageMaxPoutDsa1;
    //QwtPlotZoomer *dsa1Zoomer;
    //Plot *dsa1Plot;
    //QwtPlotPicker *dsa1Picker;
    // QwtPlotPanner *dsa1Panner;

    pageMaxPoutDsa1 = new QWidget();
    dsa1Plot = new Plot(pageMaxPoutDsa1);
    dsa1Plot->setMinimumWidth(800);


    QVBoxLayout *dsa1Layout = new QVBoxLayout();
    // dsa1Label = new QLabel();

    // legend = new QwtLegend();
    //  dcNullPlot->insertLegend( legend, QwtPlot::TopLegend);


    //Setup the zoom for the plot
    dsa1Plot ->SetYAxisLabel("Max Pout DSA1 Valye [dB]");
    dsa1Plot ->SetXAxisLabel("Frequency [MHz]");

    dsa1Zoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  dsa1Plot->canvas());
    dsa1Zoomer->setRubberBand(QwtPicker::RectRubberBand);
    dsa1Zoomer->setRubberBandPen(QColor(Qt::green));
    dsa1Zoomer->setTrackerMode(QwtPicker::ActiveOnly);
    dsa1Zoomer->setTrackerPen(QColor(Qt::green));

    //Setup the panning and picking
    dsa1Panner = new QwtPlotPanner(dsa1Plot->canvas());
    dsa1Panner->setMouseButton(Qt::MidButton);

    dsa1Picker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                   QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
                                   dsa1Plot->canvas());
    dsa1Picker->setRubberBandPen(QColor(Qt::gray));
    dsa1Picker->setRubberBand(QwtPicker::CrossRubberBand);

    dsa1Picker->setStateMachine( new QwtPickerTrackerMachine() );


    dsa1Picker->setTrackerPen(QColor(Qt::white));
    dsa1Picker->setEnabled(true);



    dsa1Layout->addWidget(dsa1Plot);



    pageMaxPoutDsa1->setLayout(dsa1Layout);





    ///////////////////////////////////////////
    //DSA3 Over Frequency
    ///////////////////////////////////////////
    QHBoxLayout *dsa3Layout = new QHBoxLayout();
    QVBoxLayout *dsa3LeftSide = new QVBoxLayout();
    QGridLayout *dsa3checkboxLayout = new QGridLayout();

    dsa3Settings = new QListWidget();
    dsa3Settings->setMinimumWidth(0);
    dsa3Plot = new Plot(pageDSA3);
    dsa3Plot->setMinimumWidth(800);

    //Setup the DSA list
    for(unsigned i=0; i<=127; i++)
    {
        int r, g,b;
        dsa3Plot->IndexToRgb(i, r, g, b);
        new QListWidgetItem(tr(double_to_string((double)i/4).c_str()), dsa3Settings);
        QListWidgetItem *theitem = dsa3Settings->item ( i) ;
        theitem->setForeground(QColor(r, g, b, 255));
        theitem->setFlags(theitem->flags()|Qt::ItemIsUserCheckable);

        if(i==40)
            theitem->setCheckState(Qt::Checked); // AND initialize check state
        else
            theitem->setCheckState(Qt::Unchecked); // AND initialize check state



    }


    //dsaSettings->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    dsa3Settings->setMaximumWidth(150);
    //sourcePlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    enableAllDsa3 = new QPushButton("Enable All");
    disableAllDsa3 = new QPushButton("Disable All");

    dsa3Port1 = new QCheckBox("Port 1");
    dsa3Port2 = new QCheckBox("Port 2");
    dsa3Port3 = new QCheckBox("Port 3");
    dsa3Port4 = new QCheckBox("Port 4");

    dsa3Port1->setCheckState(Qt::Checked);
    dsa3Port2->setCheckState(Qt::Checked);
    dsa3Port3->setCheckState(Qt::Checked);
    dsa3Port4->setCheckState(Qt::Checked);

    //Setup the zoom for the plot
    dsa3Plot ->SetYAxisLabel("Atten Relative To Port 1 @10dB [dB]");
    dsa3Zoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  dsa3Plot->canvas());
    dsa3Zoomer->setRubberBand(QwtPicker::RectRubberBand);
    dsa3Zoomer->setRubberBandPen(QColor(Qt::green));
    dsa3Zoomer->setTrackerMode(QwtPicker::ActiveOnly);
    dsa3Zoomer->setTrackerPen(QColor(Qt::white));

    //Setup the panning and picking
    dsa3Panner = new QwtPlotPanner(dsa3Plot->canvas());
    dsa3Panner->setMouseButton(Qt::MidButton);

    dsa3Picker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                   QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
                                   dsa3Plot->canvas());
    dsa3Picker->setRubberBandPen(QColor(Qt::green));
    dsa3Picker->setRubberBand(QwtPicker::CrossRubberBand);
    dsa3Picker->setTrackerPen(QColor(Qt::white));
    dsa3Picker->setEnabled(true);



    QLabel *dsa3Label = new QLabel("Attenuation [dB]");
    dsa3Label->setAlignment(Qt::AlignJustify|Qt::AlignBottom);


    dsa3LeftSide->addWidget(dsa3Label);
    dsa3LeftSide->addWidget(dsa3Settings);
    dsa3LeftSide->addWidget(enableAllDsa3);
    dsa3LeftSide->addWidget(disableAllDsa3);
    dsa3checkboxLayout->addWidget(dsa3Port1, 0, 0);
    dsa3checkboxLayout->addWidget(dsa3Port2, 1, 0);
    dsa3checkboxLayout->addWidget(dsa3Port3, 0, 1);
    dsa3checkboxLayout->addWidget(dsa3Port4, 1, 1);
    dsa3LeftSide->addLayout(dsa3checkboxLayout);





    dsa3Layout->addLayout(dsa3LeftSide);
    dsa3Layout->addWidget(dsa3Plot);

    pageDSA3->setLayout(dsa3Layout);



    ///////////////////////////////////////////
    //RX Over Frequency
    ///////////////////////////////////////////
    QHBoxLayout *rxLayout = new QHBoxLayout();
    QVBoxLayout *rxLeftSide = new QVBoxLayout();
    QGridLayout *rxcheckboxLayout = new QGridLayout();
    QGridLayout *rxcheckboxModeLayout = new QGridLayout();

    rxSettings = new QListWidget();
    rxSettings->setMinimumWidth(0);
    rxPlot = new Plot(pageRX);
    rxPlot->setMinimumWidth(800);

    //Setup the DSA list
    for(unsigned i=0; i<=31; i++)
    {
        int r, g,b;
        rxPlot->IndexToRgb(i, r, g, b);
        new QListWidgetItem(tr(double_to_string((double)i ).c_str()), rxSettings);
        QListWidgetItem *theitem = rxSettings->item ( i) ;
        theitem->setForeground(QColor(r, g, b, 255));
        theitem->setFlags(theitem->flags()|Qt::ItemIsUserCheckable);

        if(i==0)
            theitem->setCheckState(Qt::Checked); // AND initialize check state
        else
            theitem->setCheckState(Qt::Unchecked); // AND initialize check state



    }


    //dsaSettings->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    rxSettings->setMaximumWidth(150);
    //sourcePlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    enableAllRX = new QPushButton("Enable All");
    disableAllRX = new QPushButton("Disable All");

    rxPort1 = new QCheckBox("Port 1");
    rxPort2 = new QCheckBox("Port 2");
    rxPort3 = new QCheckBox("Port 3");
    rxPort4 = new QCheckBox("Port 4");

    rxPort1->setCheckState(Qt::Checked);
    rxPort2->setCheckState(Qt::Checked);
    rxPort3->setCheckState(Qt::Checked);
    rxPort4->setCheckState(Qt::Checked);


    rxGG = new QCheckBox("GG");
    rxGT = new QCheckBox("GT");
    rxTG = new QCheckBox("TG");
    rxTT = new QCheckBox("TT");

    rxGG->setCheckState(Qt::Checked);
    rxGT->setCheckState(Qt::Checked);
    rxTG->setCheckState(Qt::Unchecked);
    rxTT->setCheckState(Qt::Checked);

    //Setup the zoom for the plot
    rxPlot ->SetYAxisLabel("RX Calfactor [dB]");
    rxZoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  rxPlot->canvas());
    rxZoomer->setRubberBand(QwtPicker::RectRubberBand);
    rxZoomer->setRubberBandPen(QColor(Qt::green));
    rxZoomer->setTrackerMode(QwtPicker::ActiveOnly);
    rxZoomer->setTrackerPen(QColor(Qt::white));

    //Setup the panning and picking
    rxPanner = new QwtPlotPanner(rxPlot->canvas());
    rxPanner->setMouseButton(Qt::MidButton);

    rxPicker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                 QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
                                 rxPlot->canvas());
    rxPicker->setRubberBandPen(QColor(Qt::green));
    rxPicker->setRubberBand(QwtPicker::CrossRubberBand);
    rxPicker->setTrackerPen(QColor(Qt::white));
    rxPicker->setEnabled(true);



    QLabel *rxLabel = new QLabel("Attenuation [dB]");
    rxLabel->setAlignment(Qt::AlignJustify|Qt::AlignBottom);

    rxcheckboxLayout->addWidget(rxPort1, 0, 0);
    rxcheckboxLayout->addWidget(rxPort2, 1, 0);
    rxcheckboxLayout->addWidget(rxPort3, 0, 1);
    rxcheckboxLayout->addWidget(rxPort4, 1, 1);

    rxcheckboxModeLayout->addWidget(rxGG, 0, 0);
    rxcheckboxModeLayout->addWidget(rxGT, 1, 0);
    rxcheckboxModeLayout->addWidget(rxTG, 0, 1);
    rxcheckboxModeLayout->addWidget(rxTT, 1, 1);


    rxLeftSide->addLayout(rxcheckboxLayout);
    rxLeftSide->addWidget(rxLabel);
    rxLeftSide->addWidget(rxSettings);
    rxLeftSide->addWidget(enableAllRX);
    rxLeftSide->addWidget(disableAllRX);
    rxLeftSide->addLayout(rxcheckboxModeLayout);






    rxLayout->addLayout(rxLeftSide);
    rxLayout->addWidget(rxPlot);

    pageRX->setLayout(rxLayout);


    /////////////////////////////////////
    //LJC Tab
    ////////////////////////////////////
    //Stuff on the LJC vs freq
    //QWidget *pageLJC;
    //QwtPlotZoomer *LJCZoomer;
    //Plot *LJCPlot;
    //QwtPlotPicker *LJCPicker;
    //QwtPlotPanner *LJCPanner;

    //QSlider *LJCSlider;



    //QListWidget *LJCSettings;

    //QPushButton *enableAllLJC;
    //QPushButton *disableAllLJC;

    //QMap<unsigned long, unsigned long> LJCDsaToIndexMap;

    QHBoxLayout *LJCLayout = new QHBoxLayout();
    QVBoxLayout *LJCLeftSide = new QVBoxLayout();
    QHBoxLayout *LJCLeftSideLeftSide = new QHBoxLayout();


    LJCSettings = new QListWidget();
    LJCSettings->setMinimumWidth(0);
    LJCPlot = new Plot(pageLJC);
    LJCPlot->setMinimumWidth(800);

    //Setup the DSA list
    for(unsigned i=0; i<=31; i++)
    {
        int r, g,b;
        LJCPlot->IndexToRgb(i, r, g, b);
        new QListWidgetItem(tr(double_to_string((double)i ).c_str()), LJCSettings);
        QListWidgetItem *theitem = LJCSettings->item ( i) ;
        theitem->setForeground(QColor(r, g, b, 255));
        theitem->setFlags(theitem->flags()|Qt::ItemIsUserCheckable);

        if(i==0)
            theitem->setCheckState(Qt::Checked); // AND initialize check state
        else
            theitem->setCheckState(Qt::Unchecked); // AND initialize check state



    }


    //dsaSettings->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    LJCSettings->setMaximumWidth(150);
    //sourcePlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    enableAllLJC = new QPushButton("Enable All");
    disableAllLJC = new QPushButton("Disable All");

    LJCSlider = new QSlider(Qt::Vertical, pageLJC);

    LJCSlider->setMaximum(31);
    LJCSlider->setPageStep(1);
    LJCSlider->setValue(0);
    LJCSlider->setInvertedAppearance(true);
    //LJCSlider->setAutoFillBackground(false);

    //LJCSlider->setStyleSheet("background-color:black;");
    //LJCSlider->setStyleSheet("groove:vertical{background red;}");
    LJCSlider->setStyleSheet("sub-page:vertical {background: pink;}");

    //QSlider::groove:vertical {
    //background: red;
    //position: absolute;
    //left: 4px; right: 4px;
//}


    //Setup the zoom for the plot
    LJCPlot ->SetYAxisLabel("LJC Calfactor [dB]");
    LJCZoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  LJCPlot->canvas());
    LJCZoomer->setRubberBand(QwtPicker::RectRubberBand);
    LJCZoomer->setRubberBandPen(QColor(Qt::green));
    LJCZoomer->setTrackerMode(QwtPicker::ActiveOnly);
    LJCZoomer->setTrackerPen(QColor(Qt::white));

    //Setup the panning and picking
    LJCPanner = new QwtPlotPanner(LJCPlot->canvas());
    LJCPanner->setMouseButton(Qt::MidButton);

    LJCPicker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                  QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
                                  LJCPlot->canvas());
    LJCPicker->setRubberBandPen(QColor(Qt::green));
    LJCPicker->setRubberBand(QwtPicker::CrossRubberBand);
    LJCPicker->setTrackerPen(QColor(Qt::white));
    LJCPicker->setEnabled(true);



    QLabel *LJCLabel = new QLabel("Attenuation [dB]");
    LJCLabel->setAlignment(Qt::AlignJustify|Qt::AlignBottom);


    LJCLeftSide->addWidget(LJCLabel);
    LJCLeftSideLeftSide->addWidget(LJCSettings);
    LJCLeftSideLeftSide->addWidget(LJCSlider);
    LJCLeftSide->addLayout(LJCLeftSideLeftSide);


    LJCLeftSide->addWidget(enableAllLJC);
    LJCLeftSide->addWidget(disableAllLJC);






    LJCLayout->addLayout(LJCLeftSide);
    LJCLayout->addWidget(LJCPlot);

    pageLJC->setLayout(LJCLayout);



    /////////////////////////////////////////////
    // IF DSA Tab
    ///////////////////////////////////////////


    QHBoxLayout *IfDsaLayout = new QHBoxLayout();
    QVBoxLayout *IfDsaLeft = new QVBoxLayout();
    QVBoxLayout *IfDsaPortLayout = new QVBoxLayout();
    QVBoxLayout *IfDsaDisplayLayout = new QVBoxLayout();

    QGroupBox *ifDsaPortBox = new QGroupBox("Port");
    QGroupBox *ifDsaDisplayBox = new QGroupBox("Display");

    IfDsaPlot = new Plot(pageIfDsa);
    IfDsaPlot->setMinimumWidth(800);

    IfDsaPlot->SetXAxisLabel("Atten [dB]");

    //Setup the zoom for the plot
    IfDsaPlot ->SetYAxisLabel("IF DSA Calfactor [dB]");
    IfDsaZoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  IfDsaPlot->canvas());
    IfDsaZoomer->setRubberBand(QwtPicker::RectRubberBand);
    IfDsaZoomer->setRubberBandPen(QColor(Qt::green));
    IfDsaZoomer->setTrackerMode(QwtPicker::ActiveOnly);
    IfDsaZoomer->setTrackerPen(QColor(Qt::white));

    //Setup the panning and picking
    rxPanner = new QwtPlotPanner(IfDsaPlot->canvas());
    rxPanner->setMouseButton(Qt::MidButton);

    IfDsaPicker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                    QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
                                    IfDsaPlot->canvas());
    IfDsaPicker->setRubberBandPen(QColor(Qt::green));
    IfDsaPicker->setRubberBand(QwtPicker::CrossRubberBand);
    IfDsaPicker->setTrackerPen(QColor(Qt::white));
    IfDsaPicker->setEnabled(true);






    IfDsaPort1 = new QCheckBox("Port 1");
    IfDsaPort2 = new QCheckBox("Port 2");
    IfDsaPort3 = new QCheckBox("Port 3");
    IfDsaPort4 = new QCheckBox("Port 4");
    IfDsaErrCheckBox = new QCheckBox("Display DSA Error");

    IfDsaPortLayout->addWidget(IfDsaPort1);
    IfDsaPortLayout->addWidget(IfDsaPort2);
    IfDsaPortLayout->addWidget(IfDsaPort3);
    IfDsaPortLayout->addWidget(IfDsaPort4);

    IfDsaPort1->setCheckState(Qt::Checked);
    IfDsaPort2->setCheckState(Qt::Checked);
    IfDsaPort3->setCheckState(Qt::Checked);
    IfDsaPort4->setCheckState(Qt::Checked);


    IfDsaDisplayLayout->addWidget(IfDsaErrCheckBox);

    ifDsaPortBox->setLayout(IfDsaPortLayout);
    ifDsaDisplayBox->setLayout(IfDsaDisplayLayout);


    IfDsaLeft->addWidget(ifDsaPortBox);
    IfDsaLeft->addWidget(ifDsaDisplayBox);

    IfDsaLayout->addLayout(IfDsaLeft);

    // IfDsaLayout->addWidget(ifDsaPortBox);
    IfDsaLayout->addWidget(IfDsaPlot);


    pageIfDsa->setLayout(IfDsaLayout);

    ////////////////////////////////////////////////
    // IF Flatness tab
    ////////////////////////////////////////////////
    //QWidget *pageIfFlat;
    //QwtPlotZoomer *IfFlatZoomer;
    //Plot *IfFlatPlot;
    //QwtPlotPicker *IfFlatPicker;
    //QwtPlotPanner *IfFlatPanner;
    //QCheckBox *IfFlatPort1;
    //QCheckBox *IfFlatPort2;
    //QCheckBox *IfFlatPort3;
    //QCheckBox *IfFlatPort4;

    QGroupBox *ifPortBox = new QGroupBox("Port");
    QGroupBox *ifFilterBox = new QGroupBox("Filter");
    QGroupBox *ifBandBox = new QGroupBox("Band");

    QHBoxLayout *IfFlatLayout = new QHBoxLayout();
    QVBoxLayout *IfFlatLeftSide = new QVBoxLayout();
    QGridLayout *IfFlatcheckboxLayout = new QGridLayout();
    QGridLayout *IfFlatcheckboxModeLayout = new QGridLayout();
    QGridLayout *IfFlatcheckboxFilterLayout = new QGridLayout();


    IfFlatPlot = new Plot(pageRX);
    IfFlatPlot->setMinimumWidth(800);

    IfBand1 = new QCheckBox("Band 1");
    IfBand2 = new QCheckBox("Band 2");
    IfBand3 = new QCheckBox("Band 3");
    IfBand4 = new QCheckBox("Band 4");
    IfBand5 = new QCheckBox("Band 5");



    IfFlatPort1 = new QCheckBox("Port 1");
    IfFlatPort2 = new QCheckBox("Port 2");
    IfFlatPort3 = new QCheckBox("Port 3");
    IfFlatPort4 = new QCheckBox("Port 4");

    If200MHZ = new QCheckBox("200MHz Filter");
    If65MHZ = new QCheckBox("65MHz Filter");

    If200MHZ->setCheckState(Qt::Checked);
    If65MHZ->setCheckState(Qt::Checked);

    IfFlatPort1->setCheckState(Qt::Checked);
    IfFlatPort2->setCheckState(Qt::Checked);
    IfFlatPort3->setCheckState(Qt::Checked);
    IfFlatPort4->setCheckState(Qt::Checked);

    IfBand1->setCheckState(Qt::Checked);
    IfBand2->setCheckState(Qt::Checked);
    IfBand3->setCheckState(Qt::Checked);
    IfBand4->setCheckState(Qt::Checked);
    IfBand5->setCheckState(Qt::Checked);



    //Setup the zoom for the plot
    IfFlatPlot ->SetYAxisLabel("IF Flatness [dB]");
    IfFlatZoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  IfFlatPlot->canvas());
    IfFlatZoomer->setRubberBand(QwtPicker::RectRubberBand);
    IfFlatZoomer->setRubberBandPen(QColor(Qt::green));
    IfFlatZoomer->setTrackerMode(QwtPicker::ActiveOnly);
    IfFlatZoomer->setTrackerPen(QColor(Qt::white));

    //Setup the panning and picking
    IfFlatPanner = new QwtPlotPanner(IfFlatPlot->canvas());
    IfFlatPanner->setMouseButton(Qt::MidButton);

    IfFlatPicker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                     QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOn,
                                     IfFlatPlot->canvas());
    IfFlatPicker->setRubberBandPen(QColor(Qt::green));
    IfFlatPicker->setRubberBand(QwtPicker::CrossRubberBand);
    IfFlatPicker->setTrackerPen(QColor(Qt::white));
    IfFlatPicker->setEnabled(true);





    IfFlatcheckboxLayout->addWidget(IfFlatPort1, 0, 0);
    IfFlatcheckboxLayout->addWidget(IfFlatPort2, 1, 0);
    IfFlatcheckboxLayout->addWidget(IfFlatPort3, 0, 1);
    IfFlatcheckboxLayout->addWidget(IfFlatPort4, 1, 1);

    IfFlatcheckboxModeLayout->addWidget(IfBand1, 0, 0);
    IfFlatcheckboxModeLayout->addWidget(IfBand2, 0, 1);
    IfFlatcheckboxModeLayout->addWidget(IfBand3, 1, 0);
    IfFlatcheckboxModeLayout->addWidget(IfBand4, 1, 1);
    IfFlatcheckboxModeLayout->addWidget(IfBand5, 2, 0);


    IfFlatcheckboxFilterLayout->addWidget(If200MHZ, 0, 0);
    IfFlatcheckboxFilterLayout->addWidget(If65MHZ, 0, 1);


    ifPortBox->setLayout(IfFlatcheckboxLayout);
    ifBandBox->setLayout(IfFlatcheckboxModeLayout);
    ifFilterBox->setLayout(IfFlatcheckboxFilterLayout);

    //IfFlatLeftSide->addLayout(IfFlatcheckboxLayout);
    IfFlatLeftSide->addWidget(ifPortBox);
    IfFlatLeftSide->addWidget(ifBandBox);
    IfFlatLeftSide->addWidget(ifFilterBox);
    // IfFlatLeftSide->addLayout(IfFlatcheckboxModeLayout);






    IfFlatLayout->addLayout(IfFlatLeftSide);
    IfFlatLayout->addWidget(IfFlatPlot);

    pageIfFlat->setLayout(IfFlatLayout);


    ///////////////////////////////////////////////
    //DC Null
    //////////////////////////////////////////////
    pageDcNull = new QWidget();
    dcNullPlot = new Plot(pageDcNull);
    // dcNullPlot->setMinimumWidth(800);


    QVBoxLayout *dcNullLayout = new QVBoxLayout();
    dcNullLabel = new QLabel();

    legend = new QwtLegend();
    dcNullPlot->insertLegend( legend, QwtPlot::TopLegend);


    //Setup the zoom for the plot
    dcNullPlot ->SetYAxisLabel("I/Q Offset [milli-Volts]");
    dcNullPlot ->SetXAxisLabel("Frequency [MHz]");

    dcNullZoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  dcNullPlot->canvas());
    dcNullZoomer->setRubberBand(QwtPicker::RectRubberBand);
    dcNullZoomer->setRubberBandPen(QColor(Qt::green));
    dcNullZoomer->setTrackerMode(QwtPicker::ActiveOnly);
    dcNullZoomer->setTrackerPen(QColor(Qt::green));

    //Setup the panning and picking
    dcNullPanner = new QwtPlotPanner(dcNullPlot->canvas());
    dcNullPanner->setMouseButton(Qt::MidButton);

    dcNullPicker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                     QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOff,
                                     dcNullPlot->canvas());
    dcNullPicker->setRubberBandPen(QColor(Qt::gray));
    dcNullPicker->setRubberBand(QwtPicker::CrossRubberBand);

    dcNullPicker->setStateMachine( new QwtPickerTrackerMachine() );


    dcNullPicker->setTrackerPen(QColor(Qt::white));
    dcNullPicker->setEnabled(true);




    dcNullLayout->addWidget(dcNullPlot);
    dcNullLayout->addWidget(dcNullLabel);


    pageDcNull->setLayout(dcNullLayout);



    ///////////////////////////////////////////////
    //Modulator
    ///////////////////////////////////////////////
    pageModulator = new QWidget();
    modPhasePlot = new Plot(pageModulator);
    modPhasePlot->setMinimumWidth(800);

    QVBoxLayout *modPhaseLayout = new QVBoxLayout();
    infoLabel = new QLabel();

    //the plot needs a legend for this one
    legend = new QwtLegend();
    modPhasePlot->insertLegend( legend, QwtPlot::TopLegend);



    //Setup the zoom for the plot
    modPhasePlot ->SetYAxisLabel("Quadrature Phase [degrees]");
    modPhasePlot ->SetYAxisLabel("Gain Imbalance", QwtPlot::yRight);
    modPhasePlot ->SetXAxisLabel("Frequency [MHz]");
    modPhasePlot ->EnableRightAxis();
    modPhaseZoomer = new Zoomer( QwtPlot::xBottom, QwtPlot::yLeft,  modPhasePlot->canvas());
    modPhaseZoomer->setRubberBand(QwtPicker::RectRubberBand);
    modPhaseZoomer->setRubberBandPen(QColor(Qt::green));
    modPhaseZoomer->setTrackerMode(QwtPicker::ActiveOnly);
    modPhaseZoomer->setTrackerPen(QColor(Qt::green));

    //Setup the panning and picking
    modPhasePanner = new QwtPlotPanner(modPhasePlot->canvas());
    modPhasePanner->setMouseButton(Qt::MidButton);

    modPhasePicker = new QwtPlotPicker(QwtPlot::xBottom, QwtPlot::yLeft,
                                       QwtPlotPicker::CrossRubberBand, QwtPicker::AlwaysOff,
                                       modPhasePlot->canvas());
    modPhasePicker->setRubberBandPen(QColor(Qt::gray));
    modPhasePicker->setRubberBand(QwtPicker::CrossRubberBand);

    modPhasePicker->setStateMachine( new QwtPickerTrackerMachine() );


    modPhasePicker->setTrackerPen(QColor(Qt::white));
    modPhasePicker->setEnabled(true);

    modPhaseLayout->addWidget(modPhasePlot);
    modPhaseLayout->addWidget(infoLabel);

    pageModulator->setLayout(modPhaseLayout);


    notebook->addTab(pageGeneral, tr("General"));
    notebook->addTab(pageSource, tr("Source Over Freq"));
    notebook->addTab(pageSourceDsa, tr("Source Over Atten"));
    notebook->addTab(pageDSA3, tr("DSA3 Over Freq"));
    notebook->addTab(pageMaxPoutDsa1, tr("Max Pout DSA1"));



    notebook->addTab(pageModulator, tr("Modulator"));
    notebook->addTab(pageDcNull, tr("Modulator- DC Null"));
    notebook->addTab(pageDigitizer, tr("Digitizer"));
    notebook->addTab(pageAwg, tr("Awg"));
    notebook->addTab(pageRX, tr("Receiver"));
    notebook->addTab(pageIfFlat, tr("Receiver - IF Flatness"));
    notebook->addTab(pageIfDsa, tr("Receiver - IF DSA"));
    notebook->addTab(pageLJC, tr("Clock"));





    setContextMenuPolicy(Qt::NoContextMenu);




    QToolBar *toolBar = new QToolBar(this);


    QToolButton *btnLoadFile = new QToolButton(toolBar);
    btnLoadFile->setText("Load File");
    // btnLoadFile->setIcon(QIcon(":/trolltech/styles/commonstyle/images/file-128.png"));
    btnLoadFile->setIcon(QIcon(hawk_xpm));
    btnLoadFile->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    QToolButton *btnBuildLimits = new QToolButton(toolBar);
    btnBuildLimits->setText("Create Limits");
    //  btnBuildLimits->setIcon(QIcon(":/trolltech/styles/commonstyle/images/file-128.png"));
    btnBuildLimits->setIcon(QIcon(limits_xpm));
    btnBuildLimits->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);


    setCentralWidget(notebook);

    statusLabel = new QLabel(toolBar);

    statusLabel->setText("");

    toolBar->addWidget(btnLoadFile);
    toolBar->addWidget(btnBuildLimits);


    toolBar->addSeparator();
    toolBar->addWidget(statusLabel);



    QWidget *hBox = new QWidget(toolBar);


    (void)toolBar->addWidget(hBox);


    addToolBar(toolBar);


    connect(btnLoadFile, SIGNAL(clicked()), SLOT(loadFile()));
    connect(btnBuildLimits, SIGNAL(clicked()), SLOT(buildLimits()));

    connect(modPhasePicker, SIGNAL(moved(const QPoint &)), SLOT(modMoved(const QPoint &)));
    connect(dcNullPicker, SIGNAL(moved(const QPoint &)), SLOT(dcNullMoved(const QPoint &)));

    connect(dsaSettings, SIGNAL(itemClicked ( QListWidgetItem *)), this, SLOT(dsaSettingClicked(QListWidgetItem *)));
    connect(enableAllDsa, SIGNAL(clicked()), this, SLOT(srcEnableAllDsaClicked()));
    connect(disableAllDsa, SIGNAL(clicked()), this, SLOT(srcDisableAllDsaClicked()));


    connect(dsa3Settings, SIGNAL(itemClicked ( QListWidgetItem *)), this, SLOT(updateDsa3Plot()));
    connect(enableAllDsa3, SIGNAL(clicked()), this, SLOT(enableAllDsa3Clicked()));
    connect(disableAllDsa3, SIGNAL(clicked()), this, SLOT(disableAllDsa3Clicked()));

    connect(sourceGainGain, SIGNAL(toggled(bool)), this, SLOT(srcGGCheked(bool)));
    connect(sourceThruGain, SIGNAL(toggled(bool)), this, SLOT(srcTGCheked(bool)));
    connect(sourceGainThru, SIGNAL(toggled(bool)), this, SLOT(srcGTCheked(bool)));
    connect(sourceThruThru, SIGNAL(toggled(bool)), this, SLOT(srcTTCheked(bool)));

    connect(sourceDsaGainGain, SIGNAL(toggled(bool)), this, SLOT(srcDsaGGCheked(bool)));
    connect(sourceDsaThruGain, SIGNAL(toggled(bool)), this, SLOT(srcDsaTGCheked(bool)));
    connect(sourceDsaGainThru, SIGNAL(toggled(bool)), this, SLOT(srcDsaGTCheked(bool)));
    connect(sourceDsaThruThru, SIGNAL(toggled(bool)), this, SLOT(srcDsaTTCheked(bool)));
    connect(sourceDsaError, SIGNAL(toggled(bool)), this, SLOT(BuildSourceVsDsaPlots()));
    connect(sourceFrequenciesList, SIGNAL(itemClicked ( QListWidgetItem *)), this, SLOT(freqListClicked(QListWidgetItem *)));

    connect(enableAllFreq, SIGNAL(clicked()), this, SLOT(srcDsaEnableAllFreqClicked()));
    connect(disableAllFreq, SIGNAL(clicked()), this, SLOT(srcDsaDisableAllFreqClicked()));

    connect(dsa3Port1, SIGNAL(toggled(bool)), this, SLOT(updateDsa3Plot()));
    connect(dsa3Port2, SIGNAL(toggled(bool)), this, SLOT(updateDsa3Plot()));
    connect(dsa3Port3, SIGNAL(toggled(bool)), this, SLOT(updateDsa3Plot()));
    connect(dsa3Port4, SIGNAL(toggled(bool)), this, SLOT(updateDsa3Plot()));

    connect(digGainComboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(DisplayDigitizerStuff()));

    connect(rxSettings, SIGNAL(itemClicked ( QListWidgetItem *)), this, SLOT(updateRxPlot()));
    connect(rxPort1, SIGNAL(toggled(bool)), this, SLOT(updateRxPlot()));
    connect(rxPort2, SIGNAL(toggled(bool)), this, SLOT(updateRxPlot()));
    connect(rxPort3, SIGNAL(toggled(bool)), this, SLOT(updateRxPlot()));
    connect(rxPort4, SIGNAL(toggled(bool)), this, SLOT(updateRxPlot()));

    connect(rxGG, SIGNAL(toggled(bool)), this, SLOT(updateRxPlot()));
    connect(rxGT, SIGNAL(toggled(bool)), this, SLOT(updateRxPlot()));
    connect(rxTG, SIGNAL(toggled(bool)), this, SLOT(updateRxPlot()));
    connect(rxTT, SIGNAL(toggled(bool)), this, SLOT(updateRxPlot()));

    connect(enableAllRX, SIGNAL(clicked()), this, SLOT(enableAllRxClicked()));
    connect(disableAllRX, SIGNAL(clicked()), this, SLOT(disableAllRxClicked()));


    connect(IfFlatPort1, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));
    connect(IfFlatPort2, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));
    connect(IfFlatPort3, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));
    connect(IfFlatPort4, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));

    connect(IfDsaPort1, SIGNAL(toggled(bool)), this, SLOT(updateIfDsaPlot()));
    connect(IfDsaPort2, SIGNAL(toggled(bool)), this, SLOT(updateIfDsaPlot()));
    connect(IfDsaPort3, SIGNAL(toggled(bool)), this, SLOT(updateIfDsaPlot()));
    connect(IfDsaPort4, SIGNAL(toggled(bool)), this, SLOT(updateIfDsaPlot()));
    connect(IfDsaErrCheckBox, SIGNAL(toggled(bool)), this, SLOT(BuildIfDsaPlots()));


    connect(IfBand1, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));
    connect(IfBand2, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));
    connect(IfBand3, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));
    connect(IfBand4, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));
    connect(IfBand5, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));

    connect(If200MHZ, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));
    connect(If65MHZ, SIGNAL(toggled(bool)), this, SLOT(updateIfFlatPlot()));



    //connect(LJCSlider, SIGNAL(sliderMoved(int)), this, SLOT(updateLJCSlider(int)));
    connect(LJCSlider, SIGNAL(valueChanged(int)), this, SLOT(updateLJCSlider(int)));




}

void MainWin::buildLimits()
{

    printf("Build Limits\n");
    if(!caltable)
    {
        printf("Error::buildLimits() CalFile must be loaded first!\n");
        return;
    }


    std::vector<double> freqs = caltable->BuildFreqList(true, true, true, true, true, true, false);

    int sts;
    unsigned indexvalue = 0;
    unsigned long key = 0;

    double limitRange = 6.0;  //This is input
    double limitRangeToUse = limitRange;
    double limitScale = 0.636;   //0.25;
    double limitOffset = -19.432;  //1.56;
    bool enableLeakageLimits = true;	//This is input

    FILE* theFile = NULL;

    std::string filepath;

    for(unsigned path=0; path<4; path++)
    {
        filepath = "SourceLimitsPath"+unsigned_to_string(path)+".txt";
        printf("File Path = %s\n", filepath.c_str());
        theFile         = fopen (filepath.c_str(), "w");
        if(!theFile) {
            fprintf ( stderr, "ERROR! Unable To Open Src Limit File %s\n"  );
            return ;
        }

        fprintf(theFile, "//Source Calfactor Limit Table\n");

        switch(path)
        {

        case(0):
            fprintf(theFile, "//Path: ThruThru\n");
            break;
        case(1):
            fprintf(theFile, "//Path: GainThru\n");
            break;
        case(2):
            fprintf(theFile, "//Path: ThruGain\n");
        case(3):
            fprintf(theFile, "//Path: GainGain\n");
        default:
            fprintf(theFile, "//Path: Unknown\n");
            break;
        }


        fprintf(theFile, "//Frequency			Atten 0.0dB .... 62.0dB\n");
        fprintf(theFile, "//					llim	hlim .....\n");

        for(unsigned i = 0; i<freqs.size(); i++)
        {

            fprintf(theFile, "%f		", freqs[i]);
            for(double atten = 0.0; atten<=62.0; atten++)
            {

                double dsa1, dsa2;
                dsa1 = atten;
                dsa2 = 0.0;
                if(atten>31)
                {
                    dsa1 = 31.0;
                    dsa2 = atten-31;

                }

                //unsigned long key = caltable->Source.MakeRangeKey( NH_THRU_GAIN,dsa1, dsa2);
                key = caltable->Source.MakeRangeKey( (GainPath)path,dsa1, dsa2);
                double calfactor = caltable->Source.GetCalfactor(freqs[i], key, sts);

                limitRangeToUse = limitRange;
                if(enableLeakageLimits)
                {
                    if(path == 0 && atten>=40.0 && freqs[i] >=2.1e9)
                    {
                        limitRangeToUse=limitScale*atten;
                        limitRangeToUse+=limitOffset;
                    }
                }


                double hlim = calfactor + limitRangeToUse;
                double llim = calfactor - limitRangeToUse;


                //Lots of leakage signal here, not much we can do without hardware spin. Just blow out the lower limit
                if(enableLeakageLimits)
                {
                    if(freqs[i]>=4.2e9 && atten>50.0 && path == 0)
                        llim = -140.0;
                }

                printf("Freq = %f    Atten = %f   Calf = %f\n", freqs[i], atten, calfactor);
                fprintf(theFile, "%f	%f			", llim, hlim);

            }
            fprintf(theFile, "\n");
        }
        fclose(theFile);
    }


}

void MainWin::loadFile()
{

    printf("LoadFile!\n");

    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"),"",tr("Files (*.cal)"));

    if(fileName=='\0')
        return;


    if(caltable)
        delete caltable;

    caltable = new NightHawkCalTable();


    caltable->ReadFromFile(fileName.toStdString());

    std::string partNum, rev, serialNum, infoString;


    caltable->GetUnitInfo(partNum, serialNum, rev);

    infoString = "<pre><b>Unit:</b>           " + partNum + " "+rev+"     "+serialNum+"</pre>";
    printf("part num = %s\n", infoString.c_str());
    unitInfo->setText(infoString.c_str());


    caltable->GetBaseboardInfo(partNum, serialNum, rev);

    infoString = "<pre><b>Baseboard:</b>      " + partNum + " "+rev+"     "+serialNum+"</pre>";
    printf("part num = %s\n", infoString.c_str());
    baseboardInfo->setText(infoString.c_str());


    caltable->GetSourceInfo(partNum, serialNum, rev);
    infoString = "<pre><b>Source:</b>         " + partNum + " "+rev+"     "+serialNum+"</pre>";
    sourceInfo->setText(infoString.c_str());

    caltable->GetReceiveInfo(partNum, serialNum, rev);
    infoString = "<pre><b>FEM:</b>            " + partNum + " "+rev+"     "+serialNum+"</pre>";
    femInfo->setText(infoString.c_str());

    caltable->GetSynthesizerInfo(partNum, serialNum, rev);
    infoString = "<pre><b>Synthesizer:</b>    " + partNum + " "+rev+"     "+serialNum+"</pre>";
    synthInfo->setText(infoString.c_str());

    caltable->GetDigitizerInfo(partNum, serialNum, rev);
    infoString = "<pre><b>Digitizer:</b>      " + partNum + " "+rev+"     "+serialNum+"</pre>";
    digInfo->setText(infoString.c_str());

    caltable->GetAwgInfo(partNum, serialNum, rev);
    infoString = "<pre><b>Awg:</b>            " + partNum + " "+rev+"     "+serialNum+"</pre>";
    awgInfo->setText(infoString.c_str());

    caltable->GetLedInfo(partNum, serialNum, rev);
    infoString = "<pre><b>Led:</b>            " + partNum + " "+rev+"     "+serialNum+"</pre>";
    ledInfo->setText(infoString.c_str());


    double temperature = caltable->GetTemperature();
    infoString = "<pre><b>Temperature:</b>    "+ double_to_string(temperature) + "C"+"</pre>";
    instrumentTemp->setText(infoString.c_str());

    unsigned version = caltable->GetCalFileVersion();
    infoString = "<pre><b>Version:</b>        "+ unsigned_to_string(version)+"</pre>";
    calVersion -> setText(infoString.c_str());

    infoString = "<pre><b>Generator:</b>      "+caltable->GetCalGeneratorIdString();
    infoString.resize(infoString.size()-1);
    infoString+="</pre>";
    calGenerator-> setText(infoString.c_str());

    infoString = "<pre><b>DMM Used:</b>       "+caltable->GetDmmIdString();
    infoString.resize(infoString.size()-1);
    infoString+="</pre>";
    calDMM-> setText(infoString.c_str());


    infoString = "<pre><b>Start Time:</b>     " +caltable->GetStartDateTime() +"</pre>";
    calStart->setText(infoString.c_str());


    time_t startTime = caltable->GetStartTime();
    time_t stopTime = caltable->GetStopTime();
    double elapsed = difftime(stopTime, startTime)/3600;
    infoString = "<pre><b>Duration:</b>       " + double_to_string(elapsed)+ "hours"+"</pre>";
    calDuration->setText(infoString.c_str());

    PlotMagData();
    BuildSourceVsFreqPlots();
    BuildSourceVsDsaPlots();
    BuildModulatorPhasePlots();
    BuildModulatorDcNullPlots();
    BuildDsa3Plots();
    DisplayDigitizerStuff();
    DisplayAwgStuff();
    BuildRxPlots();
    BuildRxIfFlatnessPlots();
    BuildIfDsaPlots();
    BuildMinDsa1Plots();

}
void MainWin::DisplayAwgStuff()
{

    if(!caltable)
        return;

    awgText->clear();

    std::string infoString;

    double mDacOffsetSlope, mDacOffsetIntercept, mDacAmpSlope, mDacAmpIntercept, oDacSlope, oDacIntercept;

    infoString =             "                      Dac Offset Slope/Int                            Dac Amp Slope/Int                            Offset Dac Slope/Int";
    awgText->append(infoString.c_str());
    for(unsigned chan = 0; chan<4; chan++)
    {
        infoString.clear();
        caltable->Awg.GetCalFactors(chan,   mDacOffsetSlope,    mDacOffsetIntercept,
                                    mDacAmpSlope   ,   mDacAmpIntercept,
                                    oDacSlope,     oDacIntercept);
        infoString =         "Chan ";

        switch(chan)
        {
        case(0):
            infoString+= "I Main:      ";
            break;
        case(1):
            infoString+= "Q Main:      ";
            break;
        case(2):
            infoString+= "I Correction:";
            break;
        case(3):
            infoString+= "Q Correction:";
            break;


        default:
            break;
        };


        infoString+=  "   "+double_to_string(mDacOffsetSlope) + "   "+double_to_string(mDacOffsetIntercept)
                      + "		"+double_to_string(mDacAmpSlope)    + "   "+double_to_string(mDacAmpIntercept)
                      + "		"+double_to_string(oDacSlope)       + "   "+double_to_string(oDacIntercept);


        awgText->append(infoString.c_str());


    }


    infoString.clear();
    infoString=           "\nIQ SKEW 50MHz Filter:  "+ double_to_string(caltable->Mod.GetAvgIqSkew(false)/1e-12) +"ps\n";
    infoString+=            "IQ SKEW BYPASS Filter: "+ double_to_string(caltable->Mod.GetAvgIqSkew(true)/1e-12) +"ps";
    awgText->append(infoString.c_str());


    infoString.clear();
    infoString = "\nFullscale Current DAC Polynomial Calfactors\n";

    for(unsigned chan = 0; chan<4; chan++)
    {
        std::vector<double> coefs;
        caltable->Awg.GetCurrentDacCoefficients(chan, coefs);
        //infoString =         "Chan ";
        switch(chan)
        {
        case(0):
            infoString+= "I Main:      	";
            break;
        case(1):
            infoString+= "Q Main:      	";
            break;
        case(2):
            infoString+= "I Correction:	";
            break;
        case(3):
            infoString+= "Q Correction:	";
            break;


        default:
            break;
        };

        double sta = coefs.size()-1;
        for(int i = 0; i<coefs.size(); i++)
        {
            if(i==coefs.size()-1)
            {
                infoString+=double_to_string(coefs[i])+"	";

            } else
                infoString+=double_to_string(coefs[i])+"x^"+unsigned_to_string((unsigned)sta)+"	";

            sta--;
        }
        infoString+="\n";

    }

    awgText->append(infoString.c_str());



}
void MainWin::DisplayDigitizerStuff()
{
    std::string infoString;


    if(!caltable)
        return;

    unsigned chan = 0;
    unsigned gainPath = digGainComboBox->currentIndex();

    printf("GAIN PATH - %u\n", gainPath);
    unsigned impedance = 0;
    DigBBCalfactors calf;

    infoString = "<pre>				CH1/CH2/CH3/CH4</pre>";
    digChannelLabel->setText(infoString.c_str());

    infoString = "<pre><b>Offset DAC Gain LoZ:</b>			" ;
    int sts = CAL_OK;
    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,  0, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.oDacGain) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    offsetDacGain->setText(infoString.c_str());

    infoString = "<pre><b>Offset DAC Intercept LoZ:</b>		" ;

    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   0, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.oDacIntercept) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    offsetDacIntercept->setText(infoString.c_str());



    infoString = "<pre><b>Offset DAC Gain Hiz:</b>			" ;

    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   1, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.oDacGain) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    offsetDacGainHiz->setText(infoString.c_str());


    infoString = "<pre><b>Offset DAC Intercept Hiz:</b>		" ;

    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   1, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.oDacIntercept) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    offsetDacInterceptHiz->setText(infoString.c_str());
    //   double oDacGainCodePerVolt;
    // double oDacNullCode;



    infoString = "<pre><b>Offset DAC Intercept Code LoZ:</b>		" ;
    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   0, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.oDacNullCode) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    offsetDacInterceptCode->setText(infoString.c_str());

    infoString = "<pre><b>Offset DAC Intercept Code HiZ:</b>		" ;
    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   1, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.oDacNullCode) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    offsetDacInterceptCodeHiz->setText(infoString.c_str());


    infoString = "<pre><b>Offset DAC Code Per Volt LoZ:</b>		" ;
    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   0, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.oDacGainCodePerVolt) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    offsetDacCodePerVolt->setText(infoString.c_str());

    infoString = "<pre><b>Offset DAC Code Per Volt HiZ:</b>		" ;
    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   1, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.oDacGainCodePerVolt) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    offsetDacCodePerVoltHiz->setText(infoString.c_str());

    infoString = "<pre><b>Path Gain LoZ:</b>			" ;
    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   0, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.pathGain) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    digPathGain->setText(infoString.c_str());

    infoString = "<pre><b>Path Gain HiZ:</b>			" ;
    for(int chan = 0; chan<4; chan++)
    {
        sts = caltable->Digitizer.GetBBCalfactor(chan, gainPath,   1, calf);
        if(sts==CAL_OK)
            infoString+= double_to_string(calf.pathGain) + "/";
        sts = CAL_OK;
    }
    infoString+= "</pre>";

    digPathGainHiz->setText(infoString.c_str());


    //  QLabel	*offsetDacIntercept;
    //  QLabel 	*offsetDacGainHiz;
    //  QLabel	*offsetDacInterceptHiz;


}
void MainWin::BuildLjcPlots()
{
	
	 if(!caltable)
        return;
	
	
	
	
	
	
	
	
}
void MainWin::BuildMinDsa1Plots()
{

    if(!caltable)
        return;

    if(caltable->GetCalFileVersion()<4)
        return;

    double maxy, maxx, minx, miny;
    maxy=miny = 0.0;
    maxx=minx = 0.0;


    unsigned long numElements = caltable->Source.GetMinDsa1TableSize();
    double start = caltable->Source.GetMinDsa1StartFreq();
    double step = caltable->Source.GetMinDsa1StepFreq();

    double *xdata = new double[numElements];
    double *ydata = new double[numElements];


    double freq = start;
    for(unsigned long i = 0; i<numElements; i++)
    {
        double value = caltable->Source.GetMinDsa1Value(freq);
        xdata[i] = freq/1e6;
        ydata[i] = value;
        freq+=step;

        if(xdata[i] > maxx)
            maxx = xdata[i];

        if(ydata[i] > maxy)
            maxy = ydata[i];

        if(xdata[i] < minx)
            minx = xdata[i];

        if(ydata[i] < miny)
            miny = ydata[i];


    }


    dsa1Plot->SetData(0, xdata, ydata, numElements);
    dsa1Plot->setAxisScale(QwtPlot::xBottom,minx,   maxx);
    dsa1Plot->setAxisScale(QwtPlot::yLeft,  miny, maxy);

    dsa1Plot->ShowCurve(0, true);

    dsa1Zoomer->setZoomBase(false);


    delete [] xdata;
    delete [] ydata;


}
void MainWin::BuildIfDsaPlots()
{

    if(caltable)
    {
        IfDsaPlot->ClearCurves();
        int sts;
        double maxy, maxx, minx, miny;
        double calf;
        maxy=miny = 0.0;
        maxx=minx = 0.0;
        unsigned steps = 32;
        double ideal = 0;

        if(IfDsaErrCheckBox->checkState())
            IfDsaPlot->SetYAxisLabel("IF DSA Error [dB]");
        else
            IfDsaPlot->SetYAxisLabel("IF DSA Calfactor [dB]");

        for(unsigned port=0; port<4; port++)
        {

            double *xdata = new double[steps];
            double *ydata = new double[steps];
            int i = 0;
            for(double dsaval = 0.0; dsaval<32; dsaval++, i++)
            {
                ideal = 0.0;
                if(IfDsaErrCheckBox->checkState())
                    ideal = dsaval;

                calf =  caltable->Receiver[port].GetIfCalfactor  (caltable->Receiver[port].MakeIfKey(dsaval));
                xdata[i] = dsaval;
                ydata[i] = calf - ideal;

                if(xdata[i] > maxx)
                    maxx = xdata[i];

                if(ydata[i] > maxy)
                    maxy = ydata[i];

                if(xdata[i] < minx)
                    minx = xdata[i];

                if(ydata[i] < miny)
                    miny = ydata[i];
            }

            IfDsaPlot->SetData(port, xdata, ydata, steps);


        }
        IfDsaPlot->setAxisScale(QwtPlot::xBottom,minx,   maxx);
        IfDsaPlot->setAxisScale(QwtPlot::yLeft,  miny, maxy);
        //magPlot->replot();


        IfDsaZoomer->setZoomBase(false);




        updateIfDsaPlot();

    }

}
void MainWin::BuildRxIfFlatnessPlots()
{

    IfFlatPlot->ClearCurves();
    IfFlatPortBandToIndex.clear();

    int sts;
    unsigned indexvalue = 0;
    double maxy, maxx, minx, miny;
    maxy = miny =  0.0;
    maxx = minx =  0.0;
    unsigned key = 0;
    int i = 0;
    for(unsigned port=0; port<4; port++)
    {
        for(unsigned band = 1; band<=5; band++)
        {
            IfResponse *resp = caltable->Receiver[port].GetIf65MHzResponsePointer((NH_FREQUENCY_CAL_BANDS)band);
            double fstep = resp->GetFreqStep();
            double fstart= resp->GetFreqStart();
            double fstop = resp->GetFreqStop();

            double *xdata = new double[resp->GetTableSize()];
            double *ydata = new double[resp->GetTableSize()];

            if(fstep!=0.0)
            {

                i = 0;
                for(double freq = fstart; freq<=fstop; freq+=fstep)
                {


                    resp->GetCalfactor(freq,  ydata[i]);


                    printf("If Calfactor: Band %u  Port %u Freq %f:    %f\n", band, port, freq, 10*log10(ydata[i]));

                    ydata[i]=10*log10(ydata[i]);
                    xdata[i] = freq/1e6;


                    if(xdata[i] > maxx)
                        maxx = xdata[i];

                    if(ydata[i] > maxy)
                        maxy = ydata[i];

                    if(xdata[i] < minx)
                        minx = xdata[i];

                    if(ydata[i] < miny)
                        miny = ydata[i];
                    i++;

                }

                IfFlatPlot->SetData(indexvalue, xdata, ydata, resp->GetTableSize());
            }

            key = port<<3;
            key |= (band&0x7);
            IfFlatPortBandToIndex[key] = indexvalue;


            delete [] xdata;
            delete [] ydata;
            indexvalue++;

            //////200MHz filter
            resp = caltable->Receiver[port].GetIf200MHzResponsePointer((NH_FREQUENCY_CAL_BANDS)band);
            fstep = resp->GetFreqStep();
            fstart= resp->GetFreqStart();
            fstop = resp->GetFreqStop();

            xdata = new double[resp->GetTableSize()];
            ydata = new double[resp->GetTableSize()];


            if(fstep!=0.0)
            {

                i = 0;
                for(double freq = fstart; freq<=fstop; freq+=fstep)
                {


                    resp->GetCalfactor(freq,  ydata[i]);

                    ydata[i]=10*log10(ydata[i]);
                    xdata[i] = freq/1e6;


                    if(xdata[i] > maxx)
                        maxx = xdata[i];

                    if(ydata[i] > maxy)
                        maxy = ydata[i];

                    if(xdata[i] < minx)
                        minx = xdata[i];

                    if(ydata[i] < miny)
                        miny = ydata[i];
                    i++;

                }
            }
            key = port<<3;
            key |= 0x20;
            key |= (band&0x7);
            IfFlatPortBandToIndex[key] = indexvalue;
            IfFlatPlot->SetData(indexvalue, xdata, ydata, resp->GetTableSize());
            delete [] xdata;
            delete [] ydata;





            indexvalue++;


        }
    }

//printf("min %f max %f \n", miny, maxy);

    IfFlatPlot->setAxisScale(QwtPlot::xBottom,minx,   maxx);
    IfFlatPlot->setAxisScale(QwtPlot::yLeft,  miny, maxy);
    //magPlot->replot();


    IfFlatZoomer->setZoomBase(false);

    // updateRxPlot();


    updateIfFlatPlot();




}
void MainWin::BuildRxPlots()
{
    bool cellular = false;
    if(caltable->GetCalFileVersion() >3)
        cellular = true;
    rxPlot->ClearCurves();
    std::vector<double> freqs = caltable->BuildFreqList(true, true, true, true, true, true, false, cellular);
    rxKeyToIndexMap.clear();
    double *xdata = new double[freqs.size()];
    double *ydata = new double[freqs.size()];
    int sts;
    unsigned indexvalue = 0;
    double maxy, maxx, minx, miny;
    maxy = miny =  0.0;
    maxx = minx =  0.0;
    for(unsigned port=0; port<4; port++)
    {
        for(unsigned path = 0; path<4; path++)
        {
            for(double atten = 0.0; atten<=31; atten+=1)
            {
                unsigned long key = caltable->Receiver[port].MakeRxKey((GainPath)path, atten);

                for(unsigned i = 0; i<freqs.size(); i++)
                {



                    ydata[i] = caltable->Receiver[port].GetCalfactor(freqs[i], key,sts);

                    xdata[i] = freqs[i]/1e6;


                    if(xdata[i] > maxx)
                        maxx = xdata[i];

                    if(ydata[i] > maxy)
                        maxy = ydata[i];

                    if(xdata[i] < minx)
                        minx = xdata[i];

                    if(ydata[i] < miny)
                        miny = ydata[i];



                    if(atten == 0.0)
                        printf("%u	%f	%f\n", path, freqs[i], ydata[i]);


                }

                rxPlot->SetData(indexvalue, xdata, ydata, freqs.size());
                unsigned long plotkey = ((unsigned long)atten)|(path<<6)|(port<<8);
                rxKeyToIndexMap[plotkey] = indexvalue;
                //   keyToIndexMap[key]=indexvalue;
                indexvalue++;
            }
        }
    }

//printf("min %f max %f \n", miny, maxy);

    rxPlot->setAxisScale(QwtPlot::xBottom,minx,   maxx);
    rxPlot->setAxisScale(QwtPlot::yLeft,  miny, maxy);
    //magPlot->replot();


    rxZoomer->setZoomBase(false);

    updateRxPlot();


    delete [] xdata;
    delete [] ydata;








}
void MainWin::BuildDsa3Plots()
{

    bool cellular = false;
    if(caltable->GetCalFileVersion() >3)
        cellular = true;
    dsa3Plot->ClearCurves();
    std::vector<double> freqs = caltable->BuildFreqList(true, true, true, true, true, true, false, cellular);
    double *xdata = new double[freqs.size()];
    double *ydata = new double[freqs.size()];
    int sts;
    unsigned indexvalue = 0;
    double maxy, maxx, minx, miny;
    maxy = miny =  0.0;
    maxx = minx =  0.0;
    for(unsigned port=0; port<4; port++)
    {
        for(double atten = 0.0; atten<=31.75; atten+=0.25)
        {


            for(unsigned i = 0; i<freqs.size(); i++)
            {
                //unsigned long key = caltable->Source.MakeRangeKey( NH_THRU_GAIN,dsa1, dsa2);

                ydata[i] = caltable->Source.GetFeDsaValue(port+1, freqs[i], (unsigned)roundf(atten*4));
                xdata[i] = freqs[i]/1e6;


                if(xdata[i] > maxx)
                    maxx = xdata[i];

                if(ydata[i] > maxy)
                    maxy = ydata[i];

                if(xdata[i] < minx)
                    minx = xdata[i];

                if(ydata[i] < miny)
                    miny = ydata[i];

            }
            dsa3Plot->SetData(indexvalue, xdata, ydata, freqs.size());
            //   keyToIndexMap[key]=indexvalue;
            indexvalue++;
        }
    }

//printf("min %f max %f \n", miny, maxy);

    dsa3Plot->setAxisScale(QwtPlot::xBottom,minx,   maxx);
    dsa3Plot->setAxisScale(QwtPlot::yLeft,  miny, maxy);
    //magPlot->replot();


    dsa3Zoomer->setZoomBase(false);

    updateDsa3Plot();


    delete [] xdata;
    delete [] ydata;





}
void MainWin::BuildModulatorDcNullPlots()
{

    dcNullPlot->ClearCurves();

    bool cellular = false;
    if(caltable->GetCalFileVersion() >3)
        cellular = true;
    std::vector<double> freq = caltable->BuildFreqList(true, true, true, true, true, true, false, cellular);

    double *xdata = new double[freq.size()];
    double *iNull = new double[freq.size()];
    double *qNull = new double[freq.size()];
    double *iNullBypass = new double[freq.size()];
    double *qNullBypass = new double[freq.size()];



    double maxx,maxy = 0;
    double minx,miny = 0;

    maxx = 0;
    minx = 0;

    printf("DC Null\n");
    int sts = 0;
    for(int i = 0; i<freq.size(); i++)
    {
        DcNull null = caltable->Mod.GetDcNull(freq[i],false, sts);

        xdata[i] = freq[i];
        iNull[i] = null.inull/0.001;
        qNull[i] = null.qnull/0.001;

        null = caltable->Mod.GetDcNull(freq[i],true, sts);

        iNullBypass[i] = null.inull/0.001;
        qNullBypass[i] = null.qnull/0.001;
        printf("%f		%f		%f\n", xdata[i], iNull[i], qNull[i]);

        if(xdata[i] > maxx)
            maxx = xdata[i];



        if(xdata[i] < minx)
            minx = xdata[i];

        if(iNull[i] > maxy)
            maxy = iNull[i];

        if(iNull[i] < miny)
            miny = iNull[i];

        if(qNull[i] > maxy)
            maxy = qNull[i];

        if(qNull[i] < miny)
            miny = qNull[i];

        if(iNullBypass[i] > maxy)
            maxy = iNullBypass[i];

        if(iNullBypass[i] < miny)
            miny = iNullBypass[i];

        if(qNullBypass[i] > maxy)
            maxy = qNullBypass[i];

        if(qNullBypass[i] < miny)
            miny = qNullBypass[i];

    }

    dcNullPlot->SetData(0, "I Null", xdata, iNull, freq.size());
    dcNullPlot->SetData(1, "Q Null", xdata, qNull, freq.size());
    dcNullPlot->SetData(2, "I Null Bypass", xdata, iNullBypass, freq.size());
    dcNullPlot->SetData(3, "Q Null Bypass", xdata, qNullBypass, freq.size());


    dcNullPlot->setAxisScale(QwtPlot::xBottom,minx,   maxx);
    dcNullPlot->setAxisScale(QwtPlot::yLeft,  miny, maxy);
    dcNullPlot->replot();

    dcNullZoomer->setZoomBase(false);

    dcNullPlot->ShowCurve(0, true);
    dcNullPlot->ShowCurve(1, true);
    dcNullPlot->ShowCurve(2, true);
    dcNullPlot->ShowCurve(3, true);

    delete [] xdata;
    delete [] iNull;
    delete [] qNull;
    delete [] iNullBypass;
    delete [] qNullBypass;


}
void MainWin::BuildModulatorPhasePlots()
{
    ModCalfactor calf;  //GetModCalfactor(const double &freq);
    modPhasePlot->ClearCurves();
    bool cellular = false;
    if(caltable->GetCalFileVersion() >3)
        cellular = true;
    std::vector<double> freqs = caltable->BuildFreqList(true, true, true, true, true, true, false, cellular);
    double *xdata = new double[freqs.size()];
    double *ydata = new double[freqs.size()];
    double *ydatabypass = new double[freqs.size()];
    double *ydataimbalance = new double[freqs.size()];
    double *ydataimbalancebypass = new double[freqs.size()];
    int sts;
    for(int i = 0; i<freqs.size(); i++)
    {
        calf = caltable->Mod.GetModCalfactor(freqs[i], sts);
        if(sts!=0)
            printf("	*******************************************************************\n");
        xdata[i] = freqs[i]/1e6;
        ydata[i] = calf.quadPhaseError;
        ydatabypass[i] = calf.quadPhaseErrorBypass;
        ydataimbalance[i] = calf.gainImbalance;
        ydataimbalancebypass[i] = calf.gainImbalanceBypass;

    }
    modPhasePlot->SetData(0, "Phase",  xdata, ydata,freqs.size());
    modPhasePlot->SetData(1, "Phase Bypass", xdata, ydatabypass,freqs.size());
    modPhasePlot->SetData(2, "Gain Imb" , xdata, ydataimbalance,freqs.size(), QwtPlot::yRight);
    modPhasePlot->SetData(3, "Gain Imb Bypass", xdata, ydataimbalancebypass,freqs.size(), QwtPlot::yRight);
    modPhaseZoomer->setZoomBase(false);


    printf("IQ SKEW 50MHz Filter = %fps\n", caltable->Mod.GetAvgIqSkew(false)/1e-12);
    printf("IQ SKEW Bypass Filter = %fps\n", caltable->Mod.GetAvgIqSkew(true)/1e-12);


    delete [] xdata;
    delete [] ydata;
    delete [] ydatabypass;
    delete [] ydataimbalance;
    delete [] ydataimbalancebypass;


}
void MainWin::BuildSourceVsDsaPlots()
{

    statusLabel->setText("BUILDING PLOTS...STAND BY!");
    QCoreApplication::processEvents();	//Why do I need to call this so many times?!?!?
    QCoreApplication::processEvents();
    QCoreApplication::processEvents();
    bool cellular = false;
    if(caltable->GetCalFileVersion() >3)
        cellular = true;

    sourceDsaPlot->ClearCurves();
    std::vector<double> freqs = caltable->BuildFreqList(true, true, true, true, true, true, false, cellular);
    // std::vector<double> freqs = caltable->BuildFreqList(true, false, false, false, false, false, false);
    //Setup the freq list
    listIndexToFreqMap.clear();
    freqIndexToPlotIndices.clear();
    //  printf("lists cleared\n");


    sourceFrequenciesList->clear();
    for(unsigned i=0; i<freqs.size(); i++)
    {
        int r, g,b;
        sourceDsaPlot->IndexToRgb(i, r, g, b);
        bool initIt = false;
        if(!sourceFrequenciesList->item(i))
        {
            new QListWidgetItem(tr(double_to_string(freqs[i]).c_str()),   sourceFrequenciesList);
            initIt = true;
        }

        QListWidgetItem *theitem = sourceFrequenciesList->item ( i) ;
        theitem->setForeground(QColor(r, g, b, 255));
        theitem->setFlags(theitem->flags()|Qt::ItemIsUserCheckable);
        if(initIt)
            theitem->setCheckState(Qt::Checked); // AND initialize check state

        listIndexToFreqMap[i] = freqs[i];
        freqIndexToPlotIndices.resize(i+1);


    }
    printf("add items\n");
#define SRC_NUM_DSA_SETTINGS 63
#define SRC_NUM_PATHS 4

    for(unsigned i = 0; i<freqs.size(); i++)
        freqIndexToPlotIndices[i].resize(SRC_NUM_PATHS);



    double *xdata = new double[SRC_NUM_DSA_SETTINGS];
    double *ydata = new double[SRC_NUM_DSA_SETTINGS];
    int sts;
    unsigned indexvalue = 0;
    unsigned long key = 0;
    double maxy, maxx, minx, miny;
    maxy = miny =  0.0;
    maxx = minx =  0.0;
    sourceDsaPlot ->SetYAxisLabel("Power [dBm]");
    for(unsigned path=0; path<4; path++)
    {

        for(unsigned i = 0; i<freqs.size(); i++)
            //for(unsigned i = 0; i<1; i++)
        {
            int count = 0;
            double initialValue = 0.0;
            bool first = true;
            for(double atten = 0.0; atten<=62.0; atten++)
            {

                double dsa1, dsa2;
                dsa1 = atten;
                dsa2 = 0.0;
                if(atten>31)
                {
                    dsa1 = 31.0;
                    dsa2 = atten-31;

                }
                key = caltable->Source.MakeRangeKey( (GainPath)path,dsa1, dsa2);
                ydata[count] = caltable->Source.GetCalfactor(freqs[i], key, sts);

                if(sourceDsaError->checkState())
                {
                    sourceDsaPlot ->SetYAxisLabel("Dsa Error [dB]");
                    if(first && ydata[count]!=0.0)
                    {
                        initialValue = ydata[count];
                        first=false;

                    }
                    if(ydata[count] != 0.0)
                    {
                        ydata[count]-=initialValue;
                        initialValue--;
                    }
                }
                xdata[count] = atten;
                if(xdata[count] > maxx)
                    maxx = xdata[count];

                if(ydata[count] > maxy)
                    maxy = ydata[count];

                if(xdata[count] < minx)
                    minx = xdata[count];

                if(ydata[count] < miny)
                    miny = ydata[count];
                count++;


            }
            sourceDsaPlot->SetData(indexvalue, xdata, ydata,SRC_NUM_DSA_SETTINGS);
            freqIndexToPlotIndices[i][path] = (indexvalue);
            indexvalue++;


        }
    }
    // printf("aboute to set axis\n");
    sourceDsaPlot->setAxisScale(QwtPlot::xBottom,minx,   maxx);
    sourceDsaPlot->setAxisScale(QwtPlot::yLeft,  miny, maxy);
    //magPlot->replot();
    //  printf("aboute to set zoom base\n");

    sourceDsaZoomer->setZoomBase(false);
    //phaseZoomer->setZoomBase(false);

    updateSrcDsaPlot();

    delete [] xdata;
    delete [] ydata;

    statusLabel->setText("");




}
void MainWin::BuildSourceVsFreqPlots()
{
    bool cellular = false;
    if(caltable->GetCalFileVersion() >3)
        cellular = true;

    sourcePlot->ClearCurves();
    std::vector<double> freqs = caltable->BuildFreqList(true, true, true, true, true, true, false, cellular);
    double *xdata = new double[freqs.size()];
    double *ydata = new double[freqs.size()];
    int sts;
    unsigned indexvalue = 0;
    unsigned long key = 0;
    double maxy, maxx, minx, miny;
    maxy = miny =  0.0;
    maxx = minx =  0.0;
    for(unsigned path=0; path<4; path++)
    {
        for(double atten = 0.0; atten<=62.0; atten++)
        {

            double dsa1, dsa2;
            dsa1 = atten;
            dsa2 = 0.0;
            if(atten>31)
            {
                dsa1 = 31.0;
                dsa2 = atten-31;

            }

            for(unsigned i = 0; i<freqs.size(); i++)
            {
                //unsigned long key = caltable->Source.MakeRangeKey( NH_THRU_GAIN,dsa1, dsa2);
                key = caltable->Source.MakeRangeKey( (GainPath)path,dsa1, dsa2);
                ydata[i] = caltable->Source.GetCalfactor(freqs[i], key, sts);
                xdata[i] = freqs[i]/1e6;
                if(xdata[i] > maxx)
                    maxx = xdata[i];

                if(ydata[i] > maxy)
                    maxy = ydata[i];

                if(xdata[i] < minx)
                    minx = xdata[i];

                if(ydata[i] < miny)
                    miny = ydata[i];

            }
            sourcePlot->SetData(indexvalue, xdata, ydata, freqs.size());
            keyToIndexMap[key]=indexvalue;
            indexvalue++;
            // qApp->processEvents(); //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTo update gui
        }
    }

//printf("min %f max %f \n", miny, maxy);

    sourcePlot->setAxisScale(QwtPlot::xBottom,minx,   maxx);
    sourcePlot->setAxisScale(QwtPlot::yLeft,  miny, maxy);
    //magPlot->replot();


    sourceZoomer->setZoomBase(false);
    //phaseZoomer->setZoomBase(false);

    updateSrcPlot();

    delete [] xdata;
    delete [] ydata;


}



std::string MainWin::unsigned_to_string(const unsigned &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return(thestr.str());
}
std::string MainWin::double_to_string(const double &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << std::left << std::fixed<<std::setprecision(10)<<value;
    return(thestr.str());
}



int MainWin::srcIdxToDsa(const int &idx, double &dsa1, double &dsa2)
{
    if(idx>62)
    {
        fprintf(stderr, "ERROR: Invalid idx in idxToDsa\n");
        dsa1 = 0.0;
        dsa2 = 0.0;
        return(-1);
    }
    dsa1 = (double)idx;
    dsa2 = 0.0;
    if(idx>31)
    {
        dsa1 = 31.0;
        dsa2 = (double) (idx-31);
    }

    return(0);

}
int MainWin::srcPathDsaToIndex(const GainPath &path, const double &dsa1, const double &dsa2)
{
    if(keyToIndexMap.count(caltable->Source.MakeRangeKey( path,dsa1, dsa2)))
    {
        return(keyToIndexMap[caltable->Source.MakeRangeKey( path,dsa1, dsa2)]);
    }
    fprintf(stderr, "ERROR: Path is missing from keToIndexMap!\n");
    return(0) ;
}
void MainWin::updateLJCSlider(int val)
{



    int blah = 31 -(int)((double)((double)val/100) * 32);
    printf("MOVED %i	%i\n", val, blah);
    blah = val;

    int numsettings = LJCSettings->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = LJCSettings->item(i);
        item->setCheckState(Qt::Unchecked);
    }


    QListWidgetItem *theitem = LJCSettings->item ( blah) ;



    theitem->setCheckState(Qt::Checked); // AND initialize check state
    LJCSettings->setCurrentItem(theitem);



}
void MainWin::updateIfDsaPlot()
{

    if(!IfDsaPort1->checkState())
        IfDsaPlot->ShowCurve(0, false);
    else
        IfDsaPlot->ShowCurve(0, true);

    if(!IfDsaPort2->checkState())
        IfDsaPlot->ShowCurve(1, false);
    else
        IfDsaPlot->ShowCurve(1, true);

    if(!IfDsaPort3->checkState())
        IfDsaPlot->ShowCurve(2, false);
    else
        IfDsaPlot->ShowCurve(2, true);

    if(!IfDsaPort4->checkState())
        IfDsaPlot->ShowCurve(3, false);
    else
        IfDsaPlot->ShowCurve(3, true);





}
void MainWin::updateRxPlot()
{
    int numitems = rxSettings->count();
    unsigned long plotkey = 0;


    QListWidgetItem *itemz;
    for(int i = 0; i<numitems; i++)
    {
        itemz = rxSettings->item(i);



        if(itemz->checkState() > Qt::Unchecked)
        {

            //THIS IS A DISASTER< CLEAN UP!~

            if(rxGG->checkState())
            {
                for(unsigned port = 0; port<4; port++)
                {
                    plotkey = (i)|(3<<6)|((port)<<8);  //port 1



                    if(port == 0)
                    {
                        if(rxPort1->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }

                    if(port == 1)
                    {
                        if(rxPort2->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                    if(port == 2)
                    {
                        if(rxPort3->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                    if(port == 3)
                    {
                        if(rxPort4->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                }
            } else   //Disable all GG plots
            {
                for(unsigned port = 0; port<4; port++)
                {
                    plotkey = (i)|(3<<6)|((port)<<8);  //port 1
                    if(rxKeyToIndexMap.count(plotkey))
                        rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);

                }


            }
            if(rxTT->checkState())
            {
                for(unsigned port = 0; port<4; port++)
                {
                    plotkey = (i)|(0<<6)|((port)<<8);  //port 1 //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT



                    if(port == 0)
                    {
                        if(rxPort1->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }

                    if(port == 1)
                    {
                        if(rxPort2->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                    if(port == 2)
                    {
                        if(rxPort3->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                    if(port == 3)
                    {
                        if(rxPort4->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                }






            } else   //Disable all TT plots
            {
                for(unsigned port = 0; port<4; port++)
                {
                    plotkey = (i)|(0<<6)|((port)<<8);  //port 1
                    if(rxKeyToIndexMap.count(plotkey))
                        rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);

                }


            }
            if(rxTG->checkState())
            {
                for(unsigned port = 0; port<4; port++)
                {
                    plotkey = (i)|(2<<6)|((port)<<8);  //port 1 //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT



                    if(port == 0)
                    {
                        if(rxPort1->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }

                    if(port == 1)
                    {
                        if(rxPort2->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                    if(port == 2)
                    {
                        if(rxPort3->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                    if(port == 3)
                    {
                        if(rxPort4->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                }






            } else   //Disable all TG plots
            {
                for(unsigned port = 0; port<4; port++)
                {
                    plotkey = (i)|(2<<6)|((port)<<8);  //port 1
                    if(rxKeyToIndexMap.count(plotkey))
                        rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);

                }


            }
            if(rxGT->checkState())
            {
                for(unsigned port = 0; port<4; port++)
                {
                    plotkey = (i)|(1<<6)|((port)<<8);  //port 1 //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT



                    if(port == 0)
                    {
                        if(rxPort1->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }

                    if(port == 1)
                    {
                        if(rxPort2->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                    if(port == 2)
                    {
                        if(rxPort3->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                    if(port == 3)
                    {
                        if(rxPort4->checkState())
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], true);
                        } else
                        {
                            if(rxKeyToIndexMap.count(plotkey))
                                rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);
                        }
                    }
                }






            } else   //Disable all TG plots
            {
                for(unsigned port = 0; port<4; port++)
                {
                    plotkey = (i)|(1<<6)|((port)<<8);  //port 1
                    if(rxKeyToIndexMap.count(plotkey))
                        rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);

                }


            }



        } else
        {

            for(unsigned port = 0; port<4; port++)
            {
                plotkey = (i)|(3<<6)|((port)<<8);
                if(rxKeyToIndexMap.count(plotkey))
                    rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);


                plotkey = (i)|(2<<6)|((port)<<8);
                if(rxKeyToIndexMap.count(plotkey))
                    rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);


                plotkey = (i)|(1<<6)|((port)<<8);
                if(rxKeyToIndexMap.count(plotkey))
                    rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);


                plotkey = (i)|(0<<6)|((port)<<8);
                if(rxKeyToIndexMap.count(plotkey))
                    rxPlot->ShowCurve(rxKeyToIndexMap[plotkey], false);





            }




        }




    }



}
void MainWin::updateIfFlatPlot()
{
    unsigned key200 = 0;
    unsigned key65 = 0;

    for(unsigned port=0; port<4; port++)
    {
        for(unsigned band = 1; band<=5; band++)
        {
            key200 = port<<3;
            key200 |= 0x20;
            key200 |= (band&0x7);
            key65 = port<<3;
            key65|= (band&0x7);

            bool bandEnabled = true;
            switch(band)
            {
            case(1):
                if(!(IfBand1->checkState()))
                    bandEnabled = false;
                break;
            case(2):
                if(!(IfBand2->checkState()))
                    bandEnabled = false;
                break;
            case(3):
                if(!(IfBand3->checkState()))
                    bandEnabled = false;
                break;
            case(4):
                if(!(IfBand4->checkState()))
                    bandEnabled = false;
                break;
            case(5):
                if(!(IfBand5->checkState()))
                    bandEnabled = false;
                break;

            default:
                bandEnabled = true;
            }

            if(IfFlatPortBandToIndex.count(key200) && IfFlatPortBandToIndex.count(key65))
            {
                unsigned indexvalue200 = IfFlatPortBandToIndex[key200];
                unsigned indexvalue65 = IfFlatPortBandToIndex[key65];
                switch(port)
                {
                case(0):
                    if(IfFlatPort1->checkState() && bandEnabled)
                    {
                        if(If200MHZ->checkState())
                            IfFlatPlot->ShowCurve(indexvalue200, true);
                        else
                            IfFlatPlot->ShowCurve(indexvalue200, false);

                        if(If65MHZ->checkState())
                            IfFlatPlot->ShowCurve(indexvalue65, true);
                        else
                            IfFlatPlot->ShowCurve(indexvalue65, false);


                    }
                    else
                    {
                        IfFlatPlot->ShowCurve(indexvalue200, false);
                        IfFlatPlot->ShowCurve(indexvalue65, false);

                    }
                    break;
                case(1):
                    if(IfFlatPort2->checkState()&& bandEnabled)
                    {   if(If200MHZ->checkState())
                            IfFlatPlot->ShowCurve(indexvalue200, true);
                        else
                            IfFlatPlot->ShowCurve(indexvalue200, false);

                        if(If65MHZ->checkState())
                            IfFlatPlot->ShowCurve(indexvalue65, true);
                        else
                            IfFlatPlot->ShowCurve(indexvalue65, false);
                    }
                    else
                    {
                        IfFlatPlot->ShowCurve(indexvalue200, false);
                        IfFlatPlot->ShowCurve(indexvalue65, false);
                    }
                    break;

                case(2):
                    if(IfFlatPort3->checkState()&& bandEnabled)
                    {
                        if(If200MHZ->checkState())
                            IfFlatPlot->ShowCurve(indexvalue200, true);
                        else
                            IfFlatPlot->ShowCurve(indexvalue200, false);

                        if(If65MHZ->checkState())
                            IfFlatPlot->ShowCurve(indexvalue65, true);
                        else
                            IfFlatPlot->ShowCurve(indexvalue65, false);

                    }
                    else
                    {
                        IfFlatPlot->ShowCurve(indexvalue200, false);
                        IfFlatPlot->ShowCurve(indexvalue65, false);

                    }

                    break;
                case(3):
                    if(IfFlatPort4->checkState()&& bandEnabled)
                    {
                        if(If200MHZ->checkState())
                            IfFlatPlot->ShowCurve(indexvalue200, true);
                        else
                            IfFlatPlot->ShowCurve(indexvalue200, false);

                        if(If65MHZ->checkState())
                            IfFlatPlot->ShowCurve(indexvalue65, true);
                        else
                            IfFlatPlot->ShowCurve(indexvalue65, false);

                    }
                    else
                    {
                        IfFlatPlot->ShowCurve(indexvalue200, false);
                        IfFlatPlot->ShowCurve(indexvalue65, false);

                    }

                    break;
                default:

                    break;
                }




            }






        }
    }



}
void MainWin::updateDsa3Plot()
{

    int numitems = dsa3Settings->count();

    QListWidgetItem *itemz;
    for(int i = 0; i<numitems; i++)
    {
        itemz = dsa3Settings->item(i);

        if(itemz->checkState() > Qt::Unchecked)
        {
            if(dsa3Port1->checkState())
                dsa3Plot->ShowCurve(i, true);
            else
                dsa3Plot->ShowCurve(i, false);

            if(dsa3Port2->checkState())
                dsa3Plot->ShowCurve(i+numitems, true);
            else
                dsa3Plot->ShowCurve(i+numitems, false);

            if(dsa3Port3->checkState())
                dsa3Plot->ShowCurve(i+(numitems*2), true);
            else
                dsa3Plot->ShowCurve(i+(numitems*2), false);

            if(dsa3Port4->checkState())
                dsa3Plot->ShowCurve(i+(numitems*3), true);
            else
                dsa3Plot->ShowCurve(i+(numitems*3), false);



        }
        else
        {
            dsa3Plot->ShowCurve(i, false);
            dsa3Plot->ShowCurve(i+(numitems), false);
            dsa3Plot->ShowCurve(i+(numitems*2), false);
            dsa3Plot->ShowCurve(i+(numitems*3), false);
        }




    }



}
void MainWin::updateSrcPlot()
{

    int numitems = dsaSettings->count();

    QListWidgetItem *itemz;
    for(int i = 0; i<numitems; i++)
    {
        itemz = dsaSettings->item(i);

        //make the key
        double dsa1, dsa2;
        srcIdxToDsa(i, dsa1, dsa2);
        int idxgg = srcPathDsaToIndex(NH_GAIN_GAIN, dsa1, dsa2);
        int idxtg = srcPathDsaToIndex(NH_THRU_GAIN, dsa1, dsa2);
        int idxgt = srcPathDsaToIndex(NH_GAIN_THRU, dsa1, dsa2);
        int idxtt = srcPathDsaToIndex(NH_THRU_THRU, dsa1, dsa2);


        if(itemz->checkState() > Qt::Unchecked)
        {
            if(sourceGainGain->checkState())
                sourcePlot->ShowCurve(idxgg, true);
            else
                sourcePlot->ShowCurve(idxgg, false);

            if(sourceGainThru->checkState())
                sourcePlot->ShowCurve(idxgt, true);
            else
                sourcePlot->ShowCurve(idxgt, false);

            if(sourceThruGain->checkState())
                sourcePlot->ShowCurve(idxtg, true);
            else
                sourcePlot->ShowCurve(idxtg, false);


            if(sourceThruThru->checkState())
                sourcePlot->ShowCurve(idxtt, true);
            else
                sourcePlot->ShowCurve(idxtt, false);



        }
        else
        {
            sourcePlot->ShowCurve(idxgg, false);
            sourcePlot->ShowCurve(idxgt, false);
            sourcePlot->ShowCurve(idxtg, false);
            sourcePlot->ShowCurve(idxtt, false);
        }

    } //numitems

}
void MainWin::updateSrcDsaPlot()
{

    int numitems = sourceFrequenciesList->count();

    QListWidgetItem *itemz;
    for(int i = 0; i<numitems; i++)
    {
        itemz = sourceFrequenciesList->item(i);


        if(itemz->checkState() > Qt::Unchecked)
        {
            if(sourceDsaGainGain->checkState())
                sourceDsaPlot->ShowCurve(freqIndexToPlotIndices[i][NH_GAIN_GAIN], true);
            else
                sourceDsaPlot->ShowCurve(freqIndexToPlotIndices[i][NH_GAIN_GAIN], false);

            if(sourceDsaGainThru->checkState())
                sourceDsaPlot->ShowCurve(freqIndexToPlotIndices[i][NH_GAIN_THRU], true);
            else
                sourceDsaPlot->ShowCurve(freqIndexToPlotIndices[i][NH_GAIN_THRU], false);

            if(sourceDsaThruGain->checkState())
                sourceDsaPlot->ShowCurve(freqIndexToPlotIndices[i][NH_THRU_GAIN], true);
            else
                sourceDsaPlot->ShowCurve(freqIndexToPlotIndices[i][NH_THRU_GAIN], false);


            if(sourceDsaThruThru->checkState())
                sourceDsaPlot->ShowCurve(freqIndexToPlotIndices[i][NH_THRU_THRU], true);
            else
                sourceDsaPlot->ShowCurve(freqIndexToPlotIndices[i][NH_THRU_THRU], false);



        }
        else
        {

            for(int j =0; j< freqIndexToPlotIndices[i].size(); j++)
            {
                sourceDsaPlot->ShowCurve( freqIndexToPlotIndices[i][j], false);
                //printf("disabling %i\n", j);
            }

        }

    } //numitems

}
void MainWin::freqListClicked(QListWidgetItem *item)
{

    updateSrcDsaPlot();

}

void MainWin::dsaSettingClicked(QListWidgetItem *item)
{

    // printf("ITEM CLICKED\n");

    updateSrcPlot();

}
void MainWin::srcDsaEnableAllFreqClicked()
{

    int numsettings = sourceFrequenciesList->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = sourceFrequenciesList->item(i);
        item->setCheckState(Qt::Checked);
        freqListClicked(item);

    }


}
void MainWin::enableAllDsa3Clicked()
{
    int numsettings = dsa3Settings->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = dsa3Settings->item(i);
        item->setCheckState(Qt::Checked);
    }
    updateDsa3Plot();


}
void MainWin::disableAllDsa3Clicked()
{
    int numsettings = dsa3Settings->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = dsa3Settings->item(i);
        item->setCheckState(Qt::Unchecked);
    }
    updateDsa3Plot();
}

void MainWin::enableAllRxClicked()
{
    int numsettings = rxSettings->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = rxSettings->item(i);
        item->setCheckState(Qt::Checked);
    }
    updateRxPlot();


}
void MainWin::disableAllRxClicked()
{
    int numsettings = rxSettings->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = rxSettings->item(i);
        item->setCheckState(Qt::Unchecked);
    }
    updateRxPlot();
}

void MainWin::srcDsaDisableAllFreqClicked()
{

    int numsettings = sourceFrequenciesList->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = sourceFrequenciesList->item(i);
        item->setCheckState(Qt::Unchecked);
        freqListClicked(item);

    }
    updateDsa3Plot();


}



void MainWin::srcEnableAllDsaClicked()
{
    printf("enable all clcked\n");

    int numsettings = dsaSettings->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = dsaSettings->item(i);
        item->setCheckState(Qt::Checked);
        dsaSettingClicked(item);

    }

}
void MainWin::srcDisableAllDsaClicked()
{
    printf("disable all clcked\n");

    int numsettings = dsaSettings->count();
    for(int i = 0; i<numsettings; i++)
    {
        QListWidgetItem *item = dsaSettings->item(i);
        item->setCheckState(Qt::Unchecked);
        dsaSettingClicked(item);

    }

}

void MainWin::srcGGCheked(bool enabled)
{
    updateSrcPlot();
}

void MainWin::srcTGCheked(bool enabled)
{
    updateSrcPlot();
}

void MainWin::srcGTCheked(bool enabled)
{
    updateSrcPlot();
}

void MainWin::srcTTCheked(bool enabled)
{
    updateSrcPlot();
}
void MainWin::srcDsaGGCheked(bool enabled)
{
    updateSrcDsaPlot();
}

void MainWin::srcDsaTGCheked(bool enabled)
{
    updateSrcDsaPlot();
}

void MainWin::srcDsaGTCheked(bool enabled)
{
    updateSrcDsaPlot();
}

void MainWin::srcDsaTTCheked(bool enabled)
{
    updateSrcDsaPlot();
}



void MainWin::showInfo(QString text)
{

#ifdef JAMES
    if ( text == QString::null )
    {
        if ( d_picker->rubberBand() )
            text = "Cursor Pos: Press left mouse button in plot region";
        else
            text = "Zoom: Press mouse button and drag";
    }
#endif
#ifndef QT_NO_STATUSBAR
#if QT_VERSION >= 0x040000
    statusBar()->showMessage(text);
#else
    statusBar()->message(text);
#endif
#endif
}

void MainWin::modMoved(const QPoint &pos)
{
    QString info;

    info.sprintf("Frequency = %gMHz    Phase = %g Deg    GainImbalance = %g",

                 modPhasePlot->invTransform(QwtPlot::xBottom, pos.x()),
                 modPhasePlot->invTransform(QwtPlot::yLeft, pos.y()),
                 modPhasePlot->invTransform(QwtPlot::yRight, pos.y())
                );
    infoLabel->setText(info);
    // showInfo(info);
}

void MainWin::selected(const QPolygon &)
{
    showInfo();
}
void MainWin::PlotMagData()
{


}

void MainWin::dcNullMoved(const QPoint &pos)
{
    QString info;

    info.sprintf("Frequency = %gMHz    DC Offset = %g milli-Volts",

                 dcNullPlot->invTransform(QwtPlot::xBottom, pos.x()),
                 dcNullPlot->invTransform(QwtPlot::yLeft, pos.y())

                );
    dcNullLabel->setText(info);
    // showInfo(info);
}

