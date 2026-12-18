#include "menubackend.h"
#include "providerslogic.h"

#include <KApplicationTrader>
#include <KConfig>
#include <KConfigGroup>
#include <KIO/ApplicationLauncherJob>
#include <KService>
#include <KServiceGroup>
#include <KSycoca>

#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDBusReply>
#include <QDBusVariant>
#include <QDesktopServices>
#include <QDir>
#include <QFontDatabase>
#include <QProcessEnvironment>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QSysInfo>
#include <QUrl>

#include <algorithm>

namespace CommandMenu {

namespace {

QString stripFileScheme(const QString &pathOrUrl)
{
    if (pathOrUrl.startsWith(QStringLiteral("file://"))) {
        return QUrl(pathOrUrl).toLocalFile();
    }
    return pathOrUrl;
}

// Shell del usuario ($SHELL; zsh en este equipo) en lugar de fijar bash:
// las acciones y guardas de menu.jsonc están escritas en sintaxis portable.
QString userShell()
{
    const QString shell = QProcessEnvironment::systemEnvironment().value(QStringLiteral("SHELL"));
    return shell.isEmpty() ? QStringLiteral("/bin/bash") : shell;
}

QString readTextFile(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString();
    }
    return QString::fromUtf8(file.readAll());
}

DesktopAppInfo toDesktopAppInfo(const KService::Ptr &svc)
{
    DesktopAppInfo info;
    info.name = svc->name();
    info.genericName = svc->genericName();
    info.untranslatedGenericName = svc->untranslatedGenericName();
    info.comment = svc->comment();
    info.icon = svc->icon();
    info.desktopEntryName = svc->desktopEntryName();
    info.storageId = svc->storageId();
    info.entryPath = svc->entryPath();
    info.keywords = svc->keywords();
    info.isApplication = svc->isApplication();
    info.noDisplay = svc->noDisplay();
    info.showInCurrentDesktop = svc->showInCurrentDesktop();
    return info;
}

void collectAppsFromServiceGroup(const KServiceGroup::Ptr &group, QVector<DesktopAppInfo> &out)
{
    if (!group || !group->isValid() || group->noDisplay()) {
        return;
    }

    for (const KSycocaEntry::Ptr &entry : group->entries(true, true)) {
        if (!entry) {
            continue;
        }
        if (entry->isType(KST_KServiceGroup)) {
            auto subGroup = KServiceGroup::Ptr(static_cast<KServiceGroup *>(entry.data()));
            collectAppsFromServiceGroup(subGroup, out);
        } else if (entry->isType(KST_KService)) {
            auto service = KService::Ptr(static_cast<KService *>(entry.data()));
            if (service && service->isValid()) {
                out.append(toDesktopAppInfo(service));
            }
        }
    }
}

} // namespace

MenuBackend::MenuBackend(QObject *parent)
    : QObject(parent)
    , m_model(new MenuListModel(this))
    , m_glyphFontFamily(selectGlyphFontFamily(QFontDatabase::families()))
{
    const QString configRoot = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
    m_userMenuPath = configRoot + QStringLiteral("/plasma-command-menu/menu.jsonc");

    connect(&m_watcher, &QFileSystemWatcher::fileChanged, this, [this]() {
        setupWatcher();
        reloadAll();
    });
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, [this]() {
        setupWatcher();
        reloadAll();
    });

    setupWatcher();

    m_shutdownStatusTimer.setInterval(30000);
    connect(&m_shutdownStatusTimer, &QTimer::timeout, this, &MenuBackend::refreshScheduledShutdown);
    m_shutdownStatusTimer.start();
    refreshScheduledShutdown();
    refreshInternalStates();
    connect(KSycoca::self(), &KSycoca::databaseChanged, this, &MenuBackend::handleSycocaChanged);

    QDBusConnection bus = QDBusConnection::sessionBus();
    if (bus.isConnected()) {
        bus.registerService(QStringLiteral("org.cesar.commandmenu"));
        bus.registerObject(QStringLiteral("/Menu"), this, QDBusConnection::ExportScriptableSlots);
    }
}

MenuBackend::~MenuBackend()
{
    auto stopProc = [](QProcess *&proc) {
        if (proc) {
            proc->disconnect();
            if (proc->state() != QProcess::NotRunning) {
                proc->kill();
                proc->waitForFinished(500);
            }
            delete proc;
            proc = nullptr;
        }
    };
    stopProc(m_guardProc);
    stopProc(m_providerProc);

    QDBusConnection bus = QDBusConnection::sessionBus();
    if (bus.isConnected()) {
        bus.unregisterObject(QStringLiteral("/Menu"));
    }
    if (m_stayAwakeCookie != 0) {
        QDBusInterface iface(QStringLiteral("org.freedesktop.ScreenSaver"),
                             QStringLiteral("/ScreenSaver"),
                             QStringLiteral("org.freedesktop.ScreenSaver"),
                             QDBusConnection::sessionBus());
        if (iface.isValid()) {
            iface.call(QStringLiteral("UnInhibit"), m_stayAwakeCookie);
        }
    }
    if (m_dndCookie != 0) {
        QDBusInterface iface(QStringLiteral("org.freedesktop.Notifications"),
                             QStringLiteral("/org/freedesktop/Notifications"),
                             QStringLiteral("org.freedesktop.Notifications"),
                             QDBusConnection::sessionBus());
        if (iface.isValid()) {
            iface.call(QStringLiteral("UnInhibit"), m_dndCookie);
        }
    }
}

void MenuBackend::setupWatcher()
{
    const QString userDir = QFileInfo(m_userMenuPath).absolutePath();
    if (QDir().exists(userDir) && !m_watcher.directories().contains(userDir)) {
        m_watcher.addPath(userDir);
    }
    if (QFileInfo::exists(m_userMenuPath) && !m_watcher.files().contains(m_userMenuPath)) {
        m_watcher.addPath(m_userMenuPath);
    }
    if (!m_defaultMenuPath.isEmpty() && QFileInfo::exists(m_defaultMenuPath)
        && !m_watcher.files().contains(m_defaultMenuPath)) {
        m_watcher.addPath(m_defaultMenuPath);
    }
}

void MenuBackend::setDefaultMenuPath(const QString &path)
{
    const QString local = stripFileScheme(path);
    if (m_defaultMenuPath == local) {
        return;
    }
    m_defaultMenuPath = local;
    Q_EMIT defaultMenuPathChanged();
    setupWatcher();
    reloadAll();
}

void MenuBackend::setFilterText(const QString &text)
{
    if (m_filterText == text) {
        return;
    }
    m_filterText = text;
    Q_EMIT filterTextChanged();

    if (!m_filterText.trimmed().isEmpty()) {
        loadProvidersForSearch();
    } else {
        ensureProviderLoaded(m_activeMenu);
    }
    rebuildDisplayRows();
}

void MenuBackend::setSelectedIndex(int index)
{
    const int count = m_model->count();
    int clamped = count > 0 ? std::clamp(index, 0, count - 1) : 0;
    if (m_selectedIndex == clamped) {
        return;
    }
    m_selectedIndex = clamped;
    Q_EMIT selectedIndexChanged();
}

void MenuBackend::openMenu(const QString &route)
{
    refreshScheduledShutdown();
    if (m_defaultItems.isEmpty() && !m_defaultMenuPath.isEmpty()) {
        loadMenuFiles();
        rebuildTree();
    }

    refreshInternalStates();
    m_providersLoaded.clear();
    m_providerQueue.clear();
    rebuildTree();

    const QString resolved = resolveRoute(m_tree, route);
    m_navStack.clear();
    if (resolved != QStringLiteral("root")) {
        QString cur = m_tree.items.value(resolved).parent;
        QStringList chain;
        while (!cur.isEmpty() && cur != QStringLiteral("root")) {
            chain.prepend(cur);
            cur = m_tree.items.value(cur).parent;
        }
        chain.prepend(QStringLiteral("root"));
        m_navStack = chain;
    }

    if (m_activeMenu != resolved) {
        m_activeMenu = resolved;
        Q_EMIT activeMenuChanged();
    }
    Q_EMIT canGoBackChanged();

    if (!m_filterText.isEmpty()) {
        m_filterText.clear();
        Q_EMIT filterTextChanged();
    }

    updateActiveHeader();
    ensureProviderLoaded(m_activeMenu);
    rebuildDisplayRows();
    runGuardsAsync();
}

void MenuBackend::reloadAll()
{
    m_providersLoaded.clear();
    m_providerQueue.clear();
    loadMenuFiles();
    rebuildTree();
    refreshInternalStates();
    updateActiveHeader();
    if (!m_filterText.trimmed().isEmpty()) {
        loadProvidersForSearch();
    } else {
        ensureProviderLoaded(m_activeMenu);
    }
    rebuildDisplayRows();
    runGuardsAsync();
}

void MenuBackend::loadMenuFiles()
{
    if (!m_defaultMenuPath.isEmpty()) {
        const QString rawDefault = readTextFile(m_defaultMenuPath);
        const auto parsed = parseMenuJsonc(rawDefault);
        if (parsed.has_value() && !parsed->isEmpty()) {
            m_defaultItems = *parsed;
        }
    }

    const QString rawUser = readTextFile(m_userMenuPath);
    if (rawUser.trimmed().isEmpty()) {
        m_userItems.clear();
    } else {
        const auto parsedUser = parseMenuJsonc(rawUser);
        if (parsedUser.has_value()) {
            m_userItems = *parsedUser;
        }
    }
}

void MenuBackend::rebuildTree()
{
    m_tree = mergeMenuSources(m_defaultItems, m_userItems, QStringLiteral("Ir…"));
}

void MenuBackend::updateActiveHeader()
{
    QString title = QStringLiteral("Ir…");
    if (m_activeMenu != QStringLiteral("root") && m_tree.items.contains(m_activeMenu)) {
        const MenuItem &entry = m_tree.items.value(m_activeMenu);
        title = entry.title.isEmpty() ? entry.label : entry.title;
    }
    if (m_activeTitle != title) {
        m_activeTitle = title;
        Q_EMIT activeTitleChanged();
    }

    const QString crumb = breadcrumbFor(m_tree, m_activeMenu);
    if (m_breadcrumb != crumb) {
        m_breadcrumb = crumb;
        Q_EMIT breadcrumbChanged();
    }
}

QHash<QString, bool> MenuBackend::internalFlagsMap() const
{
    return {
        {QStringLiteral("dnd"), m_dndActive},
        {QStringLiteral("stay-awake"), m_stayAwakeCookie != 0},
        {QStringLiteral("nightlight"), m_nightLightActive},
        {QStringLiteral("animations"), m_animationsEnabled},
        {QStringLiteral("can-hibernate"), m_canHibernate},
    };
}

void MenuBackend::refreshInternalStates()
{
    // Night Light active state from kwinrc
    {
        KConfig kwinCfg(QStringLiteral("kwinrc"), KConfig::SimpleConfig);
        KConfigGroup nightGroup(&kwinCfg, QStringLiteral("NightColor"));
        m_nightLightActive = nightGroup.readEntry(QStringLiteral("Active"), true);
    }

    // KWin animations factor from kdeglobals
    {
        KConfig globalsCfg(QStringLiteral("kdeglobals"), KConfig::SimpleConfig);
        KConfigGroup kdeGroup(&globalsCfg, QStringLiteral("KDE"));
        const double factor = kdeGroup.readEntry(QStringLiteral("AnimationDurationFactor"), 1.0);
        m_animationsEnabled = factor > 0.0;
    }

    // DND state via org.freedesktop.Notifications.Inhibited
    if (m_dndCookie != 0) {
        m_dndActive = true;
    } else {
        QDBusMessage msg = QDBusMessage::createMethodCall(
            QStringLiteral("org.freedesktop.Notifications"),
            QStringLiteral("/org/freedesktop/Notifications"),
            QStringLiteral("org.freedesktop.DBus.Properties"),
            QStringLiteral("Get"));
        msg << QStringLiteral("org.freedesktop.Notifications") << QStringLiteral("Inhibited");
        QDBusReply<QDBusVariant> reply = QDBusConnection::sessionBus().call(msg, QDBus::Block, 300);
        m_dndActive = reply.isValid() ? reply.value().variant().toBool() : false;
    }

    // Hibernation capability
    {
        QDBusInterface pm(QStringLiteral("org.freedesktop.PowerManagement.Inhibit"),
                          QStringLiteral("/org/freedesktop/PowerManagement/Inhibit"),
                          QStringLiteral("org.freedesktop.PowerManagement"),
                          QDBusConnection::sessionBus());
        if (pm.isValid()) {
            QDBusReply<bool> reply = pm.call(QStringLiteral("CanHibernate"));
            m_canHibernate = reply.isValid() && reply.value();
        } else {
            m_canHibernate = false;
        }
    }

    Q_EMIT internalStatesChanged();
}

void MenuBackend::refreshScheduledShutdown()
{
    if (m_shutdownStatusProc && m_shutdownStatusProc->state() != QProcess::NotRunning) {
        return;
    }

    auto *proc = new QProcess(this);
    m_shutdownStatusProc = proc;
    QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
    environment.insert(QStringLiteral("LC_ALL"), QStringLiteral("C"));
    proc->setProcessEnvironment(environment);
    connect(proc, &QProcess::finished, this, [this, proc](int exitCode, QProcess::ExitStatus exitStatus) {
        const QString output = QString::fromUtf8(proc->readAllStandardOutput()).trimmed();
        QString text;
        if (exitStatus == QProcess::NormalExit && exitCode == 0) {
            for (const QString &line : output.split(QLatin1Char('\n'))) {
                const QString candidate = line.trimmed();
                if (candidate.startsWith(QStringLiteral("Shutdown scheduled for "))) {
                    text = candidate;
                    break;
                }
            }
        }
        if (m_shutdownStatusProc == proc) {
            m_shutdownStatusProc = nullptr;
        }
        proc->deleteLater();
        if (text != m_scheduledShutdownText) {
            m_scheduledShutdownText = text;
            Q_EMIT scheduledShutdownChanged();
        }
    });
    proc->start(QStringLiteral("systemctl"), {QStringLiteral("poweroff"), QStringLiteral("--when=show")});
}

void MenuBackend::rebuildDisplayRows()
{
    const QHash<QString, bool> flags = internalFlagsMap();
    const QString query = m_filterText.trimmed();

    QHash<QString, bool> hasVisibleChildren;
    for (const QString &id : m_tree.itemOrder) {
        if (id == QStringLiteral("root")) {
            continue;
        }
        const MenuItem &entry = m_tree.items.value(id);
        if (!entry.parent.isEmpty() && isVisible(entry, m_guards, flags)) {
            hasVisibleChildren.insert(entry.parent, true);
        }
    }

    QVector<DisplayRow> rows;

    if (query.isEmpty()) {
        for (const QString &id : m_tree.itemOrder) {
            if (id == QStringLiteral("root")) {
                continue;
            }
            const MenuItem &entry = m_tree.items.value(id);
            if (entry.parent != m_activeMenu || !isVisible(entry, m_guards, flags)) {
                continue;
            }
            DisplayRow row;
            row.id = entry.id;
            row.label = entry.label;
            row.icon = entry.icon;
            row.iconName = entry.iconName;
            row.kind = entry.kind;
            row.description = entry.description;
            row.checked = isChecked(entry, m_guards, flags);
            row.disabled = isDisabled(entry, m_guards, flags);
            row.hasChildren = (entry.kind == QStringLiteral("menu"))
                && (hasVisibleChildren.value(entry.id, false) || !entry.provider.isEmpty());
            row.action = entry.action;
            row.target = entry.target;
            rows.append(row);
        }
    } else {
        struct ScoredRow {
            int score = 0;
            int order = 0;
            DisplayRow row;
        };
        QVector<ScoredRow> scored;

        for (const QString &id : m_tree.itemOrder) {
            if (id == QStringLiteral("root")) {
                continue;
            }
            const MenuItem &entry = m_tree.items.value(id);
            if (!isVisible(entry, m_guards, flags)) {
                continue;
            }
            // Verify ancestors are visible so hidden submenus don't leak into global search
            bool ancestorsVisible = true;
            QString anc = entry.parent;
            while (!anc.isEmpty() && anc != QStringLiteral("root")) {
                if (!m_tree.items.contains(anc) || !isVisible(m_tree.items.value(anc), m_guards, flags)) {
                    ancestorsVisible = false;
                    break;
                }
                anc = m_tree.items.value(anc).parent;
            }
            if (!ancestorsVisible) {
                continue;
            }

            const QString crumb = breadcrumbFor(m_tree, entry.parent);
            const int score = scoreMatch(entry, query, crumb);
            if (score < 0) {
                continue;
            }

            DisplayRow row;
            row.id = entry.id;
            row.label = entry.label;
            row.icon = entry.icon;
            row.iconName = entry.iconName;
            row.kind = entry.kind;
            row.description = entry.description;
            row.pathHint = crumb;
            row.checked = isChecked(entry, m_guards, flags);
            row.disabled = isDisabled(entry, m_guards, flags);
            row.hasChildren = (entry.kind == QStringLiteral("menu"))
                && (hasVisibleChildren.value(entry.id, false) || !entry.provider.isEmpty());
            row.action = entry.action;
            row.target = entry.target;
            scored.append({score, entry.order, row});
        }

        std::sort(scored.begin(), scored.end(), [](const ScoredRow &a, const ScoredRow &b) {
            if (a.score != b.score) {
                return a.score > b.score;
            }
            return a.order < b.order;
        });

        rows.reserve(scored.size());
        for (const ScoredRow &s : scored) {
            rows.append(s.row);
        }
    }

    m_model->setRows(std::move(rows));
    m_selectedIndex = 0;
    Q_EMIT selectedIndexChanged();
}

void MenuBackend::runGuardsAsync()
{
    if (m_guardProc) {
        m_guardProc->disconnect(this);
        m_guardProc->kill();
        m_guardProc->deleteLater();
        m_guardProc = nullptr;
    }

    QVector<MenuItem> allItems;
    allItems.reserve(m_tree.itemOrder.size());
    for (const QString &id : m_tree.itemOrder) {
        allItems.append(m_tree.items.value(id));
    }

    const QString script = buildGuardScript(allItems);
    if (script.isEmpty()) {
        return;
    }

    m_guardProc = new QProcess(this);
    connect(m_guardProc, &QProcess::finished, this, [this](int, QProcess::ExitStatus) {
        if (!m_guardProc) {
            return;
        }
        const QString out = QString::fromUtf8(m_guardProc->readAllStandardOutput());
        m_guards = parseGuardOutput(out);
        m_guardProc->deleteLater();
        m_guardProc = nullptr;
        rebuildDisplayRows();
    });
    m_guardProc->start(userShell(), {QStringLiteral("-c"), script});
}

void MenuBackend::ensureProviderLoaded(const QString &menuId)
{
    if (!m_tree.items.contains(menuId)) {
        return;
    }
    const MenuItem &entry = m_tree.items.value(menuId);
    if (entry.provider.isEmpty() || m_providersLoaded.contains(menuId)) {
        return;
    }

    if (entry.provider == QStringLiteral("apps")) {
        m_providersLoaded.insert(menuId);
        loadAppsProvider(menuId);
        return;
    }

    if (!m_providerQueue.contains(menuId)) {
        m_providerQueue.append(menuId);
    }
    startNextProvider();
}

void MenuBackend::loadProvidersForSearch()
{
    const QStringList itemOrder = m_tree.itemOrder;
    for (const QString &id : itemOrder) {
        const MenuItem entry = m_tree.items.value(id);
        if (!entry.provider.isEmpty() && !m_providersLoaded.contains(id)) {
            if (entry.provider == QStringLiteral("apps")) {
                m_providersLoaded.insert(id);
                loadAppsProvider(id);
            } else if (!m_providerQueue.contains(id)) {
                m_providerQueue.append(id);
            }
        }
    }
    startNextProvider();
}

void MenuBackend::loadAppsProvider(const QString &menuId)
{
    KSycoca::self()->ensureCacheValid();

    QVector<DesktopAppInfo> rawApps;
    if (const KServiceGroup::Ptr root = KServiceGroup::root(); root && root->isValid()) {
        collectAppsFromServiceGroup(root, rawApps);
    }

    if (rawApps.isEmpty()) {
        const KService::List services = KApplicationTrader::query([](const KService::Ptr &service) {
            return service && service->isValid() && service->isApplication()
                && !service->noDisplay() && service->showInCurrentDesktop();
        });
        rawApps.reserve(services.size());
        for (const KService::Ptr &svc : services) {
            rawApps.append(toDesktopAppInfo(svc));
        }
    }

    const QVector<MenuItem> appRows = buildAppMenuItems(menuId, rawApps);
    m_tree = swapProviderRows(m_tree, menuId, appRows);
}

void MenuBackend::handleSycocaChanged()
{
    const QStringList itemOrder = m_tree.itemOrder;
    bool needsRebuild = false;

    for (const QString &id : itemOrder) {
        const MenuItem entry = m_tree.items.value(id);
        if (entry.provider == QStringLiteral("apps")) {
            if (m_providersLoaded.contains(id) || !m_filterText.trimmed().isEmpty() || m_activeMenu == id) {
                m_providersLoaded.insert(id);
                loadAppsProvider(id);
                needsRebuild = true;
            }
        }
    }

    if (needsRebuild) {
        rebuildDisplayRows();
    }
}

void MenuBackend::startNextProvider()
{
    if (m_providerProc || m_providerQueue.isEmpty()) {
        if (!m_providerProc && m_loading) {
            m_loading = false;
            Q_EMIT loadingChanged();
        }
        return;
    }

    const QString menuId = m_providerQueue.takeFirst();
    if (!m_tree.items.contains(menuId) || m_providersLoaded.contains(menuId)) {
        startNextProvider();
        return;
    }

    const QString providerKey = m_tree.items.value(menuId).provider;
    m_providersLoaded.insert(menuId);

    QString cmd;
    if (providerKey == QStringLiteral("colorschemes")) {
        cmd = QStringLiteral("plasma-apply-colorscheme --list-schemes 2>/dev/null");
    } else if (providerKey == QStringLiteral("lookandfeel")) {
        cmd = QStringLiteral("plasma-apply-lookandfeel --list 2>/dev/null");
    } else if (providerKey == QStringLiteral("powerprofiles")) {
        cmd = QStringLiteral("powerprofilesctl list 2>/dev/null");
    } else if (providerKey == QStringLiteral("kernels")) {
        cmd = QStringLiteral("pacman -Q 2>/dev/null | grep -E '^linux'");
    } else if (providerKey == QStringLiteral("fonts")) {
        cmd = QStringLiteral("fc-list : family 2>/dev/null");
    } else {
        startNextProvider();
        return;
    }

    m_currentProviderMenuId = menuId;
    m_currentProviderKey = providerKey;
    if (!m_loading) {
        m_loading = true;
        Q_EMIT loadingChanged();
    }

    m_providerProc = new QProcess(this);
    connect(m_providerProc, &QProcess::finished, this, [this](int, QProcess::ExitStatus) {
        if (!m_providerProc) {
            return;
        }
        const QString stdoutText = QString::fromUtf8(m_providerProc->readAllStandardOutput());
        const QString menuIdDone = m_currentProviderMenuId;
        const QString keyDone = m_currentProviderKey;
        m_providerProc->deleteLater();
        m_providerProc = nullptr;

        QVector<ProviderOption> options;
        QString icon = QStringLiteral("󰒓");
        QString actionPrefix;

        if (keyDone == QStringLiteral("colorschemes")) {
            KConfig cfg(QStringLiteral("kdeglobals"), KConfig::SimpleConfig);
            const QString current = cfg.group(QStringLiteral("General")).readEntry(QStringLiteral("ColorScheme"), QString());
            options = parseColorSchemes(stdoutText, current);
            icon = QStringLiteral("󰏘");
            actionPrefix = QStringLiteral("plasma-apply-colorscheme ");
        } else if (keyDone == QStringLiteral("lookandfeel")) {
            KConfig cfg(QStringLiteral("kdeglobals"), KConfig::SimpleConfig);
            const QString current = cfg.group(QStringLiteral("KDE")).readEntry(QStringLiteral("LookAndFeelPackage"), QString());
            options = parseLookAndFeel(stdoutText, current);
            icon = QStringLiteral("󰸌");
            actionPrefix = QStringLiteral("plasma-apply-lookandfeel -a ");
        } else if (keyDone == QStringLiteral("powerprofiles")) {
            options = parsePowerProfiles(stdoutText);
            icon = QStringLiteral("󰓅");
            actionPrefix = QStringLiteral("powerprofilesctl set ");
        } else if (keyDone == QStringLiteral("kernels")) {
            options = parseInstalledKernels(stdoutText, QSysInfo::kernelVersion());
            icon = QStringLiteral("");
        } else if (keyDone == QStringLiteral("fonts")) {
            options = parseFontFamilies(stdoutText);
            icon = QStringLiteral("");
        }

        QVector<MenuItem> rows;
        rows.reserve(options.size());
        for (int i = 0; i < options.size(); ++i) {
            const ProviderOption &opt = options.at(i);
            MenuItem row;
            row.id = menuIdDone + QStringLiteral(".__p_") + QString::number(i);
            row.parent = menuIdDone;
            row.kind = QStringLiteral("action");
            row.icon = icon;
            row.label = opt.label;
            row.description = opt.description;
            if (opt.active) {
                row.checked = QStringLiteral("internal:true");
            }
            if (keyDone == QStringLiteral("kernels")) {
                row.action = QStringLiteral("konsole --hold -e %1 -lc 'uname -a; echo; pacman -Qi %2'").arg(userShell(), opt.id);
            } else if (keyDone == QStringLiteral("fonts")) {
                QString quoted = opt.id;
                quoted.replace(QLatin1Char('\''), QStringLiteral("'\"'\"'"));
                row.action = QStringLiteral("printf '%s' '%1' | wl-copy && notify-send 'Menú de comandos' 'Fuente copiada: %1'").arg(quoted);
            } else {
                QString quoted = opt.id;
                quoted.replace(QLatin1Char('\''), QStringLiteral("'\"'\"'"));
                row.action = actionPrefix + QLatin1Char('\'') + quoted + QLatin1Char('\'');
            }
            rows.append(row);
        }

        // Keep internal flag "true" for checked active provider options
        m_tree = swapProviderRows(m_tree, menuIdDone, rows);
        for (const MenuItem &r : rows) {
            if (!r.checked.isEmpty()) {
                m_guards.checkedResults.insert(r.id, true);
            }
        }

        if (m_providerQueue.isEmpty()) {
            m_loading = false;
            Q_EMIT loadingChanged();
        }
        rebuildDisplayRows();
        startNextProvider();
    });

    m_providerProc->start(userShell(), {QStringLiteral("-lc"), cmd});
}

void MenuBackend::activateRow(int index)
{
    const DisplayRow *row = m_model->rowAt(index);
    if (!row || row->disabled) {
        return;
    }

    if (row->kind == QStringLiteral("menu")) {
        m_navStack.append(m_activeMenu);
        m_activeMenu = row->id;
        Q_EMIT activeMenuChanged();
        Q_EMIT canGoBackChanged();

        if (!m_filterText.isEmpty()) {
            m_filterText.clear();
            Q_EMIT filterTextChanged();
        }

        updateActiveHeader();
        ensureProviderLoaded(m_activeMenu);
        rebuildDisplayRows();
        return;
    }

    if (row->kind == QStringLiteral("link") && !row->target.isEmpty()) {
        const QString targetRoute = resolveRoute(m_tree, row->target);
        m_navStack.append(m_activeMenu);
        m_activeMenu = targetRoute;
        Q_EMIT activeMenuChanged();
        Q_EMIT canGoBackChanged();
        if (!m_filterText.isEmpty()) {
            m_filterText.clear();
            Q_EMIT filterTextChanged();
        }
        updateActiveHeader();
        ensureProviderLoaded(m_activeMenu);
        rebuildDisplayRows();
        return;
    }

    if (!row->action.isEmpty()) {
        executeAction(row->action);
    }
}

bool MenuBackend::navigateBack()
{
    if (!m_filterText.isEmpty()) {
        m_filterText.clear();
        Q_EMIT filterTextChanged();
        ensureProviderLoaded(m_activeMenu);
        rebuildDisplayRows();
        return true;
    }

    if (m_navStack.isEmpty()) {
        return false;
    }

    m_activeMenu = m_navStack.takeLast();
    Q_EMIT activeMenuChanged();
    Q_EMIT canGoBackChanged();
    updateActiveHeader();
    ensureProviderLoaded(m_activeMenu);
    rebuildDisplayRows();
    return true;
}

void MenuBackend::moveSelection(int delta)
{
    const int count = m_model->count();
    if (count <= 0) {
        return;
    }
    int next = (m_selectedIndex + delta) % count;
    if (next < 0) {
        next += count;
    }
    setSelectedIndex(next);
}

void MenuBackend::runCommand(const QString &command)
{
    if (command.trimmed().isEmpty()) {
        return;
    }
    QProcess::startDetached(userShell(), {QStringLiteral("-lc"), command});
}

void MenuBackend::executeAction(const QString &action)
{
    if (action == QStringLiteral("internal:toggle-stay-awake")) {
        toggleStayAwake();
        Q_EMIT closeRequested();
        return;
    }
    if (action == QStringLiteral("internal:toggle-dnd")) {
        toggleDnd();
        Q_EMIT closeRequested();
        return;
    }
    if (action == QStringLiteral("internal:toggle-nightlight")) {
        toggleNightLight();
        Q_EMIT closeRequested();
        return;
    }
    if (action == QStringLiteral("internal:toggle-animations")) {
        toggleAnimations();
        Q_EMIT closeRequested();
        return;
    }
    if (action == QStringLiteral("internal:open-user-menu")) {
        openUserMenuConfig();
        Q_EMIT closeRequested();
        return;
    }
    if (action == QStringLiteral("internal:reload-menu")) {
        reloadAll();
        Q_EMIT closeRequested();
        return;
    }
    if (action.startsWith(QStringLiteral("internal:launch-app:"))) {
        launchDesktopApp(action.mid(20));
        Q_EMIT closeRequested();
        return;
    }

    runCommand(action);
    QTimer::singleShot(1500, this, &MenuBackend::refreshScheduledShutdown);
    Q_EMIT closeRequested();
}

void MenuBackend::toggleStayAwake()
{
    QDBusInterface iface(QStringLiteral("org.freedesktop.ScreenSaver"),
                         QStringLiteral("/ScreenSaver"),
                         QStringLiteral("org.freedesktop.ScreenSaver"),
                         QDBusConnection::sessionBus());
    if (!iface.isValid()) {
        return;
    }

    if (m_stayAwakeCookie == 0) {
        QDBusReply<uint> reply = iface.call(QStringLiteral("Inhibit"),
                                            QStringLiteral("Menú de comandos"),
                                            QStringLiteral("Mantener pantalla despierta"));
        if (reply.isValid()) {
            m_stayAwakeCookie = reply.value();
        }
    } else {
        iface.call(QStringLiteral("UnInhibit"), m_stayAwakeCookie);
        m_stayAwakeCookie = 0;
    }
    Q_EMIT internalStatesChanged();
    rebuildDisplayRows();
}

void MenuBackend::toggleDnd()
{
    QDBusInterface iface(QStringLiteral("org.freedesktop.Notifications"),
                         QStringLiteral("/org/freedesktop/Notifications"),
                         QStringLiteral("org.freedesktop.Notifications"),
                         QDBusConnection::sessionBus());
    if (!iface.isValid()) {
        return;
    }

    if (m_dndCookie == 0) {
        QDBusReply<uint> reply = iface.call(QStringLiteral("Inhibit"),
                                            QStringLiteral("org.cesar.commandmenu"),
                                            QStringLiteral("Modo No Molestar"),
                                            QVariantMap{});
        if (reply.isValid()) {
            m_dndCookie = reply.value();
            m_dndActive = true;
        }
    } else {
        iface.call(QStringLiteral("UnInhibit"), m_dndCookie);
        m_dndCookie = 0;
        m_dndActive = false;
    }
    Q_EMIT internalStatesChanged();
    rebuildDisplayRows();
}

void MenuBackend::toggleNightLight()
{
    KConfig kwinCfg(QStringLiteral("kwinrc"), KConfig::SimpleConfig);
    KConfigGroup nightGroup(&kwinCfg, QStringLiteral("NightColor"));
    const bool next = !nightGroup.readEntry(QStringLiteral("Active"), true);
    nightGroup.writeEntry(QStringLiteral("Active"), next);
    kwinCfg.sync();

    QDBusInterface kwin(QStringLiteral("org.kde.KWin"),
                        QStringLiteral("/KWin"),
                        QStringLiteral("org.kde.KWin"),
                        QDBusConnection::sessionBus());
    if (kwin.isValid()) {
        kwin.call(QStringLiteral("reconfigure"));
    }

    m_nightLightActive = next;
    Q_EMIT internalStatesChanged();
    rebuildDisplayRows();
}

void MenuBackend::toggleAnimations()
{
    KConfig globalsCfg(QStringLiteral("kdeglobals"), KConfig::SimpleConfig);
    KConfigGroup kdeGroup(&globalsCfg, QStringLiteral("KDE"));
    const double current = kdeGroup.readEntry(QStringLiteral("AnimationDurationFactor"), 1.0);
    const bool enableNext = (current <= 0.0);
    kdeGroup.writeEntry(QStringLiteral("AnimationDurationFactor"), enableNext ? 1.0 : 0.0);
    globalsCfg.sync();

    QDBusInterface kwin(QStringLiteral("org.kde.KWin"),
                        QStringLiteral("/KWin"),
                        QStringLiteral("org.kde.KWin"),
                        QDBusConnection::sessionBus());
    if (kwin.isValid()) {
        kwin.call(QStringLiteral("reconfigure"));
    }

    m_animationsEnabled = enableNext;
    Q_EMIT internalStatesChanged();
    rebuildDisplayRows();
}

void MenuBackend::launchDesktopApp(const QString &appRef)
{
    KService::Ptr service;
    if (!appRef.isEmpty()) {
        service = KService::serviceByDesktopPath(appRef);
    }
    if (!service || !service->isValid()) {
        service = KService::serviceByStorageId(appRef);
    }
    if ((!service || !service->isValid()) && QFileInfo::exists(appRef)) {
        service = new KService(appRef);
    }
    if (!service || !service->isValid()) {
        return;
    }
    auto *job = new KIO::ApplicationLauncherJob(service);
    job->start();
}

void MenuBackend::openUserMenuConfig()
{
    const QFileInfo fi(m_userMenuPath);
    QDir().mkpath(fi.absolutePath());
    if (!fi.exists()) {
        QFile f(m_userMenuPath);
        if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
            const QByteArray starter = R"({
  // Extensiones personalizadas de Menú de comandos para KDE Plasma.
  // Cualquier entrada aquí sobrescribe o amplía el menú por defecto.
  // Para ocultar una entrada por defecto, usa: "id.entrada": null
  //
  // Ejemplo:
  // "trigger.mi-script": {
  //   "icon": "󰐊",
  //   "label": "Mi script",
  //   "searchTerms": ["custom", "script"],
  //   "action": "konsole --hold -e echo Hola"
  // }
}
)";
            f.write(starter);
        }
    }
    setupWatcher();
    QDesktopServices::openUrl(QUrl::fromLocalFile(m_userMenuPath));
}

void MenuBackend::toggle()
{
    Q_EMIT toggleRequested();
}

void MenuBackend::open(const QString &route)
{
    Q_EMIT openRequested(route.trimmed().isEmpty() ? QStringLiteral("root") : route);
}

void MenuBackend::close()
{
    Q_EMIT closeRequested();
}

} // namespace CommandMenu
