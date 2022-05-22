//
// Created by Artour on 21.05.2022.
//

#include "dialogs.h"
#include "event.h"

#include "../core/event.h"

#include "ui/ui_addgatedialog.h"

namespace gui {

AddGateDialog::AddGateDialog(Gate* src, const QStringList& operators, QWidget *parent) : QDialog(parent), ui(new Ui::AddGateDialog), _src(src) {
    ui->setupUi(this);

    ui->parentLe->setText(QString::fromStdString(src->node()->name()));
    ui->parentLe->setEnabled(false);

    ui->operatorCb->addItems(operators);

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
    return new Gate(core_gate);
}

}// namespace gui