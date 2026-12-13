#include "ListDiagram.h"
#include "Theme.h"
#include "../core/Library.h"

#include <QDate>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace {

const int Margin = 28;
const int Top = 46;          // space for head / tail labels
const int NodeH = 74;
const int Gap = 58;          // horizontal space for an arrow
const int NullW = 64;

void arrow(QPainter &p, QPointF from, QPointF to, const QColor &color, qreal width = 1.8)
{
    p.save();
    p.setPen(QPen(color, width, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(from, to);
    const qreal angle = qAtan2(to.y() - from.y(), to.x() - from.x());
    const qreal len = 9;
    QPointF a = to - QPointF(len * qCos(angle - 0.45), len * qSin(angle - 0.45));
    QPointF b = to - QPointF(len * qCos(angle + 0.45), len * qSin(angle + 0.45));
    QPainterPath head;
    head.moveTo(to);
    head.lineTo(a);
    head.lineTo(b);
    head.closeSubpath();
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawPath(head);
    p.restore();
}

void nullBox(QPainter &p, const QRectF &r)
{
    p.save();
    p.setPen(QPen(Theme::Slate, 1.4, Qt::DashLine));
    p.setBrush(QColor("#F8FAFC"));
    p.drawRoundedRect(r, 8, 8);
    QFont f = p.font();
    f.setBold(true);
    f.setPointSizeF(8.5);
    p.setFont(f);
    p.setPen(Theme::Slate);
    p.drawText(r, Qt::AlignCenter, "NULL");
    p.restore();
}

void pointerLabel(QPainter &p, const QString &text, qreal centerX, qreal nodeTop, const QColor &color)
{
    p.save();
    QFont f = p.font();
    f.setBold(true);
    f.setPointSizeF(8.5);
    p.setFont(f);
    const QFontMetrics fm(f);
    const qreal w = fm.horizontalAdvance(text) + 16;
    QRectF r(centerX - w / 2, nodeTop - 42, w, 20);
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawRoundedRect(r, 10, 10);
    p.setPen(Qt::white);
    p.drawText(r, Qt::AlignCenter, text);
    p.restore();
    arrow(p, QPointF(centerX, r.bottom()), QPointF(centerX, nodeTop - 2), color, 1.5);
}

// Draws one node: optional prev cell | data cell | next cell.
// state: 0 normal, 1 visited during search, 2 found
void node(QPainter &p, const QRectF &r, bool hasPrev, const QString &id, const QString &line1,
          const QString &line2, const QColor &accent, int state, const QColor &statusColor = QColor())
{
    p.save();
    QColor fill = Qt::white;
    if (state == 1) fill = QColor("#F1F5F9");
    if (state == 2) fill = QColor("#FFF4DE");
    QColor border = state == 2 ? Theme::Gold : accent;

    p.setPen(QPen(border, state == 2 ? 2.6 : 1.6));
    p.setBrush(fill);
    p.drawRoundedRect(r, 10, 10);

    const qreal cell = 30;
    QRectF dataR = r.adjusted(hasPrev ? cell : 0, 0, -cell, 0);

    // pointer cells
    p.setPen(QPen(border.lighter(130), 1.2));
    p.drawLine(QPointF(r.right() - cell, r.top() + 6), QPointF(r.right() - cell, r.bottom() - 6));
    if (hasPrev)
        p.drawLine(QPointF(r.left() + cell, r.top() + 6), QPointF(r.left() + cell, r.bottom() - 6));

    QFont tiny = p.font();
    tiny.setPointSizeF(6.5);
    tiny.setBold(true);
    p.setFont(tiny);
    p.setPen(Theme::Muted);
    p.drawText(QRectF(r.right() - cell, r.bottom() - 18, cell, 14), Qt::AlignCenter, "next");
    if (hasPrev)
        p.drawText(QRectF(r.left(), r.bottom() - 18, cell, 14), Qt::AlignCenter, "prev");

    // data
    QFont idF = p.font();
    idF.setPointSizeF(10);
    idF.setBold(true);
    p.setFont(idF);
    p.setPen(accent.darker(120));
    p.drawText(dataR.adjusted(10, 8, -6, 0), Qt::AlignLeft | Qt::AlignTop, id);

    if (statusColor.isValid()) {
        p.setPen(Qt::NoPen);
        p.setBrush(statusColor);
        p.drawEllipse(QPointF(dataR.right() - 10, dataR.top() + 16), 4.5, 4.5);
    }

    QFont small = p.font();
    small.setPointSizeF(7.8);
    small.setBold(false);
    p.setFont(small);
    const QFontMetrics fm(small);
    p.setPen(Theme::Text);
    p.drawText(dataR.adjusted(10, 30, -6, 0), Qt::AlignLeft | Qt::AlignTop,
               fm.elidedText(line1, Qt::ElideRight, int(dataR.width() - 16)));
    p.setPen(Theme::Muted);
    p.drawText(dataR.adjusted(10, 47, -6, 0), Qt::AlignLeft | Qt::AlignTop,
               fm.elidedText(line2, Qt::ElideRight, int(dataR.width() - 16)));
    p.restore();
}

} // namespace

ListDiagram::ListDiagram(Kind k, const Library *library, QWidget *parent)
    : QWidget(parent), kind(k), lib(library)
{
    refresh();
}

int ListDiagram::nodeCount() const
{
    switch (kind) {
    case Kind::Singly: return lib->books().size();
    case Kind::Doubly: return lib->members().size();
    case Kind::Circular: return lib->transactions().size();
    }
    return 0;
}

void ListDiagram::setHighlight(const QString &id)
{
    highlight = id.trimmed().toUpper();
    update();
}

void ListDiagram::refresh()
{
    const int n = nodeCount();
    int nodeW = (kind == Kind::Doubly) ? 186 : 166;
    int w = Margin * 2 + n * nodeW + qMax(0, n - 1) * Gap;
    int h = Top + NodeH + 24;
    if (kind == Kind::Singly) w += Gap + NullW;
    if (kind == Kind::Doubly) w += 2 * (Gap + NullW);
    if (kind == Kind::Circular) h += 46;
    if (n == 0) w = 400;
    setMinimumSize(w, h);
    resize(qMax(w, width()), h);
    update();
}

void ListDiagram::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);
    if (nodeCount() == 0) { drawEmpty(p); return; }
    switch (kind) {
    case Kind::Singly: drawSingly(p); break;
    case Kind::Doubly: drawDoubly(p); break;
    case Kind::Circular: drawCircular(p); break;
    }
}

void ListDiagram::drawEmpty(QPainter &p)
{
    QRectF r(Margin, Top - 10, 340, 60);
    p.setPen(QPen(Theme::Slate, 1.4, Qt::DashLine));
    p.setBrush(QColor("#F8FAFC"));
    p.drawRoundedRect(r, 10, 10);
    p.setPen(Theme::Muted);
    const char *ptr = kind == Kind::Circular ? "tail = nullptr" : "head = nullptr";
    p.drawText(r, Qt::AlignCenter, QString("%1   (the list is empty)").arg(ptr));
}

// state for highlighting: nodes before the match are "visited"
static int searchState(bool &found, const QString &highlight, const std::string &id)
{
    if (highlight.isEmpty()) return 0;
    if (found) return 0;
    if (QString::fromStdString(id) == highlight) { found = true; return 2; }
    return 1;
}

void ListDiagram::drawSingly(QPainter &p)
{
    const int nodeW = 166;
    const QColor c = Theme::Teal;
    qreal x = Margin;
    const qreal y = Top;
    bool found = false;
    bool first = true;

    for (const BookNode *cur = lib->books().first(); cur != nullptr; cur = cur->next) {
        const Book &b = cur->data;
        QRectF r(x, y, nodeW, NodeH);
        if (first) pointerLabel(p, "head", r.center().x(), y, Theme::Ink);
        if (cur->next == nullptr) pointerLabel(p, "tail", r.center().x() + (first ? 46 : 0), y, Theme::Ink);
        QColor status = b.availableQuantity == 0 ? Theme::Red
                        : (b.availableQuantity < b.totalQuantity ? Theme::Amber : Theme::Green);
        node(p, r, false, QString::fromStdString(b.id), QString::fromStdString(b.title),
             QString("%1 / %2 available").arg(b.availableQuantity).arg(b.totalQuantity), c,
             searchState(found, highlight, b.id), status);

        const QPointF from(r.right() - 15, r.center().y() - 6);
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(from, 4, 4);
        arrow(p, from, QPointF(r.right() + Gap - 2, from.y()), c);
        x += nodeW + Gap;
        first = false;
    }
    nullBox(p, QRectF(x, y + NodeH / 2.0 - 23, NullW, 34));
}

void ListDiagram::drawDoubly(QPainter &p)
{
    const int nodeW = 186;
    const QColor c = Theme::Indigo;
    const qreal y = Top;
    qreal x = Margin;

    // left NULL (head->prev)
    nullBox(p, QRectF(x, y + NodeH / 2.0 - 17, NullW, 34));
    x += NullW + Gap;
    bool found = false;
    bool first = true;

    for (const MemberNode *cur = lib->members().first(); cur != nullptr; cur = cur->next) {
        const Member &m = cur->data;
        QRectF r(x, y, nodeW, NodeH);
        if (first) pointerLabel(p, "head", r.center().x(), y, Theme::Ink);
        if (cur->next == nullptr) pointerLabel(p, "tail", r.center().x() + (first ? 46 : 0), y, Theme::Ink);
        const int loans = lib->transactions().activeForMember(m.id);
        node(p, r, true, QString::fromStdString(m.id), QString::fromStdString(m.name),
             loans > 0 ? QString("%1 book(s) on loan").arg(loans) : QString::fromStdString(m.contact),
             c, searchState(found, highlight, m.id), loans > 0 ? Theme::Amber : QColor());

        // next pointer (upper arrow, pointing right)
        const QPointF nextDot(r.right() - 15, r.top() + 24);
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(nextDot, 4, 4);
        arrow(p, nextDot, QPointF(r.right() + Gap - 2, nextDot.y()), c);

        // prev pointer (lower arrow, pointing left)
        const QPointF prevDot(r.left() + 15, r.top() + 42);
        p.setBrush(Theme::Gold.darker(115));
        p.setPen(Qt::NoPen);
        p.drawEllipse(prevDot, 4, 4);
        arrow(p, prevDot, QPointF(r.left() - Gap + 2, prevDot.y()), Theme::Gold.darker(115));

        x += nodeW + Gap;
        first = false;
    }
    nullBox(p, QRectF(x, y + NodeH / 2.0 - 17, NullW, 34));
}

void ListDiagram::drawCircular(QPainter &p)
{
    const int nodeW = 166;
    const QColor c = Theme::Amber;
    const qreal y = Top;
    qreal x = Margin;
    const QString today = QDate::currentDate().toString(Qt::ISODate);
    bool found = false;

    const TxNode *head = lib->transactions().headNode();
    const TxNode *cur = head;
    QRectF firstRect, lastRect;
    int index = 0;
    const int n = lib->transactions().size();

    do {
        const Transaction &t = cur->data;
        QRectF r(x, y, nodeW, NodeH);
        if (index == 0) { firstRect = r; pointerLabel(p, "head = tail->next", r.center().x(), y, Theme::Ink); }
        if (index == n - 1) { lastRect = r; pointerLabel(p, "tail", r.center().x() + (n == 1 ? 80 : 0), y, Theme::Ink); }

        QColor status = Theme::Green;
        if (t.status == TxStatus::Issued)
            status = QString::fromStdString(t.dueDate) < today ? Theme::Red : Theme::Amber;
        node(p, r, false, QString::fromStdString(t.id),
             QString("%1  →  %2").arg(QString::fromStdString(t.bookId), QString::fromStdString(t.memberId)),
             t.status == TxStatus::Issued ? QString("Issued %1").arg(QString::fromStdString(t.borrowDate))
                                          : QString("Returned %1").arg(QString::fromStdString(t.returnDate)),
             c, searchState(found, highlight, t.id), status);

        const QPointF dot(r.right() - 15, r.center().y() - 6);
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(dot, 4, 4);
        if (cur->next != head)
            arrow(p, dot, QPointF(r.right() + Gap - 2, dot.y()), c);

        x += nodeW + Gap;
        cur = cur->next;
        ++index;
    } while (cur != head);                      // circular traversal stops at the start

    // tail->next goes back to head: draw the wrap-around path
    const QPointF dot(lastRect.right() - 15, lastRect.center().y() - 6);
    const qreal bottom = lastRect.bottom() + 30;
    QPainterPath path;
    path.moveTo(dot);
    path.lineTo(lastRect.right() + 22, dot.y());
    path.quadTo(lastRect.right() + 34, dot.y(), lastRect.right() + 34, dot.y() + 12);
    path.lineTo(lastRect.right() + 34, bottom - 12);
    path.quadTo(lastRect.right() + 34, bottom, lastRect.right() + 22, bottom);
    path.lineTo(firstRect.center().x() + 12, bottom);
    path.quadTo(firstRect.center().x(), bottom, firstRect.center().x(), bottom - 12);
    p.setPen(QPen(Theme::Gold.darker(110), 2, Qt::DashLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    p.drawPath(path);
    arrow(p, QPointF(firstRect.center().x(), bottom - 10), QPointF(firstRect.center().x(), firstRect.bottom() + 2),
          Theme::Gold.darker(110), 2);

    QFont f = p.font();
    f.setBold(true);
    f.setPointSizeF(8.5);
    p.setFont(f);
    const QString txt = "tail->next points back to head (no NULL in a circular list)";
    const QFontMetrics fm(f);
    const qreal tw = fm.horizontalAdvance(txt) + 18;
    const qreal mid = (firstRect.center().x() + lastRect.right() + 34) / 2.0;
    QRectF lr(mid - tw / 2, bottom - 11, tw, 22);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#FFF7E8"));
    p.drawRoundedRect(lr, 11, 11);
    p.setPen(Theme::Amber.darker(120));
    p.drawText(lr, Qt::AlignCenter, txt);
}
