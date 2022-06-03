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
#include <QPainter>

#include <iostream>

namespace gui {

void FTScene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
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

void FTScene::select(Node* node) {
    if (_selected) {
        _selected->unselect();
        _selected->update();
    }

    _selected = node;
    _selected->select();
    _selected->update();
}

void FTScene::drawBackground(QPainter *painter, const QRectF &rect) {
    painter->fillRect(rect, QBrush(QColor::fromRgb(227,230,185)));
    painter->setPen(QPen(Qt::white));

    QRect r = rect.toRect();
    int xmin  =r.left() - r.left()%_gridSize - _gridSize;
    int ymin = r.top() - r.top()%_gridSize - _gridSize;
    int xmax = r.right() - r.right()%_gridSize + _gridSize;
    int ymax = r.bottom() - r.bottom()%_gridSize + _gridSize;
    for (int x = xmin ; x <= xmax; x += _gridSize ) {
        painter->drawLine(x, r.top(), x, r.bottom());
    }

    for(int y=ymin ; y <= ymax; y+= _gridSize){
        painter->drawLine(r.left(), y, r.right(), y);
    }
}

void ETScene::select(Event *event) {
    if (_selected) {
        _selected->unselect();
        _selected->update();
    }

    _selected = event;
    _selected->select();
    _selected->update();
}

void ETScene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsItem* item = this->itemAt(event->scenePos(), QTransform());
    if (auto proxy = dynamic_cast<QGraphicsProxyWidget*>(item))
        item = proxy->parentItem();

    auto node = dynamic_cast<Event*>(item);
    if (node)
        this->select(node);

    QGraphicsScene::mousePressEvent(event);
}

void ETScene::drawBackground(QPainter *painter, const QRectF &rect) {
    painter->fillRect(rect, QBrush(QColor::fromRgb(227,230,185)));
    painter->setPen(QPen(Qt::white));

    QRect r = rect.toRect();
    int xmin  =r.left() - r.left()%_gridSize - _gridSize;
    int ymin = r.top() - r.top()%_gridSize - _gridSize;
    int xmax = r.right() - r.right()%_gridSize + _gridSize;
    int ymax = r.bottom() - r.bottom()%_gridSize + _gridSize;
    for(int x=xmin ; x <= xmax; x += _gridSize ){
        painter->drawLine(x, r.top(), x, r.bottom());
    }

    for(int y=ymin ; y <= ymax; y+= _gridSize){
        painter->drawLine(r.left(), y, r.right(), y);
    }
}

}// namespace gui