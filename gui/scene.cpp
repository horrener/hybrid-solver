//
// Created by Artour on 20.05.2022.
//

#include "scene.h"
#include "event.h"

#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>
#include <QGraphicsItem>
#include <QMenu>
#include <QGraphicsProxyWidget>

#include <iostream>

namespace gui {

void Scene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    // overriding "select item" because of weird behavior of built-in solution
    QGraphicsItem* item = this->itemAt(event->scenePos(), QTransform());
    if (auto proxy = dynamic_cast<QGraphicsProxyWidget*>(item))
        item = proxy->parentItem();

    auto node = dynamic_cast<Node*>(item);
    if (node) {
        this->select(node);

        if (event->button() == Qt::RightButton) {
            QMenu menu;
            if (node->type_() == "Gate")
                menu.addAction("Добавить");
            menu.addAction("42");
            menu.exec(QCursor::pos());
        }
    }
}
void Scene::keyPressEvent(QKeyEvent *event) {
    // TODO: ADD DELETE KEY
    QGraphicsScene::keyPressEvent(event);
}

void Scene::select(Node* node) {
    if (_selected) {
        _selected->unselect();
        _selected->update();
    }

    _selected = node;
    _selected->select();
    _selected->update();
}
}// namespace gui