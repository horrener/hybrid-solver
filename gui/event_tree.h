//
// Created by Artour on 29.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_EVENT_TREE_H
#define HYBRID_SOLVER_GUI_EVENT_TREE_H

#include "fault_tree.h"
#include "scene.h"

#include <QGraphicsScene>

namespace core {
class EventTree;
}

namespace gui {

class InitEvent;
class Event;
class FuncEvent;

class EventTree : public Tree {
    Q_OBJECT
public:
    explicit EventTree(core::EventTree* event_tree, ETScene * scene, QString path);
    explicit EventTree(ETScene* scene);

    core::EventTree* eventTree() const { return _event_tree; }

    void setName(QString name) override;
    [[nodiscard]] QString name() const override;

    void save(const QString& path) override;

    bool readyToBeSolved() override;

    [[nodiscard]] QGraphicsScene* scene() const override { return _scene; }

public slots:
    void addNode() override;
    void removeNode() override;
    void changeNode() override;

private:
    void construct(FuncEvent* event);
    void render();
    int updatePos(FuncEvent* event);
    void moveToSceneCenter();
    void moveSequencesToMostRight();
    void drawLines();
    void drawLines(FuncEvent* event);
    void clearLines();

    void remove(Event* event);

    static void popUpMessageBox(const QString& text);
    Event* checkForSelectedNode();

    core::EventTree* _event_tree;
    InitEvent* _init_event;
    ETScene* _scene;

    QPointF _min, _max;
    double _deltaX, _deltaY;

    std::vector<Event*> _events;
};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_EVENT_TREE_H
