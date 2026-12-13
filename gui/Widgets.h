#ifndef WIDGETS_H
#define WIDGETS_H

// ---------------------------------------------------------------------------
//  Small reusable UI building blocks shared by every page.
// ---------------------------------------------------------------------------

#include <QFrame>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QStyledItemDelegate>
#include <QTableWidget>
#include <QVector>

class QTimer;
class QHBoxLayout;
class QVBoxLayout;

namespace UI {

// Vector icons painted at run time, so the project needs no image files.
enum class IconType { Dashboard, Books, Members, Borrow, Structures, Logo, Search };
QIcon icon(IconType type, const QColor &color, int size = 22);

QFrame *card(QWidget *parent = nullptr);                       // white rounded panel
QLabel *label(const QString &text, const char *objectName, QWidget *parent = nullptr);
QPushButton *button(const QString &text, const char *kind, QWidget *parent = nullptr);
QWidget *pageHeader(const QString &title, const QString &subtitle, QWidget *parent = nullptr);
void prepareTable(QTableWidget *table, const QStringList &headers);
void showEmptyState(QTableWidget *table, const QString &message);   // one spanning message row
QString prettyDate(const QString &isoDate);                          // 2026-12-11 -> 11 Dec 2026

} // namespace UI

// ---------------------------------------------------------------------------
//  Coloured "pill" drawn inside a table cell (Available, Issued, Overdue ...)
// ---------------------------------------------------------------------------
class PillDelegate : public QStyledItemDelegate {
    Q_OBJECT
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;
    QSize sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;
};

// ---------------------------------------------------------------------------
//  "2 / 3" availability drawn as text plus a small progress bar.
//  The cell stores available in Qt::UserRole and total in Qt::UserRole + 1.
// ---------------------------------------------------------------------------
class AvailabilityDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;
};

// ---------------------------------------------------------------------------
//  Dashboard statistic card with a coloured icon badge.
// ---------------------------------------------------------------------------
class StatCard : public QFrame {
    Q_OBJECT
public:
    StatCard(const QString &title, UI::IconType icon, const QColor &accent,
             const QColor &soft, QWidget *parent = nullptr);
    void setValue(const QString &value, const QString &footnote);

protected:
    void resizeEvent(QResizeEvent *e) override;

private:
    QLabel *valueLabel;
    QLabel *footLabel;
    QFrame *strip;
};

// ---------------------------------------------------------------------------
//  Donut chart (collection status).
// ---------------------------------------------------------------------------
class DonutChart : public QWidget {
    Q_OBJECT
public:
    struct Slice { QString name; int value; QColor color; };
    explicit DonutChart(QWidget *parent = nullptr);
    void setSlices(const QVector<Slice> &slices, const QString &centerTop, const QString &centerBottom);
    QSize sizeHint() const override { return {360, 220}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QVector<Slice> slices;
    QString centerTop, centerBottom;
};

// ---------------------------------------------------------------------------
//  Toast notification that floats over the content area.
// ---------------------------------------------------------------------------
class Toast : public QFrame {
    Q_OBJECT
public:
    explicit Toast(QWidget *parent);
    void showMessage(bool ok, const QString &message);
    void reposition();

private:
    QLabel *iconLabel;
    QLabel *textLabel;
    QTimer *timer;
};

#endif // WIDGETS_H
