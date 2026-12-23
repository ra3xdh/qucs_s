#include "magcoredialog.h"
#include "selfromlibdialog.h"

#include <QtWidgets>
#include <QSvgWidget>
#include <QSvgRenderer>

#include "component.h"
#include "schematic.h"
#include "main.h"
#include "misc.h"

MagCoreDialog::MagCoreDialog(Component *pc, Schematic *sch) : QDialog(sch) {

  comp = pc;
  Sch = sch;

  QGroupBox *gpbParams = new QGroupBox;
  gpbParams->setTitle("Model parameters");
  QVBoxLayout *vl1 = new QVBoxLayout;

  vl1->addWidget(new QLabel(tr("Core model")));
  cbxModelType = new QComboBox;
  auto pp = comp->getProperty("Model");
  QStringList model_types
      = misc::getOptionsFromString(pp->Description);
  cbxModelType->addItems(model_types);
  cbxModelType->setCurrentText(comp->getProperty("Model")->Value);
  vl1->addWidget(cbxModelType);
  connect(cbxModelType,SIGNAL(currentIndexChanged(int)),this,SLOT(slotSetModelType()));

  cbxModelType->setToolTip(tr("Select used magnetic core model:\n\n"
                              "Jiles-Atherton - full model taking into account hysteresis;\n"
                              "Ideal - ideal core without hysteresis and saturation B=mu0*mu*H;\n"
                              "Saturated - saturated core wihtout hysteresis;\n"
                              "mu and Bm parameters\n"
                              "may be taken from material datasheet;"));

  vl1->addWidget(new QLabel(tr("Model parameters table")));
  tbwProperties = new QTableWidget;
  tbwProperties->setColumnCount(4);
  QStringList hdr_lbls;
  hdr_lbls<<"Name"<<"Value"<<"Show"<<"Description";
  tbwProperties->setHorizontalHeaderLabels(hdr_lbls);
  vl1->addWidget(tbwProperties);
  tbwProperties->setMinimumWidth(400);
  tbwProperties->setToolTip(tr("Enter model parameters in this table"));

  cbHBProbes = new QCheckBox(tr("H and B probe pins"));
  if (comp->getProperty("BHprobes")->Value == "true"){
    cbHBProbes->setChecked(true);
  } else {
    cbHBProbes->setChecked(false);
  }
  cbHBProbes->setToolTip(tr("Show B and H probe pins terminals if selected;\n"
                            "Otherwise connection of core and winding by device name"));
  vl1->addWidget(cbHBProbes);

  btnSelFromLib =  new QPushButton(tr("Select model from library"));
  connect(btnSelFromLib,SIGNAL(clicked(bool)),this,SLOT(slotSelFromLibrary()));
  vl1->addWidget(btnSelFromLib);
  btnSelFromLib->setToolTip(tr("Select Jiles-Atherton core model from library\n"
                               "Not supported for other models"));
  //vl1->addStretch();

  gpbParams->setLayout(vl1);

  cbxCoreType = new QComboBox;
  auto pp1 = comp->getProperty("CoreType");
  QStringList core_types
      = misc::getOptionsFromString(pp1->Description);
  cbxCoreType->addItems(core_types);
  cbxCoreType->setCurrentText(comp->getProperty("CoreType")->Value);
  connect(cbxCoreType,SIGNAL(currentIndexChanged(int)),this,SLOT(slotSetCoreImage()));

  cbxCoreType->setToolTip(tr("Select core configuration here:\n\n"
                             "generic -- define PATH and AREA manually\n"
                             "ring, E-type, U-type -- enter dimensions in input fields\n"
                             "in the right side and caclulate PATH and AREA automatically\n"));

  QGroupBox *gpbCore = new QGroupBox;
  gpbCore->setTitle(tr("Core drawing"));
  QVBoxLayout *vl2 = new QVBoxLayout;
  vl2->addWidget(new QLabel(tr("Core configuration type:")));
  vl2->addWidget(cbxCoreType);

  coreImg = new QSvgWidget;
  vl2->addWidget(coreImg);
  coreImg->load(QString(":/bitmaps/svg/ringcore.svg"));
  coreImg->renderer()->setAspectRatioMode(Qt::KeepAspectRatio);
  coreImg->setMinimumSize(300,300);
  coreImg->setStyleSheet("background-color:white;");
  coreImg->setToolTip(tr("Core preview"));
  vl2->addStretch();
  gpbCore->setLayout(vl2);

  QGroupBox *gpbDims = new QGroupBox;
  gpbDims->setTitle(tr("Core dimensions"));
  gpbDims->setToolTip(tr("Enter core dimensions in this area"));

  QVBoxLayout *vl3 = new QVBoxLayout;

  lblD1 = new QLabel(tr("Ring diameter"));
  vl3->addWidget(lblD1);
  edtD1 = new QLineEdit;
  edtD1->setText(comp->getProperty("D1")->Value);
  connect(edtD1,SIGNAL(textChanged(QString)),this,SLOT(slotCalcPathArea()));
  vl3->addWidget(edtD1);

  lblD2 = new QLabel(tr("Ring diameter"));
  vl3->addWidget(lblD2);
  edtD2 = new QLineEdit;
  edtD2->setText(comp->getProperty("D2")->Value);
  connect(edtD2,SIGNAL(textChanged(QString)),this,SLOT(slotCalcPathArea()));
  vl3->addWidget(edtD2);

  lblD3 = new QLabel(tr("Ring diameter"));
  vl3->addWidget(lblD3);
  edtD3 = new QLineEdit;
  edtD3->setText(comp->getProperty("D3")->Value);
  connect(edtD3,SIGNAL(textChanged(QString)),this,SLOT(slotCalcPathArea()));
  vl3->addWidget(edtD3);

  lblD4 = new QLabel(tr("Ring diameter"));
  vl3->addWidget(lblD4);
  edtD4 = new QLineEdit;
  edtD4->setText(comp->getProperty("D4")->Value);
  connect(edtD4,SIGNAL(textChanged(QString)),this,SLOT(slotCalcPathArea()));
  vl3->addWidget(edtD4);

  lblD5 = new QLabel(tr("Ring diameter"));
  vl3->addWidget(lblD5);
  edtD5 = new QLineEdit;
  edtD5->setText(comp->getProperty("D5")->Value);
  connect(edtD5,SIGNAL(textChanged(QString)),this,SLOT(slotCalcPathArea()));
  vl3->addWidget(edtD5);

  lblD6 = new QLabel(tr("Ring diameter"));
  vl3->addWidget(lblD6);
  edtD6 = new QLineEdit;
  edtD6->setText(comp->getProperty("D6")->Value);
  connect(edtD6,SIGNAL(textChanged(QString)),this,SLOT(slotCalcPathArea()));
  vl3->addWidget(edtD6);
  gpbDims->setLayout(vl3);

  btnOK = new QPushButton(tr("OK"));
  connect(btnOK,SIGNAL(clicked(bool)),this,SLOT(slotOK()));
  btnCancel = new QPushButton(tr("Cancel"));
  connect(btnCancel,SIGNAL(clicked(bool)),this,SLOT(slotCancel()));
  btnApply = new QPushButton(tr("Apply"));
  connect(btnApply,SIGNAL(clicked(bool)),this,SLOT(slotApply()));

  QHBoxLayout *hl1 = new QHBoxLayout;
  hl1->addWidget(btnOK);
  hl1->addWidget(btnCancel);
  hl1->addWidget(btnApply);
  hl1->addStretch();

  sBar = new QStatusBar;
  QVBoxLayout *top = new QVBoxLayout;
  QHBoxLayout *top1 = new QHBoxLayout;
  top1->addWidget(gpbParams);
  top1->addWidget(gpbCore);
  top1->addWidget(gpbDims);
  top->addLayout(top1);
  top->addWidget(sBar);
  top->addLayout(hl1);

  setLayout(top);

  slotSetCoreImage();
  slotSetModelType(true);

}

void MagCoreDialog::setDimLabelsAtoF()
{
  lblD1->setText(tr("Dimension A (mm)"));
  lblD2->setText(tr("Dimension B (mm)"));
  lblD3->setText(tr("Dimension C (mm)"));
  lblD4->setText(tr("Dimension D (mm)"));
  lblD5->setText(tr("Dimension E (mm)"));
  lblD6->setText(tr("Dimension F (mm)"));
  lblD1->setEnabled(true);
  lblD2->setEnabled(true);
  lblD3->setEnabled(true);
  lblD4->setEnabled(true);
  lblD5->setEnabled(true);
  lblD6->setEnabled(true);
  edtD1->setEnabled(true);
  edtD2->setEnabled(true);
  edtD3->setEnabled(true);
  edtD4->setEnabled(true);
  edtD5->setEnabled(true);
  edtD6->setEnabled(true);
}

void MagCoreDialog::slotSetCoreImage()
{
  resetDimLabels();
  switch (cbxCoreType->currentIndex()) {
  case 0:
    coreImg->load(QString(":/bitmaps/svg/nocore.svg"));
    sBar->showMessage("Core type not defined; Enter magnetic path length and core area manually");
    break;
  case 1:
    coreImg->load(QString(":/bitmaps/svg/ringcore.svg"));
    lblD1->setText(tr("Ring outer diameter D (mm)"));
    lblD2->setText(tr("Ring inner diameter d (mm)"));
    lblD3->setText(tr("Ring height H (mm)"));
    edtD1->setEnabled(true);
    edtD2->setEnabled(true);
    edtD3->setEnabled(true);
    lblD1->setEnabled(true);
    lblD2->setEnabled(true);
    lblD3->setEnabled(true);
    sBar->clearMessage();
    break;
  case 2:
    coreImg->load(QString(":/bitmaps/svg/ecore.svg"));
    sBar->clearMessage();
    setDimLabelsAtoF();
    break;
  case 3:
    setDimLabelsAtoF();
    lblD6->setEnabled(false);
    edtD6->setEnabled(false);
    coreImg->load(QString(":/bitmaps/svg/ucore.svg"));
    sBar->clearMessage();
    break;
  default:
    coreImg->load(QString(":/bitmaps/svg/nocore.svg"));
    break;
  }
}

void MagCoreDialog::resetDimLabels()
{
  lblD1->setText(tr("Dimension 1"));
  lblD2->setText(tr("Dimension 2"));
  lblD3->setText(tr("Dimension 3"));
  lblD4->setText(tr("Dimension 4"));
  lblD5->setText(tr("Dimension 5"));
  lblD6->setText(tr("Dimension 6"));
  lblD1->setEnabled(false);
  lblD2->setEnabled(false);
  lblD3->setEnabled(false);
  lblD4->setEnabled(false);
  lblD5->setEnabled(false);
  lblD6->setEnabled(false);
  edtD1->setEnabled(false);
  edtD2->setEnabled(false);
  edtD3->setEnabled(false);
  edtD4->setEnabled(false);
  edtD5->setEnabled(false);
  edtD6->setEnabled(false);
}

void MagCoreDialog::slotCalcPathArea()
{
  bool r = true;
  switch (cbxCoreType->currentIndex()) {
  case 0: break;
  case 1:  r = calcRingCore();
    break;
  case 2:  r = calcECore();
    break;
  case 3: r = calcUCore();
    break;
  default: break;
  }

  if (!r) {
    sBar->showMessage(tr("Core dimension calculation error! Check input data"));
  } else {
    sBar->clearMessage();
  }
}

void MagCoreDialog::setPathAndAreaCells(const QString &path, const QString &area)
{
  for (int i = 0; i < tbwProperties->rowCount(); i++) {
    if (tbwProperties->item(i,0)->text() == "PATH") {
      tbwProperties->item(i,1)->setText(path);
    }
    if (tbwProperties->item(i,0)->text() == "AREA") {
      tbwProperties->item(i,1)->setText(area);
    }
  }
  tbwProperties->resizeColumnsToContents();
}

void MagCoreDialog::slotApply()
{

  for (int i = 0; i < tbwProperties->rowCount(); i++) {
    QString name = tbwProperties->item(i,0)->text().trimmed();
    QString val = tbwProperties->item(i,1)->text().trimmed();
    bool display = tbwProperties->item(i,2)->checkState() == Qt::Checked;
    comp->getProperty(name)->Value = val;
    comp->getProperty(name)->display = display;
  }

  comp->getProperty("CoreType")->Value = cbxCoreType->currentText();
  comp->getProperty("D1")->Value = edtD1->text().trimmed();
  comp->getProperty("D2")->Value = edtD2->text().trimmed();
  comp->getProperty("D3")->Value = edtD3->text().trimmed();
  comp->getProperty("D4")->Value = edtD4->text().trimmed();
  comp->getProperty("D5")->Value = edtD5->text().trimmed();
  comp->getProperty("D6")->Value = edtD6->text().trimmed();
  comp->getProperty("Model")->Value = cbxModelType->currentText();

  if (cbHBProbes->isChecked()) {
    comp->getProperty("BHprobes")->Value = "true";
  } else {
    comp->getProperty("BHprobes")->Value = "false";
  }

  Sch->recreateComponent(comp);
  Sch->viewport()->repaint();
  Sch->setChanged(true,true);
}

void MagCoreDialog::slotOK()
{
  slotApply();
  accept();
}

void MagCoreDialog::slotCancel()
{
  reject();
}

bool MagCoreDialog::calcRingCore()
{
  double D = edtD1->text().toDouble();
  double d = edtD2->text().toDouble();
  double H = edtD3->text().toDouble();

  if (!(std::isnormal(D)&&std::isnormal(d)&&std::isnormal(H))) {
    return false;
  }

  D *=1e-3; d *= 1e-3; H *= 1e-3;

  double lp = M_PI*(D+d)/2;
  double A = H*(D-d)/2;

  if (lp < 0 || !std::isnormal(lp)) {
    return false;
  }
  if (A < 0 || !std::isnormal(A)) {
    return false;
  }

  setPathAndAreaCells(QString::number(lp), QString::number(A));

  return true;
}

bool MagCoreDialog::calcECore()
{
  double A = edtD1->text().toDouble();
  double B = edtD2->text().toDouble();
  double C = edtD3->text().toDouble();
  double D = edtD4->text().toDouble();
  double E = edtD5->text().toDouble();
  double F = edtD6->text().toDouble();
  if (!(std::isnormal(A)&&std::isnormal(B)&&std::isnormal(C)&&
        std::isnormal(D)&&std::isnormal(E)&&std::isnormal(F))) {
    return false;
  }
  A *= 1e-3; B *= 1e-3; C *= 1e-3;
  D *= 1e-3; E *= 1e-3; F *= 1e-3;

  double h = B-D;
  double q = C;
  double s = F/2;
  double p = (A-E)/2;

  double l[5];

  l[0] = 2*D;
  l[2] = l[0];
  l[1] = (E-F);
  l[3] = (M_PI/4)*(p+h);
  l[4] = (M_PI/4)*(s+h);

  double Ar[5];
  Ar[0] = 2*q*p;
  Ar[1] = 2*q*h;
  Ar[2] = 2*s*q;
  Ar[3] = 0.5*(Ar[0]+Ar[1]);
  Ar[4] = 0.5*(Ar[2]+Ar[3]);

  double C1 = 0;
  double C2 = 0;
  for (size_t i = 0; i < 5; i++) {
    C1 += l[i]/Ar[i];
    C2 += l[i]/(Ar[i]*Ar[i]);
  }

  double lp = C1*C1/C2;
  double Area = C1/C2;

  if (lp < 0 || !std::isnormal(lp)) {
    return false;
  }
  if (Area < 0 || !std::isnormal(Area)) {
    return false;
  }

  setPathAndAreaCells(QString::number(lp), QString::number(A));

  return true;
}

bool MagCoreDialog::calcUCore()
{
  double A = edtD1->text().toDouble();
  double B = edtD2->text().toDouble();
  double C = edtD3->text().toDouble();
  double D = edtD4->text().toDouble();
  double E = edtD5->text().toDouble();
  double F = 0.5*(A-E);
  if (!(std::isnormal(A)&&std::isnormal(B)&&std::isnormal(C)&&
        std::isnormal(D)&&std::isnormal(E)&&std::isnormal(F))) {
    return false;
  }
  A *= 1e-3; B *= 1e-3; C *= 1e-3;
  D *= 1e-3; E *= 1e-3; F *= 1e-3;

  double h = B-D;
  double q = C;
  double y = F;
  double p = (A-E)/2;

  double l[5];
  l[0] = 2*D;
  l[2] = l[0];
  l[1] = 2*E;
  l[3] = (M_PI/4)*(p+h);
  l[4] = (M_PI/4)*(y+h);

  double Ar[5];
  Ar[0] = q*p;
  Ar[1] = q*h;
  Ar[2] = y*q;
  Ar[3] = 0.5*(Ar[0]+Ar[1]);
  Ar[4] = 0.5*(Ar[1]+Ar[2]);

  double C1 = 0;
  double C2 = 0;
  for (size_t i = 0; i < 5; i++) {
    C1 += l[i]/Ar[i];
    C2 += l[i]/(Ar[i]*Ar[i]);
  }

  double lp = C1*C1/C2;
  double Area = C1/C2;

  if (lp < 0 || !std::isnormal(lp)) {
    return false;
  }
  if (Area < 0 || !std::isnormal(Area)) {
    return false;
  }

  setPathAndAreaCells(QString::number(lp), QString::number(A));

  return true;
}

void MagCoreDialog::slotSelFromLibrary()
{
  if (cbxModelType->currentIndex() !=0) {
    QMessageBox::warning(this, "Warning",
                         "Library is available only for Jiles-Atherton model");
    return;
  }

  SelFromLibDialog *dlg = new SelFromLibDialog(comp);
  int r = dlg->exec();
  if (r == QDialog::Accepted) {
    QStringList prop_names;
    prop_names<<"A"<<"K"<<"C"<<"Ms"<<"alpha";
    // Don't update PATH and AREA
    for (int i = 0; i < tbwProperties->rowCount(); i++) {
      auto name = tbwProperties->item(i,0)->text();
      if (prop_names.contains(name)) {
        tbwProperties->item(i,1)->setText(comp->getProperty(name)->Value);
      }
    }
  }
  delete dlg;
}

// first_run = true -- don't update properties visibility
//                     only load properties list
void MagCoreDialog::slotSetModelType(bool first_run)
{
  auto model = cbxModelType->currentText();

  QStringList props_to_show;
  props_to_show<<"PATH"<<"AREA";

  if (model == "Jiles-Atherton") {
    props_to_show<<"A"<<"K"<<"C"<<"Ms"
                  <<"alpha"<<"GAP";
    btnSelFromLib->setEnabled(true);
  } else if (model == "Ideal") {
    props_to_show<<"mu";
    btnSelFromLib->setEnabled(false);
  } else if (model == "Saturated") {
    props_to_show<<"mu"<<"Bm";
    btnSelFromLib->setEnabled(false);
  }

  tbwProperties->clearContents();
  tbwProperties->setRowCount(props_to_show.count());

  if (!first_run) {
    for (const auto &pp: comp->Props) {
      if (props_to_show.contains(pp->Name) ||
          pp->Name == "Model" || pp->Name == "CoreType") {
        pp->display = true;
      } else {
        pp->display = false;
      }
    }
  }

  fillPropertiesTable(props_to_show);

  tbwProperties->resizeColumnsToContents();

}

void MagCoreDialog::fillPropertiesTable(const QStringList &props_to_show)
{
  int row = 0;
  for (const auto &pp: comp->Props) {
    if (props_to_show.contains(pp->Name)) {
      QTableWidgetItem *itm1 = new QTableWidgetItem;
      itm1->setText(pp->Name);
      itm1->setFlags(itm1->flags() ^ Qt::ItemIsEditable);
      tbwProperties->setItem(row, 0, itm1);

      QTableWidgetItem *itm2 = new QTableWidgetItem;
      itm2->setText(pp->Value);
      tbwProperties->setItem(row, 1, itm2);

      QTableWidgetItem *itm3 = new QTableWidgetItem;
      itm3->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable | Qt::ItemIsSelectable);
      if (pp->display) {
        itm3->setCheckState(Qt::Checked);
      } else {
        itm3->setCheckState(Qt::Unchecked);
      }
      tbwProperties->setItem(row, 2, itm3);

      QTableWidgetItem *itm4 = new QTableWidgetItem;
      itm4->setText(pp->Description);
      itm4->setFlags(itm4->flags() ^ Qt::ItemIsEditable);
      tbwProperties->setItem(row, 3, itm4);

      row++;
    }
  }
}
