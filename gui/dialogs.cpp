//
// Created by Artour on 21.05.2022.
//

#include "dialogs.h"
#include "event.h"

#include "../core/event.h"
#include "../core/parser.h"

#include "ui/ui_addgatedialog.h"
#include "ui/ui_addbasiceventdialog.h"

#include <QFileDialog>
#include <QMessageBox>

namespace gui {

AddGateDialog::AddGateDialog(Gate* src, const QStringList& operators, bool change, QWidget *parent) : QDialog(parent), ui(new Ui::AddGateDialog) {
    ui->setupUi(this);

    ui->parentLe->setEnabled(false);
    ui->operatorCb->addItems(operators);

    if (!change)
        ui->parentLe->setText(QString::fromStdString(src->node()->name()));
    else {
        this->setWindowTitle("Изменить");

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
    if (operator_str == "И")
        operator_ = core::Gate::AND;
    else if (operator_str == "ИЛИ")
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
        this->setWindowTitle("Изменить");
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
    this->setWindowTitle("Добавить путь");
    this->setMinimumWidth(500);

    _layout = new QVBoxLayout();
    setLayout(_layout);

    _statesCb = new QComboBox();
    _statesCb->addItems(states);
    _layout->addWidget(_statesCb);

    _typeCb = new QComboBox();
    _typeCb->addItems({"Дерево отказов", "Вероятность"});
    _layout->addWidget(_typeCb);

    _ftPage = new QWidget(this);
    _ftPageLayout = new QFormLayout();

    _pathLe = new QLineEdit();
    _pathLe->setEnabled(false);
    _browseBtn = new QPushButton();
    _browseBtn->setText("...");
    QObject::connect(_browseBtn, &QPushButton::clicked, this, [&]() {
        auto path = QFileDialog::getOpenFileName(this, "Выберите файл", "", "XML files (*.xml *.txt)");
        if (path == "")
            return;

        _pathLe->setText(path);
    });
    auto pathLayout = new QHBoxLayout(this);
    pathLayout->addWidget(_pathLe);
    pathLayout->addWidget(_browseBtn);

    _ftPageLayout->addRow("Расположение", pathLayout);
    _ftPage->setLayout(_ftPageLayout);

    _probPage = new QWidget(this);
    _probPageLayout = new QFormLayout();
    _probSb = new QDoubleSpinBox(this);
    _probSb->setMinimum(0);
    _probSb->setMaximum(1);
    _probSb->setDecimals(5);
    _probSb->setSingleStep(0.0001);
    _probSb->setValue(0.1);
    _probPageLayout->addRow("Вероятность", _probSb);
    _probPage->setLayout(_probPageLayout);

    _stackedLayout = new QStackedLayout();
    _stackedLayout->addWidget(_ftPage);
    _stackedLayout->addWidget(_probPage);
    _layout->addItem(_stackedLayout);

    QObject::connect(_typeCb, QOverload<const QString&>::of(&QComboBox::textActivated), this, [&](const QString& type_) {
         if (type_ == "Дерево отказов")
             _stackedLayout->setCurrentIndex(0);
         else if (type_ == "Вероятность")
             _stackedLayout->setCurrentIndex(1);
    });

    _okBtn = new QPushButton("OK", this);
    _cancelBtn = new QPushButton("Отменить", this);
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
    if (_statesCb->currentText() == "Успех")
        state = core::Path::State::Success;
    else if (_statesCb->currentText() == "Отказ")
        state = core::Path::State::Failure;

    if (_typeCb->currentText() == "Дерево отказов")
    {
        if (_pathLe->text().isEmpty()) {
            QMessageBox msg;
            msg.setText("Путь к дереву отказов не можеть быть пустым!");
            msg.setWindowTitle("Ошибка");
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
            msg.setWindowTitle("Ошибка");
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
    else if (_typeCb->currentText() == "Вероятность")
    {
        if (_probSb->value() < 0 || _probSb->value() > 1) {
            QMessageBox msg;
            msg.setText("Значение вероятности должно быть в промежутке между 0 и 1!");
            msg.setWindowTitle("Ошибка");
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
    this->setWindowTitle("Добавить предка");
    this->setMinimumWidth(400);

    _layout = new QVBoxLayout();
    setLayout(_layout);

    _typeCb = new QComboBox();
    _typeCb->addItems({"Конечное событие", "Функциональное событие"});

    _nameLe = new QLineEdit();

    auto formLayout = new QFormLayout(this);
    formLayout->addRow("Тип", _typeCb);
    formLayout->addRow("Имя", _nameLe);
    _layout->addLayout(formLayout);

    _okBtn = new QPushButton("OK", this);
    _cancelBtn = new QPushButton("Отменить", this);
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
        msg.setText("Имя не может быть пустым!");
        msg.setWindowTitle("Ошибка");
        msg.setStandardButtons(QMessageBox::Ok);
        msg.setIcon(QMessageBox::Warning);
        msg.exec();
        return nullptr;
    }

    if (_typeCb->currentText() == "Конечное событие")
    {
        auto core_sequence = new core::Sequence(_nameLe->text().toStdString());
        auto sequence = new Sequence(core_sequence, _src);
        return sequence;
    }
    else if (_typeCb->currentText() == "Функциональное событие")
    {
        auto core_fork = new core::FuncEvent(_nameLe->text().toStdString());
        auto fork = new FuncEvent(core_fork, _src);
        return fork;
    }
    return nullptr;
}
}// namespace gui