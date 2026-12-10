// The About page: a tab in the settings window, opened from the launcher's
// About option. Who made the port, where it lives, and the credits (kept in
// step with README.md's Credits section).
#include "naboo_about.h"

#include <string>
#include <vector>

#include "SDL.h"

#include "librecomp/game.hpp"
#include "recompui/config.h"
#include "recompui/program_config.h"
#include "base/ui_launcher.h"
#include "elements/ui_button.h"
#include "elements/ui_element.h"
#include "elements/ui_label.h"

namespace {
    const std::string about_tab_id = "about";
    const char* author_url = "https://github.com/wootbeer";
    const char* project_url = "https://github.com/wootbeer/naboorecomp";

    struct Credit {
        const char* name;
        const char* what;
        const char* url;
    };

    const std::vector<Credit> credits = {
        { "N64Recomp and N64ModernRuntime", "by Mr-Wiseguy and contributors: the recompiler and runtime this port is built with",
            "https://github.com/N64Recomp" },
        { "RT64", "by Dario and contributors: the renderer", "https://github.com/rt64/rt64" },
        { "RecompFrontend", "by the N64Recomp contributors: the launcher, menus and input",
            "https://github.com/N64Recomp/RecompFrontend" },
        { "splat, spimdisasm and rabbitizer", "by ethteck, Decompollaborate and contributors: used to split the ROM",
            "https://github.com/ethteck/splat" },
        { "n64sym", "by shygoo: its libultra signatures name the library functions", "https://github.com/shygoo/n64sym" },
        { "olivieryuyu's microcode research", "his decoding of Factor 5's graphics microcode for GLideN64 described how its "
            "commands behave (no GLideN64 code is included)", "https://github.com/gonetz/GLideN64" },
        { "mupen64plus", "used as a reference to compare the game's memory against", "https://mupen64plus.org/" },
        { "RogueSquadron64Recomp", "by MikeSemicolonD: a reference for Factor 5's engine (no code included)",
            "https://github.com/MikeSemicolonD/RogueSquadron64Recomp" },
        { "rogue_squadron64", "decomp by Tmcg2: a reference for Factor 5's engine (no code included)",
            "https://github.com/Tmcg2/rogue_squadron64" },
        { "Exo 2", "font by Natanael Gama, SIL Open Font License", "https://github.com/NDISCOVER/Exo-2.0" },
        { "Noto Emoji", "font by Google, SIL Open Font License", "https://github.com/googlefonts/noto-emoji" },
        { "PromptFont", "button prompt font by Shinmera, SIL Open Font License", "https://shinmera.com/promptfont" },
    };

    void open_url(const char* url) {
        SDL_OpenURL(url);
    }

    recompui::Label* add_text(recompui::ContextId context, recompui::Element* parent, const std::string& text, recompui::theme::Typography typography) {
        recompui::Label* label = context.create_element<recompui::Label>(parent, text, typography);
        label->set_white_space(recompui::WhiteSpace::Normal);
        return label;
    }

    recompui::Button* add_link(recompui::ContextId context, recompui::Element* parent, const std::string& text, const char* url) {
        recompui::Button* button = context.create_element<recompui::Button>(parent, text, recompui::ButtonStyle::Tertiary, recompui::ButtonSize::Small);
        button->add_pressed_callback([url]() { open_url(url); });
        return button;
    }

    void create_about_contents(recompui::ContextId context, recompui::Element* parent) {
        using namespace recompui;

        Element* page = context.create_element<Element>(parent, 0, "div", false);
        page->set_display(Display::Flex);
        page->set_flex_direction(FlexDirection::Column);
        page->set_width(100.0f, Unit::Percent);
        page->set_height(100.0f, Unit::Percent);
        page->set_padding(32.0f);
        page->set_gap(12.0f);
        page->set_overflow_y(Overflow::Auto);

        Label* title = add_text(context, page, "Star Wars Episode I: Battle for Naboo Recompiled", theme::Typography::Header2);
        title->set_color(theme::color::Primary);
        add_text(context, page, "Version " + recomp::get_project_version().to_string(), theme::Typography::LabelSM);

        Element* byline = context.create_element<Element>(page, 0, "div", false);
        byline->set_display(Display::Flex);
        byline->set_flex_direction(FlexDirection::Row);
        byline->set_align_items(AlignItems::Center);
        byline->set_gap(12.0f);
        add_text(context, byline, "A PC port by", theme::Typography::LabelLG);
        add_link(context, byline, "wootbeer", author_url);
        add_link(context, byline, "Project page", project_url);

        add_text(context, page,
            "Unofficial, and not affiliated with the game's rights holders. No game data is included: you need your own copy. "
            "The port's own code is licensed under the GPL-3.0; the game remains the property of its rights holders.",
            theme::Typography::Body);

        Label* heading = add_text(context, page, "Credits", theme::Typography::Header3);
        heading->set_margin_top(16.0f);

        for (const Credit& credit : credits) {
            Element* row = context.create_element<Element>(page, 0, "div", false);
            row->set_display(Display::Flex);
            row->set_flex_direction(FlexDirection::Row);
            row->set_align_items(AlignItems::Center);
            row->set_gap(12.0f);
            add_link(context, row, credit.name, credit.url);
            Label* what = add_text(context, row, credit.what, theme::Typography::Body);
            what->set_flex_shrink(1.0f);
        }
    }
}

void naboo::add_about_tab() {
    recompui::config::create_tab("About", about_tab_id, create_about_contents);
}

void naboo::init_launcher(recompui::LauncherMenu* menu) {
    const recomp::GameEntry& game = supported_games[0];
    recompui::GameOptionsMenu* options = menu->init_game_options_menu(game.game_id, game.mod_game_id, game.display_name,
        game.thumbnail_bytes, recompui::GameOptionsMenuLayout::Center);
    recompui::update_game_mod_id(game.mod_game_id);
    options->add_start_game_or_load_rom_option();
    options->add_setup_controls_option();
    options->add_settings_option();
    options->add_mods_option();
    options->add_option("About", []() {
        recompui::config::set_tab(about_tab_id);
        recompui::hide_all_contexts();
        recompui::config::open();
    });
    options->add_exit_option();
}
