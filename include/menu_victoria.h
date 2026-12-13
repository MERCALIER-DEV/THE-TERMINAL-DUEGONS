#pragma once

#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include "num_vercion.h"
#include "cajas_dialogo.h"
#include "cabesera.h"

    inline void menu_victoria_1(){

        auto screen = ScreenInteractive::Fullscreen();

    auto descripcion = hbox({
        paragraph("Has completado con exito el primer nivel llegaste mas lejos que el que muchos aventureros preparate para mas desafios "),
    }) | flex | border;
   
    std::vector<std::string> opcines = {
        "Continuar con tu aventura",
    };

    int seleccion = 0;
    MenuOption menu_options;
    menu_options.on_enter = [&] {
        screen.ExitLoopClosure()();
    };

    auto menu = Menu(&opcines, &seleccion, menu_options);

    auto renderer = Renderer(menu, [&]() {
        return vbox({
            cabesera1,
           hbox({ menu->Render() | center | border,
            descripcion,
             }) | flex | border, 
        });
    });
    screen.Loop(renderer);
    }