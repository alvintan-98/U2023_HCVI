#ifndef _S2P_MAIN_H_
#define _S2P_MAIN_H_

#include <QtGui>
#include <qmainwindow.h>
#include <QPolygon>
#include "NhcPlot.h"
#include "DetectorCalfactor.h"


class QwtPlotZoomer;
class QwtPlotPicker;
class QwtPlotPanner;
class QwtLegend;



class MainWin : public QMainWindow
{
    Q_OBJECT

public:
    MainWin(QWidget *parent = 0);

private slots:
    void modMoved(const QPoint &);
    void dcNullMoved(const QPoint &);
    void selected(const QPolygon &);
    void dsaSettingClicked(QListWidgetItem *item);
    void srcEnableAllDsaClicked();
    void srcDisableAllDsaClicked();

    void srcGGCheked(bool enabled);
    void srcTGCheked(bool enabled);
    void srcGTCheked(bool enabled);
    void srcTTCheked(bool enabled);

    void srcDsaGGCheked(bool enabled);
    void srcDsaTGCheked(bool enabled);
    void srcDsaGTCheked(bool enabled);
    void srcDsaTTCheked(bool enabled);

    void freqListClicked(QListWidgetItem *item);
    void srcDsaEnableAllFreqClicked();
    void srcDsaDisableAllFreqClicked();
    
    void disableAllDsa3Clicked();
    void enableAllDsa3Clicked();
    
	void disableAllRxClicked();
    void enableAllRxClicked(); 
    

    void updateSrcPlot();
    void updateLJCSlider(int val);
    void updateSrcDsaPlot();
    void updateDsa3Plot();
    void updateRxPlot();
    void updateIfFlatPlot();
    void updateIfDsaPlot();
    void loadFile();
    void buildLimits();
    
    void DisplayDigitizerStuff();
	void DisplayAwgStuff();
	
	void BuildIfDsaPlots();
	void BuildSourceVsDsaPlots();
	
	void BuildModulatorDcNullPlots();
	
	void BuildLjcPlots();


private:
    void showInfo(QString text = QString::null);


    void PlotMagData();

    double *xdata ;
    double *ydata;
    double *ydata2;

    Plot *magPlot;
    Plot *phasePlot;

    QwtPlotZoomer *magZoomer;
    QwtPlotZoomer *phaseZoomer;

    NightHawkCalTable *caltable;
    
    QLabel *statusLabel;

    //Stuff on the general Tab
    QWidget *pageGeneral;
    QLabel *unitInfo;
    QLabel *awgInfo;
    QLabel *ledInfo;
    QLabel *baseboardInfo;
    QLabel *sourceInfo;
    QLabel *femInfo;
    QLabel *synthInfo;
    QLabel *digInfo;
    QLabel *instrumentTemp;
    QLabel *calVersion;
    QLabel *calGenerator;
    QLabel *calDMM;
    QLabel *calDuration;
    QLabel *calStart;
    
    //Digitizer tab
    QWidget *pageDigitizer;
    QLabel  *digChannelLabel;
    QLabel 	*offsetDacGain;
    QLabel	*offsetDacIntercept;
    QLabel 	*offsetDacGainHiz;
    QLabel	*offsetDacInterceptHiz;
    QLabel	*offsetDacInterceptCode;
    QLabel  *offsetDacInterceptCodeHiz;
    QLabel	*offsetDacCodePerVolt;
    QLabel  *offsetDacCodePerVoltHiz;
    QLabel 	*digPathGain;
    QLabel 	*digPathGainHiz;
    QComboBox *digGainComboBox;
    
    //AWG Tab
    QWidget *pageAwg;
    QTextEdit *awgText;
 


    //Stuff on the sourceVs freq tab
    QWidget *pageSource;
    QwtPlotZoomer *sourceZoomer;
    Plot *sourcePlot;
    QwtPlotPicker *sourcePicker;
    QwtPlotPanner *sourcePanner;
    QCheckBox *sourceGainGain;
    QCheckBox *sourceGainThru;
    QCheckBox *sourceThruGain;
    QCheckBox *sourceThruThru;

    QListWidget *dsaSettings;

    QPushButton *enableAllDsa;
    QPushButton *disableAllDsa;

    QMap<unsigned long, unsigned long> keyToIndexMap;



    //Stuff on the source vs dsa tab
    QWidget *pageSourceDsa;
    QwtPlotZoomer *sourceDsaZoomer;
    Plot *sourceDsaPlot;
    QwtPlotPicker *sourceDsaPicker;
    QwtPlotPanner *sourceDsaPanner;
    QCheckBox *sourceDsaGainGain;
    QCheckBox *sourceDsaGainThru;
    QCheckBox *sourceDsaThruGain;
    QCheckBox *sourceDsaThruThru;
    QCheckBox *sourceDsaError;
    QListWidget *sourceFrequenciesList;
    QPushButton *enableAllFreq;
    QPushButton *disableAllFreq;
    QMap<int , double> listIndexToFreqMap;
    QVector< QVector<int> > freqIndexToPlotIndices;
    
    
    //Stuff on the MaxPoutDsa1 tab
    QWidget *pageMaxPoutDsa1;
    QwtPlotZoomer *dsa1Zoomer;
    Plot *dsa1Plot;
    QwtPlotPicker *dsa1Picker;
    QwtPlotPanner *dsa1Panner;

    //Stuff on the modulator tab
    QWidget *pageModulator;
    QwtPlotZoomer *modPhaseZoomer;
    Plot *modPhasePlot;
    QwtPlotPicker *modPhasePicker;
    QwtPlotPanner *modPhasePanner;
    QLabel *infoLabel;
    QwtLegend *legend;
    
    //Stuff on the DC NULL tab
    QWidget *pageDcNull;
    QwtPlotZoomer *dcNullZoomer;
    Plot *dcNullPlot;
    QwtPlotPicker *dcNullPicker;
    QwtPlotPanner *dcNullPanner;
    QLabel *dcNullLabel;
    QwtLegend *dcNullLegend;
     
    
     //Stuff on the DSA3 vs freq
    QWidget *pageDSA3;
    QwtPlotZoomer *dsa3Zoomer;
    Plot *dsa3Plot;
    QwtPlotPicker *dsa3Picker;
    QwtPlotPanner *dsa3Panner;
    QCheckBox *dsa3Port1;
    QCheckBox *dsa3Port2;
    QCheckBox *dsa3Port3;
    QCheckBox *dsa3Port4;
 

    QListWidget *dsa3Settings;

    QPushButton *enableAllDsa3;
    QPushButton *disableAllDsa3;
    
    
    //Stuff on the RX vs freq
    QWidget *pageRX;
    QwtPlotZoomer *rxZoomer;
    Plot *rxPlot;
    QwtPlotPicker *rxPicker;
    QwtPlotPanner *rxPanner;
    QCheckBox *rxPort1;
    QCheckBox *rxPort2;
    QCheckBox *rxPort3;
    QCheckBox *rxPort4;
 
	QCheckBox *rxGG;
    QCheckBox *rxGT;
    QCheckBox *rxTG;
    QCheckBox *rxTT;
 

    QListWidget *rxSettings;

    QPushButton *enableAllRX;
    QPushButton *disableAllRX;
    
    QMap<unsigned long, unsigned long> rxKeyToIndexMap;
    
    
     //Stuff on the RX IF Flatness tab
    QWidget *pageIfFlat;
    QwtPlotZoomer *IfFlatZoomer;
    Plot *IfFlatPlot;
    QwtPlotPicker *IfFlatPicker;
    QwtPlotPanner *IfFlatPanner;
    QCheckBox *IfFlatPort1;
    QCheckBox *IfFlatPort2;
    QCheckBox *IfFlatPort3;
    QCheckBox *IfFlatPort4;
    
    QCheckBox *If200MHZ;
    QCheckBox *If65MHZ;
    
    QCheckBox *IfBand1;
    QCheckBox *IfBand2;
    QCheckBox *IfBand3;
    QCheckBox *IfBand4;
    QCheckBox *IfBand5;
 
    
    QMap<unsigned , unsigned> IfFlatPortBandToIndex;
    
     //Stuff on the LJC vs freq
    QWidget *pageLJC;
    QwtPlotZoomer *LJCZoomer;
    Plot *LJCPlot;
    QwtPlotPicker *LJCPicker;
    QwtPlotPanner *LJCPanner;
    
    QSlider *LJCSlider;
 
 

    QListWidget *LJCSettings;

    QPushButton *enableAllLJC;
    QPushButton *disableAllLJC;
    
    QMap<unsigned long, unsigned long> LJCDsaToIndexMap;
    
    
    
    //RX IF DSA tab
    QWidget *pageIfDsa;
    QwtPlotZoomer *IfDsaZoomer;
    Plot *IfDsaPlot;
    QwtPlotPicker *IfDsaPicker;
    QwtPlotPanner *IfDsaPanner;
    QCheckBox *IfDsaPort1;
    QCheckBox *IfDsaPort2;
    QCheckBox *IfDsaPort3;
    QCheckBox *IfDsaPort4;
    QCheckBox *IfDsaErrCheckBox;
 

    ////////////////////////
    void BuildSourceVsFreqPlots();
    
    void BuildModulatorPhasePlots();
    void BuildDsa3Plots();
    void BuildRxPlots();
	void BuildRxIfFlatnessPlots();
	
	void BuildMinDsa1Plots();
	



    std::string double_to_string(const double &value);
    std::string unsigned_to_string(const unsigned &value);

    int srcIdxToDsa(const int &idx, double &dsa1, double &dsa2);
    int srcPathDsaToIndex(const GainPath &path, const double &dsa1, const double &dsa2);

};


#endif
