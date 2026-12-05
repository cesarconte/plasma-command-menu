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

QTEST_MAIN(TestProvidersLogic)
#include "test_providers_logic.moc"
