#ifndef EDITGENDLG_H
#define EDITGENDLG_H
#include "EditGenBase.h"

class EditGenDlg : public EditGenBase
{
    Q_OBJECT

public:
    EditGenDlg( QWidget* parent = 0, const char* name = 0, 
		QString genName = QString::null, int genAddr = 0);
    ~EditGenDlg();

protected slots:
	void accept();

};

#endif // EDITGENDLG_H
