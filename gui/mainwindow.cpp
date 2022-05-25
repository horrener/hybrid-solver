//
// Created by Artour on 12.05.2022.
//

#include "mainwindow.h"
#include "event.h"
#include "graphics_view.h"
#include "fault_tree.h"
#include "scene.h"

#include "ui/ui_mainwindow.h"

#include "../core/parser.h"
#include "../core/fault_tree.h"

#include <iostream>

#include <QScrollBar>
#include <QMouseEvent>
#include <QFileDialog>

namespace gui {

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    createMenus();

    QObject::connect(ui->addBtn, &QPushButton::clicked, this, &MainWindow::addNodeToTree);
    QObject::connect(ui->changeBtn, &QPushButton::clicked, this, &MainWindow::changeTreeNode);
    QObject::connect(ui->removeBtn, &QPushButton::clicked, this, &MainWindow::removeTreeNode);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::createMenus() {
    auto fileMenu = ui->menubar->addMenu("&Файл");
    auto newAct = new QAction("Новый", this);
    QObject::connect(newAct, &QAction::triggered, this, &MainWindow::newTree);
    fileMenu->addAction(newAct);

    auto openAct = new QAction("Открыть", this);
    QObject::connect(openAct, &QAction::triggered, this, &MainWindow::openTree);
    fileMenu->addAction(openAct);

    auto recentMenu = fileMenu->addMenu("Последние");
    recentMenu->addAction("test!");
    fileMenu->addSeparator();

    auto saveAct = new QAction("Сохранить", this);
    saveAct->setShortcut(QKeySequence::Save);
    fileMenu->addAction(saveAct);

    auto saveAsAct = new QAction("Сохранить как", this);
    fileMenu->addAction(saveAsAct);

    auto saveAllAct = new QAction("Сохранить все", this);
    fileMenu->addAction(saveAllAct);
    fileMenu->addSeparator();

    auto closeAct = new QAction("Закрыть", this);
    fileMenu->addAction(closeAct);
    fileMenu->addSeparator();

    auto quitAct = new QAction("Выход", this);
    fileMenu->addAction(quitAct);


    auto editMenu = ui->menubar->addMenu("Редактировать");
    auto addAct = new QAction("Добавить", this);
    QObject::connect(addAct, &QAction::triggered, this, &MainWindow::addNodeToTree);
    editMenu->addAction(addAct);

    auto changeAct = new QAction("Изменить", this);
    QObject::connect(changeAct, &QAction::triggered, this, &MainWindow::changeTreeNode);
    editMenu->addAction(changeAct);

    auto removeAct = new QAction("Удалить", this);
    QObject::connect(removeAct, &QAction::triggered, this, &MainWindow::removeTreeNode);
    editMenu->addAction(removeAct);


    auto viewMenu = ui->menubar->addMenu("&Вид");
    auto zoomInAct = new QAction("Приблизить", this);
    viewMenu->addAction(zoomInAct);

    auto zoomOutAct = new QAction("Отдалить", this);
    viewMenu->addAction(zoomOutAct);


    auto calcAct = new QAction("Расчет", this);
    menuBar()->addAction(calcAct);


    auto aboutMenu = ui->menubar->addMenu("Справка");
    auto aboutProgramAct = new QAction("О программе", this);
    aboutMenu->addAction(aboutProgramAct);
    aboutMenu->addSeparator();

    auto aboutQtAct = new QAction("О Qt", this);
    aboutMenu->addAction(aboutQtAct);
}

void MainWindow::newTree() {
    addFaultTree();
}

void MainWindow::openTree() {
    auto filepath = QFileDialog::getOpenFileName(this, "Открыть файл", "~", "XML files (*.xml)");
    if (filepath == "")
        return;

    addFaultTree(filepath);
}

inline void MainWindow::changeTreeNode() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    _fault_trees[current_tree_index]->changeNode();
}

inline void MainWindow::removeTreeNode() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    _fault_trees[current_tree_index]->removeNode();
}

inline void MainWindow::addNodeToTree() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    _fault_trees[current_tree_index]->addNode();
}

void MainWindow::addFaultTree(const QString& path) {
    auto scene = new Scene(this);
    scene->setSceneRect(0, 0, 5000, 5000);

    FaultTree* fault_tree = nullptr;
    if (path == "")
        fault_tree = new FaultTree(scene);
    else {
        auto ft = core::Parser::openFaultTree(path.toStdString().c_str());
        fault_tree = new FaultTree(ft, scene, path);
    }

    auto view = new GraphicsView();
    view->setScene(scene);
    view->horizontalScrollBar()->setVisible(false);
    view->verticalScrollBar()->setVisible(false);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setRenderHint(QPainter::Antialiasing);
    view->setTransformationAnchor(QGraphicsView::NoAnchor);
    view->centerOn(scene->sceneRect().toRect().center());
    view->setZoom(80);

    int tab_index = ui->tabWidget->addTab(view, fault_tree->name());
    ui->tabWidget->setCurrentIndex(tab_index);

    _fault_trees.push_back(fault_tree);
}


} // gui
