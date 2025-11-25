/****************************************************************************
** ui.h extension file, included from the uic-generated form implementation.
**
** If you wish to add, delete or rename functions or slots use
** Qt Designer which will update this file, preserving your code. Create an
** init() function in place of a constructor, and a destroy() function in
** place of a destructor.
*****************************************************************************/
#include "mainform.h"
#include <stdlib.h>
#include <math.h>
#include "qtextedit.h"
#include "qthread.h"
#include <qmutex.h>
#include <qmessagebox.h> 
#include <qstatusbar.h> 
#include <qprogressbar.h> 
#include <qpalette.h> 
#include "qfiledialog.h"
#include "hssbox.h"
#include <qevent.h> 
#include <qapplication.h> 
#include <qtextstream.h> 

#define NUM_TAG "NUMERIC"
#define BIG_TAG "BIGBOX"
#define ALP_TAG "ALPHABETIC"
#define ECO_TAG "ECHO_ON"
#define ECF_TAG "ECHO_OFF"
#define LOG_TAG "LOG_FILE"
#define COM_TAG ";"

#define BIG_MODE 0
#define NUM_MODE 1
#define ALP_MODE 2

#ifdef WIN32
#define endl_c "\r\n"
#else
#define endl_c "\n"
#endif

unsigned int m_register;
int m_fmt;
int m_reg;
unsigned int m_pin;
char m_name[256];
unsigned int m_NameC;
unsigned int m_NumC;
unsigned int m_BigC;
unsigned int m_NameCL;
unsigned int m_NumCL;
unsigned int m_BigCL;
bool  m_seqOn;
QString sdir;
QString loadPath;

#define SEQ_MAX_LEN 4096
#define PLAY_DONE_EVENT 65500
#define FILE_OPEN_EVENT 65501

typedef struct {
	char s_io[2];
	char s_fmt[5];
	char s_reg[4];
	char s_pin[5];
	char s_data[9];
} SequnceNum;

typedef struct {
	char s_io[2];
	char s_name[255];
	char s_pin[5];
	char s_data[9];
} SequnceName;

typedef struct {
	char s_io[2];
	char s_cage[3];
	char s_slot[3];
	char s_offset[5];
	char s_data[9];
} SequnceBig;

SequnceNum  seqListNum[SEQ_MAX_LEN];
SequnceName seqListName[SEQ_MAX_LEN];
SequnceBig seqListBig[SEQ_MAX_LEN];

SequnceNum  seqListNumL[SEQ_MAX_LEN];
SequnceName seqListNameL[SEQ_MAX_LEN];
SequnceBig seqListBigL[SEQ_MAX_LEN];
bool seqRead, seqWrite;
unsigned long seqAddr;
unsigned long seqData;
QString seqLog= "";

MainForm *mForm;
QLabel *sLabel;
QProgressBar *pBar;

hssbox *hbox;
hssbox *bbox;
bool hbox_err;
bool bbox_err;
char err[256];

static void Peek(QTextStream *logStream)
{
	if (hbox_err) {
		seqLog = "Address: 0x" + QString::number(seqAddr,16) + " Read: EMULATION";
	} else {
		hbox->peek   (seqAddr, seqData);
		seqLog = "Address: 0x" + QString::number(seqAddr,16) + "  Read: 0x" + QString::number(seqData,16);
	}
	if (logStream)
		if (logStream->device()) {
			*logStream << seqLog << endl_c ;
				}
}

static void Poke ()
{
	if (hbox_err) {
		seqLog = "Address: 0x" + QString::number(seqAddr,16) + " Write: EMULATION";
	} else {
		hbox->poke   (seqAddr, seqData);
		seqLog = "Address: 0x" + QString::number(seqAddr,16) + "  Write: 0x"
											+ QString::number(seqData,16);
	}
}


static void Peek(const unsigned long addr, unsigned long &data)
{
	if (hbox_err) {
		sLabel->setText("Address: 0x" + QString::number(addr,16) + " Read: EMULATION");
		data = 0;
	} else {
		hbox->peek   (addr, data);
		sLabel->setText("Address: 0x" + QString::number(addr,16) + "  Read: 0x" + QString::number(data,16));
	}
}

static void Poke (const unsigned long addr, const unsigned long data)
{
	if (hbox_err) {
		sLabel->setText("Address: 0x" + QString::number(addr,16) + " Write: EMULATION");
	} else {
		hbox->poke   (addr, data);
		sLabel->setText("Address: 0x" + QString::number(addr,16) + "  Write: 0x"
											+ QString::number(data,16));
	}
}

//class for playing a loaded sequence
class PlayThread : public QThread
{
public:
    PlayThread(QObject *r);
    void stop();
    void run();
	void rest( unsigned long mstime );

private:
    QObject *receiver;
    QMutex mutex;
    bool done;
	QFile *logFile;;
	QTextStream *logStream;
	QFile *inFile;;
	QTextStream *stream;
};

//receiver - ppfxform in this case
PlayThread::PlayThread(QObject *r)
    : receiver(r),done(FALSE)
{
	logFile = NULL;
	logStream = NULL;
}

void PlayThread::rest( unsigned long mstime )
{
	if (mstime > 10000) {
		sleep(mstime/1000);
	} else {
		msleep(mstime);
	}
}

//external signal to stop the thread
void PlayThread::stop()
{
	mutex.lock();
    done = TRUE;
	if (logFile){
		logFile->close();
		delete logFile;
		logFile = NULL;
	}
	if (inFile){
		inFile->close();
		delete inFile;
		inFile = NULL;
	}
	mutex.unlock();
/*
	if (logStream){
		delete logStream;
		logStream = NULL;
	}
*/
}

void PlayThread::run()
{
	int i,n,p_fmt;
	unsigned int p_reg, p_pin, p_cage, p_slot;
	double p_format;
	char * stopscan;
	unsigned long addr, l_data, data, p_offset, mstime;
	unsigned short p_data;
	bool ok;

	if (!loadPath.isEmpty()) {
		inFile = new QFile(loadPath);
		inFile->open( IO_ReadOnly );
		stream = new QTextStream(inFile);
	}

	done = FALSE;
	mstime = ((ppfxForm *)receiver)->timeBox->value();
	while (true) {
		//write loop
		if (seqWrite) {
			rest(mstime);
			mutex.lock();
			if (done) {
				mutex.unlock();
				break;
			}
			mutex.unlock();
			Poke ();
		}
		//read loop
		if (seqRead) {
			rest(mstime);
			mutex.lock();
			if (done) {
				mutex.unlock();
				break;
			}
			mutex.unlock();
			Peek (NULL);
		}


		if ((!seqRead) && (!seqWrite) ) {
			char buff[256];
			sprintf(buff,"%s",loadPath.ascii());
			QString line;
			int mode = NUM_MODE;
			bool echo = true;
			while ( !stream->atEnd() ) {
				mutex.lock();
				if (done) {
					mutex.unlock();
					break;
				}
				mutex.unlock();

				//pause
				if (mstime > 10000)
					rest(mstime);
				else
					sleep(mstime/1000);

				line = stream->readLine(); // line of text excluding '\n'
				//printf( "%3d: %s\n", i++, line.latin1() );
				sprintf(buff,"%s",line.ascii());
				if (echo && logStream)
					*logStream << line << endl_c;

				int cm = line.find(COM_TAG);
				if (cm != -1) {
					line.truncate(cm); //cut off any comments
				}
				line = line.simplifyWhiteSpace();
				if (line.isEmpty()) continue;
				sprintf(buff,"%s",line.ascii());
				if (line.find(NUM_TAG) >= 0) {
					mode = NUM_MODE;
				} else if (line.find(BIG_TAG) >= 0) {
					mode = BIG_MODE;
				} else if (line.find(ALP_TAG) >= 0) {
					mode = ALP_MODE;
				} else if (line.find(ECO_TAG) >= 0) {
					echo = true;
				} else if (line.find(ECF_TAG) >= 0) {
					echo = false;
				} else if (line.find(LOG_TAG) >= 0) {
					if (logFile) {
						logFile->close();
					}
					logFile = new QFile(line.section(' ',1,1));
					if (logFile->open(IO_ReadWrite | IO_Truncate )) {
						logStream = new QTextStream(logFile);
						//logStream->setEncoding(QTextStream::Latin1
					} else {
						logFile->close();
						delete logFile;
						logFile = NULL;
						sprintf(err,"%s",line.section(' ',1,1).ascii());
						QCustomEvent *le = new QCustomEvent(FILE_OPEN_EVENT);
						QApplication::postEvent( receiver, le ); 
						break;
					}
					//open log file
				} else {
					bool ok = true;
					bool wr = (line.section(' ',0,0) == "W");

					//read data
					if (mode == BIG_MODE) {
						//big box
                        QString sec = line.section(' ',1,1);
						sprintf(buff,"%s",sec.ascii());
						p_cage = line.section(' ',1,1).toInt();
						p_slot = line.section(' ',2,2).toInt();
						p_offset = line.section(' ',3,3).toInt(&ok,16);
						addr =  (p_cage << 14) + (p_slot << 9) + p_offset;
						if (bbox_err) {
							if ( wr ) {
								seqLog = "Address: 0x" + QString::number(addr,16) + " Write: EMULATION";
							} else  {
								seqLog = "Address: 0x" + QString::number(addr,16) + " Read: EMULATION";
								if (logFile) 
										*logStream << seqLog <<endl_c;
							}
							continue;
						}
						if ( wr ) {
							p_data = p_offset = line.section(' ',4,4).toUInt(&ok, 16);
							bbox->poke   ((addr<<1), p_data);
							seqLog = "Address: 0x" + QString::number(addr,16) + "  Write: 0x"
											+ QString::number(p_data,16);
						} else {
							bbox->peek   ((addr<<1), p_data);
							seqLog = "Address: 0x" + QString::number(addr,16) + "  Read: 0x"
											+ QString::number(p_data,16);
							if (logFile) 
								*logStream << seqLog << endl_c ;
						}
						mutex.unlock();
					} else if (mode == ALP_MODE) {
						//huge box alphabetic
					} else {
						//huge box numeric		
						p_format = line.section(' ',1,1).toInt();
						if (p_format == 0) p_format = 4096;
						n = frexp(p_format, &p_fmt);
						p_reg = line.section(' ',2,2).toInt();
						p_pin = line.section(' ',3,3).toInt();
						seqAddr = (p_reg << 15) | (p_pin << (p_fmt+2)) | (1 << (p_fmt+1));
						if ( wr ) {
							seqData = line.section(' ',4,4).toUInt(&ok,16);
							Poke();
						} else {
							Peek(logStream);
						}
					}
				}	
			}
		}

		//don't update too fast
		if 	(( ((ppfxForm *)receiver)->loopBox->isChecked() == FALSE ) || (done == TRUE) ) {
			done = FALSE;
			break;
		}

	} //while (true)

	QCustomEvent* ce = new QCustomEvent(PLAY_DONE_EVENT);
    QApplication::postEvent( receiver, ce ); 
}

//a global pointer
PlayThread *playThread;

//init procedure
void ppfxForm::init()
{ 
	int i;
	nameFrame->setEnabled(false);

	mForm = (MainForm *)topLevelWidget();
	sLabel = (QLabel*) mForm->statusBar()->child("status");
	pBar = (QProgressBar*) mForm->statusBar()->child("progress");

	m_NameC = 0;
	m_NumC = 0;
	m_BigC = 0;
	m_seqOn = false; seqRead = false; seqWrite = false;

	sdir = "sequences";
	QDir *dr = new QDir();
	dr->mkdir(sdir);
	delete dr;
	QDir dir(sdir,"*.seq");
	for ( i = 0; i < dir.count(); i++ )
        seqList->insertItem( dir[i] );

	//create big and huge hss boxes and check
	//if the hardware is present

	bbox = new hssbox(256,false,false);
	bbox_err = bbox->errored();
	
	//enable huge box 512
	if (!bbox_err)
		bbox->poke_bcmd((const unsigned long)0x30,(const unsigned long)0x60);

	hbox = new hssbox(512,false,false);
	hbox_err = hbox->errored();

	reg_tabWidget->page(0)->setPalette(mForm->palette());
	reg_tabWidget->page(1)->setPalette(mForm->palette());
}

void ppfxForm::destroy()
{
	if (playThread) {
		playThread->stop();
		do {
			for (int i = 0; i < 100; i++) i++;
		} while (playThread->running());
	}
	delete hbox;
	delete bbox;
}
//load virtual slot table
void ppfxForm::initButton_clicked()
{ 

}

//Numeric mode, enable format+register+pin, disable name+pin
void ppfxForm::numButton_clicked()
{
	numFrame->setEnabled(true);
	nameFrame->setEnabled(false);
	historyBox->clear();
	if (stopButton->isEnabled() == TRUE) {
		sLabel->setText("Sequence recording is stopped!");
		stopButton_clicked();
	}
}

//Symbolic mode, disable format+register+pin,enable name+pin
void ppfxForm::nameButton_clicked()
{
	numFrame->setEnabled(false);
	nameFrame->setEnabled(true);
	historyBox->clear();
	if (stopButton->isEnabled() == TRUE) {
		sLabel->setText("Sequence recording is stopped!");
		stopButton_clicked();
	}
}

//convert name into format+register and display in the disabled fasion
void ppfxForm::nameEdit_lostFocus()
{
	sprintf(m_name,nameEdit->text());
	regEdit->setText(m_name);
}


//process channel adress and data
void ppfxForm::writeButton_clicked()
{
	unsigned long l_data, addr;
	bool ok;
	seqWrite = false;

	getAddress(&addr, &ok);
	if (!ok) return;

	l_data = inEdit->text().toULong(&ok, 16);
	if (!ok) {
		inEdit->setPaletteBackgroundColor(QColor("red"));
		inEdit->setFocus();
		return;
	} else {
		inEdit->setBackgroundColor(QColor("white"));
	}

	Poke   (addr, l_data);
	if (loopBox->isChecked()) {
		seqWrite = true;
		seqAddr = addr;
		seqData = l_data;
		playButton_clicked();
	}


	if (m_seqOn) addSeq(true); //write mode

	//add line to the history box
	QString hist;
	if (numButton->isChecked() == TRUE)
		hist = formatEdit->text() + ":" + regEdit->text() + ":" + pinNumEdit->text()+ ":" + inEdit->text();
	else
		hist = nameEdit->text() + ":" + pinNameEdit->text() + ":" + inEdit->text();
	//add item only if it's different from the last one
	if (historyBox->count() == 0 )
		historyBox->insertItem(hist,0);
	if (historyBox->text(0) != hist)
	  	historyBox->insertItem(hist,0);
}

//process channel and read data
void ppfxForm::readButton_clicked()
{
	unsigned long addr, data;
	bool ok;
	seqRead = false;
	getAddress(&addr, &ok);
	if (ok){
		Peek   (addr, data);
		outEdit->setText(QString::number(data,16));
		if (loopBox->isChecked()) {
			seqRead = true;
			seqAddr = addr;
			playButton_clicked();
		}
	} else {
		return;
	}

	if (m_seqOn) addSeq(false); //read mode

	//add line to history box
	QString hist;
	if (numButton->isChecked() == TRUE)
		hist = formatEdit->text() + ":" + regEdit->text() + ":" + pinNumEdit->text()+ ":" + inEdit->text();
	else
		hist = nameEdit->text() + ":" + pinNameEdit->text() + ":" + inEdit->text();
	//add item only if it's different from the last one
	if (historyBox->count() == 0 )
		historyBox->insertItem(hist,0);
	if (historyBox->text(0) != hist)
		historyBox->insertItem(hist,0);
}

//TBD
void ppfxForm::resetButton_clicked()
{

}

//get history element
void ppfxForm::historyBox_activated( const QString & item)
{
	if (numButton->isChecked() == TRUE) {
		formatEdit->setText(item.section( ':', 0, 0 ));
		regEdit->setText(item.section( ':', 1, 1 ));
		pinNumEdit->setText(item.section( ':', 2, 2 ));
		inEdit->setText(item.section( ':', 3, 3 ));
	} else {
		nameEdit->setText(item.section( ':', 0, 0 ));
		pinNameEdit->setText(item.section( ':', 1, 1 ));
		inEdit->setText(item.section( ':', 2, 2 ));
	}
}

//start sequence record
void ppfxForm::startButton_clicked()
{
	int i;
	m_seqOn = TRUE;
	saveButton->setEnabled(false);
	startButton->setEnabled(false);
	stopButton->setEnabled(true);
	m_BigC = 0;
	m_NumC = 0;
	m_NameC = 0;
	seqBox->clear();
}

//stop sequence record
void ppfxForm::stopButton_clicked()
{
	saveButton->setEnabled(true);
	startButton->setEnabled(true);
	stopButton->setEnabled(false);
	m_seqOn = FALSE;
}

//save sequence into file
void ppfxForm::saveButton_clicked()
{
    QString fileName;
	QString s;
	int i;
	FILE *outFile;

	QFileDialog* fd = new QFileDialog( this, "file dialog", TRUE );
    fd->setMode( QFileDialog::AnyFile );
	fd->setFilter( "Sequences (*.seq)" );
  	fd->setViewMode( QFileDialog::Detail );
	fd->setDir(sdir);
	if ( fd->exec() == QDialog::Accepted ) {
        s = fd->selectedFile();
	} else {
		sLabel->setText("Save is cancelled.");
		return;
	}

	if (s.isEmpty()) return;
	QFileInfo fi(s);
	fileName = s + ".seq";
	if (fi.exists() == true) {
		if ( QMessageBox::question( this,
            tr("Overwrite File? -- Application Name"),
            tr("A file called %1 already exists."
                "Do you want to overwrite it?")
                .arg( s ),
            tr("&Yes"), tr("&No"),
			QString::null, 0, 1 ) ) 
		{
			sLabel->setText("Save is cancelled.");
			return;
		}else {
			fileName = s;
		}
	}
	
	outFile = fopen(fileName, "w");
	if (outFile == NULL) return;
	
	if ( m_BigC > 0 ) {
		fprintf(outFile, "%s\n", "BIGBOX");
		for ( i = 0; i < m_BigC; i++ )
			fprintf(outFile, "%s\t%s\t%s\t%s\t%s\n", seqListBig[i].s_io,
						seqListBig[i].s_cage, seqListBig[i].s_slot,
						seqListBig[i].s_offset, seqListBig[i].s_data);

	} else  if (m_NumC > 0) {
		fprintf(outFile, "%s\n", "NUMERIC");
		for ( i = 0; i < m_NumC; i++ )
			fprintf(outFile, "%s\t%s\t%s\t%s\t%s\n", seqListNum[i].s_io,
						seqListNum[i].s_fmt, seqListNum[i].s_reg,
						seqListNum[i].s_pin, seqListNum[i].s_data);

	} else {
		fprintf(outFile, "%s\n", "ALPHABETIC");
		for ( i = 0; i < m_NumC; i++ )
			fprintf(outFile, "%s\t%s\t%s\t%s\t%s\n", seqListName[i].s_io,
				seqListName[i].s_name, seqListName[i].s_pin, seqListName[i].s_data);
	}

	
	sdir = fd->dir()->absPath();
	QDir dir(sdir,"*.seq");
	seqList->clear();
	for ( i = 0; i < dir.count(); i++ )
		seqList->insertItem( dir[i] );

	QString txt = "Saved to " + fileName;
	sLabel->setText(txt);
	fclose(outFile);
}

//load selected sequence
void ppfxForm::seqList_doubleClicked( QListBoxItem * item)
{
	FILE *inFile;
	QString spath;
	char s[16], dummy[1024];
	int i;

	spath = sdir + "/" + item->text();
	inFile = fopen(spath, "r");
	if (inFile == NULL) {
		sLabel->setText("Failed to open: " + spath);
		return;
	}
	seqEdit->setText(item->text());
	loadPath = spath;
	fclose(inFile);
	playButton->setEnabled(true);
}

//replay sequence
void ppfxForm::playButton_clicked()
{
	if (!playThread)
		playThread = new PlayThread(this);
    playThread->start();

	playButton->setEnabled(false);
	pauseButton->setEnabled(true);
	writeButton->setEnabled(false);
	readButton->setEnabled(false);

}

//pause sequence
void ppfxForm::pauseButton_clicked()
{
	if (playThread){
	    playThread->stop();
		playThread->terminate();
	}

	playButton->setEnabled(true);
	pauseButton->setEnabled(false);
	writeButton->setEnabled(true);
	readButton->setEnabled(true);
	seqRead = false; seqWrite = false;
	sLabel->setText(seqLog);
}

void ppfxForm::customEvent(QCustomEvent *e) 
{
	if ( e->type() == PLAY_DONE_EVENT ) {
		pauseButton_clicked();	
	}

	if ( e->type() == FILE_OPEN_EVENT) {
		QString fl(err);
		QMessageBox::warning(this,"Sequence control.","Couldn't open log file: " +fl);
	}

}

//set directory for sequence recording
void ppfxForm::dirButton_clicked()
{
	int i;
	seqList->clear();
    sdir = QFileDialog::getExistingDirectory(
					sdir,
                    this,
                    "get existing directory"
                    "Choose a directory");

	QDir dir(sdir,"*.seq");
	for ( i = 0; i < dir.count(); i++ )
        seqList->insertItem( dir[i] );
}

//calculate adress from the fileds
void ppfxForm::getAddress( unsigned long *addr, bool *status )
{
	double m_format;
	double n;
	bool ok;
	*status = false;
	m_format = formatEdit->text().toUInt(&ok);
	if (m_format == 0) m_format = 4096;
	n = frexp(m_format, &m_fmt);
	if ((!ok) || (m_format < 0) || (m_format > 4096) || (n !=0.5 ) )  {
		formatEdit->setPaletteBackgroundColor(QColor("red"));
		formatEdit->setFocus();
		return;
	} else {
		formatEdit->setBackgroundColor(QColor("white"));
	}

	m_reg = regEdit->text().toUInt(&ok);
	if ((!ok) || (m_reg > 512) || (m_reg <= 0) )  {
		regEdit->setPaletteBackgroundColor(QColor("red"));
		regEdit->setFocus();
		return;
	} else {
		regEdit->setBackgroundColor(QColor("white"));
	}

	m_pin = pinNumEdit->text().toUInt(&ok);
	if ((!ok) || ( (m_pin << m_fmt) > 8191) )  { // 13 bits of 1
		pinNumEdit->setPaletteBackgroundColor(QColor("red"));
		pinNumEdit->setFocus();
		return;
	} else {
		pinNumEdit->setBackgroundColor(QColor("white"));
	}

	*addr = (m_reg << 15) | (m_pin << (m_fmt+2)) | (1 << (m_fmt+1));
	*status = true;
}

void ppfxForm::addSeq( bool wrt)
{
	if ( reg_tabWidget->currentPageIndex() == 1 ) { //Big Box mode
		if (m_BigC == SEQ_MAX_LEN) {
			sLabel->setText("Sequence is full. Please Save!");
			return;
		}
		if (wrt) {
			sprintf(seqListBig[m_BigC].s_io, "W");
			sprintf(seqListBig[m_BigC].s_data, inEdit_2->text());
		} else {
			sprintf(seqListBig[m_BigC].s_data, "0");
			sprintf(seqListBig[m_BigC].s_io, "R");
		}
		sprintf(seqListBig[m_BigC].s_cage, cageEdit->text());
		sprintf(seqListBig[m_BigC].s_slot, slotEdit->text());
		sprintf(seqListBig[m_BigC].s_offset, offsetEdit->text());

		if (wrt) {
			seqBox->insertItem("W:" + cageEdit->text() + ":" +
				slotEdit->text() + ":" + offsetEdit->text() + ":"+ inEdit_2->text());
		} else {
			seqBox->insertItem("R:" + cageEdit->text() + ":" +
				slotEdit->text() + ":" + offsetEdit->text());
		}

		m_BigC++;
		return;
	}
	if ( numButton->isChecked() == TRUE ) 	{ //Numeric mode
		if (m_NumC == SEQ_MAX_LEN) {
			sLabel->setText("Sequence is full. Please Save!");
			return;
		}
		if (wrt) {
			sprintf(seqListNum[m_NumC].s_io, "W");
			sprintf(seqListNum[m_NumC].s_data, inEdit->text());
		} else {
			sprintf(seqListNum[m_NumC].s_data, "0");
			sprintf(seqListNum[m_NumC].s_io, "R");
		}
		sprintf(seqListNum[m_NumC].s_fmt, formatEdit->text());
		sprintf(seqListNum[m_NumC].s_reg, regEdit->text());
		sprintf(seqListNum[m_NumC].s_pin, pinNumEdit->text());

		if (wrt) {
			seqBox->insertItem("W:" + formatEdit->text() + ":" +
				regEdit->text() + ":" + pinNumEdit->text() + ":"+ inEdit->text());
		} else {
			seqBox->insertItem("R:" + formatEdit->text() + ":" +
				regEdit->text() + ":" + pinNumEdit->text());
		}

	m_NumC++;
	} else {  //Name mode
		if (m_NameC == SEQ_MAX_LEN) {
			sLabel->setText("Sequence is full. Please Save!");
			return;
		}

		if (wrt) {
			sprintf(seqListName[m_NameC].s_io, "W");
			sprintf(seqListName[m_NameC].s_data, inEdit->text());
		} else {
			sprintf(seqListName[m_NameC].s_io, "R");
			sprintf(seqListName[m_NameC].s_data, "0");
		}
		sprintf(seqListName[m_NameC].s_name, nameEdit->text());
		sprintf(seqListName[m_NameC].s_pin, pinNameEdit->text());

		if (wrt) {
			seqBox->insertItem("W:" + nameEdit->text() + ":" + 
				pinNameEdit->text() + ":"+ inEdit->text());
		} else {
			seqBox->insertItem("R:" + nameEdit->text() + ":" + pinNameEdit->text());
		}

		m_NameC++;
	}
}


void ppfxForm::historyBox_2_activated( const QString & item)
{
	cageEdit->setText(item.section( ':', 0, 0 ));
	slotEdit->setText(item.section( ':', 1, 1 ));
	offsetEdit->setText(item.section( ':', 2, 2 ));
	inEdit_2->setText(item.section( ':', 3, 3 ));
}

void ppfxForm::writeButton_2_clicked()
{
	unsigned long addr;
	unsigned short l_data;
	bool ok;

	loopBox->setChecked (false);
	sLabel->setText("");
	getAddress_2(&addr, &ok);
	if (!ok) return;

	l_data = inEdit_2->text().toULong(&ok, 16);
	if (!ok) {
		inEdit_2->setPaletteBackgroundColor(QColor("red"));
		inEdit_2->setFocus();
		return;
	} else {
		inEdit_2->setBackgroundColor(QColor("white"));
	}

	if (!bbox_err) {
		bbox->poke((addr<<1), l_data);
		sLabel->setText("Address: 0x" + QString::number(addr,16) + "  Write: 0x"
											+ QString::number(l_data,16));
	} else {
		sLabel->setText("Address: 0x" + QString::number(addr,16) + " Write: EMULATION");
	}

	if (m_seqOn) addSeq(true); //write mode

	//add line to history box
	QString hist;
	hist = cageEdit->text() + ":" + slotEdit->text() + ":" + offsetEdit->text() + ":" +inEdit_2->text();
	if (historyBox_2->count() == 0 )
		historyBox_2->insertItem(hist,0);
	if (historyBox_2->text(0) != hist)
	  	historyBox_2->insertItem(hist,0);
}


void ppfxForm::readButton_2_clicked()
{
	unsigned long addr;
	unsigned short data;
	bool ok;
	loopBox->setChecked (false);
	sLabel->setText("");
	getAddress_2(&addr, &ok);
	if (ok) {
		if (bbox_err){
			sLabel->setText("Address: 0x" + QString::number(addr,16) + " Read: EMULATION");
			outEdit_2->setText("0");
		} else {
			bbox->peek   ((addr<<1), data);
			sLabel->setText("Address: 0x" + QString::number(addr,16) + "  Read: 0x"
											+ QString::number(data,16));
			outEdit_2->setText(QString::number(data,16));
		}
	} else {
		return;
	}
	
	if (m_seqOn) addSeq(false); //read mode

	//add line to history box
	QString hist;
	hist = cageEdit->text() + ":" + slotEdit->text() + ":" + offsetEdit->text() + ":" +inEdit_2->text();
	if (historyBox_2->count() == 0 )
		historyBox_2->insertItem(hist,0);
	if (historyBox_2->text(0) != hist)
		historyBox_2->insertItem(hist,0);
}


void ppfxForm::getAddress_2( unsigned long * addr, bool * status )
{
	int m_cage, m_slot, m_offset;
	bool ok;

	*status = false;

	m_cage = cageEdit->text().toUInt(&ok);
	if ((!ok) || (m_cage < 0) || (m_cage > 31) )  {
		cageEdit->setPaletteBackgroundColor(QColor("red"));
		cageEdit->setFocus();
		return;
	} else {
		cageEdit->setBackgroundColor(QColor("white"));
	}

	m_slot = slotEdit->text().toUInt(&ok);
	if ((!ok) || (m_slot < 0) || (m_slot > 127) )  {
		slotEdit->setPaletteBackgroundColor(QColor("red"));
		slotEdit->setFocus();
		return;
	} else {
		slotEdit->setBackgroundColor(QColor("white"));
	}

	m_offset = offsetEdit->text().toUInt(&ok,16);
	if ((!ok) || (m_offset < 0) || (m_offset > 512) )  {
		offsetEdit->setPaletteBackgroundColor(QColor("red"));
		offsetEdit->setFocus();
		return;
	} else {
		offsetEdit->setBackgroundColor(QColor("white"));
	}

	*addr =  (m_cage << 14) + (m_slot << 9) + m_offset;
	*status = true;
}


void ppfxForm::reg_tabWidget_currentChanged( QWidget * )
{
	if (stopButton->isEnabled() == TRUE) {
		sLabel->setText("Sequence recording is stopped!");
		stopButton_clicked();
	}
}
