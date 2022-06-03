//
// Created by Artour on 03.06.2022.
//

#ifndef HYBRID_SOLVER_GUI_COMPUTEWINDOW_H
#define HYBRID_SOLVER_GUI_COMPUTEWINDOW_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class ComputeFTWindow;
class ComputeETWindow;
}
QT_END_NAMESPACE

namespace core {
class FaultTree;
class EventTree;
}

namespace gui {

class ComputeFTWindow : public QDialog {
    Q_OBJECT
public:
    explicit ComputeFTWindow(core::FaultTree* ft, QWidget* parent = nullptr);

private:
    void compute();

    Ui::ComputeFTWindow* ui;
    core::FaultTree* _ft;
};

class ComputeETWindow : public QDialog {
    Q_OBJECT
public:
    explicit ComputeETWindow(core::EventTree* et, QWidget* parent = nullptr);

private:
    void compute();

    Ui::ComputeETWindow* ui;
    core::EventTree* _et;
};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_COMPUTEWINDOW_H
