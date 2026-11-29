// SPDX-FileCopyrightText: 2026 Strandzen <strandzen@gmail.com>
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QString>
#include <QStringList>

// KWin only loads an effect built for its exact version, so Sirkel stops
// working after every KWin update until it's rebuilt. Shared by the
// settings' About page and sirkel-rebuild (the login notification and the
// Rebuild button), so both always agree. Doesn't link KWin: it has to keep
// working after the KWin update it checks for. Everything here reads files
// rather than starting programs, so it's cheap enough for every login.
namespace Rebuild
{

enum class EffectStatus {
    Running, // loaded, versions match
    Rebuild, // built for another KWin than the installed one
    Relogin, // enabled and matching, but not loaded yet
    Disabled, // turned off in Desktop Effects
};

// The KWin version in an effect plugin's IID
// ("org.kde.kwin.EffectPluginFactory6.8.1"): exactly what KWin compares
// before loading it. Empty for any other IID.
QString versionFromIid(const QString &iid);
// The KWin version a library link like libkwin.so.6 points at
// ("libkwin.so.6.8.1"); empty if there's no such file.
QString versionFromLibraryLink(const QString &link);

// The KWin version the installed Sirkel was built for, read from the
// installed plugin without loading it. Right even after a rebuild while
// the settings are open, unlike a version compiled into them. The version
// this binary was built against if the plugin can't be found.
QString builtForKWin();
// The link to KWin's library (libkwin.so.6) whose target names the
// installed version. $SIRKEL_TEST_KWIN_LIBRARY replaces it in the stress
// test, which fakes a KWin update by repointing its own link.
QString kwinLibraryLink();
// The installed KWin, which is what the next login runs.
QString installedKWin();
// Whether Sirkel is turned on in Desktop Effects (kwinrc, read fresh).
bool effectEnabled();

// The installed KWin is known and isn't the one Sirkel was built for.
bool needsRebuild(const QString &builtFor, const QString &installed);
EffectStatus effectStatus(const QString &builtFor, const QString &installed, bool loaded, bool enabled);
// "running", "rebuild", "relogin" or "disabled", for QML.
QString statusName(EffectStatus status);
// The login notification: only when Sirkel is turned on and won't load.
bool shouldNotify(const QString &builtFor, const QString &installed, bool enabled);

// Where a package install says which AUR package it is: a file
// `aur-package` holding its name (sirkel or sirkel-git). Only the packages
// install it: its presence is what tells a package install from a
// `cmake --install`.
QString packageDir();
// That name, empty if there's none.
QString aurPackage();
// An AUR package name in packageDir() and sirkel-rebuild built.
bool canRebuild();
// What a rebuild needs: from base-devel fakeroot, binutils, make and a C++
// compiler, and git to fetch the package from the AUR. Looked for directly
// rather than asking pacman for base-devel, which systems that got it as a
// group (before it became a package) don't have although every tool is
// there.
bool hasBuildTools();

// What a rebuild fetches (the AUR package's git repository: its current
// PKGBUILD and files; the AUR doesn't serve downloadable snapshots) and
// where it works (~/.cache/sirkel: the build folder, the lock and the log).
struct RebuildPaths {
    QString repoUrl;
    QString buildDir;
    QString lockFile;
    QString logFile;
    QString scriptFile;
};
RebuildPaths defaultPaths();

// `value` single-quoted for sh.
QString shellQuote(const QString &value);

// The script the terminal runs: takes the lock (or says a rebuild is
// already running), clones the package from the AUR into a clean build
// folder, runs `makepkg -si` with its output also saved to the log, says
// how it went and waits for Enter so the window stays open.
QString rebuildScript(const RebuildPaths &paths);

// KTerminalLauncherJob keeps Konsole (--noclose) and xterm (-hold) open
// after the command ends, so the script's "Press Enter to close" wouldn't
// close them. For those two, given the terminal's Exec, the program and
// arguments to start it ourselves without that; empty for any other
// terminal, which KTerminalLauncherJob opens as usual.
QStringList closingTerminalCommand(const QString &terminalExec, const QString &scriptFile, const QString &workDir);

} // namespace Rebuild
