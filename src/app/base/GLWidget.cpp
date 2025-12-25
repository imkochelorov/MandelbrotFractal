#include "GLWidget.h"

#include <cmath>
#include <QDebug>

const GLfloat vertices[] = {
    -1.0f, -1.0f,
    1.0f, -1.0f,
    -1.0f, 1.0f,
    1.0f, 1.0f
};

GLWidget::GLWidget(QWidget *parent)
    : QOpenGLWidget(parent) {
    setMouseTracking(true);
    frameTime.start();
}

GLWidget::~GLWidget() {
    makeCurrent();
    vbo.destroy();
    vao.destroy();
    delete shaderProgram;
    doneCurrent();
}

void GLWidget::initializeGL() {
    initializeOpenGLFunctions();
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    shaderProgram = new QOpenGLShaderProgram(this);

    shaderProgram->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/vertex.glsl");
    shaderProgram->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/fragment.glsl");

    vao.create();
    vao.bind();

    vbo.create();
    vbo.bind();
    vbo.allocate(vertices, sizeof(vertices));

    shaderProgram->bind();
    shaderProgram->enableAttributeArray(0);
    shaderProgram->setAttributeBuffer(0, GL_FLOAT, 0, 2, 2 * sizeof(float));

    vao.release();

    vbo.release();
    shaderProgram->release();

    resolution = QVector2D(width(), height());
    time = 0.0f;

    startTimer(16);
}

void GLWidget::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT);

    shaderProgram->bind();

    shaderProgram->setUniformValue("center", center);
    shaderProgram->setUniformValue("zoom", zoom);
    shaderProgram->setUniformValue("maxIterations", maxIterations);
    shaderProgram->setUniformValue("time", time);
    shaderProgram->setUniformValue("resolution", resolution);

    vao.bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    vao.release();

    shaderProgram->release();

    frameCount++;
    updateFPSCounter();
}

void GLWidget::resizeGL(int w, int h) {
    glViewport(0, 0, w, h);
    resolution = QVector2D(w, h);
}

void GLWidget::timerEvent(QTimerEvent *event) {
    Q_UNUSED(event);
    time += 0.016f;
    update();
}

void GLWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        isDragging = true;
        lastMousePos = event->pos();
        dragStartCenter = center;
        setCursor(Qt::ClosedHandCursor);
        event->accept();
    }
}

void GLWidget::mouseMoveEvent(QMouseEvent *event) {
    if (isDragging) {
        QPoint delta = event->pos() - lastMousePos;

        float dx = -delta.x() * 2.0f * zoom / width();
        float dy = delta.y() * 2.0f * zoom / height();

        center.setX(dragStartCenter.x() + dx);
        center.setY(dragStartCenter.y() + dy);

        update();

        emit centerChanged(center);
        event->accept();
    }
}

void GLWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && isDragging) {
        isDragging = false;
        setCursor(Qt::ArrowCursor);
        event->accept();
    }
}

void GLWidget::wheelEvent(QWheelEvent *event) {
    QPoint mousePos = event->position().toPoint();
    QVector2D mouseFractalPos = screenToFractal(mousePos);

    if (event->angleDelta().y() > 0) {
        zoom /= zoomFactor;
        center = mouseFractalPos - (mouseFractalPos - center) / zoomFactor;
    } else {
        zoom *= zoomFactor;
        center = mouseFractalPos - (mouseFractalPos - center) * zoomFactor;
    }

    update();

    emit zoomChanged(zoom);
    emit centerChanged(center);

    event->accept();
}

void GLWidget::updateFPSCounter() {
    if (frameTime.elapsed() >= 1000) {
        fps = frameCount * 1000.0 / frameTime.elapsed();
        emit fpsChanged(QString("FPS: %1").arg(fps, 0, 'f', 1));
        frameCount = 0;
        frameTime.restart();
    }
}

void GLWidget::setIterations(int value) {
    maxIterations = value;
}

QVector2D GLWidget::screenToFractal(const QPoint& screenPos) {
    float x = (2.0f * screenPos.x() / width() - 1.0f) * zoom + center.x();
    float y = (1 - (2.0f * screenPos.y() / height())) * zoom + center.y();
    return QVector2D(x, y);
}
