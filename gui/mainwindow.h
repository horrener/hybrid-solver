//
// Created by Artour on 12.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_MAINWINDOW_H
#define HYBRID_SOLVER_GUI_MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

namespace gui {

class Scene;
class GraphicsView;
class FaultTree;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void createMenus();
    void addFaultTree(const QString& path = "");

private slots:
    void newTree();
    void openTree();

    inline void addNodeToTree();
    inline void changeTreeNode();
    inline void removeTreeNode();

private:
    Ui::MainWindow *ui;

    std::vector<FaultTree*> _fault_trees;
};

} // gui
#endif//HYBRID_SOLVER_GUI_MAINWINDOW_H
