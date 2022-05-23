//
// Created by Artour on 12.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_MAINWINDOW_H
#define HYBRID_SOLVER_GUI_MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

namespace gui {

class Scene;
class GraphicsView;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void createMenus();

    Ui::MainWindow *ui;
    GraphicsView *_view;
    Scene *_scene;
};

} // gui
#endif//HYBRID_SOLVER_GUI_MAINWINDOW_H
