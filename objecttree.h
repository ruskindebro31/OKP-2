#ifndef OBJECTTREE_H
#define OBJECTTREE_H

class QObject;

// Рекурсивно печатает дерево QObject: класс, objectName и число детей.
void printObjectTree(QObject* root, int depth = 0);

#endif // OBJECTTREE_H

