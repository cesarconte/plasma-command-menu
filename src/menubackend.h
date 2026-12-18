#pragma once

#include "menulistmodel.h"
#include "menuparser.h"

#include <QFileSystemWatcher>
#include <QHash>
#include <QObject>
#include <QProcess>
#include <QSet>
#include <QStringList>
#include <QTimer>
#include <qqmlregistration.h>

namespace CommandMenu {

class MenuBackend : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.cesar.commandmenu.Menu")
    QML_ELEMENT

    Q_PROPERTY(MenuListModel *model READ model CONSTANT)
    Q_PROPERTY(QString activeMenu READ activeMenu NOTIFY activeMenuChanged)
    Q_PROPERTY(QString activeTitle READ activeTitle NOTIFY activeTitleChanged)
    Q_PROPERTY(QString breadcrumb READ breadcrumb NOTIFY breadcrumbChanged)
    Q_PROPERTY(bool canGoBack READ canGoBack NOTIFY canGoBackChanged)
    Q_PROPERTY(QString filterText READ filterText WRITE setFilterText NOTIFY filterTextChanged)
    Q_PROPERTY(int selectedIndex READ selectedIndex WRITE setSelectedIndex NOTIFY selectedIndexChanged)
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    Q_PROPERTY(QString defaultMenuPath READ defaultMenuPath WRITE setDefaultMenuPath NOTIFY defaultMenuPathChanged)
    Q_PROPERTY(QString userMenuPath READ userMenuPath CONSTANT)
    Q_PROPERTY(QString glyphFontFamily READ glyphFontFamily CONSTANT)
    Q_PROPERTY(bool dndActive READ dndActive NOTIFY internalStatesChanged)
    Q_PROPERTY(bool stayAwakeActive READ stayAwakeActive NOTIFY internalStatesChanged)
    Q_PROPERTY(bool nightLightActive READ nightLightActive NOTIFY internalStatesChanged)
    Q_PROPERTY(bool animationsEnabled READ animationsEnabled NOTIFY internalStatesChanged)
    Q_PROPERTY(bool canHibernate READ canHibernate NOTIFY internalStatesChanged)
    Q_PROPERTY(QString scheduledShutdownText READ scheduledShutdownText NOTIFY scheduledShutdownChanged)
    Q_PROPERTY(bool scheduledShutdownActive READ scheduledShutdownActive NOTIFY scheduledShutdownChanged)

public:
    explicit MenuBackend(QObject *parent = nullptr);
    ~MenuBackend() override;

    MenuListModel *model() const { return m_model; }
    QString activeMenu() const { return m_activeMenu; }
    QString activeTitle() const { return m_activeTitle; }
    QString breadcrumb() const { return m_breadcrumb; }
    bool canGoBack() const { return !m_navStack.isEmpty(); }
    QString filterText() const { return m_filterText; }
    void setFilterText(const QString &text);
    int selectedIndex() const { return m_selectedIndex; }
    void setSelectedIndex(int index);
    bool loading() const { return m_loading; }
    QString defaultMenuPath() const { return m_defaultMenuPath; }
    void setDefaultMenuPath(const QString &path);
    QString userMenuPath() const { return m_userMenuPath; }
    QString glyphFontFamily() const { return m_glyphFontFamily; }

    bool dndActive() const { return m_dndActive; }
    bool stayAwakeActive() const { return m_stayAwakeCookie != 0; }
    bool nightLightActive() const { return m_nightLightActive; }
    bool animationsEnabled() const { return m_animationsEnabled; }
    bool canHibernate() const { return m_canHibernate; }
    QString scheduledShutdownText() const { return m_scheduledShutdownText; }
    bool scheduledShutdownActive() const { return !m_scheduledShutdownText.isEmpty(); }

    Q_INVOKABLE void openMenu(const QString &route = QStringLiteral("root"));
    Q_INVOKABLE void activateRow(int index);
    Q_INVOKABLE bool navigateBack();
    Q_INVOKABLE void moveSelection(int delta);
    Q_INVOKABLE void runCommand(const QString &command);
    Q_INVOKABLE void openUserMenuConfig();
    Q_INVOKABLE void reloadAll();

public Q_SLOTS:
    Q_SCRIPTABLE void toggle();
    Q_SCRIPTABLE void open(const QString &route = QStringLiteral("root"));
    Q_SCRIPTABLE void close();

Q_SIGNALS:
    void activeMenuChanged();
    void activeTitleChanged();
    void breadcrumbChanged();
    void canGoBackChanged();
    void filterTextChanged();
    void selectedIndexChanged();
    void loadingChanged();
    void defaultMenuPathChanged();
    void internalStatesChanged();
    void scheduledShutdownChanged();
    void closeRequested();
    void toggleRequested();
    void openRequested(const QString &route);

private:
    void loadMenuFiles();
    void rebuildTree();
    void rebuildDisplayRows();
    void refreshInternalStates();
    void refreshScheduledShutdown();
    void runGuardsAsync();
    void ensureProviderLoaded(const QString &menuId);
    void loadProvidersForSearch();
    void startNextProvider();
    void loadAppsProvider(const QString &menuId);
    void handleSycocaChanged();
    void executeAction(const QString &action);
    void toggleStayAwake();
    void toggleDnd();
    void toggleNightLight();
    void toggleAnimations();
    void launchDesktopApp(const QString &appRef);
    void updateActiveHeader();
    QHash<QString, bool> internalFlagsMap() const;
    void setupWatcher();

    MenuListModel *m_model = nullptr;
    QString m_defaultMenuPath;
    QString m_userMenuPath;
    QString m_glyphFontFamily;
    QVector<MenuItem> m_defaultItems;
    QVector<MenuItem> m_userItems;
    MenuTree m_tree;
    GuardResults m_guards;

    QString m_activeMenu = QStringLiteral("root");
    QString m_activeTitle = QStringLiteral("Ir…");
    QString m_breadcrumb;
    QStringList m_navStack;
    QString m_filterText;
    int m_selectedIndex = 0;
    bool m_loading = false;

    QSet<QString> m_providersLoaded;
    QStringList m_providerQueue;
    QProcess *m_guardProc = nullptr;
    QProcess *m_providerProc = nullptr;
    QProcess *m_shutdownStatusProc = nullptr;
    QTimer m_shutdownStatusTimer;
    QString m_currentProviderMenuId;
    QString m_currentProviderKey;
    QFileSystemWatcher m_watcher;

    uint m_stayAwakeCookie = 0;
    uint m_dndCookie = 0;
    bool m_dndActive = false;
    bool m_nightLightActive = false;
    bool m_animationsEnabled = true;
    bool m_canHibernate = false;
    QString m_scheduledShutdownText;
};

} // namespace CommandMenu
