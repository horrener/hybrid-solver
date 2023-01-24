//
// Created by Artour on 12.05.2022.
//

#include "mainwindow.h"
#include "event.h"
#include "graphics_view.h"
#include "fault_tree.h"
#include "event_tree.h"
#include "scene.h"
#include "computewindow.h"
#include "dialogs.h"

#include "ui/ui_mainwindow.h"

#include "../core/parser.h"
#include "../core/fault_tree.h"
#include "../core/event_tree.h"

#include "../3rd-party/nlohmann/json.hpp"

#include <iostream>
#include <fstream>
#include <utility>

#include <QScrollBar>
#include <QMouseEvent>
#include <QFileDialog>
#include <QInputDialog>
#include <QTabBar>
#include <QMessageBox>
#include <QStyle>
#include <QDebug>


namespace gui {

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    loadConfigFile();
    loadTranslation();

    createMenus();
    createToolButtons();
    connectSignals();

    ui->tabWidget->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::createMenus() {
    auto fileMenu = ui->menubar->addMenu(tr("File"));
    auto newAct = new QAction(style()->standardIcon(QStyle::SP_FileDialogNewFolder), tr("New"), this);
    newAct->setShortcut(QKeySequence::New);
    QObject::connect(newAct, &QAction::triggered, this, &MainWindow::newTree);
    fileMenu->addAction(newAct);

    auto openAct = new QAction(style()->standardIcon(QStyle::SP_DialogOpenButton), tr("Open"), this);
    openAct->setShortcut(QKeySequence::Open);
    QObject::connect(openAct, &QAction::triggered, this, &MainWindow::openTree);
    fileMenu->addAction(openAct);

    _recent_trees_menu = fileMenu->addMenu(tr("Recent"));
    for (auto path: _recent_trees_paths)
        addToRecent(path, false, false);
    _recent_trees_menu->addSeparator();
    auto clearAct = new QAction(tr("Clear"), this);
    QObject::connect(clearAct, &QAction::triggered, this, &MainWindow::clearRecent);
    _recent_trees_menu->addAction(clearAct);
    fileMenu->addSeparator();

    auto saveAct = new QAction(style()->standardIcon(QStyle::SP_DialogSaveButton), tr("Save"), this);
    saveAct->setShortcut(QKeySequence::Save);
    QObject::connect(saveAct, &QAction::triggered, this, [&]() {
        saveTree(ui->tabWidget->currentIndex());
    });
    fileMenu->addAction(saveAct);

    auto saveAsAct = new QAction(tr("Save as"), this);
    saveAsAct->setShortcut(QKeySequence::SaveAs);
    QObject::connect(saveAsAct, &QAction::triggered, this, [&]() {
        saveTree(ui->tabWidget->currentIndex(), true);
    });
    fileMenu->addAction(saveAsAct);

    auto saveAllAct = new QAction(style()->standardIcon(QStyle::SP_DialogSaveAllButton), tr("Save all"), this);
    saveAllAct->setShortcut(QKeySequence("Ctrl+Shift+S"));
    QObject::connect(saveAllAct, &QAction::triggered, this, [&]() {
        for (int i = 0; i < _trees.size(); i++)
            saveTree(i);
    });
    fileMenu->addAction(saveAllAct);
    fileMenu->addSeparator();

    auto closeAct = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton), tr("Close"), this);
    closeAct->setShortcut(QKeySequence("Ctrl+W"));
    QObject::connect(closeAct, &QAction::triggered, this, [&]() { closeTree(ui->tabWidget->currentIndex()); });
    fileMenu->addAction(closeAct);
    fileMenu->addSeparator();

    auto quitAct = new QAction(tr("Quit"), this);
    quitAct->setShortcut(QKeySequence::Quit);
    QObject::connect(quitAct, &QAction::triggered, this, &MainWindow::close);
    fileMenu->addAction(quitAct);


    auto editMenu = ui->menubar->addMenu(tr("Edit"));
    auto addAct = new QAction(QIcon(":/icons/add_action.svg"),tr("Add"), this);
    QObject::connect(addAct, &QAction::triggered, this, &MainWindow::addNodeToTree);
    editMenu->addAction(addAct);

    auto changeAct = new QAction(QIcon(":/icons/edit_action.svg"),tr("Alter"), this);
    QObject::connect(changeAct, &QAction::triggered, this, &MainWindow::changeTreeNode);
    editMenu->addAction(changeAct);

    auto removeAct = new QAction(QIcon(":/icons/remove_action.svg"), tr("Delete"), this);
    removeAct->setShortcut(QKeySequence::Delete);
    QObject::connect(removeAct, &QAction::triggered, this, &MainWindow::removeTreeNode);
    editMenu->addAction(removeAct);


    auto viewMenu = ui->menubar->addMenu(tr("View"));
    auto zoomInAct = new QAction(tr("Zoom in"), this);
    zoomInAct->setShortcut(QKeySequence::ZoomIn);
    QObject::connect(zoomInAct, &QAction::triggered, this, [&]() { zoomIn(); });
    viewMenu->addAction(zoomInAct);

    auto zoomOutAct = new QAction(tr("Zoom out"), this);
    zoomOutAct->setShortcut(QKeySequence::ZoomOut);
    QObject::connect(zoomOutAct, &QAction::triggered, this, [&]() { zoomOut(); });
    viewMenu->addAction(zoomOutAct);


    auto calcAct = new QAction(tr("Compute"), this);
    QObject::connect(calcAct, &QAction::triggered, this, &MainWindow::compute);
    menuBar()->addAction(calcAct);

    auto settingsMenu = ui->menubar->addMenu(tr("Settings"));
    auto languageAct = new QAction(tr("Language"), this);
    QObject::connect(languageAct, &QAction::triggered, this, [&]() {
            auto dialog = new LangDialog(_lang);
            if (dialog->exec() == QDialog::Rejected)
                return;
            _lang = dialog->language();
            saveConfigFile();
    });
    settingsMenu->addAction(languageAct);

    auto aboutMenu = ui->menubar->addMenu(tr("Help"));
    auto aboutProgramAct = new QAction(QIcon(":/icons/about_action.svg"), tr("About"), this);
    aboutMenu->addAction(aboutProgramAct);
    aboutMenu->addSeparator();

    auto aboutQtAct = new QAction(tr("About Qt"), this);
    aboutMenu->addAction(aboutQtAct);
}

void MainWindow::newTree() {
    bool ok;
    auto item = QInputDialog::getItem(nullptr, tr("Type"), tr("Specify type of the tree"), {tr("Fault tree"), tr("Event tree")}, 0, false, &ok);
    if (!ok or item.isEmpty())
        return;

    if (item == tr("Fault tree"))
        addFaultTree();
    else if (item == tr("Event tree"))
        addEventTree();
}

void MainWindow::openTree() {
    auto filepath = QFileDialog::getOpenFileName(this, tr("Open file"), _fileDialogDir, "XML files (*.xml)");
    if (filepath == "")
        return;
    auto info = new QFileInfo(filepath);
    _fileDialogDir = info->absoluteDir().path();

    addTree(filepath);
    addToRecent(filepath, true);
}

void MainWindow::changeTreeNode() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    if (current_tree_index < 0)
        return;
    _trees[current_tree_index]->changeNode();
}

void MainWindow::removeTreeNode() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    if (current_tree_index < 0)
        return;
    _trees[current_tree_index]->removeNode();
}

void MainWindow::addNodeToTree() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    if (current_tree_index < 0)
        return;
    _trees[current_tree_index]->addNode();
}

void MainWindow::addTree(QString path)  {
    for (auto tree: _trees)
        if (path == tree->save_path() && !path.isEmpty())
            return;

    std::string error;
    auto tree_pair = core::Parser::openFile(path.toStdString().c_str(), error);
    if (!tree_pair.first && !tree_pair.second) {
        QMessageBox msgBox;
        msgBox.setIcon(QMessageBox::Critical);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setWindowTitle(tr("Parsing error"));
        msgBox.setText(QString::fromStdString(error));
        msgBox.exec();
        return;
    }

    if (tree_pair.first)
        addFaultTree(tree_pair.first, path);
    else if (tree_pair.second)
        addEventTree(tree_pair.second, path);
}

void MainWindow::addFaultTree(core::FaultTree* ft, QString path) {
    auto scene = new FTScene(this);
    scene->setSceneRect(0, 0, 5000, 5000);

    FaultTree* fault_tree = nullptr;
    if (!ft)
        fault_tree = new FaultTree(scene);
    else {
        fault_tree = new FaultTree(ft, scene, std::move(path));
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

    _trees.push_back(fault_tree);
    int tab_index = ui->tabWidget->addTab(view, tabName);
    ui->tabWidget->setCurrentIndex(tab_index);

    QObject::connect(fault_tree, &FaultTree::changed, this, [this]() {
        auto ft = qobject_cast<FaultTree*>(sender());

        size_t tabIndex = -1;
        for (size_t i = 0; i < _trees.size(); i++)
            if (_trees[i] == ft)
                tabIndex = i;
        if (tabIndex < 0)
            return;

        ui->tabWidget->setTabText(static_cast<int>(tabIndex), ft->name() + "*");
    });
}

void MainWindow::addEventTree(core::EventTree* et, QString path) {
    auto scene = new ETScene(this);
    scene->setSceneRect(0, 0, 5000, 5000);

    EventTree* event_tree = nullptr;
    if (!et)
        event_tree = new EventTree(scene);
    else {
        event_tree = new EventTree(et, scene, std::move(path));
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

    QString tabName = event_tree->name();
    if (event_tree->hasUnsavedChanges())
        tabName += "*";

    _trees.push_back(event_tree);
    int tab_index = ui->tabWidget->addTab(view, tabName);
    ui->tabWidget->setCurrentIndex(tab_index);

    QObject::connect(event_tree, &EventTree::changed, this, [this]() {
        auto et = qobject_cast<EventTree*>(sender());

        size_t tabIndex = -1;
        for (size_t i = 0; i < _trees.size(); i++)
            if (_trees[i] == et)
                tabIndex = i;
        if (tabIndex < 0)
            return;

        ui->tabWidget->setTabText(static_cast<int>(tabIndex), et->name() + "*");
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

    j["lang"] = _lang.toStdString();

    std::ofstream stream(_configFilePath.toStdString());
    stream << j;
    stream.close();
}

void MainWindow::loadTranslation() {
    // TODO: preferably make it on main.cpp level

    if (_lang.isEmpty()) {
        auto lang = QLocale::system().name();
        if (lang.startsWith("ru"))
            _lang = lang;
        else
            _lang = "en";
    }
    if (_lang == "en")
        return;

    _translator.load("../gui/ru_RU.ts");
    QApplication::installTranslator(&_translator);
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

    auto lang = j["lang"].get<std::string>();
    _lang = QString::fromStdString(lang);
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
        addTree(_recent_trees_actions_paths[qobject_cast<QAction*>(sender())]);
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

    auto clearAct = new QAction(tr("Clear"), this);
    QObject::connect(clearAct, &QAction::triggered, this, &MainWindow::clearRecent);
    _recent_trees_menu->addAction(clearAct);
}

void MainWindow::closeEvent(QCloseEvent *event) {
    for (auto tree : _trees)
        if (tree->hasUnsavedChanges()) {
            QMessageBox msgBox;
            msgBox.setWindowTitle(tr("Warning"));
            msgBox.setText(tr("There are unsaved changes. Do you still want to close?"));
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

    auto tree = _trees[tabIndex];

    QString path = "";
    if (ask_path || tree->save_path().isEmpty()) {
        path = QFileDialog::getOpenFileName(this, tr("Choose file"), _fileDialogDir, "XML files (*.xml *.txt)");
        if (path == "")
            return;
        auto info = new QFileInfo(path);
        _fileDialogDir = info->absoluteDir().path();
    }

    if (!path.isEmpty() && path != tree->save_path()) {
        for (auto & _recent_trees_path : _recent_trees_paths)
            if (tree->save_path() == _recent_trees_path)
                _recent_trees_path = path;

        for (auto& pair : _recent_trees_actions_paths)
            if (pair.second == tree->save_path())
                pair.second = path;
    }

    if (tree->hasUnsavedChanges() || ask_path)
        tree->save(path);

    ui->tabWidget->setTabText(tabIndex, tree->name());
}

void MainWindow::showTabBarContextMenu(const QPoint& point) {
    if (point.isNull())
        return;

    int tabIndex = ui->tabWidget->tabBar()->tabAt(point);
    auto tree = _trees[tabIndex];

    QMenu menu;
    auto renameAct = menu.addAction(tr("Rename"));
    QObject::connect(renameAct, &QAction::triggered, this, [&tree, this]() {
        bool ok;
        QString new_name = QInputDialog::getText(this, tr("Input"), tr("Enter new name:"), QLineEdit::Normal, nullptr, &ok);
        if (ok && !new_name.isEmpty()) {
            tree->setName(new_name);
        }
    });

    menu.addSeparator();
    auto saveAct = menu.addAction(tr("Save"));
    QObject::connect(saveAct, &QAction::triggered, this, [this, &tabIndex]() {
        saveTree(tabIndex);
    });

    menu.exec(ui->tabWidget->tabBar()->mapToGlobal(point));
}

void MainWindow::closeTree(int tabIndex) {
    if (tabIndex < 0)
        return;

    auto tree = _trees[tabIndex];
    if (tree->hasUnsavedChanges()) {
        QMessageBox msgBox;
        msgBox.setWindowTitle(tr("Warning"));
        msgBox.setText(tr("There are unsaved changes. Do you still want to close?"));
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        int ret = msgBox.exec();

        if (ret == QMessageBox::Cancel || ret == QMessageBox::No) {
            return;
        }
    }

    auto iter = std::find(_trees.begin(), _trees.end(), tree);
    _trees.erase(iter);
    delete tree;

    ui->tabWidget->removeTab(tabIndex);
}

void MainWindow::currentTabChanged(int tabIndex) {
    if (tabIndex < 0)
        return;

    auto tree = _trees[tabIndex];
    auto scene = tree->scene();
    auto view = dynamic_cast<GraphicsView*>(scene->views()[0]);
    setZoomLevelText(view->zoom());
}

void MainWindow::setZoomLevelText(int level) {
    zoomSb->setValue(level);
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

void MainWindow::createToolButtons() {
    QSize btnSize(30, 30);

    newBtn = new QToolButton(this);
    newBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    newBtn->setIcon(QIcon(":/icons/new.svg"));
    newBtn->setIconSize(btnSize);
    newBtn->setText(tr("New"));
    ui->buttonsLayout->addWidget(newBtn);

    openBtn = new QToolButton(this);
    openBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    openBtn->setIcon(QIcon(":/icons/open.svg"));
    openBtn->setIconSize(btnSize);
    openBtn->setText(tr("Open"));
    ui->buttonsLayout->addWidget(openBtn);

    saveBtn = new QToolButton(this);
    saveBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    saveBtn->setIcon(QIcon(":/icons/save.svg"));
    saveBtn->setIconSize(btnSize);
    saveBtn->setText(tr("Save"));
    ui->buttonsLayout->addWidget(saveBtn);

    saveAsBtn = new QToolButton(this);
    saveAsBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    saveAsBtn->setIcon(QIcon(":/icons/save-as.svg"));
    saveAsBtn->setIconSize(btnSize);
    saveAsBtn->setText(tr("Save as"));
    ui->buttonsLayout->addWidget(saveAsBtn);

    closeBtn = new QToolButton(this);
    closeBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    closeBtn->setIcon(QIcon(":/icons/close.svg"));
    closeBtn->setIconSize(btnSize);
    closeBtn->setText(tr("Close"));
    ui->buttonsLayout->addWidget(closeBtn);

    auto line = new QFrame(this);
    line->setFrameShape(QFrame::VLine);
    line->setFrameShadow(QFrame::Sunken);
    ui->buttonsLayout->addWidget(line);

    addBtn = new QToolButton(this);
    addBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    addBtn->setIcon(QIcon(":/icons/add.svg"));
    addBtn->setIconSize(btnSize);
    addBtn->setText(tr("Add"));
    ui->buttonsLayout->addWidget(addBtn);

    changeBtn = new QToolButton(this);
    changeBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    changeBtn->setIcon(QIcon(":/icons/edit.svg"));
    changeBtn->setIconSize(btnSize);
    changeBtn->setText(tr("Edit"));
    ui->buttonsLayout->addWidget(changeBtn);

    removeBtn = new QToolButton(this);
    removeBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    removeBtn->setIcon(QIcon(":/icons/remove.svg"));
    removeBtn->setIconSize(btnSize);
    removeBtn->setText(tr("Delete"));
    ui->buttonsLayout->addWidget(removeBtn);

    line = new QFrame(this);
    line->setFrameShape(QFrame::VLine);
    line->setFrameShadow(QFrame::Sunken);
    ui->buttonsLayout->addWidget(line);

    runBtn = new QToolButton(this);
    runBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    runBtn->setIcon(QIcon(":/icons/run.svg"));
    runBtn->setIconSize(btnSize);
    runBtn->setText(tr("Compute"));
    ui->buttonsLayout->addWidget(runBtn);

    line = new QFrame(this);
    line->setFrameShape(QFrame::VLine);
    line->setFrameShadow(QFrame::Sunken);
    ui->buttonsLayout->addWidget(line);

    zoomInBtn = new QToolButton(this);
    zoomInBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    zoomInBtn->setIcon(QIcon(":/icons/zoom-in.svg"));
    zoomInBtn->setIconSize(btnSize);
    zoomInBtn->setText(tr("Zoom in"));
    ui->buttonsLayout->addWidget(zoomInBtn);

    zoomSb = new QSpinBox(this);
    zoomSb->setSuffix("%");
    zoomSb->setMinimum(10);
    zoomSb->setMaximum(1000);
    zoomSb->setValue(100);
    ui->buttonsLayout->addWidget(zoomSb);

    zoomOutBtn = new QToolButton(this);
    zoomOutBtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    zoomOutBtn->setIcon(QIcon(":/icons/zoom-out.svg"));
    zoomOutBtn->setIconSize(btnSize);
    zoomOutBtn->setText(tr("Zoom out"));
    ui->buttonsLayout->addWidget(zoomOutBtn);

    ui->buttonsLayout->addSpacerItem(new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));
}

void MainWindow::connectSignals() {
    QObject::connect(newBtn, &QToolButton::clicked, this, &MainWindow::newTree);
    QObject::connect(openBtn, &QToolButton::clicked, this, &MainWindow::openTree);
    QObject::connect(saveBtn, &QToolButton::clicked, this, [&]() {
        saveTree(ui->tabWidget->currentIndex());
    });
    QObject::connect(saveAsBtn, &QToolButton::clicked, this, [&]() {
        saveTree(ui->tabWidget->currentIndex(), true);
    });
    QObject::connect(closeBtn, &QToolButton::clicked, this, [&]() {
        closeTree(ui->tabWidget->currentIndex());
    });
    QObject::connect(addBtn, &QToolButton::clicked, this, &MainWindow::addNodeToTree);
    QObject::connect(changeBtn, &QToolButton::clicked, this, &MainWindow::changeTreeNode);
    QObject::connect(removeBtn, &QToolButton::clicked, this, &MainWindow::removeTreeNode);
    QObject::connect(runBtn, &QToolButton::clicked, this, &MainWindow::compute);
    QObject::connect(zoomInBtn, &QToolButton::clicked, this, [&]() { zoomIn(); });
    QObject::connect(zoomOutBtn, &QToolButton::clicked, this, [&]() { zoomOut(); });
    QObject::connect(zoomSb, &QSpinBox::editingFinished, this, [&]() { setZoom(zoomSb->value()); });

    QObject::connect(ui->tabWidget->tabBar(), &QTabBar::customContextMenuRequested, this, &MainWindow::showTabBarContextMenu);
    QObject::connect(ui->tabWidget, &QTabWidget::tabCloseRequested, this, &MainWindow::closeTree);
    QObject::connect(ui->tabWidget, &QTabWidget::currentChanged, this, &MainWindow::currentTabChanged);
}

void MainWindow::compute() {
    auto current_tree_index = ui->tabWidget->currentIndex();
    if (current_tree_index < 0)
        return;

    auto tree = _trees[current_tree_index];
    if (!tree->readyToBeSolved())
        return;

    if (auto ft = dynamic_cast<FaultTree*>(tree))
    {
        auto dialog = new ComputeFTWindow(ft->faultTree());
        dialog->exec();
    }

    if (auto et = dynamic_cast<EventTree*>(tree))
    {
        auto dialog = new ComputeETWindow(et->eventTree());
        dialog->exec();
    }
}


} // gui
