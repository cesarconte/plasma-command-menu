#include "providerslogic.h"

#include <QRegularExpression>
#include <QSet>

#include <algorithm>

namespace CommandMenu {

namespace {

QVector<ProviderOption> parsePlasmaApplyList(const QString &listOutput, const QString &currentName)
{
    QVector<ProviderOption> out;
    const QStringList lines = listOutput.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    static const QRegularExpression bulletRe(QStringLiteral("^\\s*\\*\\s+([^\\s(]+)"));

    for (const QString &rawLine : lines) {
        const QString trimmed = rawLine.trimmed();
        const QRegularExpressionMatch match = bulletRe.match(rawLine);
        QString name;
        if (match.hasMatch()) {
            name = match.captured(1).trimmed();
        } else if (!trimmed.isEmpty() && !trimmed.contains(QLatin1Char(' ')) && !trimmed.endsWith(QLatin1Char(':'))) {
            // plasma-apply-lookandfeel --list prints bare package ids without '* '
            name = trimmed;
        } else {
            continue;
        }

        if (name.isEmpty()) {
            continue;
        }

        ProviderOption opt;
        opt.id = name;
        opt.label = name;
        opt.active = !currentName.isEmpty() && (name.compare(currentName.trimmed(), Qt::CaseInsensitive) == 0);
        out.append(opt);
    }

    return out;
}

} // namespace

QVector<ProviderOption> parseColorSchemes(const QString &listOutput, const QString &currentScheme)
{
    return parsePlasmaApplyList(listOutput, currentScheme);
}

QVector<ProviderOption> parseLookAndFeel(const QString &listOutput, const QString &currentPackage)
{
    return parsePlasmaApplyList(listOutput, currentPackage);
}

QVector<ProviderOption> parsePowerProfiles(const QString &listOutput)
{
    QVector<ProviderOption> out;
    const QStringList lines = listOutput.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    static const QRegularExpression profileRe(QStringLiteral("^\\s*(\\*?)\\s*([a-zA-Z0-9_-]+):\\s*$"));

    auto spanishLabel = [](const QString &id) -> QString {
        if (id == QStringLiteral("performance")) {
            return QStringLiteral("Rendimiento");
        }
        if (id == QStringLiteral("balanced")) {
            return QStringLiteral("Equilibrado");
        }
        if (id == QStringLiteral("power-saver")) {
            return QStringLiteral("Ahorro de energía");
        }
        return id;
    };

    for (const QString &line : lines) {
        const QRegularExpressionMatch match = profileRe.match(line);
        if (!match.hasMatch()) {
            continue;
        }
        ProviderOption opt;
        opt.id = match.captured(2);
        opt.label = spanishLabel(opt.id);
        opt.description = opt.id;
        opt.active = (match.captured(1) == QStringLiteral("*"));
        out.append(opt);
    }
    return out;
}

QVector<ProviderOption> parseInstalledKernels(const QString &pacmanOutput, const QString &runningRelease)
{
    QVector<ProviderOption> out;
    const QStringList lines = pacmanOutput.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    static const QRegularExpression kernelPkgRe(QStringLiteral("^linux(-[a-z0-9-]+)?$"));

    for (const QString &line : lines) {
        const QStringList parts = line.trimmed().split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
        if (parts.size() < 2) {
            continue;
        }
        const QString &pkg = parts.at(0);
        const QString &ver = parts.at(1);
        if (!kernelPkgRe.match(pkg).hasMatch() || pkg.endsWith(QStringLiteral("-headers"))
            || pkg.endsWith(QStringLiteral("-docs")) || pkg.endsWith(QStringLiteral("-api-headers"))
            || pkg == QStringLiteral("linux-firmware") || pkg.startsWith(QStringLiteral("linux-firmware-"))) {
            continue;
        }

        ProviderOption opt;
        opt.id = pkg;
        opt.label = pkg + QStringLiteral(" (") + ver + QStringLiteral(")");
        const QString suffix = pkg == QStringLiteral("linux") ? QString() : pkg.mid(5); // "-cachyos", "-lts", etc.
        const bool matchesRunning = !runningRelease.isEmpty()
            && (suffix.isEmpty() ? !runningRelease.contains(QLatin1Char('-')) || runningRelease.startsWith(ver.section(QLatin1Char('-'), 0, 0))
                                 : runningRelease.contains(suffix, Qt::CaseInsensitive));
        opt.active = matchesRunning;
        opt.description = opt.active ? QStringLiteral("Kernel activo actualmente") : QStringLiteral("Instalado");
        out.append(opt);
    }

    return out;
}

QVector<ProviderOption> parseFontFamilies(const QString &fcListOutput)
{
    QSet<QString> seen;
    QStringList families;
    const QStringList lines = fcListOutput.split(QLatin1Char('\n'), Qt::SkipEmptyParts);

    for (const QString &line : lines) {
        // fc-list : family can output comma-separated aliases on a single line
        const QStringList parts = line.split(QLatin1Char(','), Qt::SkipEmptyParts);
        for (const QString &part : parts) {
            const QString clean = part.trimmed();
            if (!clean.isEmpty() && !seen.contains(clean)) {
                seen.insert(clean);
                families.append(clean);
            }
        }
    }

    families.sort(Qt::CaseInsensitive);
    QVector<ProviderOption> out;
    out.reserve(families.size());
    for (const QString &f : families) {
        ProviderOption opt;
        opt.id = f;
        opt.label = f;
        out.append(opt);
    }
    return out;
}

QVector<MenuItem> buildAppMenuItems(const QString &menuId, const QVector<DesktopAppInfo> &apps)
{
    QVector<DesktopAppInfo> filtered;
    filtered.reserve(apps.size());
    QSet<QString> seenKeys;

    for (const DesktopAppInfo &app : apps) {
        const QString nameTrimmed = app.name.trimmed();
        if (!app.isApplication || app.noDisplay || !app.showInCurrentDesktop || nameTrimmed.isEmpty()) {
            continue;
        }

        QString dedupKey = app.desktopEntryName.trimmed();
        if (dedupKey.isEmpty()) {
            dedupKey = app.entryPath.trimmed();
        }
        if (dedupKey.isEmpty()) {
            dedupKey = app.storageId.trimmed();
        }
        if (dedupKey.isEmpty()) {
            dedupKey = nameTrimmed;
        }

        if (seenKeys.contains(dedupKey)) {
            continue;
        }
        seenKeys.insert(dedupKey);
        filtered.append(app);
    }

    std::sort(filtered.begin(), filtered.end(), [](const DesktopAppInfo &a, const DesktopAppInfo &b) {
        return QString::localeAwareCompare(a.name.trimmed(), b.name.trimmed()) < 0;
    });

    QVector<MenuItem> out;
    out.reserve(filtered.size());

    for (int i = 0; i < filtered.size(); ++i) {
        const DesktopAppInfo &app = filtered.at(i);
        MenuItem item;
        item.id = menuId + QStringLiteral(".__p_") + QString::number(i);
        item.parent = menuId;
        item.kind = QStringLiteral("action");

        const QString iconTrimmed = app.icon.trimmed();
        item.iconName = iconTrimmed.isEmpty() ? QStringLiteral("application-x-executable") : iconTrimmed;
        item.label = app.name.trimmed();

        const QString genericTrimmed = app.genericName.trimmed();
        const QString commentTrimmed = app.comment.trimmed();
        item.description = !genericTrimmed.isEmpty() ? genericTrimmed : commentTrimmed;

        auto appendSearchTerm = [&item](const QString &term) {
            const QString clean = term.trimmed();
            if (!clean.isEmpty() && !item.searchTerms.contains(clean)) {
                item.searchTerms.append(clean);
            }
        };

        for (const QString &kw : app.keywords) {
            appendSearchTerm(kw);
        }
        appendSearchTerm(app.desktopEntryName);
        appendSearchTerm(app.storageId);
        appendSearchTerm(app.untranslatedGenericName);
        if (!commentTrimmed.isEmpty() && commentTrimmed != item.description) {
            appendSearchTerm(commentTrimmed);
        }

        const QString entryPathTrimmed = app.entryPath.trimmed();
        const QString launchRef = !entryPathTrimmed.isEmpty() ? entryPathTrimmed : app.storageId.trimmed();
        item.action = QStringLiteral("internal:launch-app:") + launchRef;

        out.append(item);
    }

    return out;
}

QString selectGlyphFontFamily(const QStringList &availableFamilies)
{
    QString firstPropo;
    QString firstMono;

    for (const QString &raw : availableFamilies) {
        const QString fam = raw.trimmed();
        if (fam.isEmpty()) {
            continue;
        }
        if (fam.compare(QStringLiteral("JetBrainsMono Nerd Font Propo"), Qt::CaseInsensitive) == 0) {
            return fam;
        }
        if (firstPropo.isEmpty()
            && (fam.contains(QStringLiteral("Nerd Font Propo"), Qt::CaseInsensitive)
                || fam.endsWith(QStringLiteral(" NFP"), Qt::CaseInsensitive))) {
            firstPropo = fam;
        } else if (firstMono.isEmpty()
                   && (fam.contains(QStringLiteral("Nerd Font Mono"), Qt::CaseInsensitive)
                       || fam.endsWith(QStringLiteral(" NFM"), Qt::CaseInsensitive))) {
            firstMono = fam;
        }
    }

    return !firstPropo.isEmpty() ? firstPropo : firstMono;
}

} // namespace CommandMenu
