//
// Created by Artour on 29.05.2022.
//

#include "event_tree.h"
#include "event.h"

#include "../core/event_tree.h"
#include "../core/event.h"
#include "../core/parser.h"

#include <utility>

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

void EventTree::setName(QString name) {
    _event_tree->setName(name.toStdString());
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
    _init_event->setPos(0, 0);
    auto func_event = _init_event->fork();
    func_event->setPos(300, 0);
    updatePos(func_event);

    moveToSceneCenter();
}

int EventTree::updatePos(FuncEvent *event) {
    int levelsNum = 0;

    auto successPath = event->successPath();
    if (successPath)
    {
        successPath->setPos(event->x() + 300, event->y());
        auto successPathFork = successPath->fork();
        if (successPathFork)
        {
            successPathFork->setPos(successPath->x() + 300, successPath->y());
            levelsNum = updatePos(successPathFork);
        }
        else if (auto successPathSequence = successPath->sequence())
        {
            successPathSequence->setPos(successPath->x() + 300, successPath->y());
            levelsNum = 1;
        }
        else
            levelsNum = 1;
    }

    auto failurePath = event->failurePath();
    if (failurePath)
    {
        failurePath->setPos(event->x() + 300, event->y() + levelsNum * 150);
        auto failurePathFork = failurePath->fork();
        if (failurePathFork)
        {
            failurePathFork->setPos(failurePath->x() + 300, failurePath->y());
            levelsNum += updatePos(failurePathFork);
        }
        else if (auto failurePathSequence = failurePath->sequence())
        {
            failurePathSequence->setPos(failurePath->x() + 300, failurePath->y());
            levelsNum += 1;
        }
        else
            levelsNum += 1;
    }

    if (!failurePath && !successPath)
        levelsNum = 1;

    return levelsNum;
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
    double delta_x = _scene->sceneRect().center().x() - current_tree_center.x();
    double delta_y = _scene->sceneRect().center().y() - current_tree_center.y();

    for (auto event : _events)
        event->moveBy(delta_x, delta_y);
}

void EventTree::addNode() {

}

void EventTree::removeNode() {

}

void EventTree::changeNode() {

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

}// namespace gui