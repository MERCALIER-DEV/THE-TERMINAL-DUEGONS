#pragma once

#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include "num_vercion.h"

using namespace ftxui;

 inline auto cabesera1 = hbox({
        text("Version: " + num_vercion) | flex,
        text("THE TERMINAL DUEGONS") | flex | color(Color::Cyan),
        text("nivel 1: Vestibulo oscuro") | flex,  
    })  |border;

 inline auto cabesera2 = hbox({
        text("Version: " + num_vercion) | flex,
        text("THE TERMINAL DUEGONS") | flex | color(Color::GrayLight),
        text("nivel 2: Corredores") | flex | color(Color::Orange1),
    })  |border;

 inline auto cabesera3 = hbox({
        text("Version: " + num_vercion) | flex,
        text("THE TERMINAL DUEGONS") | flex | color(Color::Cyan),
        text("nivel 3: Profundidades") | flex,  
    })  |border;

inline auto cabesera4 = hbox({
        text("Version: " + num_vercion) | flex,
        text("THE TERMINAL DUEGONS") | flex | color(Color::White),
        text("nivel 4: Calabozo retorcido") | flex,  
    })  |border;

inline auto cabesera5 = hbox({
        text("Version: " + num_vercion) | flex,
        text("THE TERMINAL DUEGONS") | flex | color(Color::White),
        text("nivel 5: Trono Terminal") | flex,  
    })  |border;

inline auto cabesera_menu_principal = hbox({
        text("Version: " + num_vercion) | flex | color(Color::Yellow1),
        text("THE TERMINAL DUEGONS") | flex | color(Color::Yellow1),
        text("MENU PRINCIPAL") | flex | color(Color::Yellow1),  
    })  |border;

inline auto cabesera_menu_GameOver = hbox({
        text("Version: " + num_vercion) | flex,
        text("THE TERMINAL DUEGONS") | flex | color(Color::Black),
        text("HAS MUERTO") | flex | color(Color::Black),  
    })  |border;