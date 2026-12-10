// The About page (src/main/about.cpp).
#pragma once

#include <vector>

#include "librecomp/game.hpp"

extern std::vector<recomp::GameEntry> supported_games;

namespace recompui {
    class LauncherMenu;
}

namespace naboo {
    // A tab in the settings window: the port, its author and the credits.
    // Called with the other tabs, before recompui::config::finalize().
    void add_about_tab();

    // The launcher's menu: the usual options, with About before Exit.
    void init_launcher(recompui::LauncherMenu* menu);
}
