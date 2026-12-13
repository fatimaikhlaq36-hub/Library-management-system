#ifndef THEME_H
#define THEME_H

#include <QColor>
#include <QString>

// ---------------------------------------------------------------------------
//  Central colour palette and Qt Style Sheet.
//  "Ink & Gold" theme: deep navy sidebar, warm gold accent, teal actions.
// ---------------------------------------------------------------------------
namespace Theme {

inline const QColor Ink("#14213D");       // sidebar
inline const QColor InkSoft("#1E3159");   // sidebar hover / active
inline const QColor Gold("#F4A93B");      // accent
inline const QColor Bg("#F3F5F9");        // window background
inline const QColor Card("#FFFFFF");
inline const QColor Border("#E2E7EF");
inline const QColor Text("#1B2437");
inline const QColor Muted("#6B7689");
inline const QColor Teal("#0F766E");      // primary action / books
inline const QColor TealSoft("#CCEFEA");
inline const QColor Indigo("#4F46E5");    // members
inline const QColor IndigoSoft("#E0E7FF");
inline const QColor Amber("#D97706");     // issued
inline const QColor AmberSoft("#FEF3C7");
inline const QColor Green("#16A34A");     // available / returned
inline const QColor GreenSoft("#DCFCE7");
inline const QColor Red("#DC2626");       // overdue / errors
inline const QColor RedSoft("#FEE2E2");
inline const QColor Slate("#64748B");
inline const QColor SlateSoft("#E2E8F0");

inline QString styleSheet()
{
    return QStringLiteral(R"(
QWidget { color: #1B2437; font-size: 10pt; }
QMainWindow, #ContentArea { background: #F3F5F9; }

/* ---------- Sidebar ---------- */
#Sidebar { background: #14213D; }
#Sidebar QLabel { color: #C9D3E6; }
#BrandTitle { color: #FFFFFF; font-size: 15pt; font-weight: 700; }
#BrandSub { color: #F4A93B; font-size: 7.5pt; font-weight: 700; letter-spacing: 0.5px; }
#SideSection { color: #6F7FA3; font-size: 8pt; font-weight: 700; letter-spacing: 1px; }
#SideFooter { color: #7F8DB0; font-size: 8.5pt; }
QPushButton#NavButton {
    background: transparent; color: #C9D3E6; border: none; border-radius: 10px;
    text-align: left; padding: 11px 14px; font-size: 10.5pt; font-weight: 600;
}
QPushButton#NavButton:hover { background: #1E3159; color: #FFFFFF; }
QPushButton#NavButton:checked { background: #F4A93B; color: #14213D; }

/* ---------- Page header ---------- */
#PageTitle { font-size: 19pt; font-weight: 700; color: #14213D; }
#PageSubtitle { color: #6B7689; font-size: 10pt; }

/* ---------- Cards ---------- */
#Card { background: #FFFFFF; border: 1px solid #E2E7EF; border-radius: 14px; }
#CardTitle { font-size: 12pt; font-weight: 700; color: #14213D; }
#CardHint { color: #6B7689; font-size: 9pt; }
#FieldLabel { color: #475569; font-size: 9pt; font-weight: 700; }
#StatValue { font-size: 24pt; font-weight: 800; color: #14213D; }
#StatLabel { color: #6B7689; font-size: 9.5pt; font-weight: 600; }
#StatFoot { font-size: 9pt; font-weight: 600; }
#InfoBox { background: #F8FAFC; border: 1px dashed #CBD5E1; border-radius: 10px;
           padding: 10px; color: #334155; }
#ListFooter { color: #6B7689; font-size: 9pt; }
#Mono { font-family: "Consolas", "DejaVu Sans Mono", monospace; color: #0F766E; font-weight: 600; }

/* ---------- Inputs ---------- */
QLineEdit, QSpinBox, QComboBox, QDateEdit {
    background: #FFFFFF; border: 1px solid #D5DCE6; border-radius: 8px;
    padding: 7px 10px; min-height: 20px; selection-background-color: #0F766E;
}
QLineEdit:focus, QSpinBox:focus, QComboBox:focus, QDateEdit:focus { border: 2px solid #0F766E; padding: 6px 9px; }
QLineEdit:read-only { background: #F1F5F9; color: #475569; }
QComboBox::drop-down, QDateEdit::drop-down { border: none; width: 24px; }
QComboBox QAbstractItemView { background: #FFFFFF; border: 1px solid #D5DCE6;
    selection-background-color: #CCEFEA; selection-color: #14213D; outline: none; }
QSpinBox::up-button, QSpinBox::down-button { width: 18px; border: none; }

/* ---------- Buttons ---------- */
QPushButton { border-radius: 8px; padding: 8px 16px; font-weight: 700; border: 1px solid transparent; }
QPushButton[kind="primary"] { background: #0F766E; color: #FFFFFF; }
QPushButton[kind="primary"]:hover { background: #0B5F59; }
QPushButton[kind="primary"]:pressed { background: #094C47; }
QPushButton[kind="accent"] { background: #F4A93B; color: #14213D; }
QPushButton[kind="accent"]:hover { background: #E8992A; }
QPushButton[kind="secondary"] { background: #FFFFFF; color: #14213D; border: 1px solid #D5DCE6; }
QPushButton[kind="secondary"]:hover { background: #F1F5F9; border-color: #94A3B8; }
QPushButton[kind="danger"] { background: #FFFFFF; color: #DC2626; border: 1px solid #F3B4B4; }
QPushButton[kind="danger"]:hover { background: #FEE2E2; }
QPushButton[kind="segment"] { background: #F1F5F9; color: #475569; border: 1px solid #E2E7EF; padding: 6px 12px; border-radius: 7px; }
QPushButton[kind="segment"]:checked { background: #14213D; color: #FFFFFF; border-color: #14213D; }
QPushButton[kind="segment"]:hover:!checked { background: #E2E8F0; }
QPushButton:disabled { background: #E2E8F0; color: #94A3B8; border-color: #E2E8F0; }

/* ---------- Tables ---------- */
QTableWidget {
    background: #FFFFFF; border: none; gridline-color: transparent;
    alternate-background-color: #F8FAFC; selection-background-color: #CCEFEA;
    selection-color: #14213D; outline: none;
}
QTableWidget::item { padding: 6px 8px; border-bottom: 1px solid #EEF2F7; }
QHeaderView::section {
    background: #F1F5F9; color: #475569; font-weight: 700; font-size: 9pt;
    border: none; border-bottom: 2px solid #E2E7EF; padding: 9px 8px;
}
QTableCornerButton::section { background: #F1F5F9; border: none; }

/* ---------- Scrollbars ---------- */
QScrollArea { border: none; background: transparent; }
QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: #CBD5E1; border-radius: 4px; min-height: 30px; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle:horizontal { background: #CBD5E1; border-radius: 4px; min-width: 30px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

QToolTip { background: #14213D; color: #FFFFFF; border: none; padding: 6px; border-radius: 4px; }
QMessageBox QLabel { font-size: 10pt; }
)");
}

} // namespace Theme

#endif // THEME_H
