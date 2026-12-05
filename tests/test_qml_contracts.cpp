#include <QtTest>

#include "menuparser.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

using namespace CommandMenu;

class TestQmlContracts : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void metadataAndMenuJsoncAreValid();
    void allQmlAndConfigFilesExistWithExpectedModuleUri();
};

void TestQmlContracts::metadataAndMenuJsoncAreValid()
{
    const QString rootDir = QStringLiteral(SOURCE_DIR);

    QFile metaFile(rootDir + QStringLiteral("/metadata.json"));
    QVERIFY(metaFile.open(QIODevice::ReadOnly));
    const QJsonDocument metaDoc = QJsonDocument::fromJson(metaFile.readAll());
    QVERIFY(metaDoc.isObject());
    QCOMPARE(metaDoc.object().value(QStringLiteral("KPlugin")).toObject().value(QStringLiteral("Id")).toString(),
             QStringLiteral("org.cesar.commandmenu"));

    QFile menuFile(rootDir + QStringLiteral("/contents/data/menu.jsonc"));
    QVERIFY(menuFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const auto parsed = parseMenuJsonc(QString::fromUtf8(menuFile.readAll()));
    QVERIFY(parsed.has_value());
    QVERIFY(parsed->size() >= 70);

    const MenuTree tree = mergeMenuSources(*parsed, {});
    const QStringList expectedSections = {
        QStringLiteral("apps"),
        QStringLiteral("learn"),
        QStringLiteral("appearance"),
        QStringLiteral("trigger"),
        QStringLiteral("setup"),
        QStringLiteral("install"),
        QStringLiteral("remove"),
        QStringLiteral("update"),
        QStringLiteral("about"),
        QStringLiteral("system")
    };
    for (const QString &sec : expectedSections) {
        QVERIFY2(tree.items.contains(sec), qPrintable(QStringLiteral("Missing root section: ") + sec));
    }
}

void TestQmlContracts::allQmlAndConfigFilesExistWithExpectedModuleUri()
{
    const QString rootDir = QStringLiteral(SOURCE_DIR);
    const QStringList requiredFiles = {
        QStringLiteral("/contents/config/main.xml"),
        QStringLiteral("/contents/config/config.qml"),
        QStringLiteral("/contents/ui/main.qml"),
        QStringLiteral("/contents/ui/CompactRepresentation.qml"),
        QStringLiteral("/contents/ui/MenuDialog.qml"),
        QStringLiteral("/contents/ui/ConfigGeneral.qml"),
        QStringLiteral("/contents/data/menu.jsonc"),
    };

    for (const QString &rel : requiredFiles) {
        QVERIFY2(QFile::exists(rootDir + rel), qPrintable(rel));
    }

    QFile mainQml(rootDir + QStringLiteral("/contents/ui/main.qml"));
    QVERIFY(mainQml.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString mainContent = QString::fromUtf8(mainQml.readAll());
    QVERIFY(mainContent.contains(QStringLiteral("import org.cesar.commandmenu 1.0")));
    QVERIFY(mainContent.contains(QStringLiteral("MenuBackend")));
    QVERIFY(mainContent.contains(QStringLiteral("onActivated")));
    QVERIFY(mainContent.contains(QStringLiteral("onToggleRequested")));

    QFile compactQml(rootDir + QStringLiteral("/contents/ui/CompactRepresentation.qml"));
    QVERIFY(compactQml.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString compactContent = QString::fromUtf8(compactQml.readAll());
    QVERIFY(!compactContent.contains(QStringLiteral("Qt.RightButton")));
    QVERIFY(compactContent.contains(QStringLiteral("Qt.MiddleButton")));
}

QTEST_MAIN(TestQmlContracts)
#include "test_qml_contracts.moc"
