#pragma once

#include <QString>
#include <QVector>

namespace CommandMenu {

struct ProviderOption {
    QString id;
    QString label;
    QString description;
    bool active = false;
};

QVector<ProviderOption> parseColorSchemes(const QString &listOutput, const QString &currentScheme);
QVector<ProviderOption> parseLookAndFeel(const QString &listOutput, const QString &currentPackage);
QVector<ProviderOption> parsePowerProfiles(const QString &listOutput);
QVector<ProviderOption> parseInstalledKernels(const QString &pacmanOutput, const QString &runningRelease);
QVector<ProviderOption> parseFontFamilies(const QString &fcListOutput);

} // namespace CommandMenu
