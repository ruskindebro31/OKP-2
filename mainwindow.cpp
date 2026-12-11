#include "mainwindow.h"

#include <QDebug>
#include <QFont>
#include <QPushButton>
#include <QTimer>

#include "objecttree.h"
#include "widgets.h"

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
{
    setupUi();
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow";
}

void MainWindow::setupUi()
{
    setObjectName(QStringLiteral("MainWindow"));
    setWindowTitle(QStringLiteral("Qt Object Tree Demo — дерево объектов и setParent()"));
    resize(720, 640);

    m_rootLayout = new QVBoxLayout(this);

    m_title = new LogLabel(QStringLiteral("Дерево объектов Qt: владелец и потомки"), this);
    m_title->setObjectName(QStringLiteral("titleLabel"));
    QFont titleFont = m_title->font();
    titleFont.setPointSize(13);
    titleFont.setBold(true);
    m_title->setFont(titleFont);
    m_rootLayout->addWidget(m_title);

    m_input = new LogLineEdit(this);
    m_input->setObjectName(QStringLiteral("inputEdit"));
    m_input->setPlaceholderText(QStringLiteral("Введите текст новой метки и нажмите «Добавить метку»"));
    m_rootLayout->addWidget(m_input);

    m_status = new LogLabel(QStringLiteral("Статус: окно создано"), this);
    m_status->setObjectName(QStringLiteral("statusLabel"));
    m_status->setWordWrap(true);
    m_status->setMinimumHeight(52);
    m_rootLayout->addWidget(m_status);

    createPanel();

    m_addButton = new LogButton(QStringLiteral("Добавить метку в панель"), this);
    m_addButton->setObjectName(QStringLiteral("addButton"));
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::addDynamicLabel);
    m_rootLayout->addWidget(m_addButton);

    m_moveButton = new LogButton(QStringLiteral("Переместить виджет: панель <-> окно"), this);
    m_moveButton->setObjectName(QStringLiteral("moveButton"));
    connect(m_moveButton, &QPushButton::clicked, this, &MainWindow::moveMovableWidget);
    m_rootLayout->addWidget(m_moveButton);

    m_deleteButton = new LogButton(QStringLiteral("Удалить панель (deleteLater)"), this);
    m_deleteButton->setObjectName(QStringLiteral("deleteButton"));
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::deletePanel);
    m_rootLayout->addWidget(m_deleteButton);

    m_detachButton = new LogButton(QStringLiteral("Демо setParent(nullptr)"), this);
    m_detachButton->setObjectName(QStringLiteral("detachButton"));
    connect(m_detachButton, &QPushButton::clicked, this, &MainWindow::demoDetaching);
    m_rootLayout->addWidget(m_detachButton);

    m_danglingButton = new LogButton(QStringLiteral("Демо: висячий указатель и QPointer"), this);
    m_danglingButton->setObjectName(QStringLiteral("danglingButton"));
    connect(m_danglingButton, &QPushButton::clicked, this, &MainWindow::demoDanglingPointer);
    m_rootLayout->addWidget(m_danglingButton);

    m_treeButton = new LogButton(QStringLiteral("Показать дерево объектов"), this);
    m_treeButton->setObjectName(QStringLiteral("treeButton"));
    connect(m_treeButton, &QPushButton::clicked, this, &MainWindow::dumpTree);
    m_rootLayout->addWidget(m_treeButton);

    m_restoreButton = new LogButton(QStringLiteral("Восстановить панель"), this);
    m_restoreButton->setObjectName(QStringLiteral("restoreButton"));
    connect(m_restoreButton, &QPushButton::clicked, this, &MainWindow::restorePanel);
    m_rootLayout->addWidget(m_restoreButton);

    m_rootLayout->addStretch();

    updateButtons();
    setStatus(QStringLiteral("Готово. Все виджеты созданы с родителями. "
                             "Удаление родителя автоматически удалит детей."));
}

void MainWindow::createPanel()
{
    m_panel = new LogPanel(QStringLiteral("Панель-владелец"), this);
    m_panel->setObjectName(QStringLiteral("ownerPanel"));

    m_panelLayout = new QVBoxLayout(m_panel);

    auto* panelTitle = new LogLabel(QStringLiteral("Панель-владелец"), m_panel);
    panelTitle->setObjectName(QStringLiteral("panelTitle"));
    QFont panelFont = panelTitle->font();
    panelFont.setBold(true);
    panelTitle->setFont(panelFont);
    m_panelLayout->addWidget(panelTitle);

    m_staticButton = new LogButton(QStringLiteral("Статическая кнопка внутри панели"), m_panel);
    m_staticButton->setObjectName(QStringLiteral("staticButton"));
    m_panelLayout->addWidget(m_staticButton);

    if (m_movable.isNull()) {
        m_movable = new LogButton(QStringLiteral("Перемещаемый виджет (в панели)"), m_panel);
        m_movable->setObjectName(QStringLiteral("movableButton"));
    } else {
        // Виджет пережил удаление старой панели (был отвязан через setParent),
        // поэтому используем его повторно в новой панели.
        if (m_movable->parentWidget() == this)
            m_rootLayout->removeWidget(m_movable);
        m_movable->setParent(m_panel);
        m_movable->setText(QStringLiteral("Перемещаемый виджет (в панели)"));
        m_movable->show();
    }

    m_panelLayout->addWidget(m_movable);

    // Панель ставится сразу после заголовка, поля ввода и статуса.
    m_rootLayout->insertWidget(3, m_panel);
}

void MainWindow::addDynamicLabel()
{
    if (m_panel.isNull() || m_panelLayout.isNull()) {
        setStatus(QStringLiteral("Панель удалена — сначала восстановите её."));
        return;
    }

    QString text = m_input ? m_input->text().trimmed() : QString();
    if (text.isEmpty())
        text = QStringLiteral("Динамическая метка %1").arg(m_dynamicLabels + 1);

    auto* label = new LogLabel(text, m_panel);
    label->setObjectName(QStringLiteral("dynamicLabel%1").arg(m_dynamicLabels + 1));
    label->setWordWrap(true);
    m_panelLayout->addWidget(label);

    ++m_dynamicLabels;

    const int panelChildren = m_panel->children().count();
    qDebug() << "[TREE] Прямых детей у панели:" << panelChildren
             << "| прямых детей у окна:" << children().count();

    setStatus(QStringLiteral("Добавлена метка \"%1\". Прямых детей у панели: %2.")
                  .arg(text)
                  .arg(panelChildren));
}

void MainWindow::moveMovableWidget()
{
    if (m_movable.isNull()) {
        setStatus(QStringLiteral("Перемещаемый виджет уже уничтожен вместе с панелью."));
        return;
    }

    if (m_panel.isNull()) {
        setStatus(QStringLiteral("Панель удалена — перемещать виджет некуда."));
        return;
    }

    if (m_movable->parentWidget() == m_panel.data()) {
        if (!m_panelLayout.isNull())
            m_panelLayout->removeWidget(m_movable);

        // Смена владельца: теперь родитель — главное окно.
        m_movable->setParent(this);
        m_rootLayout->insertWidget(3, m_movable);
        m_movable->setText(QStringLiteral("Перемещаемый виджет (вне панели)"));
        m_movable->show();

        setStatus(QStringLiteral("setParent(this): владелец — главное окно. "
                                 "Панель больше не удалит этот виджет автоматически."));
    } else {
        m_rootLayout->removeWidget(m_movable);

        // Возвращаем виджет панели: снова ребёнок панели.
        m_movable->setParent(m_panel);
        if (!m_panelLayout.isNull())
            m_panelLayout->addWidget(m_movable);
        m_movable->setText(QStringLiteral("Перемещаемый виджет (в панели)"));
        m_movable->show();

        setStatus(QStringLiteral("setParent(panel): владелец — панель. "
                                 "Теперь виджет будет удалён вместе с панелью."));
    }

    qDebug() << "[SET_PARENT] Новый владелец виджета:"
             << (m_movable->parentWidget() ? m_movable->parentWidget()->objectName()
                                           : QStringLiteral("nullptr"));
}

void MainWindow::deletePanel()
{
    if (m_panel.isNull()) {
        setStatus(QStringLiteral("Панель уже удалена."));
        return;
    }

    const bool movableIsChild = !m_movable.isNull()
        && m_movable->parentWidget() == m_panel.data();

    if (movableIsChild) {
        setStatus(QStringLiteral("Панель будет удалена. Перемещаемый виджет — её ребёнок, "
                                 "поэтому будет уничтожен автоматически."));
    } else {
        setStatus(QStringLiteral("Панель будет удалена. Перемещаемый виджет не её ребёнок, "
                                 "поэтому останется жив."));
    }

    if (m_addButton)
        m_addButton->setEnabled(false);
    if (m_moveButton)
        m_moveButton->setEnabled(false);
    if (m_deleteButton)
        m_deleteButton->setEnabled(false);

    qDebug() << "[DELETE_LATER] Запрошено удаление панели:" << m_panel->objectName();
    m_panel->deleteLater();

    // deleteLater выполняется в цикле событий: обновляем кнопки после него.
    QTimer::singleShot(50, this, &MainWindow::updateButtons);
}

void MainWindow::restorePanel()
{
    if (!m_panel.isNull()) {
        setStatus(QStringLiteral("Панель ещё существует — удалять и создавать заново не нужно."));
        return;
    }

    createPanel();
    m_dynamicLabels = 0;
    updateButtons();

    setStatus(QStringLiteral("Панель создана заново: новые виджеты снова принадлежат панели."));
}

void MainWindow::demoDetaching()
{
    auto* tempOwner = new LogPanel(QStringLiteral("TempOwner"), this);
    tempOwner->setObjectName(QStringLiteral("tempOwnerPanel"));
    tempOwner->hide();

    auto* child1 = new LogLabel(QStringLiteral("Ребёнок TempOwner"), tempOwner);
    child1->setObjectName(QStringLiteral("tempChild1"));

    auto* child2 = new LogLabel(QStringLiteral("Отвязанный ребёнок TempOwner"), tempOwner);
    child2->setObjectName(QStringLiteral("tempChild2"));

    qDebug() << "[DEMO] Прямых детей TempOwner до detach:" << tempOwner->children().count();

    // Отвязываем вторую метку: владельца у неё больше нет.
    QPointer<LogLabel> detached = child2;
    child2->setParent(nullptr);
    child2->hide();

    qDebug() << "[DEMO] Прямых детей TempOwner после detach:" << tempOwner->children().count();
    qDebug() << "[DEMO] parentWidget отвязанной метки:"
             << (child2->parentWidget() ? child2->parentWidget()->objectName()
                                        : QStringLiteral("nullptr"));

    setStatus(QStringLiteral("Демо: две метки были детьми TempOwner; вторую отвязали через "
                             "setParent(nullptr). При удалении TempOwner автоматически удалится "
                             "только первая, вторую нужно удалить вручную."));

    tempOwner->deleteLater();
    detached->deleteLater();

    QTimer::singleShot(50, this, [detached]() {
        qDebug() << "[DEMO] После deleteLater detached.isNull() =" << detached.isNull();
    });
}

void MainWindow::demoDanglingPointer()
{
    auto* owner = new LogPanel(QStringLiteral("DanglingOwner"), this);
    owner->hide();

    auto* child = new LogLabel(QStringLiteral("Ребёнок DanglingOwner"), owner);
    QPointer<LogLabel> safeChild = child;
    const void* rawAddress = child;

    qDebug() << "[DEMO] Удаляем DanglingOwner обычным delete...";
    delete owner;

    qDebug() << "[DEMO] QPointer обнулился: safeChild.isNull() =" << safeChild.isNull();
    qDebug() << "[DEMO] Обычный указатель стал висячим (адрес:"
             << rawAddress << "), разыменовывать его нельзя.";

    setStatus(QStringLiteral("После delete родителя QPointer обнулился, а обычный указатель "
                             "остался висячим. Для детей, которые могут быть удалены родителем, "
                             "нужно хранить QPointer."));
}

void MainWindow::dumpTree()
{
    qDebug() << "[OBJECT_TREE] Начало обхода";
    printObjectTree(this);
    qDebug() << "[OBJECT_TREE] Конец обхода";

    setStatus(QStringLiteral("Дерево объектов выведено в консоль (stdout / Application Output)."));
}

void MainWindow::setStatus(const QString& text)
{
    if (!m_status.isNull())
        m_status->setText(text);

    qDebug() << "[STATUS]" << text;
}

void MainWindow::updateButtons()
{
    const bool hasPanel = !m_panel.isNull();

    if (m_addButton)
        m_addButton->setEnabled(hasPanel);
    if (m_moveButton)
        m_moveButton->setEnabled(hasPanel && !m_movable.isNull());
    if (m_deleteButton)
        m_deleteButton->setEnabled(hasPanel);
    if (m_restoreButton)
        m_restoreButton->setEnabled(!hasPanel);
}

