#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QPointer>
#include <QVBoxLayout>
#include <QWidget>

class LogButton;
class LogLabel;
class LogLineEdit;
class LogPanel;

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

public slots:
    void addDynamicLabel();
    void moveMovableWidget();
    void deletePanel();
    void restorePanel();
    void demoDetaching();
    void demoDanglingPointer();
    void dumpTree();

private:
    void setupUi();
    void createPanel();
    void setStatus(const QString& text);
    void updateButtons();

    QVBoxLayout* m_rootLayout = nullptr;

    QPointer<LogLabel> m_title;
    QPointer<LogLineEdit> m_input;
    QPointer<LogLabel> m_status;

    QPointer<LogPanel> m_panel;
    QPointer<QVBoxLayout> m_panelLayout;
    QPointer<LogButton> m_staticButton;
    QPointer<LogButton> m_movable;

    QPointer<LogButton> m_addButton;
    QPointer<LogButton> m_moveButton;
    QPointer<LogButton> m_deleteButton;
    QPointer<LogButton> m_detachButton;
    QPointer<LogButton> m_treeButton;
    QPointer<LogButton> m_danglingButton;
    QPointer<LogButton> m_restoreButton;

    int m_dynamicLabels = 0;
};

#endif // MAINWINDOW_H
