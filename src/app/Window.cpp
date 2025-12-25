#include "Window.h"

Window::Window(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Mandelbrot");
    setMinimumSize(800, 600);

    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto *mainLayout = new QHBoxLayout(centralWidget);
    glWidget = new GLWidget(this);
    mainLayout->addWidget(glWidget, 1);

    auto *controlGroup = new QGroupBox();
    auto *controlLayout = new QVBoxLayout(controlGroup);

    iterationsLabel = new QLabel("100");
    iterationsSlider = new QSlider(Qt::Horizontal);
    iterationsSlider->setRange(10, 1000);
    iterationsSlider->setValue(100);

    fpsLabel = new QLabel("FPS: 0");

    controlLayout->addWidget(fpsLabel);
    controlLayout->addWidget(iterationsLabel);
    controlLayout->addWidget(iterationsSlider);

    mainLayout->addWidget(controlGroup);
    connect(iterationsSlider, &QSlider::valueChanged, glWidget, &GLWidget::setIterations);
    connect(iterationsSlider, &QSlider::valueChanged, this, &Window::updateIterationsLabel);
    connect(glWidget, &GLWidget::fpsChanged, fpsLabel, &QLabel::setText);
}

Window::~Window() = default;

void Window::updateIterationsLabel(int value) {
    iterationsLabel->setText(QString::number(value));
}