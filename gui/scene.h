//
// Created by Artour on 20.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_SCENE_H
#define HYBRID_SOLVER_GUI_SCENE_H

#include <QGraphicsScene>

namespace gui {

class Node;

class Scene : public QGraphicsScene {
    Q_OBJECT
public:
    explicit Scene(QObject* parent = nullptr) : QGraphicsScene(parent), _selected(nullptr) {}
    [[nodiscard]] Node* selectedItem() const { return _selected; }
    void setSelected(Node* selected) { _selected = selected; }

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    void select(Node*);

    Node* _selected;
};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_SCENE_H
