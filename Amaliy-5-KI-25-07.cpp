// =============================================================
// GUI_KI_25_07 — Uyga vazifa 5: Mini bloknot
// KI_25_07 — MAMADALIYEV JAVLONBEK
// Alohida (mustaqil) dastur. Qt Widgets.
// =============================================================

#include <QApplication>
#include <QMainWindow>
#include <QTextEdit>
#include <QAction>
#include <QKeySequence>
#include <QMenuBar>
#include <QMenu>
#include <QToolBar>
#include <QStatusBar>
#include <QLabel>
#include <QTextCursor>

static QMainWindow *task5()
{
    QMainWindow *mw = new QMainWindow;
    mw->setWindowTitle("Mini bloknot");
    auto *editor = new QTextEdit;
    editor->setPlaceholderText("Matn yozing...");
    mw->setCentralWidget(editor);

    auto *actNew = new QAction("&Yangi", mw);
    auto *actExit = new QAction("&Chiqish", mw);
    auto *actCopy = new QAction("&Nusxa", mw);
    auto *actPaste = new QAction("&Qo'yish", mw);
    auto *actAll = new QAction("&Hammasini tanlash", mw);
    actNew->setShortcut(QKeySequence::New);
    actExit->setShortcut(QKeySequence::Quit);
    actCopy->setShortcut(QKeySequence::Copy);
    actPaste->setShortcut(QKeySequence::Paste);
    actAll->setShortcut(QKeySequence::SelectAll);

    QMenu *f = mw->menuBar()->addMenu("&Fayl");
    f->addAction(actNew); f->addSeparator(); f->addAction(actExit);
    QMenu *e = mw->menuBar()->addMenu("&Tahrirlash");
    e->addAction(actCopy); e->addAction(actPaste); e->addAction(actAll);
    QToolBar *tb = mw->addToolBar("Asosiy");
    tb->addAction(actNew); tb->addAction(actCopy);
    tb->addAction(actPaste); tb->addAction(actAll);

    auto *pos = new QLabel("Qator: 1, Ustun: 1");
    mw->statusBar()->addPermanentWidget(pos);
    mw->statusBar()->showMessage("Tayyor", 2000);

    QObject::connect(actNew, &QAction::triggered, [=]() {
        editor->clear(); mw->statusBar()->showMessage("Yangi hujjat", 2000);
    });
    QObject::connect(actExit, &QAction::triggered, mw, &QWidget::close);
    QObject::connect(actCopy, &QAction::triggered, editor, &QTextEdit::copy);
    QObject::connect(actPaste, &QAction::triggered, editor, &QTextEdit::paste);
    QObject::connect(actAll, &QAction::triggered, [=]() {
        editor->selectAll(); mw->statusBar()->showMessage("Hammasi tanlandi", 2000);
    });
    QObject::connect(editor, &QTextEdit::cursorPositionChanged, [=]() {
        QTextCursor c = editor->textCursor();
        pos->setText(QString("Qator: %1, Ustun: %2")
                     .arg(c.blockNumber() + 1).arg(c.columnNumber() + 1));
    });
    return mw;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QMainWindow *w = task5();
    w->setWindowTitle("5-vazifa — Mini bloknot");
    w->resize(700, 520);
    w->show();
    return app.exec();
}
