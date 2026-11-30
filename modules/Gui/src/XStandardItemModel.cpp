#include "XStandardItemModel.h"

#include <QRegularExpression>

XStandardItemModel::XStandardItemModel(QObject* parent) : XStandardItemModel(0, 0, parent)
{
}

XStandardItemModel::XStandardItemModel(int rows, int columns, QObject* parent)
    : QStandardItemModel(rows, columns, parent)
{
    connect(this, &QAbstractItemModel::dataChanged, this, &XStandardItemModel::onDataChanged);
}

// ---------------------------------------------------------------------------
// Cell text
// ---------------------------------------------------------------------------
bool XStandardItemModel::setText(const QModelIndex& index, const QString& text)
{
    if (!index.isValid() || index.model() != this)
        return false;
    // QStandardItemModel::setData() creates the item of an empty cell.
    return setData(index, text, Qt::EditRole);
}

// ---------------------------------------------------------------------------
// Vertical header
// ---------------------------------------------------------------------------
QString XStandardItemModel::verticalHeaderFormat() const
{
    return m_verticalHeaderFormat;
}

void XStandardItemModel::setVerticalHeaderFormat(const QString& format)
{
    if (m_verticalHeaderFormat == format)
        return;
    m_verticalHeaderFormat = format;
    refreshVerticalHeader();
}

void XStandardItemModel::setVerticalHeaderProvider(VerticalHeaderProvider provider)
{
    m_verticalHeaderProvider = std::move(provider);
    refreshVerticalHeader();
}

void XStandardItemModel::clearVerticalHeader()
{
    m_verticalHeaderFormat.clear();
    m_verticalHeaderProvider = nullptr;
    refreshVerticalHeader();
}

QVariant XStandardItemModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Vertical && role == Qt::DisplayRole && section >= 0 && section < rowCount())
    {
        if (m_verticalHeaderProvider)
            return m_verticalHeaderProvider(section);
        if (!m_verticalHeaderFormat.isEmpty())
            return formatVerticalHeader(section);
    }
    return QStandardItemModel::headerData(section, orientation, role);
}

bool XStandardItemModel::hasCustomVerticalHeader() const
{
    return m_verticalHeaderProvider || !m_verticalHeaderFormat.isEmpty();
}

QString XStandardItemModel::formatVerticalHeader(int row) const
{
    static const QRegularExpression placeholder(QStringLiteral("\\{([^{}]+)\\}"));

    QString result;
    qsizetype last = 0;
    auto it = placeholder.globalMatch(m_verticalHeaderFormat);
    while (it.hasNext())
    {
        const QRegularExpressionMatch match = it.next();
        result += m_verticalHeaderFormat.mid(last, match.capturedStart() - last);
        result += placeholderValue(row, match.captured(1));
        last = match.capturedEnd();
    }
    result += m_verticalHeaderFormat.mid(last);
    return result;
}

QString XStandardItemModel::placeholderValue(int row, const QString& key) const
{
    if (key == QLatin1String("row"))
        return QString::number(row);
    if (key == QLatin1String("n"))
        return QString::number(row + 1);

    // Column name first, then column number (a column may be named "1").
    int column = -1;
    for (int col = 0; col < columnCount(); ++col)
    {
        if (QStandardItemModel::headerData(col, Qt::Horizontal, Qt::DisplayRole).toString() == key)
        {
            column = col;
            break;
        }
    }
    if (column < 0)
    {
        bool isNumber = false;
        const int col = key.toInt(&isNumber);
        if (isNumber && col >= 0 && col < columnCount())
            column = col;
    }
    if (column < 0)
        return QLatin1Char('{') + key + QLatin1Char('}');   // no match: keep as written

    return data(index(row, column)).toString();
}

void XStandardItemModel::refreshVerticalHeader()
{
    if (rowCount() > 0)
        emit headerDataChanged(Qt::Vertical, 0, rowCount() - 1);
}

void XStandardItemModel::onDataChanged(const QModelIndex& topLeft, const QModelIndex& bottomRight)
{
    // The header may show cell data: repaint the rows that changed.
    if (hasCustomVerticalHeader() && topLeft.isValid() && bottomRight.isValid())
        emit headerDataChanged(Qt::Vertical, topLeft.row(), bottomRight.row());
}
