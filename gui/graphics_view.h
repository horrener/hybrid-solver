//
// Created by Artour on 15.05.2022.
//

#ifndef HYBRID_SOLVER_GUI_GRAPHICS_VIEW_H
#define HYBRID_SOLVER_GUI_GRAPHICS_VIEW_H

#include <QGraphicsView>

namespace gui {

class GraphicsView : public QGraphicsView {
    Q_OBJECT
public:
    [[nodiscard]] int zoom() const { return _zoom; }

signals:
    void zoomChanged(int level);

public slots:
    void setZoom(int level);

    void zoomIn(int deltaLevel) { setZoom(_zoom + deltaLevel); }
    void zoomOut(int deltaLevel) { setZoom(_zoom - deltaLevel); }

protected:
    /// Provides support for zoom-in/out with a mouse while holding Control key.
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    static const int _minZoomLevel = 10;
    int _zoom = 100;

    double _originX;
    double _originY;
};

} // gui

#endif//HYBRID_SOLVER_GUI_GRAPHICS_VIEW_H
