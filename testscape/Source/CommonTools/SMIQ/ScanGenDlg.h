#ifndef SCANGENDLG_H
#define SCANGENDLG_H
#include "ScanDlgBase.h"

class ScanGenDlg : public ScanDlgBase
{
    Q_OBJECT

public:
    ScanGenDlg( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );
    ~ScanGenDlg();

public slots:
	void addMessage(const QString& msg);
};

#endif // SCANGENDLG_H
