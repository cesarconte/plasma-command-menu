#include <QtTest>

#include "providerslogic.h"

using namespace CommandMenu;

class TestProvidersLogic : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void parsesLocalizedColorSchemes();
    void parsesLookAndFeel();
    void parsesPowerProfiles();
    void parsesInstalledKernels();
    void parsesFontFamilies();
    void buildsDeduplicatedFilteredAppMenuItems();
    void selectsPropoNerdFontForGlyphs();
};

void TestProvidersLogic::parsesLocalizedColorSchemes()
{
    const QString raw = QStringLiteral(
        "Su sistema tiene los siguientes esquemas de color:\n"
        " * BreezeLight\n"
        " * BreezeDark (esquema de color actual)\n"
        " * CachyOSNord\n");
    const auto opts = parseColorSchemes(raw, QStringLiteral("BreezeDark"));
    QCOMPARE(opts.size(), 3);
    QCOMPARE(opts.at(1).id, QStringLiteral("BreezeDark"));
    QVERIFY(opts.at(1).active);
    QVERIFY(!opts.at(0).active);
}

void TestProvidersLogic::parsesLookAndFeel()
{
    const QString raw = QStringLiteral(
        "CachyOS-Nord\n"
        "org.kde.breezedark.desktop\n");
    const auto opts = parseLookAndFeel(raw, QStringLiteral("org.kde.breezedark.desktop"));
    QCOMPARE(opts.size(), 2);
    QVERIFY(!opts.at(0).active);
    QVERIFY(opts.at(1).active);
}

void TestProvidersLogic::parsesPowerProfiles()
{
    const QString raw = QStringLiteral(
        "  performance:\n"
        "    CpuDriver:\tintel_pstate\n"
        "* balanced:\n"
        "    CpuDriver:\tintel_pstate\n"
        "  power-saver:\n"
        "    CpuDriver:\tintel_pstate\n");
    const auto opts = parsePowerProfiles(raw);
    QCOMPARE(opts.size(), 3);
    QCOMPARE(opts.at(0).id, QStringLiteral("performance"));
    QCOMPARE(opts.at(0).label, QStringLiteral("Rendimiento"));
    QCOMPARE(opts.at(1).id, QStringLiteral("balanced"));
    QVERIFY(opts.at(1).active);
    QCOMPARE(opts.at(2).id, QStringLiteral("power-saver"));
}

void TestProvidersLogic::parsesInstalledKernels()
{
    const QString raw = QStringLiteral(
        "linux-cachyos 7.3.7-2\n"
        "linux-cachyos-headers 7.3.7-2\n"
        "linux-firmware 20261110-1\n"
        "linux-lts 6.18.1-1\n");
    const auto opts = parseInstalledKernels(raw, QStringLiteral("7.3.7-2-cachyos"));
    QCOMPARE(opts.size(), 2);
    QCOMPARE(opts.at(0).id, QStringLiteral("linux-cachyos"));
    QVERIFY(opts.at(0).active);
    QCOMPARE(opts.at(1).id, QStringLiteral("linux-lts"));
    QVERIFY(!opts.at(1).active);
}

void TestProvidersLogic::parsesFontFamilies()
{
    const QString raw = QStringLiteral(
        "Fira Sans,Fira Sans Book\n"
        "FantasqueSansM Nerd Font\n"
        "Fira Sans\n");
    const auto opts = parseFontFamilies(raw);
    QCOMPARE(opts.size(), 3);
    QCOMPARE(opts.at(0).id, QStringLiteral("FantasqueSansM Nerd Font"));
    QCOMPARE(opts.at(1).id, QStringLiteral("Fira Sans"));
    QCOMPARE(opts.at(2).id, QStringLiteral("Fira Sans Book"));
}

void TestProvidersLogic::buildsDeduplicatedFilteredAppMenuItems()
{
    DesktopAppInfo marknote;
    marknote.name = QStringLiteral("Marknote");
    marknote.comment = QStringLiteral("Herramienta de gestión de notas en markdown");
    marknote.icon = QStringLiteral("org.kde.marknote");
    marknote.desktopEntryName = QStringLiteral("org.kde.marknote");
    marknote.storageId = QStringLiteral("org.kde.marknote.desktop");
    marknote.entryPath = QStringLiteral("/usr/share/applications/org.kde.marknote.desktop");
    marknote.keywords = {QStringLiteral("Markdown"), QStringLiteral("Notes")};

    DesktopAppInfo marknoteDup = marknote;

    DesktopAppInfo hiddenKwrite;
    hiddenKwrite.name = QStringLiteral("KWrite");
    hiddenKwrite.desktopEntryName = QStringLiteral("org.kde.kwrite");
    hiddenKwrite.noDisplay = true;

    DesktopAppInfo serviceOnly;
    serviceOnly.name = QStringLiteral("Helper Service");
    serviceOnly.desktopEntryName = QStringLiteral("helper.service");
    serviceOnly.isApplication = false;

    DesktopAppInfo otherDesktop;
    otherDesktop.name = QStringLiteral("GNOME Only App");
    otherDesktop.desktopEntryName = QStringLiteral("gnome-only");
    otherDesktop.showInCurrentDesktop = false;

    DesktopAppInfo akonadi;
    akonadi.name = QStringLiteral("Akonadi Console");
    akonadi.desktopEntryName = QStringLiteral("akonadi");
    akonadi.storageId = QStringLiteral("akonadi.desktop");

    const QVector<MenuItem> items = buildAppMenuItems(
        QStringLiteral("apps"),
        {marknote, marknoteDup, hiddenKwrite, serviceOnly, otherDesktop, akonadi});

    QCOMPARE(items.size(), 2);

    QCOMPARE(items.at(0).id, QStringLiteral("apps.__p_0"));
    QCOMPARE(items.at(0).parent, QStringLiteral("apps"));
    QCOMPARE(items.at(0).kind, QStringLiteral("action"));
    QCOMPARE(items.at(0).label, QStringLiteral("Akonadi Console"));
    QCOMPARE(items.at(0).iconName, QStringLiteral("application-x-executable"));
    QCOMPARE(items.at(0).action, QStringLiteral("internal:launch-app:akonadi.desktop"));

    QCOMPARE(items.at(1).id, QStringLiteral("apps.__p_1"));
    QCOMPARE(items.at(1).parent, QStringLiteral("apps"));
    QCOMPARE(items.at(1).kind, QStringLiteral("action"));
    QCOMPARE(items.at(1).label, QStringLiteral("Marknote"));
    QCOMPARE(items.at(1).iconName, QStringLiteral("org.kde.marknote"));
    QCOMPARE(items.at(1).description, QStringLiteral("Herramienta de gestión de notas en markdown"));
    QCOMPARE(items.at(1).action, QStringLiteral("internal:launch-app:/usr/share/applications/org.kde.marknote.desktop"));
    QVERIFY(scoreMatch(items.at(1), QStringLiteral("marknote"), QStringLiteral("Aplicaciones")) > 0);
    QVERIFY(scoreMatch(items.at(1), QStringLiteral("markdown"), QStringLiteral("Aplicaciones")) > 0);
}

void TestProvidersLogic::selectsPropoNerdFontForGlyphs()
{
    QCOMPARE(selectGlyphFontFamily({
                 QStringLiteral("Noto Sans"),
                 QStringLiteral("JetBrainsMonoNL Nerd Font"),
                 QStringLiteral("FantasqueSansM Nerd Font Propo"),
                 QStringLiteral("JetBrainsMono Nerd Font Propo"),
             }),
             QStringLiteral("JetBrainsMono Nerd Font Propo"));

    QCOMPARE(selectGlyphFontFamily({
                 QStringLiteral("Noto Sans"),
                 QStringLiteral("JetBrainsMono Nerd Font Mono"),
                 QStringLiteral("FantasqueSansM Nerd Font Propo"),
             }),
             QStringLiteral("FantasqueSansM Nerd Font Propo"));

    QCOMPARE(selectGlyphFontFamily({
                 QStringLiteral("Noto Sans"),
                 QStringLiteral("JetBrainsMono Nerd Font Mono"),
             }),
             QStringLiteral("JetBrainsMono Nerd Font Mono"));

    QCOMPARE(selectGlyphFontFamily({QStringLiteral("Noto Sans"), QStringLiteral("DejaVu Sans")}),
             QString());
}

QTEST_MAIN(TestProvidersLogic)
#include "test_providers_logic.moc"
