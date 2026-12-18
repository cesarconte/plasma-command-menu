#include <QtTest>

#include "menuparser.h"

#include <QFile>
#include <QSet>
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
    QCOMPARE(metaDoc.object().value(QStringLiteral("KPlugin")).toObject().value(QStringLiteral("Icon")).toString(),
             QStringLiteral("org.cesar.commandmenu-symbolic"));

    QFile menuFile(rootDir + QStringLiteral("/contents/data/menu.jsonc"));
    QVERIFY(menuFile.open(QIODevice::ReadOnly | QIODevice::Text));
    const auto parsed = parseMenuJsonc(QString::fromUtf8(menuFile.readAll()));
    QVERIFY(parsed.has_value());
    QVERIFY(parsed->size() >= 250);

    const MenuTree tree = mergeMenuSources(*parsed, {});
    // Secciones raíz del menú de comandos para CachyOS + KDE Plasma 6 (Acerca de vive bajo Sistema).
    const QStringList expectedSections = {
        QStringLiteral("apps"),
        QStringLiteral("appearance"),
        QStringLiteral("trigger"),
        QStringLiteral("setup"),
        QStringLiteral("install"),
        QStringLiteral("remove"),
        QStringLiteral("update"),
        QStringLiteral("learn"),
        QStringLiteral("system")
    };
    for (const QString &sec : expectedSections) {
        QVERIFY2(tree.items.contains(sec), qPrintable(QStringLiteral("Missing root section: ") + sec));
    }
    QCOMPARE(tree.items.value(QStringLiteral("root")).label, QStringLiteral("Ir…"));
    QVERIFY(tree.items.contains(QStringLiteral("system.about")));
    QVERIFY(tree.items.contains(QStringLiteral("system.shutdown-scheduled")));
    QVERIFY(tree.items.value(QStringLiteral("system.shutdown-scheduled")).action.contains(QStringLiteral("01:30")));
    QVERIFY(tree.items.value(QStringLiteral("system.shutdown-scheduled")).action.contains(QStringLiteral("systemctl poweroff")));
    QVERIFY(tree.items.value(QStringLiteral("system.shutdown-scheduled")).checked.contains(QStringLiteral("systemctl poweroff --when=show")));
    QVERIFY(tree.items.contains(QStringLiteral("system.shutdown-cancel")));
    QVERIFY(tree.items.value(QStringLiteral("system.shutdown-cancel")).when.contains(QStringLiteral("Shutdown scheduled for")));
    QCOMPARE(tree.items.value(QStringLiteral("apps")).provider, QStringLiteral("apps"));
    QCOMPARE(tree.items.value(QStringLiteral("apps")).kind, QStringLiteral("action"));
    QVERIFY(tree.items.value(QStringLiteral("apps")).action.contains(QStringLiteral("activateLauncherMenu")));
    QVERIFY(tree.items.value(QStringLiteral("trigger.tests.network-speedtest")).action
                .contains(QStringLiteral("\"https://speed.cloudflare.com/__down?bytes=25000000\"")));
    QVERIFY(tree.items.value(QStringLiteral("trigger.tests.disk-speedtest")).action
                .contains(QStringLiteral("src=${src%%\\[*};")));
    QVERIFY(tree.items.value(QStringLiteral("trigger.tests.disk-speedtest")).action
                .contains(QStringLiteral("lsblk")));

    // Contrato de shell: sintaxis portable para $SHELL (bash/zsh), sin fijar bash
    // ni construcciones exclusivas de bash.
    const QStringList forbiddenActions = {
        QStringLiteral("bash -lc"), QStringLiteral("read -rp"), QStringLiteral("compgen")
    };
    for (const MenuItem &item : *parsed) {
        for (const QString &bad : forbiddenActions) {
            QVERIFY2(!item.action.contains(bad) && !item.when.contains(bad)
                         && !item.checked.contains(bad) && !item.disabled.contains(bad),
                     qPrintable(QStringLiteral("Forbidden '%1' in entry %2").arg(bad, item.id)));
        }
    }

    // Sin contenedores vacíos: toda entrada sin acción/proveedor/enlace debe
    // tener hijas (si no, al abrirla el menú queda en «Sin resultados»).
    QSet<QString> parentsWithChildren;
    for (const MenuItem &item : tree.items) {
        if (!item.parent.isEmpty()) {
            parentsWithChildren.insert(item.parent);
        }
    }
    for (const MenuItem &item : *parsed) {
        const bool leaf = !item.action.isEmpty() || !item.provider.isEmpty() || !item.target.isEmpty();
        QVERIFY2(leaf || parentsWithChildren.contains(item.id),
                 qPrintable(QStringLiteral("Empty container entry: %1").arg(item.id)));
    }

    // Seguridad: la activación sin contraseña solo vía pkexec al helper
    // root-owned (/usr/libexec); ninguna acción escribe en sudoers directamente
    // (un helper de usuario modificable + pkexec sería root arbitrario).
    QCOMPARE(tree.items.value(QStringLiteral("setup.security.passwordless-sudo")).action,
             QStringLiteral("konsole --hold -e pkexec /usr/libexec/cesar-security-toggle enable-sudo"));
    QVERIFY(!tree.items.value(QStringLiteral("setup.security.passwordless-sudo")).disabled.isEmpty());
    QCOMPARE(tree.items.value(QStringLiteral("setup.security.passwordless-login")).action,
             QStringLiteral("konsole --hold -e pkexec /usr/libexec/cesar-security-toggle enable-autologin"));
    QVERIFY(!tree.items.value(QStringLiteral("setup.security.passwordless-login")).disabled.isEmpty());
    QCOMPARE(tree.items.value(QStringLiteral("remove.security.passwordless-sudo")).action,
             QStringLiteral("konsole --hold -e pkexec /usr/libexec/cesar-security-toggle disable-sudo"));
    QVERIFY(!tree.items.value(QStringLiteral("remove.security.passwordless-sudo")).when.isEmpty());
    QCOMPARE(tree.items.value(QStringLiteral("remove.security.passwordless-login")).action,
             QStringLiteral("konsole --hold -e pkexec /usr/libexec/cesar-security-toggle disable-autologin"));
    QVERIFY(!tree.items.value(QStringLiteral("remove.security.passwordless-login")).when.isEmpty());
    for (const MenuItem &item : *parsed) {
        QVERIFY2(!item.action.contains(QStringLiteral("sudoers.d")),
                 qPrintable(QStringLiteral("Direct sudoers write in entry %1").arg(item.id)));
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
        QStringLiteral("/contents/icons/org.cesar.commandmenu-symbolic.svg"),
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

    QFile dialogQml(rootDir + QStringLiteral("/contents/ui/MenuDialog.qml"));
    QVERIFY(dialogQml.open(QIODevice::ReadOnly | QIODevice::Text));
    const QString dialogContent = QString::fromUtf8(dialogQml.readAll());
    QVERIFY(dialogContent.contains(QStringLiteral("glyphFontFamily")));
    QVERIFY(dialogContent.contains(QStringLiteral("fontSizeMode: Text.Fit")));
    QVERIFY(dialogContent.contains(QStringLiteral("listExactHeight")));
}

QTEST_MAIN(TestQmlContracts)
#include "test_qml_contracts.moc"
