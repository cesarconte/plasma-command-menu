#include <QtTest>

#include "menuparser.h"

#include <QFile>
#include <QProcess>
#include <QProcessEnvironment>
#include <QTemporaryDir>

using namespace CommandMenu;

class TestMenuParser : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void stripJsoncPreservesUrlsAndStripsCommentsAndTrailingCommas();
    void parseAndMergeMenuHierarchy();
    void bilingualAccentInsensitiveSearch();
    void guardScriptAndOutputParsing();
    void guardScriptCachesPacmanQueries();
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

void TestMenuParser::guardScriptCachesPacmanQueries()
{
    MenuItem noPacman;
    noPacman.id = QStringLiteral("plain.item");
    noPacman.when = QStringLiteral("true");
    const QString plainScript = buildGuardScript({noPacman});
    QVERIFY(!plainScript.contains(QStringLiteral("__cm_pacman_db")));

    MenuItem pkgInstalled;
    pkgInstalled.id = QStringLiteral("pkg.installed");
    pkgInstalled.when = QStringLiteral("pacman -Qq marknote >/dev/null 2>&1");

    MenuItem pkgMissing;
    pkgMissing.id = QStringLiteral("pkg.missing");
    pkgMissing.disabled = QStringLiteral("pacman -Qq nope >/dev/null 2>&1");

    MenuItem pkgMultiOk;
    pkgMultiOk.id = QStringLiteral("pkg.multi.ok");
    pkgMultiOk.disabled = QStringLiteral("pacman -Qq marknote linux-lts >/dev/null 2>&1");

    MenuItem pkgMultiPartial;
    pkgMultiPartial.id = QStringLiteral("pkg.multi.partial");
    pkgMultiPartial.disabled = QStringLiteral("pacman -Qq marknote nope >/dev/null 2>&1");

    MenuItem pkgKernels;
    pkgKernels.id = QStringLiteral("pkg.kernels");
    pkgKernels.when = QStringLiteral("(( $(pacman -Qq 2>/dev/null | grep -c '^linux') > 1 ))");

    MenuItem pkgOrphans;
    pkgOrphans.id = QStringLiteral("pkg.orphans");
    pkgOrphans.when = QStringLiteral("[[ -n $(pacman -Qdtq 2>/dev/null) ]]");

    const QString script = buildGuardScript({
        pkgInstalled, pkgMissing, pkgMultiOk, pkgMultiPartial, pkgKernels, pkgOrphans
    });
    QVERIFY(script.contains(QStringLiteral("__cm_pacman_db")));

    QTemporaryDir tmpDir;
    QVERIFY(tmpDir.isValid());

    const QString countFilePath = tmpDir.filePath(QStringLiteral("qq_count"));
    const QString mockPacmanPath = tmpDir.filePath(QStringLiteral("pacman"));
    QFile mockPacman(mockPacmanPath);
    QVERIFY(mockPacman.open(QIODevice::WriteOnly | QIODevice::Text));
    const QString mockBody = QStringLiteral(
        "#!/bin/sh\n"
        "if [ \"$1\" = \"-Qq\" ]; then\n"
        "  count=0\n"
        "  [ -f '%1' ] && count=$(cat '%1')\n"
        "  echo $((count + 1)) > '%1'\n"
        "  printf 'marknote\\nlinux-cachyos\\nlinux-lts\\n'\n"
        "  exit 0\n"
        "fi\n"
        "if [ \"$1\" = \"-Qdtq\" ]; then\n"
        "  exit 0\n"
        "fi\n"
        "exit 1\n")
                                 .arg(countFilePath);
    mockPacman.write(mockBody.toUtf8());
    mockPacman.close();
    QVERIFY(mockPacman.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner));

    QStringList shells{QStringLiteral("/bin/bash")};
    if (QFile::exists(QStringLiteral("/bin/zsh"))) {
        shells.append(QStringLiteral("/bin/zsh"));
    }

    for (const QString &sh : shells) {
        QFile counterReset(countFilePath);
        QVERIFY(counterReset.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate));
        counterReset.write("0\n");
        counterReset.close();

        QProcess proc;
        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        env.insert(QStringLiteral("PATH"), tmpDir.path() + QStringLiteral(":/usr/bin:/bin"));
        proc.setProcessEnvironment(env);
        proc.start(sh, {QStringLiteral("-c"), script});
        QVERIFY2(proc.waitForFinished(5000), qPrintable(sh));
        QCOMPARE(proc.exitCode(), 0);

        const GuardResults parsed = parseGuardOutput(QString::fromUtf8(proc.readAllStandardOutput()));
        QVERIFY2(isVisible(pkgInstalled, parsed, {}), qPrintable(sh));
        QVERIFY2(!isDisabled(pkgMissing, parsed, {}), qPrintable(sh));
        QVERIFY2(isDisabled(pkgMultiOk, parsed, {}), qPrintable(sh));
        QVERIFY2(!isDisabled(pkgMultiPartial, parsed, {}), qPrintable(sh));
        QVERIFY2(isVisible(pkgKernels, parsed, {}), qPrintable(sh));
        QVERIFY2(!isVisible(pkgOrphans, parsed, {}), qPrintable(sh));

        QFile counterRead(countFilePath);
        QVERIFY(counterRead.open(QIODevice::ReadOnly | QIODevice::Text));
        QCOMPARE(QString::fromUtf8(counterRead.readAll()).trimmed(), QStringLiteral("1"));
    }
}

QTEST_MAIN(TestMenuParser)
#include "test_menu_parser.moc"
