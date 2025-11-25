#include <qwt_math.h>
#include <qwt_scale_engine.h>
#include <qwt_symbol.h>
#include <qwt_plot_grid.h>
#include <qwt_plot_marker.h>
#include <qwt_plot_curve.h>
#include <qwt_legend.h>
#include <qwt_text.h>
//#include "cplx.h"
#include "NhcPlot.h"



#include <stdio.h>

static unsigned char colormapz[32*3] = {
    255,0,0,
    255,127,0,
    255,255,0,
    128,255,0,
    0,255,0,
    0,255,127,
    0,255,255,
    0,127,255,
    0,0,255,
    255,0,255,
    255,0,127,
    255,215,0,
    255,20,147,
    84,255,159,
    140,140,140,
    255,228,225,
    0,0,128,
    128,0,0,
    0,128,0,
    0,128,128,
    128,128,0,
    128,0,128,
    0,0,205,
    173,255,47,
    255,140,0,
    255,228,196,
    255,99,71,
    131,111,255,
    202,255,112,
    173,216,230,
    0,255,127,
    255,222,173
};


Plot::Plot(QWidget *parent):QwtPlot(parent)
{
    setAutoReplot(false);

    // setTitle("Frequency Response of a Second-Order System");

    //setCanvasBackground(QColor(Qt::darkBlue));
    setCanvasBackground(QColor(Qt::black));

    // legend
    // QwtLegend *legend = new QwtLegend;
    //legend->setFrameStyle(QFrame::Box|QFrame::Sunken);
    //legend->setFrameStyle(QFrame::NoFrame);
    //insertLegend(legend, QwtPlot::RightLegend);

    // grid
    QwtPlotGrid *grid = new QwtPlotGrid;
    grid->enableXMin(true);
    grid->setMajorPen(QPen(QColor(192, 192, 192, 100), 0, Qt::SolidLine));
    grid->setMinorPen(QPen(QColor(192, 192, 192, 100), 0 , Qt::SolidLine));
    //grid->setRenderHint(QwtPlotItem::RenderAntialiased);
    grid->attach(this);

    // axes
    // enableAxis(QwtPlot::yRight);
    QwtText mytext("Frequency [MHz]");
    mytext.setColor(QColor(Qt::black));
    setAxisTitle(QwtPlot::xBottom, mytext);
    mytext.setText("Amplitude [dB]");
    setAxisTitle(QwtPlot::yLeft, mytext);
    // setAxisTitle(QwtPlot::yRight, "Phase [deg]");

    setAxisMaxMajor(QwtPlot::xBottom, 6);
    setAxisMaxMinor(QwtPlot::xBottom, 10);
    setAxisScaleEngine(QwtPlot::xBottom, new QwtLinearScaleEngine);//, new QwtLog10ScaleEngine);

    // curves
    dataCurve = new QwtPlotCurve();
    dataCurve->setRenderHint(QwtPlotItem::RenderAntialiased);

    QPen mypen(Qt::yellow);
    mypen.setWidth(2);
    dataCurve->setPen(mypen);
    dataCurve->setYAxis(QwtPlot::yLeft);
    dataCurve->attach(this);

    //// marker
    //d_mrk1 = new QwtPlotMarker();
    //d_mrk1->setValue(0.0, 0.0);
    //d_mrk1->setLineStyle(QwtPlotMarker::VLine);
    //d_mrk1->setLabelAlignment(Qt::AlignRight | Qt::AlignBottom);
    //d_mrk1->setLinePen(QPen(Qt::green, 0, Qt::DashDotLine));
    //d_mrk1->attach(this);

    //d_mrk2 = new QwtPlotMarker();
    //d_mrk2->setLineStyle(QwtPlotMarker::HLine);
    //d_mrk2->setLabelAlignment(Qt::AlignRight | Qt::AlignBottom);
    //d_mrk2->setLinePen(QPen(QColor(200,150,0), 0, Qt::DashDotLine));
    //d_mrk2->setSymbol( QwtSymbol(QwtSymbol::Diamond,
    //QColor(Qt::yellow), QColor(Qt::green), QSize(7,7)));
    //d_mrk2->attach(this);

    //  setDamp(0.0);

    setAutoReplot(true);
}
void Plot::EnableRightAxis()
{

    enableAxis(QwtPlot::yRight);

}
void Plot::ShowCurve(int curveIndex, bool show)
{
    if(curveIndex>dataCurves.size()-1)
    {
        fprintf(stderr, "Error, invalid curve index\n");
        return;

    }
    if(!show)
        dataCurves[curveIndex]->hide();
    else
        dataCurves[curveIndex]->show();
}
void Plot::IndexToRgb(const int &idx, int &r, int &g, int &b)
{
    unsigned idxvalue = idx;
    idxvalue%=32;
    idxvalue*=3;
    r = colormapz[idxvalue];
    g = colormapz[idxvalue +1 ];
    b = colormapz[idxvalue + 2];


}
void Plot::ClearCurves()
{

    for(int i=0; i<dataCurves.size(); i++)
    {
        dataCurves[i]->detach();
        delete dataCurves[i];


    }
    dataCurves.clear();


}
void Plot::SetData(unsigned curveNumber, QString label, double *xdata, double *ydata, unsigned long nelm,  int leftOrRightYaxis)
{
    unsigned long numcurves = dataCurves.size();
   // printf("Num Curves = %lu\n", numcurves);
    if(numcurves<curveNumber+1)
    {

       // printf("Addr = %p\n", &dataCurves);
       // printf("Num curves is less than curve Num %u\n", curveNumber);
        dataCurves.resize(curveNumber+1);
      //  printf("Addr resize = %p\n", &dataCurves);
        for(unsigned i = numcurves; i<=curveNumber; i++)
        {

         //   printf("	Adding curve\n");
            dataCurves[i] = new QwtPlotCurve(label);
            dataCurves[i]->setRenderHint(QwtPlotItem::RenderAntialiased);

            QPen mypen(Qt::yellow);
            mypen.setWidth(2);


            int red, green ,blue;
            IndexToRgb((curveNumber)%63, red, green, blue);

            //printf("red %i	green %i blue %i\n", red, green, blue);
            QColor zeColor = QColor(red,green, blue, 255);
            
            
            zeColor = colorz.getColor     ( DARK_BGND, curveNumber);
            
            
            mypen.setColor(zeColor);



            dataCurves[i]->setPen(mypen);
            dataCurves[i]->setYAxis(leftOrRightYaxis);
            dataCurves[i]->setLegendAttribute( QwtPlotCurve::LegendShowLine );
            dataCurves[i]->attach(this);

        }

    }
    //setAutoReplot(false);
    //dataCurve->setData(xdata, ydata,nelm);
    //printf("going to add data\n");
    dataCurves[curveNumber]->setSamples(xdata, ydata,nelm);
    //setAutoReplot(true);

    replot();



}


void Plot::SetData(unsigned curveNumber, double *xdata, double *ydata, unsigned long nelm, int leftOrRightYaxis)
{
    SetData(curveNumber,"",  xdata,  ydata,  nelm,  leftOrRightYaxis );


}
void Plot::SetYAxisLabel(QString label,  int leftOrRightYaxis)
{

    QwtText mytext(label);
    mytext.setColor(QColor(Qt::black));
    setAxisTitle(leftOrRightYaxis, mytext);

}
void Plot::SetXAxisLabel(QString label)
{
    QwtText mytext(label);
    mytext.setColor(QColor(Qt::black));
    setAxisTitle(QwtPlot::xBottom, mytext);



}
