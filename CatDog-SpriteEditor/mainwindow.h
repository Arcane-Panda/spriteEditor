/* Alex Tokita, Andrew Hokanson, Austin Li, Jonah Thomas, and Lucas Zagal
 * CS3505 - A7 Sprite Editor Implementation
 * 5 April 2023
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <string>
#include <vector>

using std::vector;
using std::string;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr, SpriteEditor* e = nullptr);
    ~MainWindow();

signals:
    void newButtonPressed();
    void openButtonPressed();
    void saveButtonPressed();

    void brushMode();
    void eraserMode();
    void mPenMode();
    void changeColorButtonPressed();

    void addFrameButtonPressed();
    void removeFrameButtonPressed();
    void dupFrameButtonPressed();

    void speedChange();
    void displayAnimMode();
    void onionMode();

    void changeFrame(int index);

public slots:
    void redrawMainCanvas(QImage* img);
    void redrawMainCanvas(QImage* img, QImage* onion);
    void redrawPreviewCanvas(QImage* img);
    void addFrame();
    void removeFrame();


private:
    Ui::MainWindow *ui;
    vector<string> frames;
};
#endif // MAINWINDOW_H
