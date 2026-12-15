#pragma once

#include "menuparser.h"

#include <QString>
#include <QStringList>
#include <QVector>

namespace CommandMenu {

struct ProviderOption {
    QString id;
    QString label;
    QString description;
    bool active = false;
};

struct DesktopAppInfo {
    QString name;
    QString genericName;
    QString untranslatedGenericName;
    QString comment;
    QString icon;
    QString desktopEntryName;
    QString storageId;
    QString entryPath;
    QStringList keywords;
    bool isApplication = true;
    bool noDisplay = false;
    bool showInCurrentDesktop = true;
};

QVector<ProviderOption> parseColorSchemes(const QString &listOutput, const QString &currentScheme);
QVector<ProviderOption> parseLookAndFeel(const QString &listOutput, const QString &currentPackage);
QVector<ProviderOption> parsePowerProfiles(const QString &listOutput);
QVector<ProviderOption> parseInstalledKernels(const QString &pacmanOutput, const QString &runningRelease);
QVector<ProviderOption> parseFontFamilies(const QString &fcListOutput);
QVector<MenuItem> buildAppMenuItems(const QString &menuId, const QVector<DesktopAppInfo> &apps);
QString selectGlyphFontFamily(const QStringList &availableFamilies);

} // namespace CommandMenu
