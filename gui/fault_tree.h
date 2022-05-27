//
// Created by Artour on 16.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_FAULT_TREE_H
#define HYBRID_SOLVER_GUI_FAULT_TREE_H

#include "scene.h"

#include <graphviz/gvc.h>

#include <unordered_map>

#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QObject>
#include <utility>

namespace core {
class FaultTree;
class Gate;
}

namespace gui {

class Gate;

class FaultTree : public QObject {
    Q_OBJECT
public:
    explicit FaultTree(core::FaultTree* fault_tree, Scene* scene, QString path);
    explicit FaultTree(Scene* scene);

    void setName(QString name);
    QString name() const;
    QString save_path() const { return _save_path; }
    bool hasUnsavedChanges() const { return _changed; }

    Scene* scene() const { return _scene; }

    void save(const QString& path = "");

public slots:
    void addNode();
    void removeNode();
    void changeNode();

signals:
    void changed();

private:
    void construct(Gate* gate);
    void add(Gate* src, Node* node, bool newly = false);
    void remove(Node* node);

    static QPoint parseCoords(const std::string& coords);
    void flipTree();
    void setToSceneCenter();
    void drawConnectingLines();
    void removeConnectingLines();
    void render();

    Node* checkForSelectedNode();
    static void popupNoSelectedNodeMsg();

    QString _save_path = "";
    bool _changed = false;
    Gate* _root = nullptr;
    core::FaultTree* _fault_tree;
    Agraph_t* _graph;
    GVC_t* _context;
    Scene* _scene;

    QPointF _min, _max;

    std::unordered_map<std::string, std::pair<Agnode_s*, QGraphicsItem*>> _nodes;

    const QStringList types = { "Промежуточное событие", "Базовое событие" };
    const QStringList operators = { "И", "ИЛИ" };
};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_FAULT_TREE_H
