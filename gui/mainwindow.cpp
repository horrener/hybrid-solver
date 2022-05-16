//
// Created by Artour on 12.05.2022.
//

#include "mainwindow.h"
#include "ui/ui_mainwindow.h"
#include "event.h"
#include "graphics_view.h"

#include <graphviz/gvc.h>
#include <iostream>

#include <QScrollBar>
#include <QMouseEvent>

namespace gui {

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 2000, 2000);

    view = new GraphicsView();
    view->setScene(scene);
    view->horizontalScrollBar()->setVisible(false);
    view->verticalScrollBar()->setVisible(false);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setRenderHint(QPainter::Antialiasing);
    view->setTransformationAnchor(QGraphicsView::NoAnchor);
    view->centerOn(scene->sceneRect().toRect().center());
    ui->centralwidget->layout()->addWidget(view);

    auto gate = new Gate();
    gate->setPos(scene->sceneRect().center());
    scene->addItem(gate);
}

MainWindow::~MainWindow() {
    delete ui;
}

} // gui
