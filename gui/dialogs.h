//
// Created by Artour on 21.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_DIALOGS_H
#define HYBRID_SOLVER_GUI_DIALOGS_H

#include <QDialog>
#include <QVBoxLayout>
#include <QComboBox>
#include <QStackedLayout>
#include <QFormLayout>
#include <QDoubleSpinBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class AddGateDialog;
class AddBasicEventDialog;
class LangDialog;
}
QT_END_NAMESPACE

namespace gui {

class Gate;
class BasicEvent;
class FuncEvent;
class Path;
class Event;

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

class AddPathDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddPathDialog(FuncEvent* src, const QStringList& states, QWidget* parent = nullptr);
    Path* path();

private:
    QVBoxLayout* _layout;
    QComboBox* _statesCb;
    QComboBox* _typeCb;
    QStackedLayout* _stackedLayout;
    QFormLayout* _ftPageLayout;
    QFormLayout* _probPageLayout;

    QLineEdit* _pathLe;
    QPushButton* _browseBtn;
    QDoubleSpinBox* _probSb;

    QWidget* _ftPage;
    QWidget* _probPage;

    QPushButton* _okBtn;
    QPushButton* _cancelBtn;

    FuncEvent* _src;
};

class AddForkSequenceDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddForkSequenceDialog(Path* src, QWidget* parent = nullptr);
    Event* event();

private:
    QVBoxLayout* _layout;
    QComboBox* _typeCb;
    QLineEdit* _nameLe;

    QPushButton* _okBtn;
    QPushButton* _cancelBtn;

    Path* _src;
};

class LangDialog : public QDialog {
    Q_OBJECT
public:
    explicit LangDialog(QString current_language, QWidget* parent = nullptr);

    [[nodiscard]] QString language() const;

    Ui::LangDialog* ui;

private:
    QString _chosen_lang;
    QString _current_lang;
};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_DIALOGS_H
