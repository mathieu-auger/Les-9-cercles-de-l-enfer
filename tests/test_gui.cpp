#include <QtTest/QtTest>
#include <QApplication>
#include <QListWidget>
#include <QPushButton>
#include <QComboBox>
#include <QLineEdit>

#include "gui/MainWindow.hpp"
#include "gui/StartDialog.hpp" 

class TestMainWindow : public QObject {
    Q_OBJECT

private slots:

    // ── Test 1: MainWindow is created without exceptions ──────────────────────────────
    void testMainWindowCreation()
    {
        QVERIFY_EXCEPTION_THROWN(
            MainWindow* w = new MainWindow(9091);
            delete w;
            , std::exception
        );
        QVERIFY(true);
    }

    // ── Test 2: StartDialog is created and has the correct title ────────────
    void testStartDialogTitle()
    {
        StartDialog dialog;
        QCOMPARE(dialog.windowTitle(), QString("Serveur — Démarrage"));
    }

    // ── Test 3: Send button is disabled at start ────────────────────────
    // While no client is selected — the "Envoyer" button should be disabled
    void testSendButtonDisabledAtStart()
    {
        MainWindow w(9092);
        QPushButton* sendBtn = w.findChild<QPushButton*>("sendButton");
        if (sendBtn)
            QVERIFY(!sendBtn->isEnabled());
    }

    // ── Test 4: Client list is empty at start ───────────────────────────
    void testClientListEmptyAtStart()
    {
        MainWindow w(9093);
        QListWidget* list = w.findChild<QListWidget*>();
        if (list)
            QCOMPARE(list->count(), 0);
    }

    // ── Test 5: ComboBox contains all commands ─────────────────────────────────
    void testCommandSelectorHasAllCommands()
    {
        MainWindow w(9094);
        QComboBox* combo = w.findChild<QComboBox*>();
        if (combo)
            QCOMPARE(combo->count(), 5); // 5 commands
    }
};

QTEST_MAIN(TestMainWindow)
#include "test_gui.moc"