#ifndef LISTDIAGRAM_H
#define LISTDIAGRAM_H

#include <QColor>
#include <QString>
#include <QWidget>

class Library;

// ---------------------------------------------------------------------------
//  Draws a live picture of one linked list by following the real node
//  pointers (next / prev) of the Library's lists.  Used on the
//  "Data Structures" page so the pointer structure can be shown in a viva.
//
//  A search key can be highlighted: nodes visited during the linear search
//  are tinted, and the matching node is drawn in gold.
// ---------------------------------------------------------------------------
class ListDiagram : public QWidget {
    Q_OBJECT
public:
    enum class Kind { Singly, Doubly, Circular };

    ListDiagram(Kind kind, const Library *library, QWidget *parent = nullptr);

    void refresh();                           // re-read the list and resize
    void setHighlight(const QString &id);     // empty string = no highlight

protected:
    void paintEvent(QPaintEvent *) override;

private:
    int nodeCount() const;
    void drawSingly(QPainter &p);
    void drawDoubly(QPainter &p);
    void drawCircular(QPainter &p);
    void drawEmpty(QPainter &p);

    Kind kind;
    const Library *lib;
    QString highlight;
};

#endif // LISTDIAGRAM_H
