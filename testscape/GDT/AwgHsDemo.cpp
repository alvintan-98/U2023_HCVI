//#include <varargs.h>
//#include <pthread.h>

#include <qcanvas.h>
#include <qapplication.h>
#include <qpen.h>
#include <qstring.h>
#include <qfont.h>
#include <qnamespace.h>
#include <qcombobox.h>
#include <qtimer.h>
#include <qobject.h>
#include <qpushbutton.h>

#include "AwgHsIntf.h"
#include "Widgets.h"
#include "AwgHsDemo.h"
#include "GDTShared.h"


char tester_name[1024]="junk";
int slot=-1;
int chan=-1;


extern int wrapper_init (char *,  char *);
void get_args (int argc, char **argv);
bool streq_nc (char *str1, char *str2);
void print_help(void);

QCanvasView *myView;
QCanvas * mC;

int main (int argc, char * argv[])
{

int temp;
int i;
int outRelaysX=1100;
int topRelayY=100;
int id=0;


////////////Get Arg's///////

    get_args(argc,argv);
    if(!strcmp(tester_name,"junk"))
    {
        printf("ERROR: Tester name not specified\n");
        print_help();
        return -1;
    }
    if(slot ==-1)
    {
        printf("ERROR: Slot not specified\n");
        print_help();
        return -1;
    }
    if(chan ==-1)
    {
        printf("ERROR: Chan not specified\n");
        print_help();
        return -1;
    }

///////////Connect up to tester and init

    if(wrapper_init("/opt/ltx/ltx_os",tester_name)==-1){
        printf("Problems connecting up to tester.......ABORTING\n");
        return -1;
    }

    getAwgHsStoredState();

//////////////Init QT
    QApplication a (argc, argv);
    QWidget my(NULL,"My Widget",0);
    QCanvas myCanvas(1200,1000);
    mC=&myCanvas;
    myCanvas.setName("AWGHS Block Diagram");
    QCanvasText myTextItem("AWGHS Block Diagram", &myCanvas);
    myTextItem.move(10,10);
    myTextItem.show();

    QColor red;
    QPen pen(red,2);
    myView =new QCanvasView(&myCanvas);
    a.setMainWidget(myView);
    myView->show();

    QPushButton *reset=new QPushButton(myView,"Reset state");

    reset->move(10,200);
    reset->setText((QString) "Reset State");
    reset->show();

    QTimer *timer = new QTimer( myView );
 
////////////Get Pins associated with AWGHS
    ComboBox cb10(10,40,100,100,"AWGHS PINS",
                 (Qt::AlignmentFlags)(Qt::AlignTop|Qt::AlignLeft),&myCanvas,myView,
                  NULL,&writeNewPin,NULL,NULL,NULL,NULL);

    QObject::connect( timer, SIGNAL(timeout()), &cb10, SLOT(updateStatus()) );

    PopulatePinCombo(&cb10);
    InitChans();
    writeNewPin(0);
    cb10.setIndex(0);
/////////////Create output relays 
    Relay k2(outRelaysX,topRelayY+20,"K2","User Coax",StartRight, &myCanvas);
    Relay k1(k2.getLeftX(),topRelayY,"K1","",StartRight,&myCanvas); 
    HLine L1(id,k1.getRightX(),k1.getRightY(),outRelaysX,"L1",&myCanvas);//Extend K1 to right edge
    QCanvasText SysCoaxtext("System Coax", &myCanvas);
    SysCoaxtext.move(outRelaysX,topRelayY-10);
    SysCoaxtext.show();

    VLine l2(id,k1.getRightX(),k1.getRightY(),k2.getLeftY(),"L2",&myCanvas);//Connect K1 & K2
    JctPt j1(id,k1.getRightX(),k1.getRightY(),"J1",&myCanvas);

//Add remaining output relays
    Relay k3(outRelaysX,topRelayY+50,"K3","Analog 2",StartRight, &myCanvas);
    Relay k5(outRelaysX,topRelayY+70,"K5","DUTa+",StartRight, &myCanvas);
    Relay k8(outRelaysX,topRelayY+90,"K8","DUTb +",StartRight, &myCanvas);

    Relay k4(outRelaysX,topRelayY+120,"K4","Analog 4",StartRight, &myCanvas);

    Relay k6(outRelaysX,topRelayY+140,"K6","DUTa-",StartRight, &myCanvas);

    Relay k9(outRelaysX,topRelayY+160,"K9","DUTb -",StartRight, &myCanvas);

    outputRelays[0]=&k1;
    outputRelays[1]=&k2;
    outputRelays[2]=&k3;
    outputRelays[3]=&k4;
    outputRelays[4]=&k5;
    outputRelays[5]=&k6;
    outputRelays[6]=&k8;
    outputRelays[7]=&k9;

//////////Add + Amp with connections to relays
    Amp a1(id,outRelaysX-150,k5.getLeftY(),"A1", &myCanvas);

    HLine l14(id,k1.getLeftX(),k1.getLeftY(),a1.getInX()-20,"L14",&myCanvas);// Connect input of Amp + to K1
    VLine l15(id,a1.getInX()-20,k1.getLeftY(),a1.getInY(),"L15",&myCanvas);
    JctPt j5(id,a1.getInX()-20,a1.getInY(),"J5",&myCanvas);

    HLine l6(id,a1.getOutX(),a1.getOutY(),k5.getLeftX(),"L6",&myCanvas);//Amp + out to DUTa +
    JctPt j2(id,k5.getLeftX()-25,k5.getLeftY(),"J2",&myCanvas);
    VLine l9(id,j2.getX(),k3.getLeftY(),k8.getLeftY(),"L9",&myCanvas);//Anaolg 2 to DUTb +
    HLine l7(id,j2.getX(),k8.getLeftY(),k8.getLeftX(),"L7",&myCanvas);//Extend Analog 2 left end
    HLine l8(id,j2.getX(),k3.getLeftY(),k3.getLeftX(),"L8",&myCanvas);//extend DUTb + left end

////////Add - Amp with connections to relays
    Amp a2(id,a1.getOutX(),k6.getLeftY(),"A2", &myCanvas);
    HLine l13(id,a2.getOutX(),a2.getOutY(),k9.getLeftX(),"L13",&myCanvas);  //Amp - out to DUTb -
    JctPt j3(id,k6.getLeftX()-25,a2.getOutY(),"J3",&myCanvas);                          //Jct 1/2 way between A2 & K9
    HLine l11(id,k4.getLeftX(), k4.getLeftY(),j3.getX(),"L11",&myCanvas);   //Extend Analog 4 left end
    HLine l12(id,k9.getLeftX(), k9.getLeftY(),j3.getX(),"L12",&myCanvas);   //Extend DUTa - left end
    VLine l10(id,l11.getLeftX(),l11.getLeftY(),k9.getLeftY(),"L10",&myCanvas);//Join Analog 4 and Dutb -

/////////Dual Amp
    temp=(a2.getOutY()-a1.getOutY())/2+a1.getOutY();
    AmpDiff ad1(id,a1.getOutX()-80,temp,"AD1",&myCanvas);

    VLine l16(id,ad1.getOutPX(), ad1.getOutPY(),a1.getInY(),"L16",&myCanvas);//Draw lines to A1 input
    HLine l17(id,ad1.getOutPX(), a1.getInY(), a1.getInX(),"L17",&myCanvas);

    VLine l18(id,ad1.getOutNX(), ad1.getOutNY(),a2.getInY(),"L18",&myCanvas);//Draw lines to A2 input
    HLine l19(id,ad1.getOutNX(), a2.getInY(), a2.getInX(),"L19",&myCanvas);

////Ref Dac and 
    ComboBox cb3(ad1.getOffX(),ad1.getInY()+75,120,100,"REFERENCE",(Qt::AlignmentFlags)(Qt::AlignHCenter|Qt::AlignTop),
                 &myCanvas,myView,&getReferenceStatus,&writeNewReference,NULL,&validateReference,NULL,NULL);

    QObject::connect( timer, SIGNAL(timeout()), &cb3, SLOT(updateStatus()) );

    PopulateReferenceCombo(&cb3);
    cb3.setIndex(getReferenceStatus());

    VLine l3(id,ad1.getOffX(),ad1.getOffY(),cb3.getTopY(),"L3",&myCanvas);

////Range
    ComboBox cb2(ad1.getInX()-75,ad1.getInY(),100,100,"RANGE",(Qt::AlignmentFlags)(Qt::AlignVCenter|Qt::AlignRight),
                 &myCanvas,myView,NULL,NULL,&writeNewRange,NULL,&getCurrentPin,&getRangeStatus);

    QObject::connect( timer, SIGNAL(timeout()), &cb2, SLOT(updateStatus()) );

    PopulateRangeCombo(&cb2);
    cb2.updateStatus();
//    cb2.setIndex(getRangeStatus());

//////Filter
    ComboBox cb1(cb2.getLeftX()-75,cb2.getMidY(),100,100,"FILTER",
                 (Qt::AlignmentFlags)(Qt::AlignVCenter|Qt::AlignRight),&myCanvas,myView,
                  NULL/*&getFilterStatus*/,NULL,&writePinNewFilter,NULL,&getCurrentPin,&getFilterPinStatus);

    QObject::connect( timer, SIGNAL(timeout()), &cb1, SLOT(updateStatus()) );

    HLine l23(id,ad1.getInX(),ad1.getInY(),cb2.getRightX(),"L23",&myCanvas);    
    HLine l24(id,cb2.getLeftX(),ad1.getInY(),cb1.getRightX(),"L24",&myCanvas);

    PopulateFilterCombo(&cb1);

    cb1.updateStatus(); 
//    cb1.setIndex(getFilterStatus());

///////Output connection
    ComboBox cb4(k9.getLeftX(),k9.getLeftY()+75,120,100,"OUTPUT CONN",
                 (Qt::AlignmentFlags)(Qt::AlignHCenter|Qt::AlignTop),
                 &myCanvas,myView,NULL,NULL,&writeNewConnection,NULL,&getCurrentPin,&getConnectStatus);

    QObject::connect( timer, SIGNAL(timeout()), &cb4, SLOT(updateStatus()) );
    PopulateConnectCombo(&cb4);

    cb4.updateStatus(); 
//    cb4.setIndex(getConnectStatus());

////DAC and Memory////////////////////////////////////////////////////////////////

    Dac d2(id,cb1.getLeftX()-40,cb1.getMidY(),"D2",&myCanvas);


    QCanvasText D_off("  Gain", &myCanvas);
    D_off.move(d2.getBotX(),d2.getBotY());
    D_off.show();

////4 Input MUX (sample rate)
    
    ComboBox cb5(d2.getTopX(),d2.getTopY()-75,120,100,"CLK SOURCE",
                 (Qt::AlignmentFlags)(Qt::AlignHCenter|Qt::AlignBottom),
                 &myCanvas,myView,&getClkSrcStatus,&writeClkSel,NULL,NULL,NULL,NULL);

    QObject::connect( timer, SIGNAL(timeout()), &cb5, SLOT(updateStatus()) );
    PopulateClkSrcCombo(&cb5);
    cb5.setIndex(getClkSrcStatus());
    VLine l4(id,d2.getTopX(),d2.getTopY(),cb5.getBotY(),"L4",&myCanvas);

    HLine l5(id,d2.getOutX(),d2.getOutY(),cb1.getLeftX(),"L5",&myCanvas);

    ComboBox cb6(cb5.getLeftX()-50,cb5.getMidY(),120,100,"CLK REF",
                 (Qt::AlignmentFlags)(Qt::AlignVCenter|Qt::AlignRight),
                 &myCanvas,myView,NULL,NULL,&writeClkRef,NULL,&getCurrentPin,&getClkRefStatus);
    QObject::connect( timer, SIGNAL(timeout()), &cb6, SLOT(updateStatus()) );
    PopulateClkRefCombo(&cb6);
    
    cb6.updateStatus();
//    cb6.setIndex(getClkRefStatus());

    HLine l60(id,cb6.getRightX(),cb6.getMidY(),cb5.getLeftX(),"L60",&myCanvas);
    VLine l61(id,d2.getTopX(),d2.getTopY(),cb5.getBotY(),"L61",&myCanvas);

    HLine l62(id,d2.getOutX(),d2.getOutY(),cb1.getLeftX(),"L62",&myCanvas);

/////MEMORY
    BigTextBox bt2(d2.getInX()-75,d2.getInY(),125,75,"PATTERN MEMORY",
                   (Qt::AlignmentFlags)(Qt::AlignVCenter|Qt::AlignRight),&myCanvas);

    HLine l65(id,d2.getInX(),d2.getInY(),bt2.getRightX(),"L65",&myCanvas); 

#ifdef BOB
    ComboBox cb7(d2.getInX()-50,bt2.getBotY()+50,120,100,"DONE OUT",
                 (Qt::AlignmentFlags)(Qt::AlignTop|Qt::AlignLeft),
                  &myCanvas,myView,NULL,NULL,NULL,NULL,NULL,NULL);
 
       
    cb7.appendToPullDown("NONE");
    cb7.appendToPullDown("SYNC 1");
    cb7.appendToPullDown("SYNC 2");
    cb7.appendToPullDown("SYNC 3");
    cb7.appendToPullDown("SYNC 4");
    cb7.appendToPullDown("SYNC 5");
    cb7.appendToPullDown("SYNC 6");
    cb7.appendToPullDown("SYNC 7");
    cb7.appendToPullDown("SYNC 8");
    cb7.insertInPullDown();

    QCanvasText mbt("DONE", &myCanvas);
    mbt.move(cb7.getLeftX()-60,cb7.getMidY()-20);
    mbt.show();

    HLine l70(id,cb7.getLeftX(),cb7.getMidY(),cb7.getLeftX()-75,"L70",&myCanvas);
    VLine l71(id,l70.getLeftX(),l70.getLeftY(),bt2.getBotY(),"L71",&myCanvas);


    ComboBox cb8(cb7.getLeftX(),cb7.getTopY()+150,120,100,"MARKER OUT",
                 (Qt::AlignmentFlags)(Qt::AlignTop|Qt::AlignLeft),
                  &myCanvas,myView,NULL,NULL,NULL,NULL,NULL,NULL);
 
    cb8.appendToPullDown("NONE");
    cb8.appendToPullDown("SYNC 1");
    cb8.appendToPullDown("SYNC 2");
    cb8.appendToPullDown("SYNC 3");
    cb8.appendToPullDown("SYNC 4");
    cb8.appendToPullDown("SYNC 5");
    cb8.appendToPullDown("SYNC 6");
    cb8.appendToPullDown("SYNC 7");
    cb8.appendToPullDown("SYNC 8");
    cb8.insertInPullDown();

    QCanvasText dbt("MARKER OUT", &myCanvas);
    dbt.move(cb8.getLeftX()-110,cb8.getMidY()-20);
    dbt.show();

    HLine l72(id,cb8.getLeftX(),cb8.getMidY(),cb8.getLeftX()-125,"L72",&myCanvas);
    VLine l73(id,l72.getLeftX(),l72.getLeftY()+75,bt2.getBotY(),"L73",&myCanvas);
    JctPt j16(id,l72.getLeftX(),l72.getLeftY(),"J16",&myCanvas);
    HLine l80(id,l73.getBotX(),l73.getBotY(),cb8.getRightX(),"L80",&myCanvas);

    QCanvasText m_d("TO DUT", &myCanvas);
    m_d.move(l80.getRightX(),l80.getRightY()-20);
    m_d.show();

//#ifdef Bob
    QCanvasText m_c1("Pattern", &myCanvas);
    m_c1.move(bt2.getLeftX()-120,bt2.getTopY()+10);
    m_c1.show();
    HLine l74(id,bt2.getLeftX(),bt2.getTopY()+20,bt2.getLeftX()-40,"L74",&myCanvas);


    QCanvasText m_c2("StartAdd", &myCanvas);
    m_c2.move(bt2.getLeftX()-120,bt2.getTopY()+30);
    m_c2.show();
    HLine l75(id,bt2.getLeftX(),bt2.getTopY()+40,bt2.getLeftX()-40,"L75",&myCanvas);

    QCanvasText m_c3("Offset", &myCanvas);
    m_c3.move(bt2.getLeftX()-120,bt2.getTopY()+50);
    m_c3.show();
    HLine l76(id,bt2.getLeftX(),bt2.getTopY()+60,bt2.getLeftX()-40,"L76",&myCanvas);

    QCanvasText m_c4("Loop count", &myCanvas);
    m_c4.move(bt2.getLeftX()-120,bt2.getTopY()+70);
    m_c4.show();
    HLine l77(id,bt2.getLeftX(),bt2.getTopY()+80,bt2.getLeftX()-40,"L77",&myCanvas);

    QCanvasText m_c5("Mode", &myCanvas);
    m_c5.move(bt2.getLeftX()-120,bt2.getTopY()+90);
    m_c5.show();
    HLine l79(id,bt2.getLeftX(),bt2.getTopY()+100,bt2.getLeftX()-40,"L79",&myCanvas);
#endif
    timer->start( 500, FALSE ); // 2 seconds single-shot timer

    return a.exec();

}


void get_args (int argc, char **argv)
    {           
    bool    help=false;
    int    str_len;

        
    for (argv++; --argc; argv++)
    {
        str_len = strlen(*argv);

        if      (streq_nc (*argv, "-t"   )) {
            argv++; 
            argc--;
            strcpy (tester_name, *argv); 
            }
        else if (streq_nc (*argv, "-slot"  )) {
            argv++;
            argc--;
            slot=strtol(*argv, NULL,10);
        }
        else if (streq_nc (*argv, "-chan"   )) {
            argv++;
            argc--;
            chan=strtol(*argv, NULL,10);
        }
        else if (streq_nc (*argv, "-dpins"  )) SharedPinMapData::SetDebug();
        else if (streq_nc (*argv, "-help"  )) help=true;
        else if (streq_nc (*argv, "-h"  )) help=true;
        else
            help=true;
    }

    if (help)
        print_help();
}

char lower (char c)
    {
    return isupper(c) ? tolower(c) : c;
    }

bool streq_nc (char *str1, char *str2)
{
    while (*str1 && (lower(*str1) == lower(*str2)))
    {
        str1++;
        str2++; 
    };
    return ((lower(*str1) == lower(*str2)) ? true : false) ;
}

void print_help(void)
{
    printf ("Usage:  -t tester_name -slot slot -chan chan(0 based)\n"); 
    printf ("        -help or -h This message\n");
    printf ("        -dpins Turn on Pin debugging messages");
}
