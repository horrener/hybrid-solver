//
// Created by Artour on 12.05.2022.
//

#include "mainwindow.h"
#include "event.h"
#include "graphics_view.h"
#include "fault_tree.h"

#include "ui/ui_mainwindow.h"

#include "../core/parser.h"
#include "../core/fault_tree.h"

#include <iostream>

#include <QScrollBar>
#include <QMouseEvent>

namespace gui {

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 5000, 5000);

    view = new GraphicsView();
    view->setScene(scene);
    view->horizontalScrollBar()->setVisible(false);
    view->verticalScrollBar()->setVisible(false);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setRenderHint(QPainter::Antialiasing);
    view->setTransformationAnchor(QGraphicsView::NoAnchor);
    view->centerOn(scene->sceneRect().toRect().center());
    view->setZoom(70);
    ui->centralwidget->layout()->addWidget(view);

    /*auto gate = new Gate();
    gate->setPos(scene->sceneRect().center());
    scene->addItem(gate);*/

    auto ft = core::Parser::toFaultTree("../examples/charging.xml");
    auto fault_tree = FaultTree(ft, scene);
}

MainWindow::~MainWindow() {
    delete ui;
}

} // gui
