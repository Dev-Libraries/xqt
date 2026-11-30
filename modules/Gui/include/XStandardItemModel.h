#pragma once

#include <functional>

#include <QtGui/QStandardItemModel>
#include "XGuiGlobal.h"

/*
    XStandardItemModel: QStandardItemModel with helpers for cell text and a
    configurable vertical header (the row labels a view shows, 1..n by default).

    Cell text:
        model->setText(model->index(2, 1), "OK");      // creates the item if the cell has none

    Vertical header from a format, placeholders:
        {row}            row number from 0
        {n}              row number from 1 (Qt's default label)
        {<column name>}  text of this row's cell in the column with that header text
        {<column>}       text of this row's cell in that column (from 0)
    Placeholders that match nothing are kept as written.

        model->setVerticalHeaderFormat("{row}");          // 0 .. n-1
        model->setVerticalHeaderFormat("{Code} - {Name}"); // data of two columns

    Or from a function, for any content (wins over the format):
        model->setVerticalHeaderProvider([](int row) {
            return QString("%1").arg(row + 1, 3, 10, QChar('0'));   // 001, 002, ...
        });

        model->clearVerticalHeader();                     // back to 1 .. n

    The header follows cell edits: dataChanged() also emits headerDataChanged()
    for the rows involved, so views repaint and resize the header. Changes made
    while the model's signals are blocked (QSignalBlocker) are not reported.
*/
class XQT_GUI_EXPORT XStandardItemModel : public QStandardItemModel
{
    Q_OBJECT
    Q_PROPERTY(QString verticalHeaderFormat READ verticalHeaderFormat WRITE setVerticalHeaderFormat)
public:
    // Returns the vertical header content of a row (row from 0).
    using VerticalHeaderProvider = std::function<QVariant(int row)>;

    explicit XStandardItemModel(QObject* parent = nullptr);
    XStandardItemModel(int rows, int columns, QObject* parent = nullptr);
    ~XStandardItemModel() override = default;

    // Sets the text (Qt::DisplayRole / Qt::EditRole) of a cell, creating its item
    // if needed. Returns false for an invalid index or an index of another model.
    bool setText(const QModelIndex& index, const QString& text);

    QString verticalHeaderFormat() const;
    void setVerticalHeaderFormat(const QString& format);
    void setVerticalHeaderProvider(VerticalHeaderProvider provider);
    void clearVerticalHeader();

    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

private:
    bool hasCustomVerticalHeader() const;
    QString formatVerticalHeader(int row) const;
    QString placeholderValue(int row, const QString& key) const;
    void refreshVerticalHeader();
    void onDataChanged(const QModelIndex& topLeft, const QModelIndex& bottomRight);

private:
    QString m_verticalHeaderFormat;
    VerticalHeaderProvider m_verticalHeaderProvider;
};
