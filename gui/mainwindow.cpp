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

#include "../3rd-party/nlohmann/json.hpp"

#include <iostream>
#include <fstream>

#include <QScrollBar>
#include <QMouseEvent>
#include <QFileDialog>
#include <QInputDialog>
#include <QTabBar>
#include <QMessageBox>

namespace gui {

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    createMenus();

    QObject::connect(ui->addBtn, &QPushButton::clicked, this, &MainWindow::addNodeToTree);
    QObject::connect(ui->changeBtn, &QPushButton::clicked, this, &MainWindow::changeTreeNode);
    QObject::connect(ui->removeBtn, &QPushButton::clicked, this, &MainWindow::removeTreeNode);

    ui->tabWidget->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);
    QObject::connect(ui->tabWidget->tabBar(), &QTabBar::customContextMenuRequested, this, &MainWindow::showTabBarContextMenu);
    QObject::connect(ui->tabWidget, &QTabWidget::tabCloseRequested, this, &MainWindow::closeTree);
    QObject::connect(ui->tabWidget, &QTabWidget::currentChanged, this, &MainWindow::currentTabChanged);

    QObject::connect(ui->zoomInBtn, &QPushButton::clicked, this, [&]() { zoomIn(); });
    QObject::connect(ui->zoomOutBtn, &QPushButton::clicked, this, [&]() { zoomOut(); });
    QObject::connect(ui->zoomSb, &QSpinBox::editingFinished, this, [&]() { setZoom(ui->zoomSb->value()); });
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

    _recent_trees_menu = fileMenu->addMenu("Последние");
    loadConfigFile();
    for (auto path: _recent_trees_paths)
        addToRecent(path, false, false);
    _recent_trees_menu->addSeparator();
    auto clearAct = new QAction("Очистить", this);
    QObject::connect(clearAct, &QAction::triggered, this, &MainWindow::clearRecent);
    _recent_trees_menu->addAction(clearAct);
    fileMenu->addSeparator();

    auto saveAct = new QAction("Сохранить", this);
    saveAct->setShortcut(QKeySequence::Save);
    QObject::connect(saveAct, &QAction::triggered, this, [&]() {
        saveTree(ui->tabWidget->currentIndex());
    });
    fileMenu->addAction(saveAct);

    auto saveAsAct = new QAction("Сохранить как", this);
    QObject::connect(saveAsAct, &QAction::triggered, this, [&]() {
        saveTree(ui->tabWidget->currentIndex(), true);
    });
    fileMenu->addAction(saveAsAct);

    auto saveAllAct = new QAction("Сохранить все", this);
    QObject::connect(saveAllAct, &QAction::triggered, this, [&]() {
        for (int i = 0; i < _fault_trees.size(); i++)
            saveTree(i);
    });
    fileMenu->addAction(saveAllAct);
    fileMenu->addSeparator();

    auto closeAct = new QAction("Закрыть", this);
    fileMenu->addAction(closeAct);
    fileMenu->addSeparator();

    auto quitAct = new QAction("Выход", this);
    QObject::connect(quitAct, &QAction::triggered, this, &MainWindow::close);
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
    auto filepath = QFileDialog::getOpenFileName(this, "Открыть файл", _fileDialogDir, "XML files (*.xml)");
    if (filepath == "")
        return;
    auto info = new QFileInfo(filepath);
    _fileDialogDir = info->absoluteDir().path();

    addFaultTree(filepath);
    addToRecent(filepath, true);
}

inline void MainWindow::changeTreeNode() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    if (current_tree_index < 0)
        return;
    _fault_trees[current_tree_index]->changeNode();
}

inline void MainWindow::removeTreeNode() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    if (current_tree_index < 0)
        return;
    _fault_trees[current_tree_index]->removeNode();
}

inline void MainWindow::addNodeToTree() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    if (current_tree_index < 0)
        return;
    _fault_trees[current_tree_index]->addNode();
}

void MainWindow::addFaultTree(QString path) {
    for (auto tree: _fault_trees)
        if (path == tree->save_path() && !path.isEmpty())
            return;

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
    QObject::connect(view, &GraphicsView::zoomChanged, this, &MainWindow::setZoomLevelText);
    view->setZoom(80);

    QString tabName = fault_tree->name();
    if (fault_tree->hasUnsavedChanges())
        tabName += "*";

    _fault_trees.push_back(fault_tree);
    int tab_index = ui->tabWidget->addTab(view, tabName);
    ui->tabWidget->setCurrentIndex(tab_index);

    QObject::connect(fault_tree, &FaultTree::changed, this, [this]() {
        auto ft = qobject_cast<FaultTree*>(sender());

        size_t tabIndex = -1;
        for (size_t i = 0; i < _fault_trees.size(); i++)
            if (_fault_trees[i] == ft)
                tabIndex = i;
        if (tabIndex < 0)
            return;

        ui->tabWidget->setTabText(static_cast<int>(tabIndex), ft->name() + "*");
    });
}

void MainWindow::saveConfigFile() {
    using json = nlohmann::json;
    json j;
    j["file_dialog_dir"] = _fileDialogDir.toStdString();

    std::vector<std::string> paths;
    for (const auto& path: _recent_trees_paths)
        paths.push_back(path.toStdString());
    j["recent_trees"] = paths;

    std::ofstream stream(_configFilePath.toStdString());
    stream << j;
    stream.close();
}

void MainWindow::loadConfigFile() {
    using json = nlohmann::json;
    json j;

    std::ifstream stream(_configFilePath.toStdString());
    if (!stream.is_open())
        return;
    stream >> j;

    _recent_trees_paths.clear();
    auto paths = j["recent_trees"].get<std::vector<std::string>>();
    for (const auto& path : paths)
        _recent_trees_paths.push_back(QString::fromStdString(path));

    auto file_dialog_dir = j["file_dialog_dir"].get<std::string>();
    _fileDialogDir = QString::fromStdString(file_dialog_dir);
}

void MainWindow::addToRecent(QString path, bool save, bool newly) {
    for (const auto& _recent_tree_path : _recent_trees_paths)
        if (_recent_tree_path == path && newly)
            return;

    auto info = new QFileInfo(path);
    auto recentAct = new QAction(info->baseName(), this);
    _recent_trees_actions_paths[recentAct] = path;
    if (_recent_trees_menu->isEmpty())
        _recent_trees_menu->addAction(recentAct);
    else
        _recent_trees_menu->insertAction(_recent_trees_menu->actions()[0], recentAct);
    QObject::connect(recentAct, &QAction::triggered, this, [&]() {
        if (_recent_trees_actions_paths.find(qobject_cast<QAction*>(sender())) == _recent_trees_actions_paths.end())
            return;
        addFaultTree(_recent_trees_actions_paths[qobject_cast<QAction*>(sender())]);
    });

    if (save) {
        _recent_trees_paths.push_back(path);
        saveConfigFile();
    }
}

void MainWindow::clearRecent() {
    _recent_trees_paths.clear();
    saveConfigFile();
    _recent_trees_menu->clear();
    _recent_trees_menu->addSeparator();

    auto clearAct = new QAction("Очистить", this);
    QObject::connect(clearAct, &QAction::triggered, this, &MainWindow::clearRecent);
    _recent_trees_menu->addAction(clearAct);
}

void MainWindow::closeEvent(QCloseEvent *event) {
    for (auto fault_tree : _fault_trees)
        if (fault_tree->hasUnsavedChanges()) {
            QMessageBox msgBox;
            msgBox.setWindowTitle("Предупреждение");
            msgBox.setText("Имеются несохраненные изменения! Всё равно закрыть?");
            msgBox.setIcon(QMessageBox::Warning);
            msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
            int ret = msgBox.exec();

            if (ret == QMessageBox::Cancel || ret == QMessageBox::No) {
                event->ignore();
                return;
            }
            return;
        }

    saveConfigFile();
}

void MainWindow::saveTree(int tabIndex, bool ask_path) {
    if (tabIndex < 0)
        return;

    auto fault_tree = _fault_trees[tabIndex];

    QString path = "";
    if (ask_path || fault_tree->save_path().isEmpty()) {
        path = QFileDialog::getOpenFileName(this, "Выберите файл", _fileDialogDir, "XML files (*.xml *.txt)");
        if (path == "")
            return;
        auto info = new QFileInfo(path);
        _fileDialogDir = info->absoluteDir().path();
    }

    if (!path.isEmpty() && path != fault_tree->save_path()) {
        for (auto & _recent_trees_path : _recent_trees_paths)
            if (fault_tree->save_path() == _recent_trees_path)
                _recent_trees_path = path;

        for (auto& pair : _recent_trees_actions_paths)
            if (pair.second == fault_tree->save_path())
                pair.second = path;
    }

    if (fault_tree->hasUnsavedChanges() || ask_path)
        fault_tree->save(path);

    ui->tabWidget->setTabText(tabIndex, fault_tree->name());
}

void MainWindow::showTabBarContextMenu(const QPoint& point) {
    if (point.isNull())
        return;

    int tabIndex = ui->tabWidget->tabBar()->tabAt(point);
    auto fault_tree = _fault_trees[tabIndex];

    QMenu menu;
    auto renameAct = menu.addAction("Переименовать");
    QObject::connect(renameAct, &QAction::triggered, this, [&fault_tree, this]() {
        bool ok;
        QString new_name = QInputDialog::getText(this, "Ввод", "Введите новое имя:", QLineEdit::Normal, nullptr, &ok);
        if (ok && !new_name.isEmpty()) {
            fault_tree->setName(new_name);
        }
    });

    menu.addSeparator();
    auto saveAct = menu.addAction("Сохранить");
    QObject::connect(saveAct, &QAction::triggered, this, [this, &tabIndex]() {
        saveTree(tabIndex);
    });

    menu.exec(ui->tabWidget->tabBar()->mapToGlobal(point));
}

void MainWindow::closeTree(int tabIndex) {
    auto ft = _fault_trees[tabIndex];
    if (ft->hasUnsavedChanges()) {
        QMessageBox msgBox;
        msgBox.setWindowTitle("Предупреждение");
        msgBox.setText("Имеются несохраненные изменения! Всё равно закрыть?");
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        int ret = msgBox.exec();

        if (ret == QMessageBox::Cancel || ret == QMessageBox::No) {
            return;
        }
    }

    auto iter = std::find(_fault_trees.begin(), _fault_trees.end(), ft);
    _fault_trees.erase(iter);
    delete ft;

    ui->tabWidget->removeTab(tabIndex);
}

void MainWindow::currentTabChanged(int tabIndex) {
    if (tabIndex < 0)
        return;

    auto ft = _fault_trees[tabIndex];
    auto scene = ft->scene();
    auto view = dynamic_cast<GraphicsView*>(scene->views()[0]);
    setZoomLevelText(view->zoom());
}

void MainWindow::setZoomLevelText(int level) {
    ui->zoomSb->setValue(level);
}

void MainWindow::zoomOut(int deltaLevel) {
    int tabIndex = ui->tabWidget->currentIndex();
    if (tabIndex < 0)
        return;

    auto view = dynamic_cast<GraphicsView*>(ui->tabWidget->widget(tabIndex));
    view->zoomOut(deltaLevel);
}

void MainWindow::zoomIn(int deltaLevel) {
    int tabIndex = ui->tabWidget->currentIndex();
    if (tabIndex < 0)
        return;

    auto view = dynamic_cast<GraphicsView*>(ui->tabWidget->widget(tabIndex));
    view->zoomIn(deltaLevel);
}

void MainWindow::setZoom(int level) {
    int tabIndex = ui->tabWidget->currentIndex();
    if (tabIndex < 0)
        return;

    auto view = dynamic_cast<GraphicsView*>(ui->tabWidget->widget(tabIndex));
    view->setZoom(level);
}


} // gui
