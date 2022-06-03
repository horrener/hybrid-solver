//
// Created by Artour on 20.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_SCENE_H
#define HYBRID_SOLVER_GUI_SCENE_H

#include <QGraphicsScene>

namespace gui {

class Node;
class Event;

class FTScene : public QGraphicsScene {
    Q_OBJECT
public:
    explicit FTScene(QObject* parent = nullptr) : QGraphicsScene(parent), _selected(nullptr) {}
    [[nodiscard]] Node* selectedItem() const { return _selected; }
    void setSelected(Node* selected) { _selected = selected; }

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;

private:
    void select(Node*);

    Node* _selected;
    int _gridSize = 60;
};

class ETScene : public QGraphicsScene {
public:
    explicit ETScene(QObject* parent = nullptr) : QGraphicsScene(parent), _selected(nullptr) {}
    [[nodiscard]] Event* selectedItem() const { return _selected; }
    void setSelected(Event* selected) { _selected = selected; }

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;

private:
    void select(Event*);

    Event* _selected;
    int _gridSize = 60;

};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_SCENE_H
