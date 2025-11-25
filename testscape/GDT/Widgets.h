#ifndef WIDGET_H
#define WIDGET_H
#include <qcanvas.h>
#include <qpen.h>
#include <qnamespace.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qlineedit.h>


enum GDTPinType{
    GDT_PIN,
    GDT_CHAN,
    GDT_PINGROUP,
    GDT_INVALID
};
enum ComboColor{
    COMBO_BLUE,
    COMBO_PINK,
    COMBO_YELLOW,
    COMBO_INVALID
};
typedef struct{
    GDTPinType type;
    unsigned long num;
}GDTPinInfo;

enum RelayTypes{
   StartRight,
   StartLeft
};
/////////////////////////////////////////
class Relay{

public:
    Relay(int x, int y, char *,char *, RelayTypes,QCanvas * myCanvas);

int Relay::getLeftX(){return leftX;}
int Relay::getLeftY(){return leftY;}
int Relay::getRightX(){return rightX;}
int Relay::getRightY(){return rightY;}

//void makeRelay(int, int, char *, QCanvas *);

void closeRelay(void);
void openRelay(void);

protected:
    QCanvasLine *left;
    QCanvasLine *arm;
    QCanvasLine *right;
    QCanvas * myCanvas;
    int leftX, leftY;
    int rightX,rightY;
    int baseX,baseY;
    int openX, openY;
    int closeX,closeY;
    
};

/////////////////////////////////////////
class VLine{

public:
    VLine(int,int, int , int,char *, QCanvas * myCanvas);

int VLine::getTopX(){return topX;}
int VLine::getTopY(){return topY;}
int VLine::getBotX(){return botX;}
int VLine::getBotY(){return botY;}

protected:
    QCanvasLine *line;

    int topX, topY;
    int botX,botY;
    
};

/////////////////////////////////////////
class HLine{

public:
    HLine(int,int, int , int,char *, QCanvas * );

int HLine::getLeftX(){return leftX;}
int HLine::getLeftY(){return leftY;}
int HLine::getRightX(){return rightX;}
int HLine::getRightY(){return rightY;}

protected:
    QCanvasLine *line;

    int leftX, leftY;
    int rightX,rightY;
    
};

/////////////////////////////////////////
class JctPt{

 public:
    JctPt(int,int, int, char *, QCanvas * );

int JctPt::getX(){return startX;}
int JctPt::getY(){return startY;}

protected:
    QCanvasEllipse * myDot;

    int startX, startY;
};

/////////////////////////////////////////
class Amp{

 public:
    Amp(int,int ,int, char * aName, QCanvas * );

    int Amp::getInX(){return InX;}
    int Amp::getInY(){return InY;}
    int Amp::getOutX(){return OutX;}
    int Amp::getOutY(){return OutY;}

protected:
    int InX, InY, OutX, OutY;
    QCanvasLine * top, * bot, * end;
};

/////////////////////////////////////////
class AmpDiff{

 public:
    AmpDiff(int,int ,int, char * aName, QCanvas * );

    int AmpDiff::getInX(){return InX;}
    int AmpDiff::getInY(){return InY;}
    int AmpDiff::getOutPX(){return OutPX;}
    int AmpDiff::getOutPY(){return OutPY;}
    int AmpDiff::getOutNX(){return OutNX;}
    int AmpDiff::getOutNY(){return OutNY;}
    int AmpDiff::getOffX(){return OffX;}
    int AmpDiff::getOffY(){return OffY;}


protected:
    int InX, InY, OutPX, OutPY, OutNX, OutNY, OffX, OffY;
    QCanvasLine * top, * bot, * end;
};

/////////////////////////////////////////
class Dac{

 public:
    Dac(int,int, int, char *, QCanvas *);

    int getOutX(){return OutX;}
    int getOutY(){return OutY;}
    int getInX(){return InX;}
    int getInY(){return InY;}
    int getTopX(){return TopX;}
    int getTopY(){return TopY;}
    int getBotX(){return BotX;}
    int getBotY(){return BotY;}

 protected:
    int OutX, OutY;
    int InX, InY;
    int TopX, TopY;
    int BotX, BotY;
    QCanvasLine * top_angle, *top, *bot_angle, *bot, *end;
};

/////////////////////////////////////////
class TextBox{

 public:
    TextBox(int, int,char *,Qt::AlignmentFlags , QCanvas *);

int getInX(){return inX;}
int getInY(){return inY;}
int getOutX(){return outX;}
int getOutY(){return outY;}

 protected:
    int inX, inY, outX, outY;
    QCanvasRectangle * box;
};

/////////////////////////////////////////
class BigTextBox{

 public:
    BigTextBox(int, int,int ,int,char *,Qt::AlignmentFlags , QCanvas *);

int getRightX(){return RightX;}
int getTopY(){return TopY;}
int getLeftX(){return LeftX;}
int getBotY(){return BotY;}

 protected:
    int RightX, LeftX, TopY, BotY;
    QCanvasRectangle * box;
};

/////////////////////////////////////////
class ComboBox :public QObject
{
    Q_OBJECT

 public:
    ComboBox(int, int,int ,int,char *,Qt::AlignmentFlags , QCanvas *,QCanvasView *mv,
             int (*)(),void(*)(int),void(*)(int,GDTPinInfo),void(*)( char *,char *),void(*)(GDTPinInfo *),int(*)(GDTPinInfo));

int getRightX(){return RightX;}
int getTopY(){return TopY;}
int getLeftX(){return LeftX;}
int getBotY(){return BotY;}
int getMidY(){return ((BotY-TopY)/2+TopY);}
int getMidX(){return ((RightX-LeftX)/2+LeftX);}

 void appendToPullDown(char *s){strl->append(s);}
 void insertInPullDown(void){cb->insertStringList( *strl,0 );}
 void setIndex(int);

 void paintBoxGray();
 void paintBoxYellow();
 void paintTextBlack();
 void paintTextRed();
 void paintPink();

 void writeText (char *);
 void hideText(void){lE->hide();}

 public slots:
      void updateStatus(void){
          if(block_status)
              return;
          if(getPinInfo){
              (*getPinInfo)(&myGDTPinInfo);
              if(getPinStatus)
                  setIndex((*getPinStatus)(myGDTPinInfo));
	   }
	   else{   
              if(getStatus)
              setIndex((*getStatus)());
           }
      }
      void getComboClick(int x);
      void editChanged(const QString &);
      void validateEdit(void);

 protected:
    int RightX, LeftX, TopY, BotY;

    QCanvasRectangle * box;
    QComboBox *cb;
    QStringList* strl;
    QCanvas *mC;
    QLineEdit *lE;

    int(*getStatus)(void);
    int(*getPinStatus)(GDTPinInfo);
    void(*writeCmd)(int);
    void(*writeCmdPin)(int,GDTPinInfo);
    void (*validateText)(char *,char *);
    void(*getPinInfo)(GDTPinInfo *);

    GDTPinInfo myGDTPinInfo;
    int lastIndex;
    ComboColor currentColor[/*EV_MAX_POSSIBLE_PINS*/1024];
    bool block_status;


};


/////////////////////////////////////////
class Mux{

 public:
    Mux(int ,int, int, int, char * ,QCanvas *);
int getOutX(){return outX;}
int getOutY(){return outY;}
int getInX(int);
int getInY(int);
void drawInputLines(int);
 protected:
    int outX, outY;
    int inX[32], inY[32];
    int numInputs;
    int inputLineSize;

    QCanvas *myCanvas;
    QCanvasLine *inputLines[32];

    QCanvasLine *front;
    QCanvasLine *top;
    QCanvasLine *bot;
    QCanvasLine *back;
};

#endif
