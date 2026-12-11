#include "objecttree.h"

#include <QDebug>
#include <QObject>
#include <QString>

void printObjectTree(QObject* root, int depth)
{
    if (!root)
        return;

    const QString indent(depth * 2, QLatin1Char(' '));
    const QString className = QString::fromLatin1(root->metaObject()->className());
    const QString objectName = root->objectName();

    qDebug().noquote() << QStringLiteral("%1%2 \"%3\", детей: %4")
                              .arg(indent, className, objectName)
                              .arg(root->children().size());

    // children() возвращает прямых потомков; рекурсия обходит всё дерево.
    const QObjectList children = root->children();
    for (QObject* child : children)
        printObjectTree(child, depth + 1);
}

