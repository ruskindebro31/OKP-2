#ifndef WIDGETS_H
#define WIDGETS_H

#include <QDebug>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

// Каждый класс печатает сообщение при создании и уничтожении,
// чтобы по консоли было видно, когда Qt удаляет дочерние виджеты.

class LogLabel : public QLabel
{
public:
    explicit LogLabel(const QString& text, QWidget* parent = nullptr)
        : QLabel(text, parent)
    {
        qDebug() << "[CREATE] LogLabel" << text;
    }

    ~LogLabel() override
    {
        qDebug() << "[DESTROY] LogLabel" << text();
    }
};

class LogButton : public QPushButton
{
public:
    explicit LogButton(const QString& text, QWidget* parent = nullptr)
        : QPushButton(text, parent)
    {
        qDebug() << "[CREATE] LogButton" << text;
    }

    ~LogButton() override
    {
        qDebug() << "[DESTROY] LogButton" << text();
    }
};

class LogLineEdit : public QLineEdit
{
public:
    explicit LogLineEdit(QWidget* parent = nullptr)
        : QLineEdit(parent)
    {
        qDebug() << "[CREATE] LogLineEdit";
    }

    ~LogLineEdit() override
    {
        qDebug() << "[DESTROY] LogLineEdit" << text();
    }
};

class LogPanel : public QFrame
{
public:
    explicit LogPanel(const QString& title, QWidget* parent = nullptr)
        : QFrame(parent)
    {
        setObjectName(title);
        setFrameShape(QFrame::StyledPanel);
        qDebug() << "[CREATE] LogPanel" << title;
    }

    ~LogPanel() override
    {
        // objectName() ещё доступен: тело производного деструктора выполняется
        // до деструктора QObject, который удаляет детей.
        qDebug() << "[DESTROY] LogPanel" << objectName();
    }
};

#endif // WIDGETS_H
