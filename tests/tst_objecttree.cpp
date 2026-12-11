#include <QtTest>

#include <QFrame>
#include <QLabel>
#include <QPointer>
#include <QPushButton>

#include "mainwindow.h"

class TestObjectTree : public QObject
{
    Q_OBJECT

private slots:
    void windowHasAtLeastFiveWidgets();
    void panelIsChildOfWindow();
    void movingWidgetChangesParent();
    void deletingPanelDestroysChildren();
    void detachingRemovesChildFromPanel();
    void deletingParentNullsQPointer();
};

void TestObjectTree::windowHasAtLeastFiveWidgets()
{
    MainWindow window;

    QVERIFY(window.findChildren<QWidget*>().size() >= 5);
}

void TestObjectTree::panelIsChildOfWindow()
{
    MainWindow window;
    auto* panel = window.findChild<QWidget*>(QStringLiteral("ownerPanel"));

    QVERIFY(panel);
    QCOMPARE(panel->parentWidget(), static_cast<QWidget*>(&window));
}

void TestObjectTree::movingWidgetChangesParent()
{
    MainWindow window;
    auto* panel = window.findChild<QWidget*>(QStringLiteral("ownerPanel"));
    auto* movable = window.findChild<QPushButton*>(QStringLiteral("movableButton"));

    QVERIFY(panel);
    QVERIFY(movable);
    QCOMPARE(movable->parentWidget(), panel);

    window.moveMovableWidget();
    QCOMPARE(movable->parentWidget(), static_cast<QWidget*>(&window));

    window.moveMovableWidget();
    QCOMPARE(movable->parentWidget(), panel);
}

void TestObjectTree::deletingPanelDestroysChildren()
{
    MainWindow window;
    QVERIFY(window.findChild<QWidget*>(QStringLiteral("ownerPanel")));
    QVERIFY(window.findChild<QPushButton*>(QStringLiteral("staticButton")));

    window.deletePanel();
    QTest::qWait(50);

    QVERIFY(window.findChild<QWidget*>(QStringLiteral("ownerPanel")) == nullptr);
    QVERIFY(window.findChild<QPushButton*>(QStringLiteral("staticButton")) == nullptr);
    QVERIFY(window.findChild<QPushButton*>(QStringLiteral("movableButton")) == nullptr);
}

void TestObjectTree::detachingRemovesChildFromPanel()
{
    MainWindow window;
    auto* panel = new QFrame(&window);
    auto* child = new QLabel(QStringLiteral("TempChild"), panel);
    QPointer<QLabel> guard(child);

    QCOMPARE(panel->children().count(), 1);

    child->setParent(nullptr);
    QCOMPARE(panel->children().count(), 0);

    delete panel;
    QVERIFY(!guard.isNull());

    guard->deleteLater();
    QTest::qWait(0);
}

void TestObjectTree::deletingParentNullsQPointer()
{
    MainWindow window;
    auto* panel = new QFrame(&window);
    QPointer<QLabel> guard = new QLabel(QStringLiteral("Child"), panel);

    delete panel;

    QVERIFY(guard.isNull());
}

QTEST_MAIN(TestObjectTree)

#include "tst_objecttree.moc"
