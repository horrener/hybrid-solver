//
// Created by Artour on 12.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_MAINWINDOW_H
#define HYBRID_SOLVER_GUI_MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

namespace gui {

class GraphicsView;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    GraphicsView *view;
    QGraphicsScene *scene;
};

} // gui
#endif//HYBRID_SOLVER_GUI_MAINWINDOW_H
