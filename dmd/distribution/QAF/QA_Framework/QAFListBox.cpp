#include <QtGui>
#include <iostream>
#include "QAFListBox.h"

QAFListBox::QAFListBox(const std::string & a_str, QDialog *parent):
QDialog(parent)
{
	if ( a_str == "radioButton") {
		CreateRadioButtonWidget();
	}else if (a_str == "checkBox") {
		CreateCheckBoxWidget();
	} else {
		CreateWidgets();
		//QList<QListWidgetItem*> m_ptrCurrentLeftItemsList   = new QList<QListWidgetItem*>();
		CreateEvents();
	}



}
void QAFListBox::
CreateRadioButtonWidget()
{
	m_ptrListWidgetRadioButton = new QListWidget();
	m_ptrListWidgetRadioButton->setDragDropMode(QAbstractItemView::NoDragDrop);
	m_ptrListWidgetRadioButton->setViewMode(QListView::ListMode);
	m_ptrListWidgetRadioButton->setSelectionMode(QAbstractItemView::SingleSelection);
	m_ptrButtonBox = new QDialogButtonBox(QDialogButtonBox::Ok
	                                | QDialogButtonBox::Cancel);
	m_ptrButtonBox->setMaximumSize(m_ptrButtonBox->minimumSizeHint());
	connect(m_ptrButtonBox, SIGNAL(accepted()), this, SLOT(OnOkButtonOnRadioButtonBoxClicked()));
	connect(m_ptrButtonBox, SIGNAL(rejected()), this, SLOT(reject()));
	
	QHBoxLayout *topLayout = new QHBoxLayout();
	topLayout->addWidget(m_ptrListWidgetRadioButton);
	
	QHBoxLayout *buttonBoxLayout = new QHBoxLayout();
	buttonBoxLayout->addStretch();
	buttonBoxLayout->addWidget(m_ptrButtonBox);
	buttonBoxLayout->addStretch();

	QVBoxLayout *mainLayout = new QVBoxLayout();
	mainLayout->addLayout(topLayout);
	mainLayout->addLayout(buttonBoxLayout);
	
	setLayout(mainLayout);


}
void QAFListBox::
AddRadioItem(QListWidgetItem *item)
{
	//QListWidgetItem *rItem = new QListWidgetItem();
	m_ptrListWidgetRadioButton->addItem(item);	
	//m_ptrListWidgetRadioButton->setItemWidget(rItem, new QRadioButton(item->text()));
}
std::string QAFListBox::
getCurrentItem() const
{
	QList<QListWidgetItem*> list = m_ptrListWidgetRadioButton->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	std::string str = "";
	for (int i = 0; i < list.size(); ++i ) {
		if (m_ptrListWidgetRadioButton->item(i)->isSelected() ) {
			str = m_ptrListWidgetRadioButton->item(i)->text().toStdString();
		}
	}
	return str;
}

void QAFListBox::
setCurrentItem(const std::string &a_str)
{
	QList<QListWidgetItem*> list = m_ptrListWidgetRadioButton->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	for (int i = 0; i < list.size(); ++i ) {
		if (m_ptrListWidgetRadioButton->item(i)->text().toStdString() == a_str ) {
			m_ptrListWidgetRadioButton->item(i)->setSelected(true);
		}
	}
	
}
void QAFListBox::
CreateCheckBoxWidget()
{
	m_ptrListWidgetCheckBox = new QListWidget();
	m_ptrListWidgetCheckBox->setDragDropMode(QAbstractItemView::NoDragDrop);
	m_ptrListWidgetCheckBox->setViewMode(QListView::ListMode);
	m_ptrListWidgetCheckBox->setSelectionMode(QAbstractItemView::MultiSelection);
	m_ptrButtonBox = new QDialogButtonBox(QDialogButtonBox::Ok
	                                | QDialogButtonBox::Cancel);
	m_ptrButtonBox->setMaximumSize(m_ptrButtonBox->minimumSizeHint());
	connect(m_ptrButtonBox, SIGNAL(accepted()), this, SLOT(accept()));
	connect(m_ptrButtonBox, SIGNAL(rejected()), this, SLOT(reject()));
	
	QHBoxLayout *topLayout = new QHBoxLayout();
	topLayout->addWidget(m_ptrListWidgetCheckBox);
	
	QHBoxLayout *buttonBoxLayout = new QHBoxLayout();
	buttonBoxLayout->addStretch();
	buttonBoxLayout->addWidget(m_ptrButtonBox);
	buttonBoxLayout->addStretch();

	QVBoxLayout *mainLayout = new QVBoxLayout();
	mainLayout->addLayout(topLayout);
	mainLayout->addLayout(buttonBoxLayout);
	
	setLayout(mainLayout);
}

void QAFListBox::
AddCheckBoxItem(QListWidgetItem *item) 
{
	m_ptrListWidgetCheckBox->addItem(item);	
}

void QAFListBox::
setCurrentItemToCheckBox(const std::string & a_str)
{
	QList<QListWidgetItem*> list = m_ptrListWidgetCheckBox->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	for (int i = 0; i < list.size(); ++i ) {
		if (m_ptrListWidgetCheckBox->item(i)->text().toStdString() == a_str ) {
			m_ptrListWidgetCheckBox->item(i)->setSelected(true);
		}
	}
}
std::string QAFListBox::
getCurrentItemFromCheckBox() const
{
	QList<QListWidgetItem*> list = m_ptrListWidgetCheckBox->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	std::string str = "";
	for (int i = 0; i < list.size(); ++i ) {
		if (m_ptrListWidgetCheckBox->item(i)->isSelected() ) {
			str.append(m_ptrListWidgetCheckBox->item(i)->text().toStdString());
			str.append(",");
		}
	}
	str = str.substr(0, str.find_last_of(','));
	return str;
}

void QAFListBox::
CreateWidgets()
{
	m_ptrButtonBox = new QDialogButtonBox(QDialogButtonBox::Ok
	                                | QDialogButtonBox::Cancel);
	//m_ptrButtonBox->setMaximumWidth(95);
	m_ptrButtonBox->setMaximumSize(m_ptrButtonBox->minimumSizeHint());
	m_ptrListWidgetRight = new QListWidget();
	m_ptrListWidgetRight->setMaximumHeight(100);
	m_ptrListWidgetRight->setMaximumWidth(160);
	//m_ptrListWidgetRight->setWrapping(true);
	//m_ptrListWidgetRight->setWordWrap(true);
	m_ptrListWidgetRight->setSelectionMode(QAbstractItemView::MultiSelection);
	m_ptrListWidgetRight->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
	m_ptrListWidgetRight->setDragDropMode(QAbstractItemView::NoDragDrop);
	m_ptrListWidgetRight->setDragDropOverwriteMode(true);
	m_ptrListWidgetRight->setViewMode(QListView::ListMode);
	
	m_ptrListWidgetLeft = new QListWidget();
	m_ptrListWidgetLeft->setMaximumHeight(100);
	m_ptrListWidgetLeft->setMaximumWidth(160);
	//m_ptrListWidgetLeft->setWordWrap(true);
	//m_ptrListWidgetLeft->setWrapping(true);
	m_ptrListWidgetLeft->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
	m_ptrListWidgetLeft->setSelectionMode(QAbstractItemView::MultiSelection);
	m_ptrListWidgetLeft->setDragDropMode(QAbstractItemView::NoDragDrop);
	m_ptrListWidgetLeft->setDragDropOverwriteMode(true);
	m_ptrListWidgetLeft->setViewMode(QListView::ListMode);

// Add/Remove Buttons

	m_ptrAddToLeftButton  = new QPushButton(tr("<<"));
	m_ptrAddToLeftButton->setEnabled(false);
	m_ptrAddToLeftButton->setMaximumWidth(40);

	m_ptrAddToRightButton  = new QPushButton(tr(">>"));
	m_ptrAddToRightButton->setEnabled(false);
	m_ptrAddToRightButton->setMaximumWidth(40);

// wighets Layout

	QVBoxLayout *buttonsLayout = new QVBoxLayout();
	buttonsLayout->addStretch();
	buttonsLayout->addWidget(m_ptrAddToLeftButton);
	buttonsLayout->addWidget(m_ptrAddToRightButton);
	buttonsLayout->addStretch();
	
	QHBoxLayout *topLayout = new QHBoxLayout();
	topLayout->addStretch();
	topLayout->addWidget(m_ptrListWidgetLeft);
	topLayout->addLayout(buttonsLayout);
	topLayout->addWidget(m_ptrListWidgetRight);
	topLayout->addStretch();
	
	
	QHBoxLayout *buttonBoxLayout = new QHBoxLayout();
	buttonBoxLayout->addStretch();
	buttonBoxLayout->addWidget(m_ptrButtonBox);
	buttonBoxLayout->addStretch();

	QVBoxLayout *mainLayout = new QVBoxLayout();
	mainLayout->addLayout(topLayout);
	mainLayout->addLayout(buttonBoxLayout);
	
	setLayout(mainLayout);

}

void QAFListBox::
CreateEvents()
{
	connect(m_ptrButtonBox, SIGNAL(accepted()), this, SLOT(OnOkButtonClicked()));
	connect(m_ptrButtonBox, SIGNAL(rejected()), this, SLOT(OnCancelButtonClicked()));
	connect(m_ptrListWidgetRight,  SIGNAL(itemDoubleClicked(QListWidgetItem*)), this, SLOT(OnRightItemDoubleClicked()));
	connect(m_ptrListWidgetLeft,  SIGNAL(itemDoubleClicked(QListWidgetItem*)), this, SLOT(OnLefItemDoubleClicked()));
	connect(m_ptrListWidgetRight, SIGNAL(itemClicked(QListWidgetItem*)), this, SLOT(OnRightItemClicked()));
	connect(m_ptrListWidgetLeft, SIGNAL(itemClicked(QListWidgetItem*)), this, SLOT(OnLefItemClicked()));
	connect(m_ptrListWidgetRight, SIGNAL(itemSelectionChanged()), this, SLOT(OnRightItemClicked()));
	connect(m_ptrListWidgetLeft, SIGNAL(itemSelectionChanged()), this, SLOT(OnLefItemClicked()));

	connect(m_ptrAddToLeftButton, SIGNAL(clicked()), this, SLOT(OnAddToLeftButtonClicked()) );
	connect(m_ptrAddToRightButton, SIGNAL(clicked()), this, SLOT(OnAddToRightButtonClicked()));
}

void QAFListBox::
AddItem(QListWidgetItem *item, const std::string & a_str)
{
	QList<QListWidgetItem*> listLeft = m_ptrListWidgetLeft->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	QList<QListWidgetItem*> listRight = m_ptrListWidgetRight->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	if (a_str == "right") {
		bool isExists = false;
		for (int i = 0; i < listLeft.size(); ++i) {
			if (listLeft[i]->text().contains(item->text(), Qt::CaseInsensitive) ) {
				isExists = true;
			}
		}
		for (int i = 0; i < listRight.size(); ++i) {
			if (listRight[i]->text().contains(item->text(), Qt::CaseInsensitive) ) {
				isExists = true;
			}
		}
		if (! isExists) {
			QString str = item->text();
			QStringList strList ;			//This is done because Test Result type contains spaces
			if (item->text().toStdString() == "True False" || item->text().toStdString() == "False True") {
			        strList = str.split(" ", QString::SkipEmptyParts);
			} else {
				strList = str.split(",", QString::SkipEmptyParts);
			}
			for (int i = 0; i < strList.size() ; ++i) {
				m_ptrListWidgetRight->addItem(new QListWidgetItem(strList[i]));
			}
		}
	}	
	else if (a_str == "left") {
		bool isExists = false;
		for (int i = 0; i < listLeft.size(); ++i) {
			if (listLeft[i]->text().contains(item->text(), Qt::CaseInsensitive) ) {
				isExists = true;
			}
		}
		for (int i = 0; i < listRight.size(); ++i) {
			if (listRight[i]->text().contains(item->text(), Qt::CaseInsensitive) ) {
				isExists = true;
			}
		}
		if (! isExists) {
			QString str = item->text();
			QStringList strList ;
			if (item->text().toStdString() == "True False" || item->text().toStdString() == "False True") {
				strList = str.split(" ", QString::SkipEmptyParts);
			} else {
				strList = str.split(",", QString::SkipEmptyParts);
			}
			for (int i = 0; i < strList.size() ; ++i) {
				m_ptrListWidgetLeft->addItem(new QListWidgetItem(strList[i]));
			}
		}
	}	
}
void QAFListBox::
OnOkButtonClicked()
{
	if (m_ptrListWidgetLeft->count() == 0) {
		QMessageBox msgBox;
		msgBox.setIcon( QMessageBox::Warning );
		msgBox.setText("You should select at least 1 item");
		msgBox.setStandardButtons(QMessageBox::Ok);
		msgBox.exec();
	} else {
		accept();
	}
	
}
void QAFListBox::
OnOkButtonOnRadioButtonBoxClicked()
{
	if (getCurrentItem() == "") {
		QMessageBox msgBox;
		msgBox.setIcon( QMessageBox::Warning );
		msgBox.setText("You should select at least 1 item");
		msgBox.setStandardButtons(QMessageBox::Ok);
		msgBox.exec();
	} else {
		accept();
	}
	
}
void QAFListBox::
OnCancelButtonClicked()
{
	//QList<QListWidgetItem*> listLeft = m_ptrListWidgetLeft->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	//for (int i = 0; i < listLeft.size(); ++i) {
	//	//AddItem(listLeft[i], "right");
	//	m_ptrListWidgetLeft->takeItem(i);
	//	m_ptrListWidgetRight->addItem(listLeft[i]);
	//	
	//}
	//for (int i = 0; i < m_ptrCurrentLeftItemsList.size(); ++i) {
	//	std::cout << "fdfdsf" << m_ptrCurrentLeftItemsList[i] << std::endl;
	//	m_ptrListWidgetLeft->addItem(m_ptrCurrentLeftItemsList[i]);
	//	std::cout <<" dgdg" <<  m_ptrListWidgetLeft->item(i)->text().toStdString();
	//}
	reject();
}
void QAFListBox::
OnSelectionChanged()
{
	//QList<QListWidgetItem*> list = m_ptrListWidget->selectedItems();	
	//QString str = "";
	//for (int i = 0; i < list.size(); ++i) {
	//	str += list[i]->text();
	//}
	//m_ptrLineEdit->setText(str);
}

void QAFListBox::
OnRightItemDoubleClicked()
{
	int iRow = m_ptrListWidgetRight->currentRow();
	m_ptrListWidgetLeft->addItem(m_ptrListWidgetRight->takeItem(iRow));
	m_ptrAddToLeftButton->setEnabled(false);
	//delete 
	//m_ptrListWidgetRight->takeItem(iRow);
}
void QAFListBox::
OnLefItemDoubleClicked()
{
	int iRow = m_ptrListWidgetLeft->currentRow();
	m_ptrListWidgetRight->addItem(m_ptrListWidgetLeft->takeItem(iRow));
	m_ptrAddToRightButton->setEnabled(false);
	//delete 
	//m_ptrListWidgetLeft->takeItem(iRow);
}


void QAFListBox::
OnRightItemClicked()
{
	QList<QListWidgetItem*> list = m_ptrListWidgetRight->selectedItems();	
	if (list.size()) {
		m_ptrAddToLeftButton->setEnabled(true);
	} else {
		m_ptrAddToLeftButton->setEnabled(false);
	}
}
void QAFListBox::
OnLefItemClicked()
{
	QList<QListWidgetItem*> list = m_ptrListWidgetLeft->selectedItems();	
	if (list.size()) {
		m_ptrAddToRightButton->setEnabled(true);
	} else {
		m_ptrAddToRightButton->setEnabled(false);
	}
}

void QAFListBox::
OnAddToLeftButtonClicked()
{
	QList<QListWidgetItem*> list = m_ptrListWidgetRight->selectedItems();	
	for (int i = 0; i < list.size(); ++i) {
		m_ptrListWidgetLeft->addItem(m_ptrListWidgetRight->takeItem(m_ptrListWidgetRight->row(list[i])));
	}
	m_ptrAddToLeftButton->setEnabled(false);
}

void QAFListBox::
OnAddToRightButtonClicked()
{
	QList<QListWidgetItem*> list = m_ptrListWidgetLeft->selectedItems();	
	for (int i = 0; i < list.size(); ++i) {
		m_ptrListWidgetRight->addItem(m_ptrListWidgetLeft->takeItem(m_ptrListWidgetLeft->row(list[i])));
	}
	m_ptrAddToRightButton->setEnabled(false);
}

std::string QAFListBox::
getRightListWidgetText () const
{
	std::string str = "";
	QList<QListWidgetItem*> list = m_ptrListWidgetRight->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	for (int i = 0; i < list.size(); ++i) {
		str.append(list[i]->text().toStdString());
		//if (list[i]->text().toStdString() == "True False" || list[i]->text().toStdString() == "False True") {
		//	std::cout << "TRue" << std::endl;
		//	str.append(" ");
		//} else {
			str.append(",");
		//}
		
	}
	str = str.substr(0, str.find_last_of(','));
	return str;
}

std::string QAFListBox::
getLeftListWidgetText () const
{
	std::string str = "";
	QList<QListWidgetItem*> list = m_ptrListWidgetLeft->findItems(QString("*"), Qt::MatchWrap | Qt::MatchWildcard);
	for (int i = 0; i < list.size(); ++i) {
		str.append(list[i]->text().toStdString());
		//if (list[i]->text().toStdString() == "True False" || list[i]->text().toStdString() == "False True") {
		//	str.append(" ");
		//} else {
			str.append(",");
		//}
	}
	str = str.substr(0, str.find_last_of(','));
	return str;
}

