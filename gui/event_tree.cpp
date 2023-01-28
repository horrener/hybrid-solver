//
// Created by Artour on 29.05.2022.
//

#include "event_tree.h"
#include "event.h"
#include "dialogs.h"

#include "../core/event_tree.h"
#include "../core/event.h"
#include "../core/parser.h"

#include <utility>

#include <QMessageBox>
#include <QInputDialog>

namespace gui {

EventTree::EventTree(core::EventTree *event_tree, ETScene *scene, QString path)
    : Tree(std::move(path)), _event_tree(event_tree), _scene(scene),
      _min(_scene->sceneRect().width() + 100, _scene->sceneRect().height() + 100), _max(-1, -1)
{
    auto coreInitEvent = event_tree->initEvent();
    _init_event = new InitEvent(coreInitEvent);
    _scene->addItem(_init_event);
    _events.push_back(_init_event);

    auto func_event = new FuncEvent(coreInitEvent->fork(), nullptr);
    _scene->addItem(func_event);
    _events.push_back(func_event);

    _init_event->setFork(func_event);
    construct(func_event);

    render();
}

EventTree::EventTree(ETScene *scene)
    : Tree(""), _scene(scene),
      _min(_scene->sceneRect().width() + 100, _scene->sceneRect().height() + 100), _max(-1, -1)
{
    auto coreInitEvent = new core::InitEvent(QObject::tr("Initial event").toStdString());
    _init_event = new InitEvent(coreInitEvent);
    _scene->addItem(_init_event);
    _events.push_back(_init_event);

    auto coreFuncEvent = new core::FuncEvent(QObject::tr("Functional event").toStdString());
    auto funcEvent = new FuncEvent(coreFuncEvent, nullptr);
    _scene->addItem(funcEvent);
    _events.push_back(funcEvent);

    _event_tree = new core::EventTree("untitled", coreInitEvent);
    _init_event->setFork(funcEvent);

    render();

    _changed = true;
}

void EventTree::setName(QString name) {
    _event_tree->setName(name.toStdString());

    emit changed();
}

QString EventTree::name() const {
    return QString::fromStdString(_event_tree->name());
}

void EventTree::construct(FuncEvent *event) {
    for (auto path : event->fork()->paths())
    {
        auto gui_path = new Path(path, event);
        event->addPath(gui_path);
        _scene->addItem(gui_path);
        _events.push_back(gui_path);

        if (path->fork())
        {
            auto gui_fork = new FuncEvent(path->fork(), gui_path);
            gui_path->setFork(gui_fork);
            _scene->addItem(gui_fork);
            _events.push_back(gui_fork);

            construct(gui_fork);
        }
        else if (path->sequence())
        {
            auto gui_sequence = new Sequence(path->sequence(), gui_path);
            gui_path->setSequence(gui_sequence);
            _scene->addItem(gui_sequence);
            _events.push_back(gui_sequence);
        }
    }
}

void EventTree::render() {
    clearLines();

    _init_event->setPos(0, 0);
    auto func_event = _init_event->fork();
    func_event->setPos(300, 0);
    updatePos(func_event);

    moveToSceneCenter();
    moveSequencesToMostRight();
    drawLines();
}

int EventTree::updatePos(FuncEvent *event) {
    int levelsNum = 0;

    auto successPath = event->successPath();
    if (successPath)
    {
        successPath->setPos(event->x() + 370, event->y());

        auto successPathFork = successPath->fork();
        if (successPathFork)
        {
            successPathFork->setPos(successPath->x() + 200, successPath->y());
            levelsNum = updatePos(successPathFork);
        }
        else if (auto successPathSequence = successPath->sequence())
        {
            successPathSequence->setPos(successPath->x() + 200, successPath->y());
            levelsNum = 1;
        }
        else
            levelsNum = 1;
    }

    auto failurePath = event->failurePath();
    if (failurePath)
    {
        failurePath->setPos(event->x() + 370, event->y() + levelsNum * 230);

        if (auto failurePathFork = failurePath->fork())
        {
            failurePathFork->setPos(failurePath->x() + 200, failurePath->y());
            levelsNum += updatePos(failurePathFork);
        }
        else if (auto failurePathSequence = failurePath->sequence())
        {
            failurePathSequence->setPos(failurePath->x() + 200, failurePath->y());
            levelsNum += 1;
        }
        else
            levelsNum += 1;
    }

    if (!failurePath && !successPath)
        levelsNum = 1;

    return levelsNum;
}

void EventTree::drawLines() {
    auto initEventRightPoint = _init_event->mapToScene(_init_event->rightConnectingPoint());
    auto funcEventLeftPoint = _init_event->fork()->mapToScene(_init_event->fork()->leftConnectingPoint());
    auto initEvent_funcEvent_line = new QGraphicsLineItem(
            initEventRightPoint.x(), initEventRightPoint.y(), funcEventLeftPoint.x(), funcEventLeftPoint.y()
            );
    initEvent_funcEvent_line->setPen(QPen(Qt::green, 2));
    _scene->addItem(initEvent_funcEvent_line);

    for (auto event : _events) {
        if (auto funcEvent = dynamic_cast<FuncEvent*>(event))
            drawLines(funcEvent);
    }
}

void EventTree::drawLines(FuncEvent* event) {
    auto funcEventRightPoint = event->mapToScene(event->rightConnectingPoint());
    auto forkPoint = funcEventRightPoint + QPoint(50, 0);
    auto funcEvent_fork_line = new QGraphicsLineItem(funcEventRightPoint.x(), funcEventRightPoint.y(), forkPoint.x(), forkPoint.y());
    funcEvent_fork_line->setPen(QPen(Qt::green, 2));
    _scene->addItem(funcEvent_fork_line);

    if (auto successPath = event->successPath())
    {
        auto successPathLeftPoint = successPath->mapToScene(successPath->leftConnectingPoint());
        auto successPathRightPoint = successPath->mapToScene(successPath->rightConnectingPoint());
        auto fork_successPath_line = new QGraphicsLineItem(forkPoint.x(), forkPoint.y(), successPathLeftPoint.x(), successPathRightPoint.y());
        fork_successPath_line->setPen(QPen(Qt::green, 2));
        _scene->addItem(fork_successPath_line);

        QPointF childLeftPoint;
        if (auto successPathFork = successPath->fork())
            childLeftPoint = successPathFork->mapToScene(successPathFork->leftConnectingPoint());
        else if (auto successPathSequence = successPath->sequence())
            childLeftPoint = successPathSequence->mapToScene(successPathSequence->leftConnectingPoint());

        if (!childLeftPoint.isNull()) {
            auto successPath_child_line = new QGraphicsLineItem(
                    successPathRightPoint.x(), successPathRightPoint.y(), childLeftPoint.x(), childLeftPoint.y()
            );
            successPath_child_line->setPen(QPen(Qt::green, 2));
            _scene->addItem(successPath_child_line);
        }
    }

    if (auto failurePath = event->failurePath())
    {
        auto failurePathLeftPoint = failurePath->mapToScene(failurePath->leftConnectingPoint());
        auto failurePathRightPoint = failurePath->mapToScene(failurePath->rightConnectingPoint());

        QPointF turnPoint(forkPoint.x(), failurePathLeftPoint.y());
        auto forkPoint_turnPoint_line = new QGraphicsLineItem(forkPoint.x(), forkPoint.y(), turnPoint.x(), turnPoint.y());
        forkPoint_turnPoint_line->setPen(QPen(Qt::red, 2));
        _scene->addItem(forkPoint_turnPoint_line);

        auto turnPoint_failurePath_line = new QGraphicsLineItem(turnPoint.x(), turnPoint.y(), failurePathLeftPoint.x(), failurePathLeftPoint.y());
        turnPoint_failurePath_line->setPen(QPen(Qt::red, 2));
        _scene->addItem(turnPoint_failurePath_line);

        QPointF childLeftPoint;
        if (auto failurePathFork = failurePath->fork())
            childLeftPoint = failurePathFork->mapToScene(failurePathFork->leftConnectingPoint());
        else if (auto failurePathSequence = failurePath->sequence())
            childLeftPoint = failurePathSequence->mapToScene(failurePathSequence->leftConnectingPoint());

        if (!childLeftPoint.isNull()) {
            auto failurePath_child_line = new QGraphicsLineItem(
                    failurePathRightPoint.x(), failurePathRightPoint.y(), childLeftPoint.x(), childLeftPoint.y()
            );
            failurePath_child_line->setPen(QPen(Qt::red, 2));
            _scene->addItem(failurePath_child_line);
        }
    }
}

void EventTree::clearLines() {
    auto items = _scene->items();
    for (auto item : items) {
        auto line = dynamic_cast<QGraphicsLineItem*>(item);
        if (!line)
            continue;

        _scene->removeItem(line);
    }
}

void EventTree::moveToSceneCenter() {
    for (auto event : _events) {
        double x = event->pos().x();
        double y = event->pos().y();

        if (x > _max.x())
            _max.setX(x);
        if (x < _min.x())
            _min.setX(x);

        if (y > _max.y())
            _max.setY(y);
        if (y < _min.y())
            _min.setY(y);
    }

    QPointF current_tree_center((_max.x() + _min.x()) / 2, (_max.y() + _min.y()) / 2);
    _deltaX = _scene->sceneRect().center().x() - current_tree_center.x();
    _deltaY = _scene->sceneRect().center().y() - current_tree_center.y();

    for (auto event : _events)
        event->moveBy(_deltaX, _deltaY);
}

void EventTree::moveSequencesToMostRight() {
    for (auto event : _events)
        if (auto sequence = dynamic_cast<Sequence*>(event))
            sequence->setX(_max.x() + _deltaX);
}

void EventTree::popUpMessageBox(const QString& text) {
    QMessageBox msg;
    msg.setText(text);
    msg.setWindowTitle(tr("Error"));
    msg.setStandardButtons(QMessageBox::Ok);
    msg.setIcon(QMessageBox::Warning);
    msg.exec();
}

Event* EventTree::checkForSelectedNode() {
    auto selected = _scene->selectedItem();
    if (!selected)
        popUpMessageBox(tr("You must choose node first before applying action"));

    return selected;
}

void EventTree::addNode() {
    auto selected = checkForSelectedNode();
    if (!selected)
        return;

    if (auto path = dynamic_cast<Path*>(selected))
    {
        if (path->fork() || path->sequence()) {
            popUpMessageBox(tr("It's forbade for this kind of node to have two or more parents! First you have to delete the existing one!"));
            return;
        }

        auto dialog = new AddForkSequenceDialog(path);
        if (dialog->exec() == QDialog::Rejected)
            return;

        auto child = dialog->event();
        if (!child)
            return;

        if (auto sequence = dynamic_cast<Sequence*>(child)) {
            path->setSequence(sequence);
        } else if (auto funcEvent = dynamic_cast<FuncEvent*>(child)) {
            path->setFork(funcEvent);
        }
        _scene->addItem(child);
        _events.push_back(child);

        render();
        emit changed();
    }

    if (auto funcEvent = dynamic_cast<FuncEvent*>(selected))
    {
        if (funcEvent->successPath() && funcEvent->failurePath()) {
            popUpMessageBox(tr("It's forbade to add more than two paths for the functional event! First delete at least one!"));
            return;
        }

        QStringList states_str;
        if (!funcEvent->successPath())
            states_str.append(tr("Success"));
        if (!funcEvent->failurePath())
            states_str.append(tr("Failure"));

        auto dialog = new AddPathDialog(funcEvent, states_str);
        if (dialog->exec() == QDialog::Rejected)
            return;

        auto path = dialog->path();
        if (!path)
            return;

        Path* sibling_path;
        if (path->path()->state() == core::Path::State::Success)
            sibling_path = funcEvent->failurePath();
        else
            sibling_path = funcEvent->successPath();

        if (path->path()->faultTree() && sibling_path)
            sibling_path->setFaultTree(path->path()->faultTree());
        else if (path->path()->prob() != -1 && sibling_path)
            sibling_path->setProb(1 - path->path()->prob());

        funcEvent->addPath(path, true);
        _scene->addItem(path);
        _events.push_back(path);

        render();
        emit changed();
    }
}

void EventTree::removeNode() {
    auto selected = checkForSelectedNode();
    if (!selected || selected == _init_event || selected == _init_event->fork())
        return;

    QMessageBox msgBox;
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setText(tr("Are you sure you want to remove the node?"));
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    msgBox.setWindowTitle(tr("Warning"));
    int ret = msgBox.exec();

    _scene->setSelected(nullptr);

    if (ret == QMessageBox::Cancel || ret == QMessageBox::No)
        return;

    remove(selected);

    render();
    emit changed();
}

void EventTree::changeNode() {
    auto selected = checkForSelectedNode();
    if (!selected)
        return;

    if (auto named_event = dynamic_cast<NamedEvent*>(selected))
    {
        bool ok;
        QString new_name = QInputDialog::getText(nullptr, tr("Input"), tr("Enter new name:"), QLineEdit::Normal, nullptr, &ok);
        if (ok && !new_name.isEmpty()) {
            named_event->setName(new_name);

            emit changed();
        }
    }

    if (auto path = dynamic_cast<Path*>(selected))
    {
        auto parentFuncEvent = path->parentFork();
        if (!parentFuncEvent)
            return;

        QStringList states_str;
        if (parentFuncEvent->paths().size() == 1)
            states_str.append({tr("Success"), tr("Failure")});
        else if (path->path()->state() == core::Path::State::Success)
            states_str.append(tr("Success"));
        else if (path->path()->state() == core::Path::State::Failure)
            states_str.append(tr("Failure"));

        auto dialog = new AddPathDialog(parentFuncEvent, states_str);
        if (dialog->exec() == QDialog::Rejected)
            return;

        auto new_path = dialog->path();
        if (!new_path)
            return;

        if (new_path->path()->faultTree()) {
            path->setFaultTree(new_path->path()->faultTree());
            path->path()->setFaultTreeSavePath(new_path->path()->faultTreeSavePath());
        }
        else if (new_path->path()->prob() != -1)
            path->setProb(new_path->path()->prob());
        path->path()->setState(new_path->path()->state());

        Path* sibling_path;
        if (path->path()->state() == core::Path::State::Success)
            sibling_path = parentFuncEvent->failurePath();
        else
            sibling_path = parentFuncEvent->successPath();

        if (path->path()->faultTree() && sibling_path) {
            sibling_path->setFaultTree(path->path()->faultTree());
            sibling_path->path()->setFaultTreeSavePath(path->path()->faultTreeSavePath());
        }
        else if (path->path()->prob() != -1 && sibling_path)
            sibling_path->setProb(1 - path->path()->prob());

        emit changed();

        render();
    }
}

void EventTree::remove(Event* event) {
    _scene->removeItem(qgraphicsitem_cast<QGraphicsItem*>(event));
    auto iter = std::find(_events.begin(), _events.end(), event);
    _events.erase(iter);

    if (auto sequence = dynamic_cast<Sequence*>(event))
        sequence->parentPath()->removeSequence(sequence);
    else if (auto fork = dynamic_cast<FuncEvent*>(event))
    {
        fork->parentPath()->removeFork(fork);

        for (auto path : fork->paths())
            remove(path);
    }
    else if (auto path = dynamic_cast<Path*>(event))
    {
        path->parentFork()->removePath(path);

        if (path->fork())
            remove(path->fork());
        else if (path->sequence())
            remove(path->sequence());
    }

    delete event;
}

void EventTree::save(const QString &path) {
    std::string save_path = path.toStdString();
    if (save_path.empty())
        save_path = _save_path.toStdString();
    else
        _save_path = path;

    core::XMLWriter::write(this->_event_tree, save_path.c_str());
    _changed = false;
}

bool EventTree::readyToBeSolved() {
    for (auto event : _events)
    {
        if (auto fork = dynamic_cast<FuncEvent*>(event))
            if (fork->paths().size() != 2) {
                popUpMessageBox(tr("Functional event ") + fork->name() +
                                tr("has less than 2 paths! Calculation aborted."));
                return false;
            }

        if (auto path = dynamic_cast<Path*>(event))
            if (!path->sequence() && !path->fork()) {
                popUpMessageBox(tr("Path does not have a child! Calculation aborted."));
                return false;
            }
    }

    return true;
}

}// namespace gui