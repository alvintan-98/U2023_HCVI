#ifndef _S2P_PLOT_H_
#define _S2P_PLOT_H_

#include <qwt_plot.h>
#include <qwt_plot_zoomer.h>
#include <qwt_plot_panner.h>
#include "qt_plot_colors.h"


class QwtPlotCurve;
class QwtPlotMarker;

class Zoomer: public QwtPlotZoomer
{
public:

    Zoomer( int xAxis, int yAxis, QWidget *canvas ):
        QwtPlotZoomer( xAxis, yAxis, canvas )
    {
        setTrackerMode( QwtPicker::AlwaysOff );
        setRubberBand( QwtPicker::NoRubberBand );

        // RightButton: zoom out by 1
        // Ctrl+RightButton: zoom out to full size

        setMousePattern( QwtEventPattern::MouseSelect2,
                         Qt::RightButton, Qt::ControlModifier );
        setMousePattern( QwtEventPattern::MouseSelect3,
                         Qt::RightButton );
    }
};


class Plot: public QwtPlot
{
    Q_OBJECT
public:
    Plot(QWidget *parent);
    void SetYAxisLabel(QString label,  int leftOrRightYaxis=QwtPlot::yLeft);
    void SetXAxisLabel(QString label);
    void ShowCurve(int curveIndex, bool show);

    void ClearCurves();
    void EnableRightAxis();

public slots:
 
    void SetData(unsigned curveNumber, double *xdata, double *ydata, unsigned long nelm,  int leftOrRightYaxis=QwtPlot::yLeft);
    void SetData(unsigned curveNumber, QString label, double *xdata, double *ydata, unsigned long nelm,  int leftOrRightYaxis=QwtPlot::yLeft);

    void IndexToRgb(const int &idx, int &r, int &g, int &b);

private:
    void showData(double *frequency, double *amplitude,
                  double *phase, int count);
    void showPeak(double freq, double amplitude);
    void show3dB(double freq);

    QwtPlotCurve *dataCurve;
    QVector<QwtPlotCurve*> dataCurves;
    
    QTraceColor colorz;

    
};

#endif

