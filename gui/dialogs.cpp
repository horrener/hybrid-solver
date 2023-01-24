//
// Created by Artour on 21.05.2022.
//

#include "dialogs.h"
#include "event.h"

#include "../core/event.h"
#include "../core/parser.h"

#include "ui/ui_addgatedialog.h"
#include "ui/ui_addbasiceventdialog.h"
#include "ui/ui_langdialog.h"

#include <QFileDialog>
#include <QMessageBox>
#include <utility>

namespace gui {

AddGateDialog::AddGateDialog(Gate* src, const QStringList& operators, bool change, QWidget *parent) : QDialog(parent), ui(new Ui::AddGateDialog) {
    ui->setupUi(this);

    ui->parentLe->setEnabled(false);
    ui->operatorCb->addItems(operators);

    if (!change)
        ui->parentLe->setText(QString::fromStdString(src->node()->name()));
    else {
        this->setWindowTitle(tr("Alter"));

        if (src->parent())
            ui->parentLe->setText(QString::fromStdString(src->parent()->node()->name()));

        ui->nameLe->setText(QString::fromStdString(src->node()->name()));
        core::Gate::Operator operator_ = src->gate()->operator_();
        if (operator_ == core::Gate::AND)
            ui->operatorCb->setCurrentIndex(0);
        else
            ui->operatorCb->setCurrentIndex(1);
    }

    if (!change)
        _src = src;

    QObject::connect(ui->okBtn, &QPushButton::clicked, this, &QDialog::accept);
    QObject::connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

Gate *AddGateDialog::gate() {
    std::string operator_str = ui->operatorCb->currentText().toStdString();
    core::Gate::Operator operator_;
    if (operator_str == tr("AND").toStdString())
        operator_ = core::Gate::AND;
    else if (operator_str == tr("OR").toStdString())
        operator_ = core::Gate::OR;
    else
        throw std::bad_exception();

    std::string name = ui->nameLe->text().toStdString();
    auto core_gate = new core::Gate(operator_, name);
    return new Gate(core_gate, _src);
}

AddBasicEventDialog::AddBasicEventDialog(Gate *src, BasicEvent* basic_event, bool change, QWidget *parent) : QDialog(parent), ui(new Ui::AddBasicEventDialog) {
    ui->setupUi(this);

    ui->parentLe->setEnabled(false);

    if (!change)
        ui->parentLe->setText(QString::fromStdString(src->node()->name()));
    else {
        this->setWindowTitle(tr("Alter"));
        ui->parentLe->setText(QString::fromStdString(basic_event->parent()->node()->name()));
        ui->nameLe->setText(QString::fromStdString(basic_event->node()->name()));
        ui->probSb->setValue(basic_event->basicEvent()->prob());
    }

    if (!change)
        _src = src;

    QObject::connect(ui->okBtn, &QPushButton::clicked, this, &QDialog::accept);
    QObject::connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

BasicEvent *AddBasicEventDialog::basicEvent() {
    double prob = ui->probSb->value();
    std::string name = ui->nameLe->text().toStdString();
    auto basic_event_core = new core::BasicEvent(prob, name);
    return new BasicEvent(basic_event_core, _src);
}

AddPathDialog::AddPathDialog(FuncEvent *src, const QStringList& states, QWidget *parent)
    : QDialog(parent), _src(src) {
    this->setWindowTitle(tr("Add path"));
    this->setMinimumWidth(500);

    _layout = new QVBoxLayout();
    setLayout(_layout);

    _statesCb = new QComboBox();
    _statesCb->addItems(states);
    _layout->addWidget(_statesCb);

    _typeCb = new QComboBox();
    _typeCb->addItems({tr("Fault tree"), tr("Probability")});
    _layout->addWidget(_typeCb);

    _ftPage = new QWidget(this);
    _ftPageLayout = new QFormLayout();

    _pathLe = new QLineEdit();
    _pathLe->setEnabled(false);
    _browseBtn = new QPushButton();
    _browseBtn->setText("...");
    QObject::connect(_browseBtn, &QPushButton::clicked, this, [&]() {
        auto path = QFileDialog::getOpenFileName(this, tr("Choose file"), "", "XML files (*.xml *.txt)");
        if (path == "")
            return;

        _pathLe->setText(path);
    });
    auto pathLayout = new QHBoxLayout(this);
    pathLayout->addWidget(_pathLe);
    pathLayout->addWidget(_browseBtn);

    _ftPageLayout->addRow(tr("Location"), pathLayout);
    _ftPage->setLayout(_ftPageLayout);

    _probPage = new QWidget(this);
    _probPageLayout = new QFormLayout();
    _probSb = new QDoubleSpinBox(this);
    _probSb->setMinimum(0);
    _probSb->setMaximum(1);
    _probSb->setDecimals(5);
    _probSb->setSingleStep(0.0001);
    _probSb->setValue(0.1);
    _probPageLayout->addRow(tr("Probability"), _probSb);
    _probPage->setLayout(_probPageLayout);

    _stackedLayout = new QStackedLayout();
    _stackedLayout->addWidget(_ftPage);
    _stackedLayout->addWidget(_probPage);
    _layout->addItem(_stackedLayout);

    QObject::connect(_typeCb, QOverload<const QString&>::of(&QComboBox::textActivated), this, [&](const QString& type_) {
         if (type_ == tr("Fault tree"))
             _stackedLayout->setCurrentIndex(0);
         else if (type_ == tr("Probability"))
             _stackedLayout->setCurrentIndex(1);
    });

    _okBtn = new QPushButton("OK", this);
    _cancelBtn = new QPushButton(tr("Cancel"), this);
    QObject::connect(_okBtn, &QPushButton::clicked, this, &QDialog::accept);
    QObject::connect(_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    auto btnsLayout = new QHBoxLayout(this);
    btnsLayout->addSpacerItem(new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));
    btnsLayout->addWidget(_okBtn);
    btnsLayout->addWidget(_cancelBtn);
    _layout->addItem(btnsLayout);
}

Path *AddPathDialog::path() {
    core::Path::State state;
    if (_statesCb->currentText() == tr("Success"))
        state = core::Path::State::Success;
    else if (_statesCb->currentText() == tr("Failure"))
        state = core::Path::State::Failure;

    if (_typeCb->currentText() == tr("Fault tree"))
    {
        if (_pathLe->text().isEmpty()) {
            QMessageBox msg;
            msg.setText(tr("Path to fault tree location cannot be empty"));
            msg.setWindowTitle(tr("Error"));
            msg.setStandardButtons(QMessageBox::Ok);
            msg.setIcon(QMessageBox::Warning);
            msg.exec();
            return nullptr;
        }

        std::string error;
        auto ft = core::Parser::openFaultTree(_pathLe->text().toStdString().c_str(), error);
        if (!ft) {
            QMessageBox msg;
            msg.setText(QString::fromStdString(error));
            msg.setWindowTitle(tr("Error"));
            msg.setStandardButtons(QMessageBox::Ok);
            msg.setIcon(QMessageBox::Warning);
            msg.exec();
            return nullptr;
        }

        auto core_path = new core::Path(state, ft);
        auto path = new Path(core_path, _src);
        core_path->setFaultTreeSavePath(_pathLe->text().toStdString());
        return path;
    }
    else if (_typeCb->currentText() == tr("Probability"))
    {
        if (_probSb->value() < 0 || _probSb->value() > 1) {
            QMessageBox msg;
            msg.setText(tr("The probability value must be between 0 and 1 range!"));
            msg.setWindowTitle(tr("Error"));
            msg.setStandardButtons(QMessageBox::Ok);
            msg.setIcon(QMessageBox::Warning);
            msg.exec();
            return nullptr;
        }

        auto core_path = new core::Path(state, _probSb->value());
        auto path = new Path(core_path, _src);
        return path;
    }
    return nullptr;
}
AddForkSequenceDialog::AddForkSequenceDialog(Path *src, QWidget *parent)
    : QDialog(parent), _src(src) {
    this->setWindowTitle(tr("Add child"));
    this->setMinimumWidth(400);

    _layout = new QVBoxLayout();
    setLayout(_layout);

    _typeCb = new QComboBox();
    _typeCb->addItems({tr("Outcome event"), tr("Functional event")});

    _nameLe = new QLineEdit();

    auto formLayout = new QFormLayout(this);
    formLayout->addRow(tr("Type"), _typeCb);
    formLayout->addRow(tr("Name"), _nameLe);
    _layout->addLayout(formLayout);

    _okBtn = new QPushButton("OK", this);
    _cancelBtn = new QPushButton(tr("Cancel"), this);
    QObject::connect(_okBtn, &QPushButton::clicked, this, &QDialog::accept);
    QObject::connect(_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    auto btnsLayout = new QHBoxLayout(this);
    btnsLayout->addSpacerItem(new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));
    btnsLayout->addWidget(_okBtn);
    btnsLayout->addWidget(_cancelBtn);
    _layout->addItem(btnsLayout);
}

Event *AddForkSequenceDialog::event() {
    if (_nameLe->text().isEmpty()) {
        QMessageBox msg;
        msg.setText(tr("Name field cannot be empty!"));
        msg.setWindowTitle(tr("Error"));
        msg.setStandardButtons(QMessageBox::Ok);
        msg.setIcon(QMessageBox::Warning);
        msg.exec();
        return nullptr;
    }

    if (_typeCb->currentText() == tr("Outcome event"))
    {
        auto core_sequence = new core::Sequence(_nameLe->text().toStdString());
        auto sequence = new Sequence(core_sequence, _src);
        return sequence;
    }
    else if (_typeCb->currentText() == tr("Functional event"))
    {
        auto core_fork = new core::FuncEvent(_nameLe->text().toStdString());
        auto fork = new FuncEvent(core_fork, _src);
        return fork;
    }
    return nullptr;
}

LangDialog::LangDialog(QString current_language, QWidget *parent)
    : QDialog(parent), _current_lang(std::move(current_language)), ui(new Ui::LangDialog) {
    ui->setupUi(this);

    if (_current_lang == "en")
        ui->englishRb->setChecked(true);
    else
        ui->russianRb->setChecked(true);

    QObject::connect(ui->okBtn, &QPushButton::clicked, this, [&]() {
        _chosen_lang = ui->englishRb->isChecked() ? "en" : "ru";

        if (_current_lang == _chosen_lang) {
            reject();
            return;
        }

        QMessageBox msg;
        QString text = _chosen_lang == "en" ? "Restart required to complete changes" : "Необходима перезагрузка чтобы изменения вступили в силу";
        msg.setText(text);
        msg.setWindowTitle(_chosen_lang == "en" ? "Warning" : "Предупреждение");
        msg.setStandardButtons(QMessageBox::Ok);
        msg.setIcon(QMessageBox::Warning);
        msg.exec();
        accept();
    });
    QObject::connect(ui->cancelBtn, &QPushButton::clicked, this, &QDialog::reject);


}

QString LangDialog::language() const {
    return _chosen_lang;
}

}// namespace gui