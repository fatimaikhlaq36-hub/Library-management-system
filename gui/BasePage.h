#ifndef BASEPAGE_H
#define BASEPAGE_H

#include <QWidget>
#include "../core/Library.h"

// ---------------------------------------------------------------------------
//  Common parent of every screen.
//  - holds a reference to the Library (the linked lists)
//  - emits dataChanged() after a successful operation, so MainWindow can
//    refresh all screens and the dashboard counters
//  - emits notify() with the success / error message for the toast
// ---------------------------------------------------------------------------
class BasePage : public QWidget {
    Q_OBJECT
public:
    explicit BasePage(Library &library, QWidget *parent = nullptr)
        : QWidget(parent), lib(library) {}

    virtual void refresh() = 0;   // redraw from the current linked-list contents

signals:
    void dataChanged();
    void notify(bool ok, const QString &message);
    void navigate(int pageIndex);

protected:
    // Show the result of a Library operation; returns result.ok
    bool report(const OpResult &r)
    {
        emit notify(r.ok, QString::fromStdString(r.message));
        if (r.ok)
            emit dataChanged();
        return r.ok;
    }

    Library &lib;
};

#endif // BASEPAGE_H
