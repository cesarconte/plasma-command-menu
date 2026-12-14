#include "menuparser.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSet>

namespace CommandMenu {

namespace {

QStringList normalizeStringList(const QJsonValue &val)
{
    QStringList out;
    if (val.isArray()) {
        const QJsonArray arr = val.toArray();
        for (const QJsonValue &v : arr) {
            const QString s = v.toString().trimmed();
            if (!s.isEmpty()) {
                out.append(s);
            }
        }
    } else if (val.isString()) {
        const QString s = val.toString().trimmed();
        if (!s.isEmpty()) {
            out.append(s);
        }
    }
    return out;
}

QString inferParent(const QString &id, const QJsonObject &obj)
{
    if (id == QStringLiteral("root")) {
        return QString();
    }
    if (obj.contains(QStringLiteral("parent")) && obj.value(QStringLiteral("parent")).isString()) {
        return obj.value(QStringLiteral("parent")).toString();
    }
    const int dot = id.lastIndexOf(QLatin1Char('.'));
    return dot >= 0 ? id.left(dot) : QStringLiteral("root");
}

MenuItem parseEntry(const QString &id, const QJsonValue &rawVal)
{
    MenuItem item;
    item.id = id;
    if (rawVal.isNull()) {
        item.hidden = true;
        return item;
    }

    const QJsonObject obj = rawVal.toObject();
    item.parent = inferParent(id, obj);
    item.icon = obj.value(QStringLiteral("icon")).toString();
    item.iconName = obj.value(QStringLiteral("iconName")).toString();
    item.label = obj.value(QStringLiteral("label")).toString();
    if (item.label.isEmpty()) {
        item.label = id;
    }
    item.title = obj.value(QStringLiteral("title")).toString();
    item.target = obj.value(QStringLiteral("target")).toString();
    item.description = obj.value(QStringLiteral("description")).toString();
    item.action = obj.value(QStringLiteral("action")).toString();
    item.provider = obj.value(QStringLiteral("provider")).toString();
    item.aliases = normalizeStringList(obj.value(QStringLiteral("aliases")));
    item.searchTerms = normalizeStringList(obj.value(QStringLiteral("searchTerms")));
    item.when = obj.value(QStringLiteral("when")).toString();
    item.checked = obj.value(QStringLiteral("checked")).toString();
    item.disabled = obj.value(QStringLiteral("disabled")).toString();
    item.hidden = obj.value(QStringLiteral("hidden")).toBool(false);

    if (!item.action.isEmpty()) {
        item.kind = QStringLiteral("action");
    } else if (!item.target.isEmpty()) {
        item.kind = QStringLiteral("link");
    } else {
        item.kind = QStringLiteral("menu");
    }

    return item;
}

bool evaluateGuardExpr(const QString &expr,
                       const QHash<QString, bool> &shellMap,
                       const QHash<QString, bool> &internalFlags,
                       const QString &itemId,
                       bool defaultValue)
{
    if (expr.isEmpty()) {
        return defaultValue;
    }
    if (expr.startsWith(QStringLiteral("internal:"))) {
        const QString key = expr.mid(9);
        if (key.startsWith(QLatin1Char('!'))) {
            return !internalFlags.value(key.mid(1), false);
        }
        return internalFlags.value(key, false);
    }
    return shellMap.value(itemId, defaultValue);
}

QString bashSingleQuote(const QString &s)
{
    QString quoted = s;
    quoted.replace(QLatin1Char('\''), QStringLiteral("'\"'\"'"));
    return QLatin1Char('\'') + quoted + QLatin1Char('\'');
}

QStringList splitSearchTokens(const QString &normalizedText)
{
    static const QRegularExpression nonAlnum(QStringLiteral("[^a-z0-9]+"));
    return normalizedText.split(nonAlnum, Qt::SkipEmptyParts);
}

} // namespace

QString stripJsonc(const QString &raw)
{
    QString noComments;
    noComments.reserve(raw.size());

    bool inString = false;
    bool escaped = false;
    const int len = raw.size();

    for (int i = 0; i < len; ++i) {
        const QChar c = raw.at(i);

        if (inString) {
            noComments.append(c);
            if (escaped) {
                escaped = false;
            } else if (c == QLatin1Char('\\')) {
                escaped = true;
            } else if (c == QLatin1Char('"')) {
                inString = false;
            }
            continue;
        }

        if (c == QLatin1Char('"')) {
            inString = true;
            noComments.append(c);
            continue;
        }

        // Line comment //
        if (c == QLatin1Char('/') && i + 1 < len && raw.at(i + 1) == QLatin1Char('/')) {
            i += 2;
            while (i < len && raw.at(i) != QLatin1Char('\n')) {
                ++i;
            }
            if (i < len) {
                noComments.append(QLatin1Char('\n'));
            }
            continue;
        }

        // Block comment /* ... */
        if (c == QLatin1Char('/') && i + 1 < len && raw.at(i + 1) == QLatin1Char('*')) {
            i += 2;
            while (i + 1 < len && !(raw.at(i) == QLatin1Char('*') && raw.at(i + 1) == QLatin1Char('/'))) {
                if (raw.at(i) == QLatin1Char('\n')) {
                    noComments.append(QLatin1Char('\n'));
                }
                ++i;
            }
            ++i; // skip '/'
            continue;
        }

        noComments.append(c);
    }

    // Second pass: remove trailing commas before '}' or ']' outside string literals.
    QString out;
    out.reserve(noComments.size());
    inString = false;
    escaped = false;
    const int nLen = noComments.size();

    for (int i = 0; i < nLen; ++i) {
        const QChar c = noComments.at(i);
        if (inString) {
            out.append(c);
            if (escaped) {
                escaped = false;
            } else if (c == QLatin1Char('\\')) {
                escaped = true;
            } else if (c == QLatin1Char('"')) {
                inString = false;
            }
            continue;
        }

        if (c == QLatin1Char('"')) {
            inString = true;
            out.append(c);
            continue;
        }

        if (c == QLatin1Char(',')) {
            int j = i + 1;
            while (j < nLen && noComments.at(j).isSpace()) {
                ++j;
            }
            if (j < nLen && (noComments.at(j) == QLatin1Char('}') || noComments.at(j) == QLatin1Char(']'))) {
                continue;
            }
        }

        out.append(c);
    }

    return out;
}

std::optional<QVector<MenuItem>> parseMenuJsonc(const QString &raw)
{
    const QString stripped = stripJsonc(raw).trimmed();
    if (stripped.isEmpty()) {
        return QVector<MenuItem>{};
    }

    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(stripped.toUtf8(), &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        return std::nullopt;
    }

    QJsonObject source = doc.object();
    if (source.contains(QStringLiteral("items")) && source.value(QStringLiteral("items")).isObject()) {
        source = source.value(QStringLiteral("items")).toObject();
    }

    // QJsonObject sorts keys alphabetically, so scan top-level property insertion order
    // from stripped JSON text to preserve intentional menu ordering (matching JS JSON.parse).
    QVector<MenuItem> items;
    QSet<QString> seen;

    // Extract keys in document order by scanning top-level object keys.
    int depth = 0;
    bool inStr = false;
    bool esc = false;
    QString currentStr;
    QStringList orderedKeys;
    const int sLen = stripped.size();

    for (int i = 0; i < sLen; ++i) {
        const QChar c = stripped.at(i);
        if (inStr) {
            if (esc) {
                currentStr.append(c);
                esc = false;
            } else if (c == QLatin1Char('\\')) {
                currentStr.append(c);
                esc = true;
            } else if (c == QLatin1Char('"')) {
                inStr = false;
                if (depth == 1) {
                    int k = i + 1;
                    while (k < sLen && stripped.at(k).isSpace()) {
                        ++k;
                    }
                    if (k < sLen && stripped.at(k) == QLatin1Char(':')) {
                        const QByteArray unescaped = QString(QLatin1Char('"') + currentStr + QLatin1Char('"')).toUtf8();
                        const QJsonDocument kDoc = QJsonDocument::fromJson(QByteArray("[") + unescaped + QByteArray("]"));
                        const QString key = kDoc.isArray() && !kDoc.array().isEmpty()
                            ? kDoc.array().at(0).toString()
                            : currentStr;
                        if (key != QStringLiteral("items") && source.contains(key) && !seen.contains(key)) {
                            orderedKeys.append(key);
                            seen.insert(key);
                        }
                    }
                }
            } else {
                currentStr.append(c);
            }
            continue;
        }

        if (c == QLatin1Char('"')) {
            inStr = true;
            currentStr.clear();
        } else if (c == QLatin1Char('{') || c == QLatin1Char('[')) {
            ++depth;
        } else if (c == QLatin1Char('}') || c == QLatin1Char(']')) {
            --depth;
        }
    }

    for (const QString &key : source.keys()) {
        if (!seen.contains(key)) {
            orderedKeys.append(key);
        }
    }

    for (const QString &id : orderedKeys) {
        const QJsonValue val = source.value(id);
        if (!val.isObject() && !val.isNull()) {
            continue;
        }
        items.append(parseEntry(id, val));
    }

    return items;
}

MenuTree mergeMenuSources(const QVector<MenuItem> &defaults,
                          const QVector<MenuItem> &userItems,
                          const QString &rootLabel)
{
    MenuTree tree;

    auto applyList = [&tree](const QVector<MenuItem> &list) {
        for (const MenuItem &entry : list) {
            if (entry.id.isEmpty()) {
                continue;
            }
            if (entry.hidden) {
                tree.items.remove(entry.id);
                tree.itemOrder.removeAll(entry.id);
                continue;
            }
            if (!tree.items.contains(entry.id)) {
                tree.itemOrder.append(entry.id);
                tree.items.insert(entry.id, entry);
            } else {
                MenuItem merged = tree.items.value(entry.id);
                if (!entry.parent.isEmpty()) merged.parent = entry.parent;
                if (!entry.kind.isEmpty()) merged.kind = entry.kind;
                if (!entry.icon.isEmpty()) merged.icon = entry.icon;
                if (!entry.iconName.isEmpty()) merged.iconName = entry.iconName;
                if (!entry.label.isEmpty() && entry.label != entry.id) merged.label = entry.label;
                if (!entry.title.isEmpty()) merged.title = entry.title;
                if (!entry.target.isEmpty()) merged.target = entry.target;
                if (!entry.description.isEmpty()) merged.description = entry.description;
                if (!entry.action.isEmpty()) merged.action = entry.action;
                if (!entry.provider.isEmpty()) merged.provider = entry.provider;
                if (!entry.aliases.isEmpty()) merged.aliases = entry.aliases;
                if (!entry.searchTerms.isEmpty()) merged.searchTerms = entry.searchTerms;
                if (!entry.when.isEmpty()) merged.when = entry.when;
                if (!entry.checked.isEmpty()) merged.checked = entry.checked;
                if (!entry.disabled.isEmpty()) merged.disabled = entry.disabled;
                merged.hidden = false;
                tree.items.insert(entry.id, merged);
            }
        }
    };

    applyList(defaults);
    applyList(userItems);

    if (!tree.items.contains(QStringLiteral("root"))) {
        MenuItem root;
        root.id = QStringLiteral("root");
        root.kind = QStringLiteral("menu");
        root.label = rootLabel.isEmpty() ? QStringLiteral("Ir…") : rootLabel;
        root.title = root.label;
        tree.items.insert(root.id, root);
        tree.itemOrder.prepend(root.id);
    }

    for (int i = 0; i < tree.itemOrder.size(); ++i) {
        const QString &id = tree.itemOrder.at(i);
        if (tree.items.contains(id)) {
            tree.items[id].order = i;
        }
    }

    return tree;
}

MenuTree swapProviderRows(const MenuTree &tree,
                          const QString &menuId,
                          const QVector<MenuItem> &providerRows)
{
    MenuTree next;
    for (const QString &id : tree.itemOrder) {
        const MenuItem entry = tree.items.value(id);
        if (entry.parent == menuId && id.startsWith(menuId + QStringLiteral(".__p_"))) {
            continue;
        }
        next.itemOrder.append(id);
        next.items.insert(id, entry);
    }

    for (int i = 0; i < providerRows.size(); ++i) {
        MenuItem row = providerRows.at(i);
        if (row.id.isEmpty()) {
            row.id = menuId + QStringLiteral(".__p_") + QString::number(i);
        }
        row.parent = menuId;
        if (row.kind.isEmpty()) {
            row.kind = row.action.isEmpty() ? QStringLiteral("menu") : QStringLiteral("action");
        }
        if (!next.items.contains(row.id)) {
            next.itemOrder.append(row.id);
        }
        next.items.insert(row.id, row);
    }

    for (int i = 0; i < next.itemOrder.size(); ++i) {
        const QString &id = next.itemOrder.at(i);
        next.items[id].order = i;
    }

    return next;
}

bool isVisible(const MenuItem &item,
               const GuardResults &guards,
               const QHash<QString, bool> &internalFlags)
{
    if (item.hidden) {
        return false;
    }
    return evaluateGuardExpr(item.when, guards.whenResults, internalFlags, item.id, true);
}

bool isChecked(const MenuItem &item,
               const GuardResults &guards,
               const QHash<QString, bool> &internalFlags)
{
    return evaluateGuardExpr(item.checked, guards.checkedResults, internalFlags, item.id, false);
}

bool isDisabled(const MenuItem &item,
                const GuardResults &guards,
                const QHash<QString, bool> &internalFlags)
{
    return evaluateGuardExpr(item.disabled, guards.disabledResults, internalFlags, item.id, false);
}

QString breadcrumbFor(const MenuTree &tree, const QString &menuId)
{
    if (menuId.isEmpty() || menuId == QStringLiteral("root")) {
        return QString();
    }

    QStringList parts;
    QSet<QString> visited;
    QString current = menuId;

    while (!current.isEmpty() && current != QStringLiteral("root") && !visited.contains(current)) {
        visited.insert(current);
        if (!tree.items.contains(current)) {
            break;
        }
        const MenuItem &entry = tree.items.value(current);
        parts.prepend(entry.title.isEmpty() ? entry.label : entry.title);
        current = entry.parent;
    }

    return parts.join(QStringLiteral(" › "));
}

QString resolveRoute(const MenuTree &tree, const QString &route)
{
    const QString clean = route.trimmed();
    if (clean.isEmpty() || clean == QStringLiteral("root")) {
        return QStringLiteral("root");
    }
    if (tree.items.contains(clean)) {
        return clean;
    }
    const QString norm = normalizeSearch(clean);
    for (const QString &id : tree.itemOrder) {
        const MenuItem &entry = tree.items.value(id);
        if (normalizeSearch(entry.id) == norm || normalizeSearch(entry.label) == norm) {
            return id;
        }
        for (const QString &alias : entry.aliases) {
            if (normalizeSearch(alias) == norm) {
                return id;
            }
        }
    }
    return QStringLiteral("root");
}

QString normalizeSearch(const QString &text)
{
    QString decomposed = text.normalized(QString::NormalizationForm_D).toLower();
    QString out;
    out.reserve(decomposed.size());
    for (const QChar c : decomposed) {
        if (c.category() != QChar::Mark_NonSpacing) {
            out.append(c);
        }
    }
    return out.trimmed();
}

int scoreMatch(const MenuItem &item, const QString &query, const QString &breadcrumb)
{
    const QString q = normalizeSearch(query);
    if (q.isEmpty()) {
        return 0;
    }

    const QStringList queryWords = q.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
    if (queryWords.isEmpty()) {
        return 0;
    }

    const QString normLabel = normalizeSearch(item.label);
    const QString normDesc = normalizeSearch(item.description);
    const QString normPath = normalizeSearch(breadcrumb);

    QStringList allAliases;
    for (const QString &a : item.aliases) {
        allAliases.append(normalizeSearch(a));
    }
    for (const QString &t : item.searchTerms) {
        allAliases.append(normalizeSearch(t));
    }

    const QString combined = normLabel + QLatin1Char(' ') + allAliases.join(QLatin1Char(' '))
        + QLatin1Char(' ') + normDesc + QLatin1Char(' ') + normPath;

    // Require every query word to appear somewhere across label/aliases/terms/description/path.
    for (const QString &qw : queryWords) {
        if (!combined.contains(qw)) {
            return -1;
        }
    }

    if (normLabel == q) {
        return 1000;
    }
    if (normLabel.startsWith(q)) {
        return 900;
    }

    const QStringList labelWords = splitSearchTokens(normLabel);
    for (const QString &lw : labelWords) {
        if (lw.startsWith(q)) {
            return 800;
        }
    }

    if (normLabel.contains(q)) {
        return 700;
    }

    for (const QString &alias : allAliases) {
        if (alias == q) {
            return 650;
        }
        if (alias.startsWith(q)) {
            return 600;
        }
        if (alias.contains(q)) {
            return 550;
        }
    }

    if (normDesc.contains(q)) {
        return 400;
    }
    if (normPath.contains(q)) {
        return 300;
    }

    // Multi-word partial match across fields
    return 200;
}

QString buildGuardScript(const QVector<MenuItem> &items)
{
    QStringList checks;
    bool usesPacman = false;
    for (const MenuItem &item : items) {
        auto addExpr = [&checks, &item, &usesPacman](const QString &kind, const QString &expr) {
            if (expr.isEmpty() || expr.startsWith(QStringLiteral("internal:"))) {
                return;
            }
            if (expr.contains(QStringLiteral("pacman"))) {
                usesPacman = true;
            }
            checks.append(QStringLiteral("if eval %1 >/dev/null 2>&1; then printf '%s\\t%s\\t1\\n' %2 %3; else printf '%s\\t%s\\t0\\n' %2 %3; fi")
                              .arg(bashSingleQuote(expr),
                                   bashSingleQuote(item.id),
                                   bashSingleQuote(kind)));
        };

        addExpr(QStringLiteral("w"), item.when);
        addExpr(QStringLiteral("c"), item.checked);
        addExpr(QStringLiteral("d"), item.disabled);
    }

    if (checks.isEmpty()) {
        return QString();
    }

    QString header = QStringLiteral("# shell portable (bash/zsh): eval + printf\n");
    if (usesPacman) {
        header += QStringLiteral(
            "__cm_pacman_db=\"\"\n"
            "__cm_pacman_loaded=0\n"
            "__cm_pacman_rc=0\n"
            "pacman() {\n"
            "  if [[ $1 == -Qq ]]; then\n"
            "    if (( ! __cm_pacman_loaded )); then\n"
            "      local __out\n"
            "      __out=$(command pacman -Qq 2>/dev/null)\n"
            "      __cm_pacman_rc=$?\n"
            "      __cm_pacman_db=$'\\n'\"$__out\"$'\\n'\n"
            "      __cm_pacman_loaded=1\n"
            "    fi\n"
            "    (( __cm_pacman_rc == 0 )) || return $__cm_pacman_rc\n"
            "    shift\n"
            "    if (( $# == 0 )); then\n"
            "      if [[ $__cm_pacman_db != $'\\n\\n' ]]; then\n"
            "        printf '%s' \"${__cm_pacman_db#$'\\n'}\"\n"
            "      fi\n"
            "      return 0\n"
            "    fi\n"
            "    local __p\n"
            "    for __p in \"$@\"; do\n"
            "      [[ $__cm_pacman_db == *$'\\n'\"$__p\"$'\\n'* ]] || return 1\n"
            "    done\n"
            "    return 0\n"
            "  fi\n"
            "  command pacman \"$@\"\n"
            "}\n");
    }

    return header + checks.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

GuardResults parseGuardOutput(const QString &stdoutText)
{
    GuardResults results;
    const QStringList lines = stdoutText.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        const QStringList parts = line.split(QLatin1Char('\t'));
        if (parts.size() != 3) {
            continue;
        }
        const QString &id = parts.at(0);
        const QString &kind = parts.at(1);
        const bool val = (parts.at(2).trimmed() == QStringLiteral("1"));

        if (kind == QStringLiteral("w")) {
            results.whenResults.insert(id, val);
        } else if (kind == QStringLiteral("c")) {
            results.checkedResults.insert(id, val);
        } else if (kind == QStringLiteral("d")) {
            results.disabledResults.insert(id, val);
        }
    }
    return results;
}

} // namespace CommandMenu
