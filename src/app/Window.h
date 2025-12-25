#ifndef FRACTAL_WINDOW_H
#define FRACTAL_WINDOW_H

#include "base/GLWidget.h"
#include <QMainWindow>
#include <QSlider>
#include <QLabel>
#include <QHBoxLayout>
#include <QGroupBox>

class Window : public QMainWindow {
    Q_OBJECT

public:
    explicit Window(QWidget *parent = nullptr);

    ~Window() override;

    void updateIterationsLabel(int value);

private:
    GLWidget *glWidget;
    QSlider *iterationsSlider;
    QLabel *iterationsLabel;
    QLabel *fpsLabel;
};


#endif //FRACTAL_WINDOW_H