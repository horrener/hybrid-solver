//
// Created by Artour on 03.06.2022.
//

#include "computewindow.h"

#include "ui/ui_computeftwindow.h"
#include "ui/ui_computeetwindow.h"

#include "../core/solver.h"

namespace gui {

ComputeFTWindow::ComputeFTWindow(core::FaultTree *ft, QWidget *parent)
            : _ft(ft), QDialog(parent), ui(new Ui::ComputeFTWindow) {
    ui->setupUi(this);

    QObject::connect(ui->closeBtn, &QPushButton::clicked, this, &ComputeFTWindow::reject);
    QObject::connect(ui->computeBtn, &QPushButton::clicked, this, &ComputeFTWindow::compute);
}

void ComputeFTWindow::compute() {
    double prob;
    core::Solver solver;
    core::Solver::FTSolverType type;

    if (ui->bddRb->isChecked())
        type = core::Solver::FTSolverType::BDD;
    else if (ui->bottomUpRb->isChecked())
        type = core::Solver::FTSolverType::BottomUp;
    else
        return;

    prob = solver.analyze(_ft, type);
    if (type == core::Solver::FTSolverType::BDD)
        prob = 1 - prob;

    ui->probLabel->setText(QString::number(prob));
}

ComputeETWindow::ComputeETWindow(core::EventTree *et, QWidget *parent)
            : _et(et), QDialog(parent), ui(new Ui::ComputeETWindow) {
    ui->setupUi(this);

    QObject::connect(ui->closeBtn, &QPushButton::clicked, this, &ComputeETWindow::reject);
    QObject::connect(ui->computeBtn, &QPushButton::clicked, this, &ComputeETWindow::compute);

    ui->table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeMode::Stretch);
    ui->table->setHorizontalHeaderLabels({tr("Event name"), tr("Probability")});
}

void ComputeETWindow::compute() {
    auto table = core::ETSolver::analyze(_et);

    ui->table->setRowCount(table.size());
    int i = 0;
    for (const auto& it : table) {
        ui->table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(it.first)));
        ui->table->setItem(i, 1, new QTableWidgetItem(QString::number(it.second)));

        i++;
    }

}
}// namespace gui