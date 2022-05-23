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

namespace gui {

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    _scene = new Scene(this);
    _scene->setSceneRect(0, 0, 5000, 5000);

    _view = new GraphicsView();
    _view->setScene(_scene);
    _view->horizontalScrollBar()->setVisible(false);
    _view->verticalScrollBar()->setVisible(false);
    _view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _view->setRenderHint(QPainter::Antialiasing);
    _view->setTransformationAnchor(QGraphicsView::NoAnchor);
    _view->centerOn(_scene->sceneRect().toRect().center());
    _view->setZoom(70);
    ui->centralwidget->layout()->addWidget(_view);

    createMenus();

    auto ft = core::Parser::openFaultTree("../examples/charging.xml");
    auto fault_tree = new FaultTree(ft, _scene);

    QObject::connect(ui->addBtn, &QPushButton::clicked, fault_tree, &FaultTree::addNode);
    QObject::connect(ui->changeBtn, &QPushButton::clicked, fault_tree, &FaultTree::changeNode);
    QObject::connect(ui->removeBtn, &QPushButton::clicked, fault_tree, &FaultTree::removeNode);
}

MainWindow::~MainWindow() {
    delete ui;
    delete _view;
    delete _scene;
}

void MainWindow::createMenus() {
    auto fileMenu = ui->menubar->addMenu("&Файл");
    auto newAct = new QAction("Новый", this);
    fileMenu->addAction(newAct);

    auto openAct = new QAction("Открыть", this);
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
    editMenu->addAction(addAct);

    auto changeAct = new QAction("Изменить", this);
    editMenu->addAction(changeAct);

    auto removeAct = new QAction("Удалить", this);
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


} // gui
