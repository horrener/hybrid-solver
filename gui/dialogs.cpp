//
// Created by Artour on 21.05.2022.
//

#include "dialogs.h"
#include "event.h"

#include "../core/event.h"

#include "ui/ui_addgatedialog.h"
#include "ui/ui_addbasiceventdialog.h"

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

}// namespace gui