#include <iostream>
#include <string>
#include <vector>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/component.hpp>
#include "sit2_1.h"
#include "num_vercion.h"
#include "cajas_dialogo.h"
#include "cabesera.h"

using namespace ftxui;

enum class estadosit2_1{
    vivo,
    salir,
};

bool sit2_1(){

 auto crear_dialogo = [&](const std::vector<std::string>& opciones,
                           int& seleccion,
                           const Elements& contenido,
                           std::function<void()> accion) {
       auto caja = std::make_shared<cajas_dialogo>();
       caja->textos = contenido;

       auto menu = caja->menu_sit(opciones, seleccion, std::move(accion));

       return Renderer(menu, [caja, menu]() {
           return vbox({
               cabesera1,
               hbox({ menu->Render() | center | border, caja->texto_sit() }) | flex | border,
           });
       });
   };

   auto screen = ScreenInteractive::Fullscreen();
   estadosit2_1 estado_actual = estadosit2_1::vivo;

   std::vector<std::string> opcines = {
       "1.",
       "2.",
   };
   int seleccion = 0;

   screen.Loop(crear_dialogo(opcines, seleccion, {
       paragraph("texto ramdon xd"),
   }, [&] {
       if (seleccion == 0) {
           estado_actual = estadosit2_1::vivo;
       } else if (seleccion == 1) {
           estado_actual = estadosit2_1::vivo;
       }
       screen.ExitLoopClosure()();
   }));

 return false;
}
