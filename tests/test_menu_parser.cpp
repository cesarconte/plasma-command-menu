#include <QtTest>

#include "menuparser.h"

using namespace CommandMenu;

class TestMenuParser : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void stripJsoncPreservesUrlsAndStripsCommentsAndTrailingCommas();
    void parseAndMergeMenuHierarchy();
    void bilingualAccentInsensitiveSearch();
    void guardScriptAndOutputParsing();
};

void TestMenuParser::stripJsoncPreservesUrlsAndStripsCommentsAndTrailingCommas()
{
    const QString raw = QStringLiteral(R"({
  // Comentario de cabecera
  "learn.arch": {
    "label": "Arch Wiki",
    "action": "xdg-open 'https://wiki.archlinux.org/title/Main_page'", // comentario final
  },
  /* Bloque
     multilinea */
  "about": { "label": "Acerca de", },
})");

    const QString stripped = stripJsonc(raw);
    QVERIFY(stripped.contains(QStringLiteral("https://wiki.archlinux.org/title/Main_page")));
    QVERIFY(!stripped.contains(QStringLiteral("Comentario de cabecera")));
    QVERIFY(!stripped.contains(QStringLiteral("comentario final")));
    QVERIFY(!stripped.contains(QStringLiteral("multilinea")));

    const auto parsed = parseMenuJsonc(raw);
    QVERIFY(parsed.has_value());
    QCOMPARE(parsed->size(), 2);
    QCOMPARE(parsed->at(0).id, QStringLiteral("learn.arch"));
    QCOMPARE(parsed->at(0).parent, QStringLiteral("learn"));
    QCOMPARE(parsed->at(0).kind, QStringLiteral("action"));
}

void TestMenuParser::parseAndMergeMenuHierarchy()
{
    const QString defaultsRaw = QStringLiteral(R"({
  "setup": { "label": "Configuración" },
  "setup.audio": { "label": "Audio", "action": "systemsettings kcm_pulseaudio" },
  "setup.hidden": { "label": "Ocultable", "action": "true" }
})");
    const QString userRaw = QStringLiteral(R"({
  "setup.audio": { "label": "Sonido personalizado" },
  "setup.hidden": null,
  "setup.custom": { "label": "Mi ajuste", "action": "konsole" }
})");

    const auto defaults = parseMenuJsonc(defaultsRaw);
    const auto user = parseMenuJsonc(userRaw);
    QVERIFY(defaults.has_value());
    QVERIFY(user.has_value());

    const MenuTree tree = mergeMenuSources(*defaults, *user);
    QVERIFY(tree.items.contains(QStringLiteral("root")));
    QCOMPARE(tree.items.value(QStringLiteral("root")).label, QStringLiteral("Ir…"));
    QVERIFY(!tree.items.contains(QStringLiteral("setup.hidden")));
    QCOMPARE(tree.items.value(QStringLiteral("setup.audio")).label, QStringLiteral("Sonido personalizado"));
    QCOMPARE(tree.items.value(QStringLiteral("setup.audio")).action, QStringLiteral("systemsettings kcm_pulseaudio"));
    QCOMPARE(tree.items.value(QStringLiteral("setup.custom")).parent, QStringLiteral("setup"));
    QCOMPARE(breadcrumbFor(tree, QStringLiteral("setup")), QStringLiteral("Configuración"));
    QCOMPARE(resolveRoute(tree, QStringLiteral("configuracion")), QStringLiteral("setup"));
}

void TestMenuParser::bilingualAccentInsensitiveSearch()
{
    MenuItem item;
    item.id = QStringLiteral("setup.power");
    item.label = QStringLiteral("Energía");
    item.searchTerms = {QStringLiteral("Power"), QStringLiteral("Profiles")};

    QVERIFY(scoreMatch(item, QStringLiteral("energia"), QStringLiteral("Configuración")) > 0);
    QVERIFY(scoreMatch(item, QStringLiteral("power"), QStringLiteral("Configuración")) > 0);
    QVERIFY(scoreMatch(item, QStringLiteral("configuracion energia"), QStringLiteral("Configuración")) > 0);
    QCOMPARE(scoreMatch(item, QStringLiteral("inexistente"), QStringLiteral("Configuración")), -1);
}

void TestMenuParser::guardScriptAndOutputParsing()
{
    MenuItem a;
    a.id = QStringLiteral("row.a");
    a.when = QStringLiteral("command -v konsole");
    a.disabled = QStringLiteral("false");

    MenuItem b;
    b.id = QStringLiteral("row.b");
    b.when = QStringLiteral("internal:can-hibernate");
    b.checked = QStringLiteral("internal:dnd");

    const QString script = buildGuardScript({a, b});
    QVERIFY(script.contains(QStringLiteral("row.a")));
    QVERIFY(!script.contains(QStringLiteral("internal:can-hibernate")));

    const GuardResults parsed = parseGuardOutput(QStringLiteral("row.a\tw\t1\nrow.a\td\t0\n"));
    QVERIFY(isVisible(a, parsed, {}));
    QVERIFY(!isDisabled(a, parsed, {}));
    QVERIFY(isVisible(b, parsed, {{QStringLiteral("can-hibernate"), true}}));
    QVERIFY(!isVisible(b, parsed, {{QStringLiteral("can-hibernate"), false}}));
    QVERIFY(isChecked(b, parsed, {{QStringLiteral("dnd"), true}}));
}

QTEST_MAIN(TestMenuParser)
#include "test_menu_parser.moc"
