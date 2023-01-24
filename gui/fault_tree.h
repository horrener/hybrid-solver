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

class Tree : public QObject {
    Q_OBJECT
public:
    explicit Tree(QString path);

    virtual void setName(QString name) = 0;
    [[nodiscard]] virtual QString name() const = 0;

    [[nodiscard]] QString save_path() const { return _save_path; }
    [[nodiscard]] bool hasUnsavedChanges() const { return _changed; }

    virtual void save(const QString& path) = 0;
    [[nodiscard]] virtual QGraphicsScene* scene() const = 0;

    virtual bool readyToBeSolved() = 0;

public slots:
    virtual void addNode() = 0;
    virtual void removeNode() = 0;
    virtual void changeNode() = 0;

signals:
    void changed();

protected:
    QString _save_path = "";
    bool _changed = false;
};

class FaultTree : public Tree {
    Q_OBJECT
public:
    explicit FaultTree(core::FaultTree* fault_tree, FTScene * scene, QString path);
    explicit FaultTree(FTScene * scene);

    core::FaultTree* faultTree() const { return _fault_tree; }

    void setName(QString name) override;
    QString name() const override;

    QGraphicsScene* scene() const override { return _scene; }

    void save(const QString& path) override;

    bool readyToBeSolved() override;

public slots:
    void addNode() override;
    void removeNode() override;
    void changeNode() override;

private:
    bool readyToBeSolved(Gate* gate);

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

    Gate* _root = nullptr;
    core::FaultTree* _fault_tree;
    Agraph_t* _graph;
    GVC_t* _context;
    FTScene * _scene;

    QPointF _min, _max;

    std::unordered_map<std::string, std::pair<Agnode_s*, QGraphicsItem*>> _nodes;

    const QStringList types = { tr("Intermediate event"), tr("Basic event") };
    const QStringList operators = { tr("AND"), tr("OR") };
};

}// namespace gui

#endif//HYBRID_SOLVER_GUI_FAULT_TREE_H
