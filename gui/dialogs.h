//
// Created by Artour on 21.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_DIALOGS_H
#define HYBRID_SOLVER_GUI_DIALOGS_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class AddGateDialog;
class AddBasicEventDialog;
}
QT_END_NAMESPACE

namespace gui {

class Gate;
class BasicEvent;

class AddGateDialog : public QDialog {
    Q_OBJECT
public:
    AddGateDialog(Gate* src, const QStringList& operators, bool change = false, QWidget* parent = nullptr);
    Gate* gate();

private:
    Ui::AddGateDialog* ui;
    Gate* _src = nullptr;
};

class AddBasicEventDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddBasicEventDialog(Gate* src, BasicEvent* basic_event = nullptr, bool change = false, QWidget* parent = nullptr);
    BasicEvent* basicEvent();

private:
    Ui::AddBasicEventDialog* ui;
    Gate* _src = nullptr;
};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_DIALOGS_H
