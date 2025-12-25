#ifndef FRACTAL_GLWIDGET_H
#define FRACTAL_GLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QTimer>
#include <QVector2D>
#include <QMouseEvent>
#include <QOpenGLFunctions>
#include <QElapsedTimer>

class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit GLWidget(QWidget *parent = nullptr);

    void setIterations(int value);

    ~GLWidget();

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;
    void timerEvent(QTimerEvent *event) override;

    void mousePressEvent(QMouseEvent *event);

    void mouseMoveEvent(QMouseEvent *event);

    void mouseReleaseEvent(QMouseEvent *event);

    void wheelEvent(QWheelEvent *event);

    void updateFPSCounter();

    QVector2D screenToFractal(const QPoint &screenPos);

signals:
    void centerChanged(QVector2D center);
    void zoomChanged(float zoom);
    void fpsChanged(const QString &qString);

private:
    QOpenGLShaderProgram *shaderProgram = nullptr;
    QOpenGLVertexArrayObject vao;
    QOpenGLBuffer vbo;
    float zoomFactor = 1.1f;

    QElapsedTimer frameTime;
    int frameCount;
    long double fps;

    QVector2D center = QVector2D(-0.5f, 0.0f);
    float zoom = 1.0f;
    int maxIterations = 500;
    float time = 0.0f;
    QVector2D resolution;

    bool isDragging = false;
    QPoint lastMousePos;
    QVector2D dragStartCenter;
};


#endif //FRACTAL_GLWIDGET_H