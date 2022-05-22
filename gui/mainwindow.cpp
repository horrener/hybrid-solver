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

    auto ft = core::Parser::toFaultTree("../examples/charging.xml");
    auto fault_tree = new FaultTree(ft, _scene);

    QObject::connect(ui->addBtn, &QPushButton::clicked, fault_tree, &FaultTree::addNode);
    QObject::connect(ui->changeBtn, &QPushButton::clicked, fault_tree, &FaultTree::changeNode);
    QObject::connect(ui->removeBtn, &QPushButton::clicked, fault_tree, &FaultTree::removeNode);
}

MainWindow::~MainWindow() {
    delete ui;
}

} // gui
