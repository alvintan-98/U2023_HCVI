#include <qcanvas.h>
#include <qpen.h>
#include <qpainter.h>
#include "Widgets.h"


Relay::Relay(int x, int y, char * knum, char * name,RelayTypes rt,QCanvas * mc){

    if(rt==StartLeft)
        x+=60;
    rightX=x;
    rightY=y;
    leftX=x-60;
    leftY=y;

    myCanvas=mc;
    left=new QCanvasLine (mc);
    arm=new QCanvasLine (mc);
    right=new QCanvasLine (mc);
    
    QColor blue;
    QPen* pen=new QPen ();


    left->setPen(QPen(QColor(0,0,0xff), 2) );
    left->setPoints(x-60,y,x-40,y );
    left->show();

    baseX=x-40;
    baseY=y;
    openX=x-20;
    openY=y-10;
    closeX=x-20;
    closeY=y;
    arm->setPen(QPen(QColor( 0xff, 0x66,0x33),2));
//    arm->setPoints(x-30,y,x-20,y-10 );
//    arm->show();
    openRelay();

    QFont f1;
    f1.setPointSize(8);

    if(knum){
        QCanvasText* kn=new QCanvasText (knum, mc);
//        kn->setColor(0xff,0x66,0x33);
        kn->setFont(f1);
        kn->move(x-30,y);
        kn->show();
    }

    right->setPen(QPen(QColor(0,0,0xff), 2) );
    right->setPoints(x-20,y,x,y );
    right->show();

    QFont fo;
    fo.setPointSize(10);

    if(name){
        QCanvasText* kname=new QCanvasText (name, mc);
        kname->setColor(blue);
        kname->setFont(fo);
        kname->move(x,y-10);
        kname->show();
    }
}
void Relay::openRelay(void)
{
    arm->setPoints(baseX,baseY,openX,openY );
    arm->setPen(QPen(QColor(0,0,0xff), 2) );    
    arm->show();
//    myCanvas->update();
//    printf("Openrelay\n");
}
void Relay::closeRelay(void)
{
    arm->setPoints(baseX,baseY,closeX,closeY );
    arm->setPen(QPen(QColor( 0xff, 0x66,0x33),2));
    arm->show();
//    myCanvas->update();
//    printf("Closerelay\n");
}

VLine::VLine(int id,int startX, int startY, int endY,char * lnum,QCanvas * mc){

    topX=botX=startX;
    topY=(startY<endY)?startY:endY;
    botY=(startY<endY)?endY:startY;

    line=new QCanvasLine (mc);
    
    QColor red;
    QPen pen(red,2);

    line->setPen(pen);
    line->setPoints(startX,startY,startX,endY );
    line->show();

    QFont f1;
    f1.setPointSize(8);

    if(lnum&&id){
        QCanvasText* ln=new QCanvasText (lnum, mc);
        ln->setColor(red);
        ln->setFont(f1);
        int dy=(startY-endY)/2;
        ln->move(startX+5,(dy + endY-5));
        ln->show();
    }

}

HLine::HLine(int id,int startX, int startY, int endX,char * lnum,QCanvas * mc){

    leftY=rightY=startY;
    leftX=(startX<endX)?startX:endX;
    rightX=(startX<endX)?endX:startX;

    line=new QCanvasLine (mc);
    
    QColor red;
    QPen pen(red,2);

    line->setPen(pen);
    line->setPoints(startX,startY,endX,startY );
    line->show();

    QFont f1;
    f1.setPointSize(8);

    if(lnum&&id){
        QCanvasText* ln=new QCanvasText (lnum, mc);
        ln->setColor(red);
        ln->setFont(f1);
        int dx=(startX-endX)/2;
        ln->move(dx+endX,startY);
        ln->show();
    }

}

JctPt::JctPt(int id,int x, int y, char * jName,QCanvas * mc)
{
    myDot=new QCanvasEllipse (5,5,mc);
    
    myDot->setBrush(Qt::black);
    myDot->move(x,y);
    myDot->show();

    startX=x;
    startY=y;
    
    QFont f1;
    f1.setPointSize(8);

    QColor red;
    QPen pen(red,2);

    if(jName&&id){
        QCanvasText* jn=new QCanvasText (jName, mc);
        jn->setColor(red);
        jn->setFont(f1);
        jn->move(x+3,y-10);
        jn->show();
    }
}

Amp::Amp(int id,int startX, int startY, char * aName, QCanvas * mc)
{
    QColor red;
    QPen pen(red,2);

    top=new QCanvasLine (mc);
    bot=new QCanvasLine (mc);
    end=new QCanvasLine (mc);

    top->setPen(pen);
    top->setPoints(startX,startY, startX-40,startY-20);
    top->show();

    bot->setPen(pen);
    bot->setPoints(startX,startY, startX-40,startY+20);
    bot->show();

    end->setPen(pen);
    end->setPoints(startX-40,startY-20, startX-40,startY+20);
    end->show();

    InX=startX-40;
    InY=startY;
    OutX=startX;
    OutY=startY;

    QFont f1;
    f1.setPointSize(8);


    if(aName&&id){
        QCanvasText* an=new QCanvasText (aName, mc);
        an->setColor(red);
        an->setFont(f1);
        an->move(startX-30,startY-5);
        an->show();
    }
}

AmpDiff::AmpDiff(int id,int startX, int startY, char * aName, QCanvas * mc)
{
    QColor red;
    QPen pen(red,2);

    top=new QCanvasLine (mc);
    bot=new QCanvasLine (mc);
    end=new QCanvasLine (mc);

    top->setPen(pen);
    top->setPoints(startX,startY, startX-40,startY-20);
    top->show();

    bot->setPen(pen);
    bot->setPoints(startX,startY, startX-40,startY+20);
    bot->show();

    end->setPen(pen);
    end->setPoints(startX-40,startY-20, startX-40,startY+20);
    end->show();

    InX=startX-40;
    InY=startY;
    OutPX=startX-20;
    OutPY=startY-10;
    OutNX=startX-20;
    OutNY=startY+10;
    OffX=startX-30;
    OffY=startY+15;

    QFont f1;
    f1.setPointSize(8);


    if(aName&&id){
        QCanvasText* an=new QCanvasText (aName, mc);
        an->setColor(red);
        an->setFont(f1);
        an->move(startX-30,startY-5);
        an->show();
    }
}

Dac::Dac(int id,int startX, int startY, char * dName,QCanvas * mc)
{
    QColor red;
    QPen pen(red,2);

    top_angle=new QCanvasLine (mc);
    top=new QCanvasLine (mc);
    bot_angle=new QCanvasLine (mc);
    bot=new QCanvasLine (mc);
    end=new QCanvasLine (mc);
        
    top_angle->setPen(pen);
    top->setPen(pen);
    bot_angle->setPen(pen);
    bot->setPen(pen);
    end->setPen(pen);

    top_angle->setPoints(startX,startY, startX-20, startY-20);
    bot_angle->setPoints(startX,startY, startX-20, startY+20);
    top->setPoints(startX-20,startY-20, startX-40, startY-20);
    bot->setPoints(startX-20,startY+20, startX-40, startY+20);
    end->setPoints(startX-40,startY-20, startX-40, startY+20);

    top_angle->show();
    top->show();
    bot_angle->show();
    bot->show();
    end->show();
    
    OutX=startX;
    OutY=startY;
    InX=startX-40;
    InY=startY;
    TopX=startX-30;
    TopY=startY-20;
    BotX=startX-30;
    BotY=startY+20;

    QFont f1;
    f1.setPointSize(8);


    if(dName&&id){
        QCanvasText* dn=new QCanvasText (dName, mc);
        dn->setColor(red);
        dn->setFont(f1);
        dn->move(startX-30,startY-5);
        dn->show();
    }
}

TextBox::TextBox(int startX, int startY, char * text,Qt::AlignmentFlags af, QCanvas * mc)
{

int xSize,ySize;
int rX, rY;
int tX, tY;

    QColor red;
    QPen pen(red,2);

    QCanvasText* dn=new QCanvasText (text, mc);
    dn->setColor(red);
    dn->move(startX,startY);

    QRect mr(dn->boundingRect());

    xSize=mr.right()-mr.left()+10;
    ySize=mr.bottom()-mr.top()+10;

    if( af==Qt::AlignLeft){
        rX=startX-(xSize/2);
        inX=startX;
        outX=inX+xSize;
    }
    else{
        rX=startX-xSize;
        inX=rX;
        outX=startX;
    }

    inY=outY=startY;

    rY=startY-(ySize/2);
    tX=rX+5;
    tY=rY+5;

    dn->move(tX,tY);
    dn->show();

    box=new QCanvasRectangle(rX,rY,xSize,ySize,mc);
    box->setPen(pen);
    box->show();


}

BigTextBox::BigTextBox(int startX, int startY, int xSize, int ySize, char * text,Qt::AlignmentFlags af, QCanvas * mc)
{

int rX, rY;
int tX, tY;

    QColor red;
    QPen pen(red,2);

    if(af&Qt::AlignHorizontal_Mask&Qt::AlignLeft)
        rX=startX;
    else if(af&Qt::AlignHorizontal_Mask&Qt::AlignRight)
        rX=startX-xSize;
    else //Must be align center
        rX=startX-(xSize/2);

    if(af&Qt::AlignVertical_Mask&Qt::AlignTop)
        rY=startY;
    else if(af&Qt::AlignVertical_Mask&Qt::AlignBottom)
        rY=startY-ySize;
    else //Must be align center
        rY=startY-(ySize/2);

    QCanvasText* dn=new QCanvasText (text, mc);
    dn->setColor(red);
    dn->move(startX,startY);

    QRect mr(dn->boundingRect());

    tX=xSize-(mr.right()-mr.left());
    tX/=2;
    tX+=rX;
    tY=ySize-(mr.bottom()-mr.top());
    tY/=2;
    tY+=rY;


    dn->move(tX,tY);
    dn->show();

    box=new QCanvasRectangle(rX,rY,xSize,ySize,mc);
    box->setPen(pen);
    box->show();

    RightX=rX+xSize;
    LeftX=rX;
    TopY=rY;
    BotY=rY+ySize;

}

ComboBox::ComboBox(int startX, int startY, int xSize, int ySize, char * text,Qt::AlignmentFlags af, QCanvas * mc,QCanvasView *mv,
                   int (*hwStatus)(),void(*wCmdToHdwr)(int),void(*wCmdToPin)(int,GDTPinInfo),void(*validate)(char *,char *),void(*pinInfo)(GDTPinInfo *),
                   int (*pStatus)(GDTPinInfo))
{

int rX, rY;
int tX, tY;
int newIndex;

    block_status=false;

    getStatus=hwStatus;
    writeCmd=wCmdToHdwr;
    writeCmdPin=wCmdToPin;
    validateText=validate;
    getPinInfo=pinInfo;
    getPinStatus=pStatus;
    
    myGDTPinInfo.type=GDT_INVALID;

    lastIndex=-1;
    mC=mc;

    QColor redd;
    QPen pen(redd,2);

    if(af&Qt::AlignHorizontal_Mask&Qt::AlignLeft)
        rX=startX;
    else if(af&Qt::AlignHorizontal_Mask&Qt::AlignRight)
        rX=startX-xSize;
    else //Must be align center
        rX=startX-(xSize/2);

    if(af&Qt::AlignVertical_Mask&Qt::AlignTop)
        rY=startY;
    else if(af&Qt::AlignVertical_Mask&Qt::AlignBottom)
        rY=startY-ySize;
    else //Must be align center
        rY=startY-(ySize/2);

    box=new QCanvasRectangle(rX,rY,xSize,ySize,mc);
    box->setBrush(QColor(0x00,0xdd,0x00));
    box->show();


    RightX=rX+xSize;
    LeftX=rX;
    TopY=rY;
    BotY=rY+ySize;


    QCanvasText*lb=new QCanvasText (text,mc);
    lb->setColor(QColor(0x66,0x33,0x66));
    lb->move(LeftX+10,TopY);
    lb->show();

    cb=new QComboBox (true,mv, "My Combo Box");
    strl=new QStringList();
    cb->resize(xSize,30);
    cb->move(LeftX,TopY+20);
    if(getPinInfo)//Need to do this before paintYellow 
        (*getPinInfo)(&myGDTPinInfo);
    paintBoxYellow();
//    cb->setPaletteBackgroundColor(QColor(0xff,0xff,0));
//    cb->show();

    if(wCmdToHdwr||writeCmdPin)
        QObject::connect(cb, SIGNAL(activated(int)), this, SLOT(getComboClick(int)));

    lE=new QLineEdit (mv, "My Line editor");
    lE->resize(xSize,20);
    lE->move(LeftX,TopY+60);
    lE->setPaletteBackgroundColor(QColor(0xff,0xff,0xff));
    lE->hide();


    QObject::connect(lE, SIGNAL(textChanged(const QString &)),this, SLOT(editChanged(const QString &)));
    QObject::connect(lE, SIGNAL(returnPressed(void)),this, SLOT(validateEdit(void)));
}
void ComboBox::validateEdit(void)
{
char buf[100],ebuf[100];

    QString str=lE->displayText();
    strcpy(buf,str.ascii());
    if(validateText)
    {
        (*validateText)(buf,ebuf);
        if (!strcmp(ebuf,"OK"))
            lE->setPaletteBackgroundColor(QColor(0xff,0xff,0xff));
        else
        {
            strcat(buf,ebuf);
            lE->clear();
            lE->setText(QString(buf));
            lE->show();
        }

    }

}
void ComboBox::editChanged(const QString & str)
{
    //Could be changed because we sent it new data.
    //Only want to know when user modified it.
    if(lE->isModified()){
        lE->setPaletteBackgroundColor(QColor(0xcc,0x99,0xff));//Purple
        lE->clearModified();
}
}
void ComboBox::writeText(char * buf)
{
    lE->setText(QString(buf));
    lE->show();
}
void ComboBox::paintBoxGray(void)
{
    cb->setPaletteBackgroundColor(QColor(0xee,0xee,0xee));
//    cb->setPaletteForegroundColor(QColor(0xaa,0x00,0x00));
    cb->show();
    mC->setAllChanged();
    mC->update();
}
void ComboBox::paintTextBlack(void)
{

    cb->setPaletteForegroundColor(QColor(0x00,0x00,0x00));
    cb->show();
    mC->setAllChanged();
    mC->update();
}
void ComboBox::paintTextRed(void)
{

    cb->setPaletteForegroundColor(QColor(0xaa,0x00,0x00));
//    cb->setPaletteForegroundColor(QColor(0x66,0x00,0x33));
    cb->show();
    mC->setAllChanged();
    mC->update();
}
void ComboBox::paintBoxYellow(void)
{
    cb->setPaletteBackgroundColor(QColor(0xff,0xff,0));
//    cb->setPaletteForegroundColor(QColor(0xaa,0x00,0x00));
    cb->show();
    mC->setAllChanged();
    mC->update();
}
void ComboBox::setIndex(int index)
{
    if(index>=0)
    {
        lastIndex=index;
        cb->setCurrentItem(index);
    }
        
}
void ComboBox::getComboClick(int x)
{
    block_status=true;
    printf("IN getComboClick, x=%d lastIndex=%d\n",x,lastIndex);
    if(x==lastIndex)
        return;
    lastIndex=x;
//    paintBoxGray();
    if(writeCmd)
        (*writeCmd)(x);
    else if(writeCmdPin){
        if(getPinInfo){
            (*getPinInfo)(&myGDTPinInfo);
            (*writeCmdPin)(x,myGDTPinInfo);
        }
    }
    block_status=false;
    updateStatus();
//    if(getStatus)
//        setIndex((*getStatus)());
}


Mux::Mux(int id,int nInputs, int startX, int startY, char * mName,QCanvas *mc)
{
    int ft,fb,bt,bb;
    int i;

    myCanvas=mc;

    QColor red;
    QPen pen(red,2);

    fb=(nInputs*10)-10;
    bb=fb+20;
    ft=-1*fb;
    bt=-1*bb;
    fb+=startY;
    ft+=startY;
    bb+=startY;
    bt+=startY;

    front=new QCanvasLine (mc);
    top=new QCanvasLine (mc);
    bot=new QCanvasLine (mc);
    back=new QCanvasLine (mc);

    front->setPen(pen);
    top->setPen(pen);
    bot->setPen(pen);
    back->setPen(pen);

    front->setPoints(startX,ft,startX,fb);
    top->setPoints(startX-40,bt,startX,ft);
    bot->setPoints(startX-40,bb,startX,fb);
    back->setPoints(startX-40,bt,startX-40,bb);

    front->show();
    top->show();
    bot->show();
    back->show();
    QFont f1;
    f1.setPointSize(8);


    if(mName&&id){
        QCanvasText* mn=new QCanvasText (mName, mc);
        mn->setColor(red);
        mn->setFont(f1);
        mn->move(startX-30,startY-5);
        mn->show();
    }

    outX=startX;
    outY=startY;

    for(i=0; i<nInputs; i++)
    {
        inX[i]=startX-40;
        inY[i]=ft+(i*20);
        inputLines[i]=NULL;
    }
    numInputs=nInputs;
}
int Mux::getInX(int inNum){
    
    if(inNum<=numInputs)
        return inX[inNum-1];
    else
        return 0;
}
int Mux::getInY(int inNum){
    
    if(inNum<=numInputs)
        return inY[inNum-1];
    else
        return 0;
}

void Mux::drawInputLines(int length)
{
int i;

    QColor red;
    QPen pen(red,2);
    for(i=0; i<numInputs; i++)
    {
        if(!inputLines[i])
            inputLines[i]=new QCanvasLine (myCanvas);
        inputLines[i]->setPen(pen);
        inputLines[i]->setPoints(inX[i],inY[i],inX[i]-length,inY[i]);
        inputLines[i]->show();
        inX[i]-=length;
    }

}

