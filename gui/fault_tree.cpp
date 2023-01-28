//
// Created by Artour on 16.05.2022.
//

#include "../core/fault_tree.h"
#include "../core/event.h"
#include "../core/parser.h"

#include "fault_tree.h"
#include "event.h"
#include "dialogs.h"

#include <iostream>
#include <sstream>

#include <QGraphicsLineItem>
#include <QMessageBox>
#include <QInputDialog>
#include <utility>

namespace gui {

FaultTree::FaultTree(core::FaultTree* fault_tree, FTScene * scene, QString path)
    : _fault_tree(fault_tree), _context(gvContext()), _scene(scene), Tree(std::move(path)),
      _graph(agopen(fault_tree->name().data(), Agdirected, nullptr)),
      _min(_scene->sceneRect().width() + 100, _scene->sceneRect().height() + 100), _max(-1, -1)
{
    auto root = fault_tree->root();
    _root = new Gate(root, nullptr);
    this->add(nullptr, _root);
    construct(_root);

    render();
}

FaultTree::FaultTree(FTScene *scene)
    : _context(gvContext()), _scene(scene), Tree(""),
      _graph(agopen((char*)"untitled", Agdirected, nullptr)),
      _min(_scene->sceneRect().width() + 100, _scene->sceneRect().height() + 100), _max(-1, -1)
{
    auto root = new core::Gate(core::Gate::OR, tr("Top event").toStdString());
    _fault_tree = new core::FaultTree("untitled", root);

    _root = new Gate(root, nullptr);
    this->add(nullptr, _root);

    render();

    _changed = true;
}


void FaultTree::construct(Gate* gate__) {
    auto gate_ = gate__->gate();
    auto children = gate_->children();
    for (auto child : children)
    {
        Node* node = nullptr;
        if (auto gate = dynamic_cast<core::Gate*>(child))
            node = new Gate(gate, gate__);
        else if (auto basic_event = dynamic_cast<core::BasicEvent*>(child))
            node = new BasicEvent(basic_event, gate__);

        this->add(gate__, node);
    }

    for (auto child : gate__->children())
    {
        if (auto gate = dynamic_cast<Gate*>(child))
        {
            construct(gate);
        }
    }
}

QPoint FaultTree::parseCoords(const std::string& coords) {
    std::stringstream stream(coords);
    std::string segment;
    QPoint pos;
    std::getline(stream, segment, ',');
    pos.setX(std::stoi(segment));

    std::getline(stream, segment, ',');
    pos.setY(std::stoi(segment));
    return pos;
}

void FaultTree::flipTree() {
    for (const auto& pair : _nodes) {
        std::string pos_str = agget(pair.second.first, (char*)"pos");

        auto node = pair.second.second;
        auto coords = parseCoords(pos_str);
        coords.setY(_scene->sceneRect().height() - coords.y());
        node->setPos(coords);
    }
}

void FaultTree::setToSceneCenter() {
    for (const auto& pair : _nodes) {
        auto node = pair.second.second;

        double x = node->pos().x();
        double y = node->pos().y();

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

    for (const auto& pair : _nodes) {
        auto node = pair.second.second;
        node->moveBy(delta_x, delta_y);
    }
}

void FaultTree::drawConnectingLines() {
    for (const auto& pair : _nodes) {
        auto gate = dynamic_cast<Gate*>(pair.second.second);
        if (!gate)
            continue;

        auto children = gate->children();
        for (auto child : children) {
            QPointF child_connect_top_point;
            if (auto gate_ = dynamic_cast<Gate*>(child))
                child_connect_top_point = gate_->mapToScene(gate_->topConnectPoint());
            else if (auto basic_event = dynamic_cast<BasicEvent*>(child))
                child_connect_top_point = basic_event->mapToScene(basic_event->topConnectPoint());
            else
                continue;

            auto gate_point = gate->mapToScene(gate->bottomConnectPoint());
            auto line = new QGraphicsLineItem(gate_point.x(), gate_point.y(), child_connect_top_point.x(), child_connect_top_point.y());
            line->setPen(QPen(Qt::black));
            _scene->addItem(line);
        }
    }
}

void FaultTree::removeConnectingLines() {
    auto items = _scene->items();
    for (auto item : items) {
        auto line = dynamic_cast<QGraphicsLineItem*>(item);
        if (!line)
            continue;

        _scene->removeItem(line);
    }
}

void FaultTree::addNode() {
    auto selected = checkForSelectedNode();
    if (!selected)
        return;

    bool ok;
    auto item = QInputDialog::getItem(nullptr, tr("type"), tr("Specify type of the node"), types, 0, false, &ok);
    if (!ok or item.isEmpty())
        return;

    auto parent_gate = dynamic_cast<Gate*>(selected);
    if (item == tr("Intermediate event")) {
        auto dialog = new AddGateDialog(parent_gate, operators);
        if (dialog->exec() == QDialog::Rejected)
            return;

        auto gate = dialog->gate();
        if (gate->gate()->name().empty()) {
            QMessageBox msg;
            msg.setText(tr("Name field cannot be empty"));
            msg.setWindowTitle(tr("Error"));
            msg.setStandardButtons(QMessageBox::Ok);
            msg.setIcon(QMessageBox::Warning);
            msg.exec();
            return;
        }

        this->add(parent_gate, gate, true);
        render();

        emit changed();
    } else if (item == tr("Basic event")) {
        auto dialog = new AddBasicEventDialog(parent_gate);
        if (dialog->exec() == QDialog::Rejected)
            return;

        auto basic_event = dialog->basicEvent();
        if (basic_event->basicEvent()->name().empty()) {
            QMessageBox msg;
            msg.setText(tr("Name field cannot be empty"));
            msg.setWindowTitle(tr("Error"));
            msg.setStandardButtons(QMessageBox::Ok);
            msg.setIcon(QMessageBox::Warning);
            msg.exec();
            return;
        }

        this->add(parent_gate, basic_event, true);
        render();

        emit changed();
    }
}

void FaultTree::removeNode() {
    auto selected = checkForSelectedNode();
    if (!selected || selected == _root)
        return;

    auto name = QString::fromStdString(selected->node()->name());
    QMessageBox msgBox;
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setText(tr("Are you sure you want to remove the node \"") + name + "\"?");
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    msgBox.setWindowTitle(tr("Warning"));
    int ret = msgBox.exec();

    if (ret == QMessageBox::Cancel || ret == QMessageBox::No)
        return;

    selected->parent()->removeChild(selected);
    _scene->setSelected(nullptr);
    remove(selected);
    render();

    emit changed();
}

void FaultTree::changeNode() {
    auto selected = checkForSelectedNode();
    if (!selected)
        return;

    if (auto gate = dynamic_cast<Gate*>(selected)) {
        auto dialog = new AddGateDialog(gate, operators, true);
        if (dialog->exec() == QDialog::Rejected)
            return;

        auto new_gate = dialog->gate();
        if (new_gate->gate()->name().empty()) {
            QMessageBox msg;
            msg.setText(tr("Name field cannot be empty"));
            msg.setWindowTitle(tr("Error"));
            msg.setStandardButtons(QMessageBox::Ok);
            msg.setIcon(QMessageBox::Warning);
            msg.exec();
            return;
        }

        gate->setOperator(new_gate->gate()->operator_());
        auto pair = _nodes.extract(gate->gate()->name());
        gate->setName(new_gate->gate()->name());
        pair.key() = gate->gate()->name();
        _nodes.insert(std::move(pair));
        delete new_gate;
        gate->update();

        emit changed();
    }

    if (auto basic_event = dynamic_cast<BasicEvent*>(selected)) {
        auto dialog = new AddBasicEventDialog(nullptr, basic_event, true);
        if (dialog->exec() == QDialog::Rejected)
            return;

        auto new_basic_event = dialog->basicEvent();
        if (new_basic_event->basicEvent()->name().empty()) {
            QMessageBox msg;
            msg.setText(tr("Name field cannot be empty"));
            msg.setWindowTitle(tr("Error"));
            msg.setStandardButtons(QMessageBox::Ok);
            msg.setIcon(QMessageBox::Warning);
            msg.exec();
            return;
        }

        basic_event->setProb(new_basic_event->basicEvent()->prob());
        auto pair = _nodes.extract(basic_event->basicEvent()->name());
        basic_event->setName(new_basic_event->basicEvent()->name());
        pair.key() = basic_event->basicEvent()->name();
        _nodes.insert(std::move(pair));
        delete new_basic_event;
        basic_event->update();

        emit changed();
    }
}

void FaultTree::popupNoSelectedNodeMsg() {
    QMessageBox msg;
    msg.setText(tr("You must choose node first before applying action"));
    msg.setWindowTitle(tr("Error"));
    msg.setStandardButtons(QMessageBox::Ok);
    msg.setIcon(QMessageBox::Warning);
    msg.exec();
}

Node* FaultTree::checkForSelectedNode() {
    auto selected = _scene->selectedItem();
    if (!selected)
        popupNoSelectedNodeMsg();

    return selected;
}

void FaultTree::render() {
    removeConnectingLines();

    std::string engine_name = "dot";
    gvLayout(_context, _graph, engine_name.data());
    gvRender(_context, _graph, engine_name.data(), nullptr);
    gvFreeLayout(_context, _graph);

    flipTree();
    setToSceneCenter();
    drawConnectingLines();
}

void FaultTree::add(Gate* src, Node* node, bool newly) {
    auto name = node->node()->name();
    // if node with this name already exists
    if (_nodes.find(name) == _nodes.end()) {
        _scene->addItem(node);
        _nodes[name] = std::make_pair(agnode(_graph, name.data(), 1), node);
        agsafeset(_nodes[name].first, (char*)"width", (char*)"5", (char*)"");
        agsafeset(_nodes[name].first, (char*)"height", (char*)"5", (char*)"");
    }

    if (!src)
        return;

    src->addChild(dynamic_cast<Node*>(_nodes[name].second), newly);
    agedge(_graph, _nodes[src->node()->name()].first, _nodes[name].first, (char*)"xd", 1);
}

void FaultTree::remove(Node *node) {
    _scene->removeItem(qgraphicsitem_cast<QGraphicsItem*>(node));
    auto name = node->node()->name();
    agdelnode(_graph, _nodes[name].first);
    _nodes.erase(name);

    if (auto gate = dynamic_cast<Gate*>(node)) {
        for (auto child : gate->children())
            this->remove(child);
    }

    delete node;
}

void FaultTree::save(const QString& path) {
    std::string save_path = path.toStdString();
    if (save_path.empty())
        save_path = _save_path.toStdString();
    else
        _save_path = path;

    core::XMLWriter::write(this->_fault_tree, save_path.c_str());

    _changed = false;
}

QString FaultTree::name() const {
    return QString::fromStdString(_fault_tree->name());
}

void FaultTree::setName(QString name) {
    _fault_tree->setName(name.toStdString());

    emit changed();
}

bool FaultTree::readyToBeSolved() {
    return readyToBeSolved(_root);
}

bool FaultTree::readyToBeSolved(Gate *gate) {
    if (gate->children().size() < 2) {
        QMessageBox msg;
        msg.setText(tr("Intermediate event ") +
                    QString::fromStdString(gate->gate()->name()) +
                    tr(" has less than 2 children! Calculation aborted."));
        msg.setWindowTitle(tr("Error"));
        msg.setStandardButtons(QMessageBox::Ok);
        msg.setIcon(QMessageBox::Warning);
        msg.exec();
        return false;
    }

    for (auto child : gate->children())
        if (auto gate_ = dynamic_cast<Gate*>(child))
            if (!readyToBeSolved(gate_))
                return false;
    return true;
}

Tree::Tree(QString path) : _save_path(std::move(path)) {
    QObject::connect(this, &FaultTree::changed, this, [&]() { _changed = true; });
}
}// namespace gui