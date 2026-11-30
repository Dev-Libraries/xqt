// Tests of the customized XStandardItemModel: setText() and the vertical header.
#include <QSignalSpy>
#include <QTest>

#include "XStandardItemModel.h"

class tst_XStandardItemModel : public QObject
{
    Q_OBJECT

private:
    // 3 rows: Code = C0..C2, Name = Name 0..Name 2
    static void fill(XStandardItemModel& model)
    {
        model.setHorizontalHeaderLabels({ QStringLiteral("Code"), QStringLiteral("Name") });
        for (int row = 0; row < model.rowCount(); ++row)
        {
            model.setItem(row, 0, new QStandardItem(QStringLiteral("C%1").arg(row)));
            model.setItem(row, 1, new QStandardItem(QStringLiteral("Name %1").arg(row)));
        }
    }

    static QString vertical(const XStandardItemModel& model, int row)
    {
        return model.headerData(row, Qt::Vertical).toString();
    }

private slots:
    void setTextCreatesItem()
    {
        XStandardItemModel model(2, 2);
        QVERIFY(model.item(1, 1) == nullptr);
        QVERIFY(model.setText(model.index(1, 1), QStringLiteral("OK")));
        QVERIFY(model.item(1, 1) != nullptr);
        QCOMPARE(model.item(1, 1)->text(), QStringLiteral("OK"));
        QCOMPARE(model.data(model.index(1, 1)).toString(), QStringLiteral("OK"));
    }

    void setTextRejectsForeignAndInvalidIndex()
    {
        XStandardItemModel model(1, 1);
        XStandardItemModel other(1, 1);
        QVERIFY(!model.setText(QModelIndex(), QStringLiteral("x")));
        QVERIFY(!model.setText(other.index(0, 0), QStringLiteral("x")));
        QVERIFY(other.item(0, 0) == nullptr);
    }

    void verticalHeaderDefault()
    {
        XStandardItemModel model(3, 2);
        QCOMPARE(vertical(model, 0), QStringLiteral("1"));
        QCOMPARE(vertical(model, 2), QStringLiteral("3"));
    }

    void verticalHeaderFormat_data()
    {
        QTest::addColumn<QString>("format");
        QTest::addColumn<int>("row");
        QTest::addColumn<QString>("expected");

        QTest::newRow("row from 0") << "{row}" << 2 << "2";
        QTest::newRow("n from 1") << "#{n}" << 0 << "#1";
        QTest::newRow("column names") << "{Code} - {Name}" << 1 << "C1 - Name 1";
        QTest::newRow("column number") << "{1}" << 2 << "Name 2";
        QTest::newRow("unknown kept") << "{missing} {n}" << 0 << "{missing} 1";
        QTest::newRow("plain text") << "row" << 1 << "row";
    }

    void verticalHeaderFormat()
    {
        QFETCH(QString, format);
        QFETCH(int, row);
        QFETCH(QString, expected);

        XStandardItemModel model(3, 2);
        fill(model);
        model.setVerticalHeaderFormat(format);
        QCOMPARE(model.verticalHeaderFormat(), format);
        QCOMPARE(vertical(model, row), expected);
        QCOMPARE(model.headerData(0, Qt::Horizontal).toString(), QStringLiteral("Code"));   // horizontal untouched
    }

    void verticalHeaderFormatAsProperty()
    {
        XStandardItemModel model(2, 1);
        QVERIFY(model.setProperty("verticalHeaderFormat", QStringLiteral("{row}")));
        QCOMPARE(vertical(model, 1), QStringLiteral("1"));
    }

    void verticalHeaderProviderWinsAndClears()
    {
        XStandardItemModel model(3, 2);
        fill(model);
        model.setVerticalHeaderFormat(QStringLiteral("{Code}"));
        model.setVerticalHeaderProvider([](int row) { return QStringLiteral("%1").arg(row + 1, 3, 10, QChar('0')); });
        QCOMPARE(vertical(model, 1), QStringLiteral("002"));

        model.clearVerticalHeader();
        QCOMPARE(vertical(model, 1), QStringLiteral("2"));
        QVERIFY(model.verticalHeaderFormat().isEmpty());
    }

    void verticalHeaderFollowsCellEdits()
    {
        XStandardItemModel model(3, 2);
        fill(model);
        model.setVerticalHeaderFormat(QStringLiteral("{Code}"));

        QSignalSpy spy(&model, &QAbstractItemModel::headerDataChanged);
        model.setText(model.index(1, 0), QStringLiteral("XYZ"));
        QCOMPARE(vertical(model, 1), QStringLiteral("XYZ"));
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.at(0).at(0).value<Qt::Orientation>(), Qt::Vertical);
        QCOMPARE(spy.at(0).at(1).toInt(), 1);
        QCOMPARE(spy.at(0).at(2).toInt(), 1);
    }

    void defaultHeaderEmitsNothingOnEdit()
    {
        XStandardItemModel model(2, 1);
        QSignalSpy spy(&model, &QAbstractItemModel::headerDataChanged);
        model.setText(model.index(0, 0), QStringLiteral("a"));
        QCOMPARE(spy.count(), 0);
    }

    void settingHeaderNotifiesViews()
    {
        XStandardItemModel model(3, 1);
        QSignalSpy spy(&model, &QAbstractItemModel::headerDataChanged);
        model.setVerticalHeaderFormat(QStringLiteral("{row}"));
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.at(0).at(1).toInt(), 0);
        QCOMPARE(spy.at(0).at(2).toInt(), 2);
    }
};

QTEST_APPLESS_MAIN(tst_XStandardItemModel)
#include "tst_xstandarditemmodel.moc"
