#pragma once

#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>

#include <optional>

namespace CommandMenu {

struct MenuItem {
    QString id;
    QString parent;
    QString kind; // "menu", "action", "link"
    QString icon;
    QString iconName;
    QString label;
    QString title;
    QString target;
    QString description;
    QString action;
    QString provider;
    QStringList aliases;
    QStringList searchTerms;
    QString when;
    QString checked;
    QString disabled;
    bool hidden = false;
    int order = 0;
};

struct MenuTree {
    QHash<QString, MenuItem> items;
    QStringList itemOrder;
};

struct GuardResults {
    QHash<QString, bool> whenResults;
    QHash<QString, bool> checkedResults;
    QHash<QString, bool> disabledResults;
};

// Strips // line comments, /* */ block comments, and trailing commas outside string literals.
QString stripJsonc(const QString &raw);

// Parses JSONC menu definition; returns std::nullopt on malformed JSON.
std::optional<QVector<MenuItem>> parseMenuJsonc(const QString &raw);

// Merges user items on top of defaults and injects "root" if absent.
MenuTree mergeMenuSources(const QVector<MenuItem> &defaults,
                          const QVector<MenuItem> &userItems,
                          const QString &rootLabel = QStringLiteral("Command Menu"));

// Replaces/inserts dynamic provider rows as children of menuId.
MenuTree swapProviderRows(const MenuTree &tree,
                          const QString &menuId,
                          const QVector<MenuItem> &providerRows);

// Evaluates visibility/checked/disabled using shell guard results and internal state flags.
bool isVisible(const MenuItem &item,
               const GuardResults &guards,
               const QHash<QString, bool> &internalFlags);
bool isChecked(const MenuItem &item,
               const GuardResults &guards,
               const QHash<QString, bool> &internalFlags);
bool isDisabled(const MenuItem &item,
                const GuardResults &guards,
                const QHash<QString, bool> &internalFlags);

// Returns parent breadcrumb string (e.g. "Apariencia > Esquema de color").
QString breadcrumbFor(const MenuTree &tree, const QString &menuId);

// Resolves route or alias (e.g. "theme", "settings", "appearance.colorscheme") to an item id.
QString resolveRoute(const MenuTree &tree, const QString &route);

// Normalizes text to lowercase ASCII (folding Spanish accents/diacritics) for search.
QString normalizeSearch(const QString &text);

// Scores an item against query; returns -1 if it does not match.
int scoreMatch(const MenuItem &item, const QString &query, const QString &breadcrumb);

// Builds a single batched bash script to evaluate all non-internal when/checked/disabled guards.
QString buildGuardScript(const QVector<MenuItem> &items);

// Parses "<id>\t<w|c|d>\t<0|1>" lines produced by buildGuardScript.
GuardResults parseGuardOutput(const QString &stdoutText);

} // namespace CommandMenu
