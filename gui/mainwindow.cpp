//
// Created by Artour on 12.05.2022.
//

#include "mainwindow.h"
#include "ui/ui_mainwindow.h"

#include <graphviz/gvc.h>
#include <iostream>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
}

MainWindow::~MainWindow() {
    delete ui;
}
