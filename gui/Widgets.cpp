#include "Widgets.h"
#include "Theme.h"

#include <QDate>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>
#include <QVBoxLayout>
#include <QtMath>

namespace UI {

// ------------------------------------------------------------------ icons

QIcon icon(IconType type, const QColor &color, int size)
{
    const qreal dpr = 2.0;                      // crisp on high-DPI screens
    QPixmap pm(int(size * dpr), int(size * dpr));
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(size / 24.0, size / 24.0);          // draw on a 24x24 grid
    QPen pen(color, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    switch (type) {
    case IconType::Dashboard:
        p.drawRoundedRect(QRectF(3, 3, 7.5, 7.5), 2, 2);
        p.drawRoundedRect(QRectF(13.5, 3, 7.5, 7.5), 2, 2);
        p.drawRoundedRect(QRectF(3, 13.5, 7.5, 7.5), 2, 2);
        p.drawRoundedRect(QRectF(13.5, 13.5, 7.5, 7.5), 2, 2);
        break;
    case IconType::Books:
        p.drawRoundedRect(QRectF(3, 4, 4.5, 16), 1, 1);
        p.drawRoundedRect(QRectF(9.5, 4, 4.5, 16), 1, 1);
        p.save();
        p.translate(17.2, 4.6);
        p.rotate(-14);
        p.drawRoundedRect(QRectF(0, 0, 4.2, 15.6), 1, 1);
        p.restore();
        p.drawLine(QPointF(2, 21), QPointF(22, 21));
        break;
    case IconType::Members:
        p.drawEllipse(QPointF(9, 8), 3.5, 3.5);
        p.drawArc(QRectF(2.5, 13, 13, 12), 0, 180 * 16);
        p.drawEllipse(QPointF(17, 8.5), 2.6, 2.6);
        p.drawArc(QRectF(14, 13.5, 8, 9), 0, 110 * 16);
        break;
    case IconType::Borrow: {
        p.drawLine(QPointF(4, 8), QPointF(19, 8));
        p.drawLine(QPointF(15, 4), QPointF(19, 8));
        p.drawLine(QPointF(15, 12), QPointF(19, 8));
        p.drawLine(QPointF(20, 16), QPointF(5, 16));
        p.drawLine(QPointF(9, 12), QPointF(5, 16));
        p.drawLine(QPointF(9, 20), QPointF(5, 16));
        break;
    }
    case IconType::Structures:
        p.drawRoundedRect(QRectF(2, 9, 6, 6), 1.5, 1.5);
        p.drawRoundedRect(QRectF(16, 9, 6, 6), 1.5, 1.5);
        p.drawRoundedRect(QRectF(9, 2, 6, 6), 1.5, 1.5);
        p.drawLine(QPointF(8, 12), QPointF(16, 12));
        p.drawLine(QPointF(12, 8), QPointF(12, 12));
        p.drawLine(QPointF(12, 15), QPointF(12, 21));
        p.drawLine(QPointF(12, 21), QPointF(19, 21));
        p.drawLine(QPointF(19, 21), QPointF(19, 15));
        break;
    case IconType::Logo: {
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        QPainterPath left, right;
        left.moveTo(12, 6);
        left.cubicTo(9, 4, 5, 4, 2.5, 5);
        left.lineTo(2.5, 19);
        left.cubicTo(5, 18, 9, 18, 12, 20);
        left.closeSubpath();
        right.moveTo(12, 6);
        right.cubicTo(15, 4, 19, 4, 21.5, 5);
        right.lineTo(21.5, 19);
        right.cubicTo(19, 18, 15, 18, 12, 20);
        right.closeSubpath();
        p.drawPath(left);
        p.setOpacity(0.75);
        p.drawPath(right);
        break;
    }
    case IconType::Search:
        p.drawEllipse(QPointF(10.5, 10.5), 6, 6);
        p.drawLine(QPointF(15, 15), QPointF(20.5, 20.5));
        break;
    }
    p.end();
    return QIcon(pm);
}

// ------------------------------------------------------------------ helpers

QFrame *card(QWidget *parent)
{
    auto *f = new QFrame(parent);
    f->setObjectName("Card");
    auto *shadow = new QGraphicsDropShadowEffect(f);
    shadow->setBlurRadius(24);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(20, 33, 61, 22));
    f->setGraphicsEffect(shadow);
    return f;
}

QLabel *label(const QString &text, const char *objectName, QWidget *parent)
{
    auto *l = new QLabel(text, parent);
    l->setObjectName(objectName);
    return l;
}

QPushButton *button(const QString &text, const char *kind, QWidget *parent)
{
    auto *b = new QPushButton(text, parent);
    b->setProperty("kind", kind);
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

QWidget *pageHeader(const QString &title, const QString &subtitle, QWidget *parent)
{
    auto *w = new QWidget(parent);
    auto *h = new QHBoxLayout(w);
    h->setContentsMargins(0, 0, 0, 0);
    auto *texts = new QVBoxLayout;
    texts->setSpacing(2);
    texts->addWidget(label(title, "PageTitle"));
    texts->addWidget(label(subtitle, "PageSubtitle"));
    h->addLayout(texts);
    h->addStretch();
    return w;
}

void prepareTable(QTableWidget *table, const QStringList &headers)
{
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(42);
    table->horizontalHeader()->setHighlightSections(false);
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->horizontalHeader()->setStretchLastSection(false);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->setFocusPolicy(Qt::NoFocus);
    table->setWordWrap(false);
}

void showEmptyState(QTableWidget *table, const QString &message)
{
    table->clearSpans();
    table->setRowCount(1);
    auto *item = new QTableWidgetItem(message);
    item->setTextAlignment(Qt::AlignCenter);
    item->setForeground(Theme::Muted);
    item->setFlags(Qt::ItemIsEnabled);
    QFont f = item->font();
    f.setItalic(true);
    item->setFont(f);
    table->setItem(0, 0, item);
    table->setSpan(0, 0, 1, table->columnCount());
    table->setRowHeight(0, 90);
}

QString prettyDate(const QString &isoDate)
{
    if (isoDate.isEmpty())
        return QStringLiteral("—");
    const QDate d = QDate::fromString(isoDate, Qt::ISODate);
    return d.isValid() ? d.toString("d MMM yyyy") : isoDate;
}

} // namespace UI

// ------------------------------------------------------------------ PillDelegate

static void pillColors(const QString &text, QColor &fg, QColor &bg)
{
    if (text == "Available" || text == "Returned" || text == "Clear") {
        fg = Theme::Green; bg = Theme::GreenSoft;
    } else if (text == "Low stock" || text == "Issued" || text.startsWith("On loan")) {
        fg = Theme::Amber; bg = Theme::AmberSoft;
    } else if (text == "Out of stock" || text.startsWith("Overdue") || text == "Late") {
        fg = Theme::Red; bg = Theme::RedSoft;
    } else {
        fg = Theme::Slate; bg = Theme::SlateSoft;
    }
}

void PillDelegate::paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const
{
    // Draw the normal background (selection / alternate colour) without text
    QStyleOptionViewItem o(opt);
    initStyleOption(&o, idx);
    const QString text = o.text;
    o.text.clear();
    QStyledItemDelegate::paint(p, o, idx);
    if (text.isEmpty())
        return;

    QColor fg, bg;
    pillColors(text, fg, bg);

    p->save();
    p->setRenderHint(QPainter::Antialiasing);
    QFont f = opt.font;
    f.setBold(true);
    f.setPointSizeF(f.pointSizeF() * 0.9);
    p->setFont(f);
    const QFontMetrics fm(f);
    const int w = fm.horizontalAdvance(text) + 28;
    const int h = fm.height() + 8;
    QRectF r(opt.rect.left() + 8, opt.rect.center().y() - h / 2.0, w, h);
    p->setPen(Qt::NoPen);
    p->setBrush(bg);
    p->drawRoundedRect(r, h / 2.0, h / 2.0);
    p->setBrush(fg);
    p->drawEllipse(QPointF(r.left() + 11, r.center().y()), 3, 3);
    p->setPen(fg);
    p->drawText(r.adjusted(18, 0, -6, 0), Qt::AlignVCenter | Qt::AlignLeft, text);
    p->restore();
}

QSize PillDelegate::sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &idx) const
{
    QSize s = QStyledItemDelegate::sizeHint(opt, idx);
    s.setWidth(s.width() + 40);
    return s;
}

// ------------------------------------------------------------------ AvailabilityDelegate

void AvailabilityDelegate::paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const
{
    QStyleOptionViewItem o(opt);
    initStyleOption(&o, idx);
    o.text.clear();
    QStyledItemDelegate::paint(p, o, idx);

    const int avail = idx.data(Qt::UserRole).toInt();
    const int total = idx.data(Qt::UserRole + 1).toInt();
    if (total <= 0) return;

    p->save();
    p->setRenderHint(QPainter::Antialiasing);
    QFont f = opt.font;
    f.setBold(true);
    p->setFont(f);
    p->setPen(Theme::Text);
    const QRect textR(opt.rect.left() + 10, opt.rect.top(), 46, opt.rect.height());
    p->drawText(textR, Qt::AlignVCenter | Qt::AlignLeft, QString("%1/%2").arg(avail).arg(total));

    const qreal barW = qMax(30, opt.rect.width() - 72);
    QRectF bar(opt.rect.left() + 60, opt.rect.center().y() - 3, barW, 6);
    p->setPen(Qt::NoPen);
    p->setBrush(Theme::SlateSoft);
    p->drawRoundedRect(bar, 3, 3);
    const qreal ratio = double(avail) / total;
    QColor c = avail == 0 ? Theme::Red : (ratio < 0.5 ? Theme::Amber : Theme::Green);
    p->setBrush(c);
    if (avail > 0)
        p->drawRoundedRect(QRectF(bar.left(), bar.top(), bar.width() * ratio, bar.height()), 3, 3);
    p->restore();
}

// ------------------------------------------------------------------ StatCard

StatCard::StatCard(const QString &title, UI::IconType iconType, const QColor &accent,
                   const QColor &soft, QWidget *parent)
    : QFrame(parent)
{
    setObjectName("Card");
    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(24);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(20, 33, 61, 22));
    setGraphicsEffect(shadow);
    setMinimumHeight(128);

    auto *lay = new QHBoxLayout(this);
    lay->setContentsMargins(20, 18, 20, 18);
    lay->setSpacing(16);

    auto *badge = new QLabel;
    badge->setFixedSize(52, 52);
    badge->setAlignment(Qt::AlignCenter);
    badge->setPixmap(UI::icon(iconType, accent, 26).pixmap(26, 26));
    badge->setStyleSheet(QString("background:%1; border-radius:14px;").arg(soft.name()));
    lay->addWidget(badge, 0, Qt::AlignTop);

    auto *texts = new QVBoxLayout;
    texts->setSpacing(0);
    texts->addWidget(UI::label(title, "StatLabel"));
    valueLabel = UI::label("0", "StatValue");
    texts->addWidget(valueLabel);
    footLabel = UI::label("", "StatFoot");
    footLabel->setStyleSheet(QString("color:%1;").arg(accent.name()));
    texts->addWidget(footLabel);
    lay->addLayout(texts, 1);

    // coloured strip at the top of the card
    strip = new QFrame(this);
    strip->setStyleSheet(QString("background:%1; border-top-left-radius:13px; border-top-right-radius:13px;")
                             .arg(accent.name()));
    strip->setAttribute(Qt::WA_TransparentForMouseEvents);
    strip->setGeometry(1, 1, width() - 2, 5);
}

void StatCard::resizeEvent(QResizeEvent *e)
{
    QFrame::resizeEvent(e);
    strip->setGeometry(1, 1, width() - 2, 5);   // keep the strip as wide as the card
}

void StatCard::setValue(const QString &value, const QString &footnote)
{
    valueLabel->setText(value);
    footLabel->setText(footnote);
}

// ------------------------------------------------------------------ DonutChart

DonutChart::DonutChart(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(210);
}

void DonutChart::setSlices(const QVector<Slice> &s, const QString &top, const QString &bottom)
{
    slices = s;
    centerTop = top;
    centerBottom = bottom;
    update();
}

void DonutChart::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const int d = qMin(height() - 10, 190);
    QRectF ring(10, (height() - d) / 2.0, d, d);
    const qreal thickness = d * 0.16;
    QRectF arcRect = ring.adjusted(thickness / 2, thickness / 2, -thickness / 2, -thickness / 2);

    int total = 0;
    for (const auto &s : slices) total += s.value;

    QPen track(Theme::SlateSoft, thickness, Qt::SolidLine, Qt::FlatCap);
    p.setPen(track);
    p.drawArc(arcRect, 0, 360 * 16);

    if (total > 0) {
        qreal start = 90.0;                 // start at 12 o'clock
        for (const auto &s : slices) {
            if (s.value <= 0) continue;
            const qreal span = -360.0 * s.value / total;
            QPen pen(s.color, thickness, Qt::SolidLine, Qt::FlatCap);
            p.setPen(pen);
            p.drawArc(arcRect, int(start * 16), int(span * 16));
            start += span;
        }
    }

    // centre text
    p.setPen(Theme::Ink);
    QFont big = font();
    big.setPointSizeF(20);
    big.setBold(true);
    p.setFont(big);
    p.drawText(ring.adjusted(0, -14, 0, -14), Qt::AlignCenter, centerTop);
    QFont small = font();
    small.setPointSizeF(8.5);
    p.setFont(small);
    p.setPen(Theme::Muted);
    p.drawText(ring.adjusted(0, 26, 0, 26), Qt::AlignCenter, centerBottom);

    // legend: name on the left, value and share right-aligned
    const qreal x = ring.right() + 28;
    const qreal right = width() - 6;
    qreal y = height() / 2.0 - slices.size() * 34 / 2.0;
    for (const auto &s : slices) {
        p.setPen(Qt::NoPen);
        p.setBrush(s.color);
        p.drawRoundedRect(QRectF(x, y + 6, 12, 12), 3, 3);
        QFont lf = font();
        lf.setPointSizeF(9.5);
        p.setFont(lf);
        p.setPen(Theme::Text);
        p.drawText(QRectF(x + 20, y, right - x - 20, 24), Qt::AlignVCenter | Qt::AlignLeft, s.name);
        lf.setBold(true);
        p.setFont(lf);
        const QString pct = total > 0 ? QString("%1  \u00b7  %2%").arg(s.value).arg(qRound(100.0 * s.value / total))
                                      : QString("0");
        p.drawText(QRectF(x, y, right - x, 24), Qt::AlignVCenter | Qt::AlignRight, pct);
        y += 34;
    }
}

// ------------------------------------------------------------------ Toast

Toast::Toast(QWidget *parent) : QFrame(parent)
{
    setObjectName("Toast");
    auto *lay = new QHBoxLayout(this);
    lay->setContentsMargins(14, 10, 16, 10);
    lay->setSpacing(10);
    iconLabel = new QLabel;
    iconLabel->setFixedSize(24, 24);
    iconLabel->setAlignment(Qt::AlignCenter);
    textLabel = new QLabel;
    textLabel->setWordWrap(true);
    textLabel->setFixedWidth(360);
    lay->addWidget(iconLabel, 0, Qt::AlignTop);
    lay->addWidget(textLabel, 1);

    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(30);
    shadow->setOffset(0, 6);
    shadow->setColor(QColor(20, 33, 61, 60));
    setGraphicsEffect(shadow);

    timer = new QTimer(this);
    timer->setSingleShot(true);
    connect(timer, &QTimer::timeout, this, &QWidget::hide);
    hide();
}

void Toast::showMessage(bool ok, const QString &message)
{
    const QColor accent = ok ? Theme::Green : Theme::Red;
    const QColor soft = ok ? Theme::GreenSoft : Theme::RedSoft;
    setStyleSheet(QString("#Toast { background:#FFFFFF; border:1px solid %1; border-left:5px solid %2;"
                          " border-radius:10px; } QLabel { color:#1B2437; font-weight:600; }")
                      .arg(soft.darker(110).name(), accent.name()));
    iconLabel->setText(ok ? QString::fromUtf8("✓") : QStringLiteral("!"));
    iconLabel->setStyleSheet(QString("background:%1; color:#FFFFFF; border-radius:12px; font-weight:800;")
                                 .arg(accent.name()));
    textLabel->setText(message);
    textLabel->setFixedHeight(textLabel->heightForWidth(textLabel->width()));  // room for wrapped lines
    layout()->activate();
    adjustSize();
    reposition();
    show();
    raise();
    timer->start(ok ? 3500 : 5000);
}

void Toast::reposition()
{
    if (!parentWidget()) return;
    adjustSize();
    move(parentWidget()->width() - width() - 28, 22);
}
