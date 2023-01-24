//
// Created by Artour on 12.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_MAINWINDOW_H
#define HYBRID_SOLVER_GUI_MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QMenu>
#include <QToolButton>
#include <QSpinBox>
#include <QTranslator>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

namespace core {
class FaultTree;
class EventTree;
}

namespace gui {

class Tree;
class FTScene;
class GraphicsView;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    void createMenus();
    void createToolButtons();
    void connectSignals();

    void addTree(QString path = "");
    void addFaultTree(core::FaultTree* ft = nullptr, QString path = "");
    void addEventTree(core::EventTree* et = nullptr, QString path = "");

    void saveConfigFile();
    void loadConfigFile();
    void loadTranslation();
    void addToRecent(QString path, bool save = false, bool newly = true);
    void clearRecent();

private slots:
    void newTree();
    void openTree();
    void saveTree(int tabIndex, bool ask_path = false);
    void closeTree(int tabIndex);

    void showTabBarContextMenu(const QPoint& point);
    void currentTabChanged(int tabIndex);

    void setZoomLevelText(int level);
    void setZoom(int level);
    void zoomIn(int deltaLevel = 5);
    void zoomOut(int deltaLevel = 5);

    void addNodeToTree();
    void changeTreeNode();
    void removeTreeNode();

    void compute();

private:
    Ui::MainWindow *ui;

    QToolButton* newBtn;
    QToolButton* openBtn;
    QToolButton* saveBtn;
    QToolButton* saveAsBtn;
    QToolButton* closeBtn;
    QToolButton* addBtn;
    QToolButton* changeBtn;
    QToolButton* removeBtn;
    QToolButton* runBtn;
    QToolButton* zoomInBtn;
    QToolButton* zoomOutBtn;
    QSpinBox* zoomSb;

    std::vector<Tree*> _trees;

    std::vector<QString> _recent_trees_paths;
    std::unordered_map<QAction*, QString> _recent_trees_actions_paths;
    QMenu* _recent_trees_menu;

    QTranslator _translator;

    QString _configFilePath = "config.json";
    QString _fileDialogDir = "";
    QString _lang = "";
};

} // gui
#endif//HYBRID_SOLVER_GUI_MAINWINDOW_H
